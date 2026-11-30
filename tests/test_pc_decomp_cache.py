"""Supported JP PC decompiles are copied from a batch cache. Packs never run Ghidra."""
import json
import os
from pathlib import Path
import tempfile
import unittest
from unittest import mock

from tools import ghidra_decompile as gd
from tools import pack_asm
from tools import pc_decomp_cache
from tools import pc_gc_anchors
from tools import shared_work

tp = pack_asm._task_pack()

ANCHORS = """\
gc_addr\tgc_function\tpc_function\tevidence\taudit
0x80001000\tFoo\t0x00401000\tstrings: a\tsupported: 2 constants, 0 floats, callees 1 agree 0 differ
0x80002000\tBar\t0x00402000\tcallee of Foo\tweak: 0 constants, 0 floats, callees 0 agree 1 differ
0x80003000\tBaz\t0x00403000\tlayout gap\tpartial: 1 constants, 0 floats, callees 0 agree 0 differ
0x80004000\tQux\t0x00404000\tcallee of Foo\tunchecked: 0 constants, 0 floats, callees 0 agree 0 differ
0x80005000\tAlmost\t0x00405000\tstrings: a\tsupportedly not a verdict
"""


class ParseTest(unittest.TestCase):
    def test_only_an_exact_supported_verdict(self):
        rows = pc_decomp_cache.parse_supported(ANCHORS)
        self.assertEqual([row.name for row in rows], ["Foo"])

    def test_key_changes_with_the_exe_or_the_audit(self):
        rows = pc_decomp_cache.parse_supported(ANCHORS)
        first = pc_decomp_cache.cache_key("aaa", rows)
        self.assertNotEqual(first, pc_decomp_cache.cache_key("bbb", rows))
        edited = [pc_decomp_cache.Pair(rows[0].gc_addr, rows[0].name, rows[0].pc_addr,
                                       rows[0].evidence, "supported: 9 constants, 0 floats, callees 1 agree 0 differ")]
        self.assertNotEqual(first, pc_decomp_cache.cache_key("aaa", edited))


