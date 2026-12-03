"""bss_owners.py: symbol parsing, reference owners and run grouping. No build needed."""
import unittest

from tools import bss_owners as bo

SYMBOLS = """\
lbl_80299BA4 = .bss:0x80299BA4; // type:object size:0x10 data:4byte
lbl_80299C20 = .bss:0x80299C20; // type:object size:0x8
lbl_80299C28 = .bss:0x80299C28; // type:object size:0x38
lbl_802AFC20 = .bss:0x802AFC20; // type:object size:0x1000 data:4byte
lbl_8030FE80 = .bss:0x8030FE80; // type:object size:0x20
lbl_8040A000 = .sbss:0x8040A000; // type:object size:0x4
"""

ASM = {
    "auto/a": "lis r3, lbl_80299BA4@ha\naddi r3, r3, lbl_80299BA4@l\n",
    "auto/b": "lis r3, lbl_80299C20@ha\nlwz r0, lbl_80299C28+0x8@l(r3)\nlis r4, lbl_802AFC20@ha\n",
    "auto/c": "addi r5, r5, lbl_802AFC20@l\nlis r6, lbl_8030FE80@ha\n",
}


class BssOwners(unittest.TestCase):
    def setUp(self):
        self.symbols = bo.parse_symbols(SYMBOLS)
        self.owned = bo.owners(self.symbols, ASM)

    def test_parse_keeps_only_bss(self):
        self.assertEqual(sorted(self.symbols), ["lbl_80299BA4", "lbl_80299C20", "lbl_80299C28",
                                                "lbl_802AFC20", "lbl_8030FE80"])
        self.assertEqual(self.symbols["lbl_80299C28"], (0x80299C28, 0x38))

    def test_owners_follow_operands_with_addends(self):
        self.assertEqual(self.owned["lbl_80299C28"], frozenset({"auto/b"}))
        self.assertEqual(self.owned["lbl_802AFC20"], frozenset({"auto/b", "auto/c"}))

    def test_runs_merge_same_owner_and_split_regions(self):
        rs = bo.runs(self.symbols, self.owned)
        self.assertEqual([(r["start"], r["end"], r["region"]) for r in rs],
                         [(0x80299BA4, 0x80299BB4, "game"), (0x80299C20, 0x80299C60, "game"),
                          (0x802AFC20, 0x802B0C20, "game"), (0x8030FE80, 0x8030FEA0, "common")])
        self.assertEqual(rs[1]["symbols"], ["lbl_80299C20", "lbl_80299C28"])
        self.assertEqual(bo.summary(rs), {("game", "one"): 0x50, ("game", "many"): 0x1000,
                                          ("common", "one"): 0x20})


if __name__ == "__main__":
    unittest.main()
