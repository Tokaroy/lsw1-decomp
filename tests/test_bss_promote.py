"""bss_promote.py: range planning, split and source edits. No build needed."""
import tempfile
import unittest
from pathlib import Path

from tools import bss_owners as bo
from tools import bss_promote as bp

SYMBOLS = {
    "lbl_80200000": (0x80200000, 0x10),
    "lbl_80200010": (0x80200010, 0x4),
    "lbl_80200014": (0x80200014, 0x20),
    "lbl_80200034": (0x80200034, 0x10),
    "lbl_80200044": (0x80200044, 0x10),
}


def owned(**units):
    out = {n: frozenset() for n in SYMBOLS}
    for unit, names in units.items():
        for n in names:
            out[n] = out[n] | {unit}
    return out


class PlanTests(unittest.TestCase):
    def plan(self, unit, **units):
        return bp.plan(unit, bo.runs(SYMBOLS, owned(**units)), SYMBOLS)

    def test_contiguous_single_owner_runs_become_one_range(self):
        p = self.plan("a", a=["lbl_80200000", "lbl_80200010", "lbl_80200014"])
        self.assertEqual((p["start"], p["end"]), (0x80200000, 0x80200034))
        self.assertEqual([n for n, _, _ in p["symbols"]], ["lbl_80200000", "lbl_80200010", "lbl_80200014"])
        self.assertEqual(p["small"], ["lbl_80200010"])

    def test_shared_runs_are_left_out_and_reported(self):
        p = self.plan("a", a=["lbl_80200000", "lbl_80200010"], b=["lbl_80200010", "lbl_80200014"])
        self.assertEqual((p["start"], p["end"]), (0x80200000, 0x80200010))
        self.assertEqual(p["shared"], [(0x80200010, 0x80200014)])

    def test_shared_and_unnamed_runs_between_own_runs_are_bridged(self):
        p = self.plan("a", a=["lbl_80200000", "lbl_80200014", "lbl_80200044"], b=["lbl_80200014"])
        self.assertEqual((p["start"], p["end"]), (0x80200000, 0x80200054))
        self.assertEqual(p["global"], ["lbl_80200014"])
        self.assertEqual(p["shared"], [])

    def test_another_units_run_between_keeps_the_larger_block(self):
        p = self.plan("a", a=["lbl_80200000", "lbl_80200034", "lbl_80200044"], b=["lbl_80200014"])
        self.assertEqual((p["start"], p["end"]), (0x80200034, 0x80200054))
        self.assertEqual(p["shared"], [(0x80200000, 0x80200010)])
        self.assertIn("refusal", self.plan("a", b=["lbl_80200000"]))
        self.assertIn("shared", self.plan("a", a=["lbl_80200000"], b=["lbl_80200000"])["refusal"])


SPLITS = """\
auto/x.c:
\t.text       start:0x80001000 end:0x80001100
\t.sbss       start:0x80400000 end:0x80400010

auto/y.c:
\t.text       start:0x80001100 end:0x80001200
"""


class SplitTests(unittest.TestCase):
    def test_bss_goes_before_sbss_or_ends_the_entry(self):
        out = bp.add_split(SPLITS, "auto/x", 0x80200000, 0x80200010)
        self.assertIn("0x80001100\n\t.bss        start:0x80200000 end:0x80200010\n\t.sbss", out)
        out = bp.add_split(SPLITS, "auto/y", 0x80200010, 0x80200020)
        self.assertTrue(out.endswith("0x80001200\n\t.bss        start:0x80200010 end:0x80200020\n"))

    def test_existing_bss_and_unknown_unit_refuse(self):
        once = bp.add_split(SPLITS, "auto/y", 0x80200010, 0x80200020)
        with self.assertRaises(ValueError):
            bp.add_split(once, "auto/y", 0x80200010, 0x80200020)
        with self.assertRaises(ValueError):
            bp.add_split(SPLITS, "auto/z", 0, 4)


