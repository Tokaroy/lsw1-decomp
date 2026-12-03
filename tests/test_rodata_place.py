"""Synthetic sources and bytes for tools/rodata_place.py (`rodata_promote.py place`); no retail data."""
import struct
import unittest
from unittest import mock

from tools import rodata_place as rpl

BASE = 0x80100000


def words(*ws):
    return b"".join(struct.pack(">I", w) for w in ws)


RETAIL = words(0x11111111, 0x22222222, 0x3DCCCCCD, 0x44444444, 0xBDCCCCCD, 0x66666666)

SRC = """#include "types.h"

void a(void)
{
}

/* Retail .rodata 0x80100000..0x80100010 (stripped/unmatched pool). */
static const u32 unk_80100000[4] = {
    0x11111111, 0x22222222, 0x3DCCCCCD, 0x44444444,
};

void b(void)
{
}

extern void helper(f32);
struct b_s {
    u8 pad[4];
};

void c(struct b_s *s)
{
    helper(0.1f);
}
"""


def state(retail=RETAIL, symbols=None):
    return rpl.State("u", BASE, BASE + len(retail), retail, {}, symbols or {})


class PlaceholderTests(unittest.TestCase):
    def test_parses_words_and_address(self):
        (ph,) = rpl.placeholders(SRC, RETAIL, BASE)
        self.assertEqual((ph.addr, ph.size, ph.stub), (BASE, 16, False))
        self.assertEqual(ph.words[2], 0x3DCCCCCD)

    def test_name_four_bytes_off_is_moved_to_its_words(self):
        src = "static const u32 unk_80100000[2] = { 0x22222222, 0x3DCCCCCD };"
        (ph,) = rpl.placeholders(src, RETAIL, BASE)
        self.assertEqual(ph.addr, BASE + 4)

    def test_stub_takes_comment_range_and_retail_words(self):
        src = ('/* Retail .rodata 0x80100010..0x80100018 (4/8B pool gap). */\n'
               'static inline const char *unk_80100010_stub(void) { return "~p00005"; }')
        (ph,) = rpl.placeholders(src, RETAIL, BASE)
        self.assertTrue(ph.stub)
        self.assertEqual((ph.addr, ph.words), (BASE + 0x10, [0xBDCCCCCD, 0x66666666]))

    def test_split_renders_both_halves_and_small_half_in_rodata(self):
        (ph,) = rpl.placeholders(SRC, RETAIL, BASE)
        head, tail = rpl.split_placeholder(ph, BASE + 8, BASE + 12)
        self.assertIn("unk_80100000[2]", head)
        self.assertIn("section(\".rodata\")", tail)  # 4 bytes would go to .sdata2
        self.assertIn("unk_8010000C[1]", tail)
        self.assertIn("0x80100000..0x80100008", head)


class MoveTests(unittest.TestCase):
    def test_function_group_carries_its_declarations(self):
        lo, mid, hi = rpl.function_group(SRC, "c")
        self.assertTrue(SRC[lo:].lstrip().startswith("extern void helper"))
        self.assertNotIn("void b(", SRC[lo:mid])
        self.assertTrue(SRC[mid:].startswith("void c("))

    def test_move_splits_placeholder_at_retail_pool(self):
        with mock.patch.object(rpl, "retail_pool", return_value=[(8, 4)]):
            cands = rpl.repair_move(state(), SRC, "c")
        label, text = cands[0]
        self.assertIn("0x80100008", label)
        i_head, i_c, i_tail = (text.index("unk_80100000[2]"), text.index("void c("),
                               text.index("unk_80100008[2]"))
        self.assertLess(i_head, i_c)
        self.assertLess(i_c, i_tail)
        self.assertLess(text.index("struct b_s {"), i_c)
        self.assertEqual(text.count("void c("), 1)
        # the definition-only variant leaves the declarations behind
        self.assertEqual(len(cands), 2)

    def test_no_move_without_covering_placeholder(self):
        with mock.patch.object(rpl, "retail_pool", return_value=[(0x40, 4)]):
            self.assertEqual(rpl.repair_move(state(), SRC, "c"), [])


