"""Compact objdiff JSON summaries, and the score_fn.py --diff-json fallback."""
import contextlib
import io
import json
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools import objdiff_compact as oc
from tools import score_fn

FIXTURES = Path(__file__).resolve().parent / "fixtures" / "objdiff"


def load(name: str) -> dict:
    return json.loads((FIXTURES / name).read_text())


class SummaryTests(unittest.TestCase):
    def test_register_kind_and_first_mismatch(self):
        summary = oc.summarize(load("register.json"), "fn")
        text = oc.format_summary(summary)
        self.assertEqual(summary.first_kind, "register")
        self.assertEqual(summary.first_row, 0)
        self.assertIn("objdiff first: #0 register  target: mr r3, r4  mine: mr r3, r5", text)
        self.assertIn("first block: #0-#0", text)
        self.assertTrue(oc.same_first_mismatch("mr r3, r4", "mr r3, r5", summary.first_target, summary.first_mine))

    def test_opcode_kind(self):
        summary = oc.summarize(load("opcode.json"), "fn")
        self.assertEqual(summary.first_kind, "opcode")
        self.assertIn("lwz r3, 0x4(r4)", summary.first_target)
        self.assertIn("lbz r3, 0x4(r4)", summary.first_mine)

    def test_symbol_kind_ignores_shared_reloc_type(self):
        summary = oc.summarize(load("symbol.json"), "fn")
        self.assertEqual(summary.first_kind, "symbol")
        self.assertIn("lbl_A@ha", summary.first_target)
        self.assertIn("lbl_B@ha", summary.first_mine)

    def test_relocation_kind_when_the_type_differs(self):
        summary = oc.summarize(load("relocation.json"), "fn")
        self.assertEqual(summary.first_kind, "relocation")
        self.assertIn("lbl_A@ha", summary.first_target)
        self.assertIn("lbl_A@l", summary.first_mine)

    def test_insert_and_delete_are_separate_ranges(self):
        summary = oc.summarize(load("insert_delete.json"), "fn")
        self.assertEqual([item.kind for item in summary.ranges], ["delete", "insert"])
        self.assertEqual(summary.first_kind, "delete")
        self.assertEqual(summary.first_target, "stw r0, 0x4(r28)")
        self.assertEqual(summary.first_mine, "")
        text = oc.format_summary(summary)
        self.assertIn("#0 delete  target: stw r0, 0x4(r28)  mine: -", text)
        self.assertIn("#1 insert  target: -  mine: addi r3, r3, 0x1", text)

    def test_first_block_starts_after_the_branch_and_includes_the_call(self):
        summary = oc.summarize(load("block.json"), "fn")
        self.assertEqual(summary.first_row, 4)
        self.assertEqual(summary.first_kind, "immediate")
        # `bl` falls through, so the prologue and the call share a block. `b` ends it,
        # and the branch target (`blr`) starts the block after the mismatch.
        self.assertEqual((summary.block_start, summary.block_end), (3, 4))
        self.assertIn("first block: #3-#4  1 mismatches", oc.format_summary(summary))

    def test_long_diff_keeps_the_first_block_and_caps_ranges(self):
        rows_l, rows_r = [], []
        for i in range(12):
            rows_l.append({
                "diff_kind": "DIFF_OP_MISMATCH",
                "instruction": {
                    "address": str(i * 8),
                    "formatted": f"lwz r3, 0x{i:x}(r4)",
                    "parts": [{"opcode": {"mnemonic": "lwz"}}, {"arg": {"opaque": "r3"}}],
                },
            })
            rows_r.append({
                "diff_kind": "DIFF_OP_MISMATCH",
                "instruction": {
                    "address": str(i * 8),
                    "formatted": f"lbz r3, 0x{i:x}(r4)",
                    "parts": [{"opcode": {"mnemonic": "lbz"}}, {"arg": {"opaque": "r3"}}],
                },
            })
            if i != 11:
                rows_l.append({"instruction": {"address": str(i * 8 + 4), "formatted": "nop",
                                               "parts": [{"opcode": {"mnemonic": "nop"}}]}})
                rows_r.append({"instruction": {"address": str(i * 8 + 4), "formatted": "nop",
                                               "parts": [{"opcode": {"mnemonic": "nop"}}]}})
        payload = {"left": {"symbols": [{"name": "fn", "match_percent": 1.0, "instructions": rows_l}]},
                   "right": {"symbols": [{"name": "fn", "match_percent": 1.0, "instructions": rows_r}]}}
        text = oc.format_summary(oc.summarize(payload, "fn"))
        self.assertIn("objdiff first: #0 opcode", text)
        self.assertIn("first block: #0-#22", text)
        self.assertIn("... 4 more ranges", text)
        self.assertLess(len(text.encode()), 1200)

    def test_missing_symbol(self):
        with self.assertRaises(oc.CompactError):
            oc.summarize(load("register.json"), "other")

    def test_instruction_text_collapses_hex_and_local_labels(self):
        self.assertTrue(oc.same_first_mismatch(
            "bne loc_10C", "bne loc_110", "bne 0x10c", "bne 0x110"))
        self.assertFalse(oc.same_first_mismatch("mr r3, r4", "mr r3, r5", "mr r3, r4", "mr r3, r6"))

    def test_load_diff_reports_a_missing_cli(self):
        with mock.patch.object(oc, "cli_path", return_value=None):
            payload, err = oc.load_diff(Path("target.o"), Path("mine.o"))
        self.assertIsNone(payload)
        self.assertIn("objdiff-cli not found", err)


class ScoreFnDiffJsonTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.source = Path(tmp.name) / "u.c"
        self.source.write_text("void fn(void) {}\n")

    def _run(self, compact):
        report = score_fn.vf.Report("fn", "MISMATCH", 1, target_insns=4,
                                    mine_insns=4, exact_insns=3)
        verified = report, None, None, None, None, Path("target.o"), None, False
        rows = ["   TARGET                                 MINE",
                "!! mr r3, r4                             mr r3, r5                        [operand]"]
        out = io.StringIO()
        with mock.patch.object(score_fn, "missing_toolchain", return_value=[]), \
             mock.patch.object(score_fn, "compile_source", return_value=None), \
             mock.patch.object(score_fn.vf, "verify", return_value=verified) as verify, \
             mock.patch.object(score_fn, "_verifier_listing", return_value=rows), \
             mock.patch.object(score_fn, "score", return_value=7), \
             mock.patch.object(score_fn, "_compact_diff", return_value=compact), \
             contextlib.redirect_stdout(out), contextlib.redirect_stderr(io.StringIO()):
            code = score_fn.main(["fn", str(self.source), "--diff-json", "--no-queue"])
        verify.assert_called_once()
        self.assertTrue(verify.call_args.args[0].quiet)
        self.assertEqual(code, 1)
        return out.getvalue()

    def test_compact_summary_replaces_the_listing(self):
        text = self._run(("compact: fn  objdiff 90.000%  1 mismatch rows, 1 ranges\n"
                          "objdiff first: #0 register  target: mr r3, r4  mine: mr r3, r5", None))
        self.assertIn("first mismatch: !! mr r3, r4", text)
        self.assertIn("objdiff first: #0 register", text)
        self.assertNotIn("showing score_fn.py --diff", text)

    def test_missing_objdiff_falls_back_to_the_listing(self):
        text = self._run((None, "objdiff-cli not found (build/tools/objdiff-cli)"))
        self.assertIn("note: objdiff compact diff unavailable (objdiff-cli not found "
                      "(build/tools/objdiff-cli)); showing score_fn.py --diff", text)
        self.assertIn("!! mr r3, r4", text)


if __name__ == "__main__":
    unittest.main()