SRC = """\
#include "types.h"
struct s { s32 a, b; };
extern struct s lbl_80200014[];
extern f32 lbl_80200034[][4];
extern s32 lbl_80200044;

void f(void) { lbl_80200014[0].a = (s32)lbl_80200034[0][0] + lbl_80200044; }
"""


class DefinitionTests(unittest.TestCase):
    def test_externs_keep_their_types_and_undeclared_symbols_are_static(self):
        self.assertEqual(bp.definitions(SRC, [("lbl_80200010", 0, 4)]),
                         ['static u8 lbl_80200010[0x4] __attribute__((section(".bss")));'])
        syms = [("lbl_80200000", 0, 0x10), ("lbl_80200014", 0, 0x20), ("lbl_80200034", 0, 0x10),
                ("lbl_80200044", 0, 4)]
        self.assertEqual(bp.definitions(SRC, syms + [("lbl_80200010", 0, 4)], frozenset({"lbl_80200000"}))[:4], [
            'u8 lbl_80200000[0x10] __attribute__((section(".bss")));',
            'struct s lbl_80200014[0x20 / sizeof(struct s)] __attribute__((section(".bss")));',
            'f32 lbl_80200034[0x10 / sizeof(f32[4])][4] __attribute__((section(".bss")));',
            's32 lbl_80200044 __attribute__((section(".bss")));',
        ])

    def test_included_header_array_defines_storage_with_its_element_type(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "table.h").write_text("struct row { int a, b; };\nextern struct row rows[];\n")
            (root / "other.h").write_text("extern char other[];\n")
            src = '#include "table.h"\n#if 0\n#include "other.h"\n#endif\nint read(void) { return rows[0].a; }\n'
            path = root / "unit.c"
            path.write_text(src)
            headers = bp.header_externs(path)
            defs = bp.definitions(src, [("rows", 0, 32)], headers=headers)
            self.assertEqual(defs, [f"struct row rows[0x20 / sizeof(struct row)] {bp.ATTR};"])
            self.assertNotIn("other", headers)
            self.assertTrue(bp.place_definitions(src, defs, ["rows"]).startswith(src))

    def test_refusals(self):
        self.assertIn("without a file-scope extern",
                      bp.definitions("void f(void) { extern s32 lbl_1[]; lbl_1[0] = 0; }", [("lbl_1", 0, 4)]))
        self.assertIn("already defined", bp.definitions("s32 lbl_1[1];\n", [("lbl_1", 0, 4)]))
        self.assertIn("several names", bp.definitions("extern s32 a, lbl_1;\n", [("lbl_1", 0, 4)]))

    def test_block_replaces_the_first_extern_so_declaration_order_is_address_order(self):
        # ProDG emits a variable first declared earlier in the file first: the definitions must
        # sit where the first extern was, and the externs they replace must go.
        out = bp.place_definitions(SRC, ["DEF_A;", "DEF_B;"], ["lbl_80200034", "lbl_80200014"])
        self.assertIn("struct s { s32 a, b; };\n" + bp.MARK + "\nDEF_A;\nDEF_B;\nextern s32 lbl_80200044;", out)
        self.assertNotIn("extern struct s lbl_80200014", out)
        self.assertNotIn("extern f32 lbl_80200034", out)
        out = bp.place_definitions("void f(void) {}\n", ["DEF;"], ["lbl_9"])
        self.assertEqual(out, "void f(void) {}\n\n" + bp.MARK + "\nDEF;\n")

    def test_build_error_names_the_dtk_cause(self):
        out = "INFO x\nFailed: While processing\n\nCaused by:\n    Cyclic dependency encountered\n"
        self.assertEqual(bp.build_error(out), "Cyclic dependency encountered")
        out = "cc1.exe -quiet x.i\nZ:/home/w/src/auto/a.c:333: sizeof applied to an incomplete type\nninja: stopped"
        self.assertEqual(bp.build_error(out), "src/auto/a.c:333: sizeof applied to an incomplete type")


if __name__ == "__main__":
    unittest.main()