class CacheTest(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.shared = self.root / "shared"
        self.shared.mkdir()
        self.exe = self.root / "game.exe"
        self.exe.write_bytes(b"exe-v1")
        self.analysis = self.root / "pc_analysis"
        self.analysis.mkdir()
        (self.analysis / "gc_pc_anchors.tsv").write_text(ANCHORS)
        self.out = self.root / "work"
        self._old_shared = os.environ.get("LSW1_SHARED_WORK")
        os.environ["LSW1_SHARED_WORK"] = str(self.shared)
        shared_work.shared_work.cache_clear()
        pc_decomp_cache._pairs_memo.clear()
        pc_decomp_cache._sha_memo.clear()

        def restore_shared():
            if self._old_shared is None:
                os.environ.pop("LSW1_SHARED_WORK", None)
            else:
                os.environ["LSW1_SHARED_WORK"] = self._old_shared
            shared_work.shared_work.cache_clear()

        self.addCleanup(restore_shared)
        self.addCleanup(pc_decomp_cache._pairs_memo.clear)
        self.addCleanup(pc_decomp_cache._sha_memo.clear)
        for patch in (mock.patch.object(pc_gc_anchors, "OUT_DIR", self.analysis),
                      mock.patch.object(pc_gc_anchors, "find_exe", return_value=self.exe)):
            patch.start()
            self.addCleanup(patch.stop)

    def seed(self, body: str, failed: dict | None = None) -> Path:
        pairs = pc_decomp_cache.supported_pairs()
        key = pc_decomp_cache.cache_key(pc_decomp_cache.file_sha256(self.exe), pairs)
        directory = self.shared / "pc-decompile" / key
        path = directory / "bodies" / "80001000.c"
        path.parent.mkdir(parents=True, exist_ok=True)
        if body is not None:
            path.write_text(body)
        (directory / "manifest.json").write_text(json.dumps({
            "version": 1, "key": key, "count": len(pairs), "wrote": 1, "failed": failed or {}}))
        pc_decomp_cache._sha_memo.clear()
        return path

    def test_supported_pack_inlines_the_body_and_the_audit(self):
        self.seed("void Foo(void) {\n  if (flag) use(1, \"spawn\");\n}\n")
        with mock.patch("subprocess.run", side_effect=AssertionError("ghidra")):
            path = pc_decomp_cache.install("Foo", self.out / "Foo", 0x80001000)
        text = path.read_text()
        self.assertIn(pc_decomp_cache.BANNER_MARK, text)
        self.assertIn("Struct offsets, calling convention and register use do not transfer.", text)
        self.assertIn("Only control flow, constants and strings are evidence. Target assembly decides.", text)
        self.assertIn("Audit: supported: 2 constants", text)
        self.assertIn("Pairing: strings: a", text)
        self.assertIn("use(1, \"spawn\")", text)
        note = pc_decomp_cache.donor_lines(0x80001000)
        self.assertIn("jp_ghidra.c", note[0])
        self.assertIn("Target assembly decides", " ".join(note))

    def test_weak_partial_unchecked_and_missing_add_nothing(self):
        self.seed("void Foo(void) {}\n")
        for name, addr in (("Bar", 0x80002000), ("Baz", 0x80003000), ("Qux", 0x80004000),
                           ("Almost", 0x80005000), ("Nope", 0x80009900)):
            task = self.out / name
            task.mkdir(parents=True)
            (task / "jp_ghidra.c").write_text("/* 32-bit MSVC x86 stale */\n")
            with mock.patch("subprocess.run", side_effect=AssertionError("ghidra")):
                self.assertIsNone(pc_decomp_cache.install(name, task, addr))
            self.assertFalse((task / "jp_ghidra.c").exists())
            self.assertEqual(pc_decomp_cache.donor_lines(addr), [])
            self.assertEqual(pc_decomp_cache.stamp_token(name), "none")
        task = self.out / "Bar"
        (task / "jp_ghidra.c").write_text("/* keeper notes */\n")
        self.assertIsNone(pc_decomp_cache.install("Bar", task, 0x80002000))
        self.assertEqual((task / "jp_ghidra.c").read_text(), "/* keeper notes */\n")

    def test_duplicate_name_is_not_guessed(self):
        (self.analysis / "gc_pc_anchors.tsv").write_text(
            ANCHORS + "0x80001004\tFoo\t0x00401004\tcallee of Foo\tsupported: 3 constants, 0 floats, callees 1 agree 0 differ\n")
        pc_decomp_cache._pairs_memo.clear()
        task = self.out / "Foo"
        task.mkdir(parents=True)
        self.assertIsNone(pc_decomp_cache.install("Foo", task))
        self.assertFalse((task / "jp_ghidra.c").exists())
        self.assertEqual(pc_decomp_cache.stamp_token("Foo"), "none")
        self.seed("void at_1000(void) {}\n")
        # The address still selects one pair. The name alone does not.
        path = pc_decomp_cache.install("Foo", task, 0x80001000)
        self.assertIn("void at_1000", path.read_text())

    def test_large_body_is_a_pointer(self):
        raw = "void big(void) {\n" + ("  x++;\n" * (pc_decomp_cache.INLINE_LIMIT // 4))
        src = self.seed(raw)
        path = pc_decomp_cache.install("Foo", self.out / "Foo", 0x80001000)
        text = path.read_text()
        self.assertIn(str(src), text)
        self.assertIn("Audit: supported:", text)
        self.assertNotIn("x++;", text)

    def test_missing_cache_and_missing_exe_leave_a_note(self):
        with mock.patch("subprocess.run", side_effect=AssertionError("ghidra")):
            path = pc_decomp_cache.install("Foo", self.out / "Foo", 0x80001000)
        self.assertIn("Nothing was guessed", path.read_text())
        self.assertIn("cache-pc", path.read_text())
        self.assertNotIn("void ", path.read_text())
        with mock.patch.object(pc_gc_anchors, "find_exe", return_value=None):
            path = pc_decomp_cache.install("Foo", self.out / "Foo", 0x80001000)
            self.assertEqual(pc_decomp_cache.stamp_token("Foo"), "supported:unavailable")
        self.assertIn("not available", path.read_text())

    def test_absent_tables_add_nothing(self):
        (self.analysis / "gc_pc_anchors.tsv").unlink()
        pc_decomp_cache._pairs_memo.clear()
        self.assertIsNone(pc_decomp_cache.install("Foo", self.out / "Foo", 0x80001000))
        self.assertFalse((self.out / "Foo" / "jp_ghidra.c").exists())
        self.assertEqual(pc_decomp_cache.stamp_token("Foo"), "none")

    def test_failed_decompile_is_not_replaced_with_a_guess(self):
        self.seed(None, failed={"0x80001000": "error: function not found: 0x00401000"})
        # seed() with body None still writes the path only if body is not None. Create the dir.
        path = pc_decomp_cache.install("Foo", self.out / "Foo", 0x80001000)
        text = path.read_text()
        self.assertIn("decompile failed", text)
        self.assertIn("Nothing was guessed", text)
        self.assertNotIn("void ", text)

    def test_build_is_one_headless_pass(self):
        calls = []

        def fake_headless(args, **kwargs):
            calls.append(list(args))
            jobs = Path(args[args.index("--jobs") + 1])
            for line in jobs.read_text().splitlines():
                dest = Path(line.split("=", 1)[1])
                dest.write_text("void cached(int n) { use(n, \"ok\"); }\n")
            return "INFO  ExportFunctionDecomp.java> wrote out.c (GhidraScript)\n"

        patches = (
            mock.patch.object(gd, "find_analyze_headless", return_value="analyzeHeadless"),
            mock.patch.object(gd, "pc_ready", return_value=True),
            mock.patch.object(gd, "check_location"),
            mock.patch.object(gd, "pc_context", return_value=(self.exe, None, {})),
            mock.patch.object(gd, "write_pc_names", return_value=[]),
            mock.patch.object(gd, "headless", side_effect=fake_headless),
            mock.patch.object(pc_gc_anchors, "ensure_tables", return_value=None),
        )
        for patch in patches:
            patch.start()
            self.addCleanup(patch.stop)
        self.assertEqual(pc_decomp_cache.build(), 0)
        self.assertEqual(len(calls), 1)
        self.assertIn("--jobs", calls[0])
        self.assertEqual(calls[0].count("-postScript"), 1)
        self.assertEqual(pc_decomp_cache.build(), 0)
        self.assertEqual(len(calls), 1)
        text = pc_decomp_cache.install("Foo", self.out / "Foo", 0x80001000).read_text()
        self.assertIn("use(n, \"ok\")", text)

    def test_stamp_refreshes_the_decompile_and_keeps_the_candidate(self):
        build = self.root / "build/GL5E4F"
        unit = build / "asm/auto/game/foo.s"
        unit.parent.mkdir(parents=True)
        asm = ".fn Foo, global\n\tblr\n.endfn Foo\n"
        unit.write_text(asm)
        (build / "config.json").write_text(json.dumps({"units": [
            {"object": "build/GL5E4F/obj/auto/game/foo.o", "name": "auto/game/foo.c"}]}))
        symtab = self.root / "symbols.txt"
        symtab.write_text("Foo = .text:0x80001000; // type:function size:0x4\n")
        for patch in (mock.patch.object(tp, "ASM_FILE", build / "asm/auto_01_800034A0_text.s"),
                      mock.patch.object(tp, "SYMTAB", symtab),
                      mock.patch.dict(tp._ASM_INDEX, clear=True),
                      mock.patch.dict(tp._UNIT_ASM, clear=True),
                      mock.patch.dict(pack_asm._SYMBOLS, clear=True)):
            patch.start()
            self.addCleanup(patch.stop)
        self.seed("void old_body(void) {}\n")
        task = self.out / "Foo"
        task.mkdir(parents=True)
        (task / "asm.s").write_text(asm)
        (task / "candidate.c").write_text("void Foo(void) { keep(); }\n")
        (task / "donor_evidence.md").write_text("donor\n")
        pack_asm.ensure_asm("Foo", self.out)
        self.assertIn("old_body", (task / "jp_ghidra.c").read_text())
        self.assertTrue(pack_asm.stamp_current(task))
        src = self.seed("void new_body(void) {}\n")
        os.utime(src, ns=(src.stat().st_atime_ns, src.stat().st_mtime_ns + 1_000_000))
        pc_decomp_cache._sha_memo.clear()
        pack_asm.ensure_asm("Foo", self.out)
        self.assertIn("new_body", (task / "jp_ghidra.c").read_text())
        self.assertEqual((task / "candidate.c").read_text(), "void Foo(void) { keep(); }\n")
        self.assertTrue(pack_asm.stamp_current(task))
        with mock.patch.object(tp, "locate_asm", side_effect=AssertionError("re-extracted")):
            pack_asm.ensure_asm("Foo", self.out)
