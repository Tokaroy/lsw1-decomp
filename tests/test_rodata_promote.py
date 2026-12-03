"""Synthetic layouts and sources for tools/rodata_promote.py; no retail bytes."""
import unittest

from tools import rodata_promote as rp

BASE = 0x80100000
HDR = b"../nu2api.legogc/numath/ngc/VuMath.h\0\0\0\0"  # 0x28
STUB = b"VuMtxInitRot NOT fully implemented!\0"          # 0x24, header copy 0x4C


class BoundaryTests(unittest.TestCase):
    def test_one_header_copy_late(self):
        data = bytes(16) + HDR + STUB + bytes(4) + bytes(32)
        copy = BASE + 16
        start = copy + len(HDR) + len(STUB)  # 0x4C after the copy, 4 mod 8
        rows = rp.boundary_issues([("a", (BASE, copy)), ("b", (start, start + 32))], data, BASE)
        (row,) = rows
        self.assertEqual(row["kind"], "one header copy late")
        self.assertEqual(row["proposed_start"], copy)

    def test_head_belongs_to_previous_tu(self):
        start = BASE + 12
        data = bytes(16) + bytes(8) + HDR + STUB + bytes(16)
        copy = BASE + 24
        rows = rp.boundary_issues([("a", (BASE, start)), ("b", (start, BASE + len(data)))], data, BASE)
        (row,) = rows
        self.assertEqual(row["kind"], "head belongs to the previous TU")
        self.assertEqual(row["proposed_start"], copy)

    def test_aligned_start_is_fine(self):
        data = HDR + STUB + bytes(12)
        self.assertEqual(rp.boundary_issues([("a", (BASE, BASE + len(data)))], data, BASE), [])


SRC = """#include "types.h"
static const char unk_1[] = "x";
void a(void)
{
}
static const char unk_2[] = "y";
void c(void)
{
    b();
}
void b(void)
{
}
"""


class OrderTests(unittest.TestCase):
    def test_block_comment_line_ending_in_semicolon_stays_whole(self):
        src = "/* a;\n * b. */\nvoid f(void) { }\n"
        chunks = rp.split_chunks(src)
        self.assertEqual(chunks[0], "/* a;\n * b. */\nvoid f(void) { }")

    def test_continued_define_is_one_chunk(self):
        src = ("#define STEP(v) \\\n    if ((v) > 0) { \\\n        (v)--; \\\n    }\n"
               "struct s { int x; };\nvoid f(void) { }\n")
        chunks = rp.split_chunks(src)
        self.assertEqual(chunks[0], "#define STEP(v) \\\n    if ((v) > 0) { \\\n        (v)--; \\\n    }")
        self.assertEqual(rp.definition_name(chunks[-2] if chunks[-1] == "" else chunks[-1]), "f")
        self.assertIsNone(rp.definition_name(chunks[0]))
        self.assertEqual(rp._chunk_kind(chunks[0], {"f"}), "shared")

    def test_reorder_keeps_placeholders_with_next_definition(self):
        text, moved = rp.reorder(SRC, ["a", "b", "c"])
        self.assertEqual(moved, ["b", "c"])
        self.assertLess(text.index("void b"), text.index("unk_2"))
        self.assertLess(text.index("unk_2"), text.index("void c"))
        self.assertLess(text.index("unk_1"), text.index("void a"))

    def test_inline_marks_and_checks_caller_order(self):
        text, _ = rp.reorder(SRC, ["a", "b", "c"], {"b"})
        self.assertIn("inline void b", text)
        problems = rp.inline_problems(text, {"b"})
        self.assertTrue(any("c calls deferred b" in p for p in problems))
        ok, _ = rp.reorder(SRC, ["a", "c", "b"], {"b"})
        self.assertEqual(rp.inline_problems(ok, {"b"}), [])

    def test_moved_callback_gets_prototype(self):
        src = ('#include "types.h"\nvoid cb(s32 a)\n{\n}\n\nvoid f(void)\n{\n    set(cb);\n}\n')
        text, moved = rp.reorder(src, ["f", "cb"])
        self.assertEqual(moved, ["f", "cb"])
        self.assertLess(text.index("void cb(s32 a);"), text.index("void f(void)"))

    def test_mixed_declaration_forms_stay_in_place(self):
        src = ('#include "types.h"\ns32 m();\n\nvoid a(void)\n{\n    m(1);\n}\n\n'
               's32 m(s32);\n\nvoid b(void)\n{\n    m(2);\n}\n')
        text, _ = rp.reorder(src, ["a", "b"])
        self.assertLess(text.index("void a(void)"), text.index("s32 m(s32);"))

    def test_macro_problems(self):
        self.assertEqual(rp.macro_problems("#define X 1\n#undef X\n"), [])
        self.assertTrue(rp.macro_problems("#undef X\n#define X 1\n"))

    def test_already_ordered(self):
        text, moved = rp.reorder(SRC, ["a", "c", "b"])
        self.assertEqual((text, moved), (SRC, []))


