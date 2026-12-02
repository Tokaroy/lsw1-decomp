"""Synthetic layouts for tools/rodata_anchors.py; no retail bytes."""
import unittest

from tools import rodata_anchors as ra

BASE = 0x80100000
HDR = b"../nu2api.legogc/numath/ngc/VuMath.h\0\0\0\0"
PATH = b"../nu2api.legogc/x/ngc_obj/../b.c\0\0\0"


def symbols(*rows):
    return ra.Symbols("\n".join(f"s{a:X} = .rodata:0x{a:08X}; // type:object size:0x{n:X}" for a, n in rows))


class AnalyseTests(unittest.TestCase):
    def setUp(self):
        # a: 0x00..0x10, b: header copy at 0x10, own path, literals; c: after
        self.data = bytes(16) + HDR + PATH + bytes(16)
        self.path_at = BASE + 16 + len(HDR)
        self.lit = self.path_at + len(PATH)
        self.reached = {BASE: {"a"}, BASE + 8: {"a"}, self.path_at: {"b"}, self.lit: {"b"},
                        self.lit + 12: {"c"}}
        self.syms = symbols((self.path_at, len(PATH) - 2), (self.lit, 4))

    def test_proposes_from_header_copy(self):
        rows = ra.analyse([("a", (BASE, BASE + 16)), ("b", None), ("c", None)], self.reached,
                          self.syms, self.data, BASE, {"b": 100})
        (row,) = rows
        self.assertEqual(row["status"], "proposed")
        self.assertEqual(row["proposed"], [BASE + 16, self.lit + 4])
        self.assertEqual(row["header_copy"], BASE + 16)
        self.assertTrue(row["own_file"])

    def test_intruder_blocks_proposal(self):
        self.reached[self.lit - 4] = {"c"}
        rows = ra.analyse([("a", None), ("b", None), ("c", None)], self.reached, self.syms,
                          self.data, BASE, {"b": 1})
        self.assertEqual(rows[0]["status"], "other units reference the span")
        self.assertEqual(rows[0]["intruders"], ["c"])

    def test_range_missing_own_reference(self):
        rows = ra.analyse([("a", None), ("b", (BASE + 16, self.lit)), ("c", None)], self.reached,
                          self.syms, self.data, BASE, {"b": 1})
        self.assertEqual(rows[0]["status"], "range misses own references")
        self.assertEqual(rows[0]["refs_outside_range"], 1)


class RegressTests(unittest.TestCase):
    def test_reports_only_falls(self):
        old = {"units": [{"name": "u", "functions": [{"name": "f", "fuzzy_match_percent": 99.0},
                                                     {"name": "g", "fuzzy_match_percent": 50.0}]}]}
        new = {"units": [{"name": "u", "functions": [{"name": "f", "fuzzy_match_percent": 98.0},
                                                     {"name": "g", "fuzzy_match_percent": 60.0}]}]}
        self.assertEqual(ra.regress(old, new), [("u", "f", 99.0, 98.0)])

    def test_follows_function_moved_to_another_unit(self):
        old = {"units": [{"name": "u", "functions": [{"name": "f", "fuzzy_match_percent": 100.0},
                                                     {"name": "g", "fuzzy_match_percent": 100.0}]}]}
        new = {"units": [{"name": "u", "functions": [{"name": "g", "fuzzy_match_percent": 100.0}]},
                         {"name": "v", "functions": [{"name": "f", "fuzzy_match_percent": 100.0}]}]}
        self.assertEqual(ra.regress(old, new), [])
        new["units"][1]["functions"][0]["fuzzy_match_percent"] = 90.0
        self.assertEqual(ra.regress(old, new), [("u", "f", 100.0, 90.0)])


if __name__ == "__main__":
    unittest.main()