class DefineTests(unittest.TestCase):
    STUB_SRC = """extern f32 lbl_80100010[];
extern const char str_Dir[];
void f(void) { g(lbl_80100010[0]); }

/* Retail .rodata 0x80100010..0x80100018 (4/8B pool gap). */
static inline const char *unk_80100010_stub(void) { return "~p00005"; }
"""

    def test_stub_replaced_by_label_definition(self):
        st = state(symbols={"lbl_80100010": (".rodata", BASE + 0x10)})
        with mock.patch.object(rpl, "_symbol_size", return_value=4):
            cands = rpl.repair_define(st, self.STUB_SRC)
        label, text = cands[0]
        self.assertIn("define lbl_80100010", label)
        self.assertIn('const f32 lbl_80100010[] __attribute__((section(".rodata"))) = { -0.1f };', text)
        self.assertNotIn("~p00005", text)
        self.assertIn("extern const f32 lbl_80100010[];", text)

    def test_unnamed_stub_offers_retail_words(self):
        src = self.STUB_SRC.replace("lbl_80100010", "lbl_X")
        with mock.patch.object(rpl, "_symbol_size", return_value=None):
            labels = [lab for lab, _ in rpl.repair_define(state(), src)]
        self.assertEqual(labels, ["replace stub unk_80100010_stub with 4 retail bytes",
                                  "replace stub unk_80100010_stub with 8 retail bytes"])

    def test_string_value(self):
        self.assertEqual(rpl._value_text("char", b"cut\\\0\0\0\0"), '"cut\\\\"')
        self.assertIsNone(rpl._value_text("char", b"abcd"))


class OrderTests(unittest.TestCase):
    FN = """void f(void)
{
    if (x) {
        f32 y = g();
        if (y != 2000000.0f) {
            h(5.0f);
        }
    }
}
"""

    def test_hoists_nested_local_with_body_spelling(self):
        two_m = struct.pack(">f", 2000000.0)
        five = struct.pack(">f", 5.0)
        with mock.patch.object(rpl, "retail_pool", return_value=[(0, 4), (4, 4)]), \
                mock.patch.object(rpl.rl, "object_refs", return_value=({"f": [(BASE + 4, 4), (BASE, 4)]}, [])), \
                mock.patch.object(rpl, "rodata_bytes", return_value=(five + two_m, {})):
            cands = rpl.repair_order(state(two_m + five), self.FN, "f")
        label, text = cands[0]
        self.assertIn("2000000.0f", label)
        self.assertIn("{\n    f32 y = 2000000.0f;\n", text)
        self.assertIn("        y = g();", text)


class MergeTests(unittest.TestCase):
    def test_merges_interior_label_into_outer(self):
        text = ("lbl_8040B060 = .sbss:0x8040B060; // type:object size:0x1 data:byte\n"
                "lbl_8040B061 = .sbss:0x8040B061; // type:object size:0x1 data:byte\n"
                "lbl_8040B063 = .sbss:0x8040B063; // type:object size:0x5 data:byte")
        out = rpl.merged_symbols(text, "lbl_8040B061", "lbl_8040B060")
        self.assertEqual(out.splitlines(), [
            "lbl_8040B060 = .sbss:0x8040B060; // type:object size:0x2 data:byte",
            "lbl_8040B063 = .sbss:0x8040B063; // type:object size:0x5 data:byte"])


class AcceptTests(unittest.TestCase):
    def test_rejects_any_fall_and_needs_a_gain(self):
        before = {"t": 99.0, "o": 100.0, "[.rodata-0]": 90.0}
        self.assertTrue(rpl._accepts(before, {"t": 100.0, "o": 100.0}, ["t"]))
        self.assertFalse(rpl._accepts(before, {"t": 100.0, "o": 99.0}, ["t"]))
        self.assertFalse(rpl._accepts(before, dict(before), ["t"]))
        self.assertTrue(rpl._accepts(before, {**before, "[.rodata-0]": 91.0}, ["t"]))


if __name__ == "__main__":
    unittest.main()