class GateTests(unittest.TestCase):
    def test_newly_counted(self):
        old = {"units": [{"functions": [{"name": "f", "fuzzy_match_percent": 99.5, "size": "8"},
                                        {"name": "g", "fuzzy_match_percent": 100.0, "size": "4"}]}]}
        new = {"units": [{"functions": [{"name": "f", "fuzzy_match_percent": 100.0, "size": "8"},
                                        {"name": "g", "fuzzy_match_percent": 100.0, "size": "4"}]}]}
        self.assertEqual(rp.newly_counted(old, new), [("f", 8)])


class SplitTests(unittest.TestCase):
    def test_placeholder_across_a_cut_is_cut_without_the_header_copy(self):
        words = ", ".join(str(n) for n in range(2 + 19 + 3))
        src = f"static const u32 unk_80001000[24] = {{\n    {words},\n}};\n"
        out = rp.cut_placeholders(src, [0x80001008], {0x80001008})
        self.assertIn("unk_80001000[2] = {\n    0, 1,\n};", out)
        self.assertIn("unk_80001054[3] = {\n    21, 22, 23,\n};", out)
        self.assertEqual(rp.cut_placeholders(src, [0x80002000], {0x80002000}), src)

    def test_placeholder_goes_to_the_piece_holding_its_address(self):
        src = ("void a(void) { }\n/* pool */\nstatic const u32 unk_80001010[1] = { 0 };\n"
               "void b(void) { }\n")
        texts, _ = rp.split_source(src, {"a": 0, "b": 1}, 2, [(0x80001000, 0x80001020),
                                                               (0x80001020, 0x80001040)])
        self.assertIn("unk_80001010", texts[0])
        self.assertIn("/* pool */", texts[0])
        self.assertNotIn("unk_80001010", texts[1])

    def test_filler_stub_goes_to_the_piece_holding_its_address(self):
        src = ("void a(void) { }\n"
               "static inline const char *unk_80001024_stub(void) { return \"~p\"; }\n"
               "void b(void) { }\n")
        texts, _ = rp.split_source(src, {"a": 0, "b": 1}, 2, [(0x80001000, 0x80001020),
                                                               (0x80001020, 0x80001040)])
        self.assertNotIn("unk_80001024_stub", texts[0])
        self.assertIn("unk_80001024_stub", texts[1])

    def test_reorder_keeps_a_filler_stub_before_its_definition(self):
        # the stub emits its string where it stands; hoisting it moved every later literal
        src = ("void a(void) { }\n"
               "void b(void) { }\n"
               "static inline const char *unk_80001024_stub(void) { return \"~p\"; }\n"
               "void c(void) { }\n")
        text, _ = rp.reorder(src, ["a", "b", "c"])
        self.assertLess(text.index("void b("), text.index("unk_80001024_stub"))
        self.assertLess(text.index("unk_80001024_stub"), text.index("void c("))

    SRC = """#include "types.h"
extern int g;

void a(void)
{
    g = 1;
}

static const unsigned unk_1[1] = { 1 };

#define _ONCE 1
void b(void)
{
    g = _ONCE;
}
"""

    def test_split_source_shares_declarations_and_moves_data(self):
        outs, notes = rp.split_source(self.SRC, {"a": 0, "b": 1}, 2)
        self.assertEqual(notes, [])
        for out in outs:
            self.assertIn('#include "types.h"', out)
            self.assertIn("extern int g;", out)
            self.assertIn("#define _ONCE 1", out)  # single-use macro hoisted into every piece
        self.assertIn("void a(void)", outs[0])
        self.assertNotIn("void b(void)", outs[0])
        self.assertIn("unk_1", outs[1])  # data travels with the definition after it
        self.assertLess(outs[1].index("#define _ONCE"), outs[1].index("void b(void)"))

    def test_redefined_macro_stays_in_place(self):
        src = self.SRC.replace("#define _ONCE 1\n", "#define _ONCE 1\n#undef _ONCE\n#define _ONCE 2\n")
        outs, _ = rp.split_source(src, {"a": 0, "b": 1}, 2)
        self.assertNotIn("_ONCE", outs[0].split("void a(void)")[0])

    def test_rewrite_splits_and_configure(self):
        text = ("u.c:\n\t.text       start:0x80000000 end:0x80000100\n"
                "\t.rodata     start:0x80100000 end:0x80100100\n\t.data       start:0x80200000 end:0x80200010\n")
        out = rp._rewrite_splits(text, "u", [("u", (0x80000000, 0x80000080), (0x80100000, 0x80100050)),
                                             ("u_2", (0x80000080, 0x80000100), (0x80100050, 0x80100100))], None)
        self.assertIn("u.c:\n\t.text       start:0x80000000 end:0x80000080", out)
        self.assertIn(".data       start:0x80200000", out.split("u_2.c:")[0])
        self.assertIn("u_2.c:\n\t.text       start:0x80000080 end:0x80000100", out)
        cfg = '    Object(Matching, "u.c"),\n'
        self.assertEqual(rp._rewrite_configure(cfg, "u", ["u_2"]),
                         '    Object(Matching, "u.c"),\n    Object(NonMatching, "u_2.c"),\n')
        # a head split off as its own unit links before UNIT
        self.assertEqual(rp._rewrite_configure(cfg, "u", ["p_2", "u", "u_2"]),
                         '    Object(NonMatching, "p_2.c"),\n    Object(Matching, "u.c"),\n'
                         '    Object(NonMatching, "u_2.c"),\n')

    def test_head_unit_name_skips_taken(self):
        self.assertEqual(rp.head_unit_name("d/p", {"d/p", "d/p_2", "d/p_3"}), "d/p_4")
        self.assertEqual(rp.head_unit_name("d/p", {"d/p"}), "d/p_2")

    def test_definition_name_struct_pointer_return(self):
        self.assertEqual(rp.definition_name("struct s* f(int a)\n{\n    return 0;\n}"), "f")
        self.assertIsNone(rp.definition_name("struct s {\n    int (*cb)(void);\n}"))

    def test_stale_target_check(self):
        from unittest import mock
        import verify_fn as vf
        sec = mock.Mock(size=0x208)
        sec.name = ".text"
        target = rp.rl.ROOT / "build" / "x.o"
        with mock.patch.object(vf, "Elf", return_value=mock.Mock(sections=[sec])):
            rp.stale_target_check(target, 0x208)
            with self.assertRaises(SystemExit):
                rp.stale_target_check(target, 0xAB8)

    def test_has_definition(self):
        self.assertFalse(rp.has_definition('#include "x.h"\nextern int a;\nvoid f(void);\n', {"f"}))
        self.assertTrue(rp.has_definition('extern int a;\nvoid f(void)\n{\n    a = 1;\n}\n', {"f"}))


