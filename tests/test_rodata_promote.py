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


if __name__ == "__main__":
    unittest.main()