class ScoreTests(unittest.TestCase):
    def test_function_scores(self):
        rep = {"units": [{"functions": [{"name": "f", "fuzzy_match_percent": 97.5}, {"name": "asm"}]}]}
        self.assertEqual(rp.function_scores(rep), {"f": 97.5, "asm": 0.0})


class LiteralTests(unittest.TestCase):
    def test_float_literal(self):
        import struct
        self.assertEqual(rp.float_literal(struct.pack(">f", 1.0)), "1.0f")
        self.assertEqual(rp.float_literal(struct.pack(">f", 0.1)), "0.1f")
        self.assertEqual(rp.float_literal(struct.pack(">d", 4503601774854144.0)), "4503601774854144.0")
        self.assertEqual(rp.float_literal(struct.pack(">f", 1e30)), "1.0e+30f")
        # FLT_MAX: shorter forms round past the f32 range and must not raise OverflowError.
        self.assertEqual(rp.float_literal(bytes.fromhex("7f7fffff")), "3.4028235e+38f")
        self.assertIsNone(rp.float_literal(struct.pack(">f", float("inf"))))

    def test_literal_rewrites(self):
        import struct
        data = struct.pack(">f", 0.5) + b"hello\0\0\0" + struct.pack(">f", 2.0)
        src = ("extern f32 lbl_80000000[];\nextern char lbl_80000004[];\nextern f32 lbl_8000000C[];\n"
               "void f(void) { g(lbl_80000000[0], lbl_80000004); h(lbl_8000000C); }\n")
        out, notes = rp.literal_rewrites(src, data, 0x80000000)
        self.assertNotIn("lbl_80000000", out)
        self.assertNotIn("lbl_80000004", out)
        self.assertIn('g(0.5f, "hello")', out)
        self.assertIn("extern f32 lbl_8000000C[];", out)
        self.assertEqual(notes, ["lbl_8000000C: 1 other uses kept"])

    def test_forward_tag_declaration_is_shared(self):
        self.assertEqual(rp._chunk_kind("struct nuscene_s;\n", set()), "shared")

    def test_gnu_inline_helper_is_shared(self):
        for kw in ("inline", "__inline__", "__inline"):
            self.assertEqual(rp._chunk_kind(f"static {kw} void *h(void) {{ return 0; }}\n", set()),
                             "shared", kw)
        self.assertEqual(rp._chunk_kind("void *h(void) { return 0; }\n", set()), "def?")

    def test_prototype_returning_function_pointer_is_shared(self):
        self.assertEqual(rp._chunk_kind("void (*fn_80009948(char *, s32))(char *, ...);\n", set()),
                         "shared")
        self.assertEqual(rp._chunk_kind("void (*hook)(s32);\n", set()), "data")

    def test_join_pieces_keeps_a_piece_with_the_one_before(self):
        plan = {"unit": "u", "pieces": [
            {"rodata": [0, 8], "text": [0, 16], "functions": ["a"], "paths": ["a.c"]},
            {"rodata": [8, 12], "text": [16, 32], "functions": ["b"], "paths": ["b.c"]},
            {"rodata": [12, 20], "text": [32, 40], "functions": ["c"], "paths": ["c.c"]},
        ]}
        joined = rp.join_pieces(plan, [2])
        self.assertEqual(len(joined["pieces"]), 2)
        self.assertEqual(joined["pieces"][1]["rodata"], [8, 20])
        self.assertEqual(joined["pieces"][1]["text"], [16, 40])
        self.assertEqual(joined["pieces"][1]["functions"], ["b", "c"])
        self.assertEqual(joined["pieces"][1]["folded"], ["c.c"])
        self.assertEqual(len(plan["pieces"]), 3)
        with self.assertRaises(SystemExit):
            rp.join_pieces(plan, [0])


if __name__ == "__main__":
    unittest.main()


class AsmPoolTests(unittest.TestCase):
    RETAIL = [
        {"offset": 0x0, "size": 0x4C, "kind": "header", "refs": []},
        {"offset": 0x50, "size": 4, "kind": "float", "refs": ["c_fn"]},
        {"offset": 0x54, "size": 4, "kind": "float", "refs": ["asm_a"]},
        {"offset": 0x58, "size": 2, "kind": "stripped", "refs": []},
        {"offset": 0x5C, "size": 4, "kind": "float", "refs": ["asm_b", "asm_a"]},
        {"offset": 0x60, "size": 4, "kind": "float", "refs": ["c_late", "c_next"]},
        {"offset": 0x64, "size": 4, "kind": "float", "refs": ["asm_c"]},
        {"offset": 0x68, "size": 4, "kind": "stripped", "refs": []},
    ]

    def test_runs_stop_at_defined_refs(self):
        runs = rp.asm_pool_runs(self.RETAIL, {"c_fn", "c_next", "c_late"})
        self.assertEqual(runs, [
            {"start": 0x54, "end": 0x60, "owners": ["asm_a", "asm_b"], "before": "c_late"},
            {"start": 0x64, "end": 0x68, "owners": ["asm_c"], "before": None},
        ])

    def test_extern_rodata_offsets(self):
        symbols = ("str_Podrace_Go = .rodata:0x801AFDA0; // type:object\n"
                   "lbl_801AFC9C = .rodata:0x801AFC9C; // type:object\n"
                   "str_Elsewhere = .rodata:0x80100000; // type:object\n")
        src = ("extern s32 str_Podrace_Go[];\nextern char str_Elsewhere[];\n"
               "f32 f(void) { return lbl_801AFC9C[0]; }\n")
        self.assertEqual(rp.extern_rodata_offsets(src, 0x801AFC50, 0x328, symbols), {0x150, 0x4C})

    def test_extern_read_word_joins_the_run(self):
        # c_late/c_next read 0x60 through lbl_ADDR, so the run carries it on to asm_c's float
        runs = rp.asm_pool_runs(self.RETAIL, {"c_fn", "c_next", "c_late"}, {0x60})
        self.assertEqual(runs, [
            {"start": 0x54, "end": 0x68, "owners": ["asm_a", "asm_b", "c_late", "c_next", "asm_c"],
             "before": None},
        ])

    def test_place_before_definition_and_at_end(self):
        src = "int a;\n\nvoid c_fn(void) {\n}\n\nvoid c_late(void) {\n}\n"
        runs = rp.asm_pool_runs(self.RETAIL, {"c_fn", "c_late"})
        out, notes = rp.place_asm_pools(src, runs, [["static const u32 unk_80000054[3];"],
                                                    ["static const u32 unk_80000064[1];"]], 0x80000000)
        self.assertLess(out.index("unk_80000054"), out.index("void c_late"))
        self.assertGreater(out.index("unk_80000054"), out.index("void c_fn"))
        self.assertTrue(out.rstrip().endswith("unk_80000064[1];"))
        self.assertEqual(len(notes), 2)
        again, notes = rp.place_asm_pools(out, runs, [["x"], ["y"]], 0x80000000)
        self.assertEqual(again, out)
        self.assertTrue(all("already has a placeholder" in n for n in notes))

    def test_place_never_splits_a_continued_define(self):
        src = "int a;\n\nvoid c_fn(void) {\n}\n\n#define M \\\n    (1)\nvoid c_late(void) {\n}\n"
        runs = rp.asm_pool_runs(self.RETAIL, {"c_fn", "c_late"})[:1]
        out, _ = rp.place_asm_pools(src, runs, [["static const u32 unk_80000054[3];"]], 0x80000000)
        self.assertLess(out.index("unk_80000054"), out.index("#define M"))
        self.assertIn("#define M \\\n    (1)\nvoid c_late", out)
