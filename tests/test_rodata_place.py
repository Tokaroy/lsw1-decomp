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


class SplitPieceTests(unittest.TestCase):
    def test_strip_placeholders_drops_arrays_and_stubs_only(self):
        src = SRC + ('/* Retail .rodata 0x80100010..0x80100018 (4/8B pool gap). */\n'
                     'static inline const char *unk_80100010_stub(void) { return "~p00005"; }\n'
                     'static const u32 __attribute__((section(".rodata"))) unk_80100014[1] = { 0 };\n'
                     'static const char keep_me[] = "x";\n')
        out, n = rpl.strip_placeholders(src)
        self.assertEqual(n, 3)
        self.assertNotIn("unk_", out)
        self.assertIn("keep_me", out)
        self.assertIn("void c(", out)

    def test_header_include_replaces_clashing_prologue_prototype(self):
        src = ('#include "types.h"\n\ns32 (*fn_80009948(s32 *, s32))();\n'
               'void f(void) { fn_80009948((s32 *)"a", 1)((s32 *)"b"); }\n')
        (label, text), = rpl.repair_header(state(rpl.VUMATH_COPY + b"\0" * 12), src)
        self.assertTrue(text.startswith('#include "types.h"\n#include "numath/VuMath.h"\n'))
        self.assertNotIn("s32 (*fn_80009948", text)
        self.assertEqual(rpl.repair_header(state(), src), [])
        self.assertEqual(rpl.repair_header(state(rpl.VUMATH_COPY), text), [])

    INLINE_SRC = """#include "types.h"

void a(void)
{
    g(1.0f);
}

/* Retail .rodata 0x80100008..0x80100010 (stripped/unmatched pool). */
static const u32 unk_80100008[2] = { 0x3DCCCCCD, 0x44444444 };

void b(void)
{
}

s32 (*err(s32 *, s32))();
s32 alloc(s32 n)
{
    err((s32 *)"f.c", 1)((s32 *)"too big");
    return n;
}
"""

    def test_inline_moves_before_later_pool_with_its_prototypes(self):
        refs = {"alloc": [(BASE + 4, 4)], "a": [(BASE, 4)]}
        with mock.patch.object(rpl, "retail_pool", return_value=[(4, 4)]), \
                mock.patch.object(rpl.rl, "object_refs", return_value=(refs, [])):
            (label, text), = rpl.repair_inline(state(), self.INLINE_SRC, "alloc")
        self.assertTrue(label.startswith("define alloc inline"))
        i_proto, i_fn, i_ph = (text.index("s32 (*err("), text.index("inline s32 alloc("),
                               text.index("static const u32 unk_80100008"))
        self.assertLess(text.index("void a("), i_proto)
        self.assertLess(i_proto, i_fn)
        self.assertLess(i_fn, i_ph)
        self.assertEqual(text.count("alloc("), 1)
        self.assertEqual(text.count("s32 (*err("), 1)

    def test_inline_skips_static_and_already_inline(self):
        src = self.INLINE_SRC.replace("s32 alloc(", "static s32 alloc(")
        with mock.patch.object(rpl, "retail_pool", return_value=[(4, 4)]):
            self.assertEqual(rpl.repair_inline(state(), src, "alloc"), [])

    def test_gap_placeholder_goes_before_the_emitting_definition(self):
        src = "void a(void)\n{\n}\n\nvoid b(void)\n{\n    g(0.1f);\n}\n"
        built = words(0x11111111, 0x3DCCCCCD)
        retail = words(0x11111111, 0x22222222, 0x3DCCCCCD)

        def refs(path, base, symbols):
            return ({"a": [(BASE, 4)], "b": [(BASE + (4 if path == "B" else 8), 4)]}, [])
        with mock.patch.object(rpl, "rodata_bytes", return_value=(built, {})), \
                mock.patch.object(rpl, "built_obj", return_value="B"), \
                mock.patch.object(rpl, "target_obj", return_value="T"), \
                mock.patch.object(rpl.rl, "object_refs", side_effect=refs):
            cands = rpl.repair_gap(state(retail), src)
        label, text = cands[0]
        self.assertIn("0x80100004..0x80100008 before b", label)
        self.assertLess(text.index("unk_80100004[1]"), text.index("void b("))
        self.assertGreater(text.index("unk_80100004[1]"), text.index("void a("))
        self.assertIn('section(".rodata")', text)
        # a placeholder of that name already exists: leave it to move/trim
        with mock.patch.object(rpl, "rodata_bytes", return_value=(built, {})), \
                mock.patch.object(rpl, "built_obj", return_value="B"), \
                mock.patch.object(rpl, "target_obj", return_value="T"), \
                mock.patch.object(rpl.rl, "object_refs", side_effect=refs):
            self.assertEqual(rpl.repair_gap(state(retail), src + "static const char unk_80100004[] = \"\";\n"), [])

    def test_restore_rewrites_snapshots_and_removes_new_files(self):
        import tempfile
        from pathlib import Path
        with tempfile.TemporaryDirectory() as d:
            kept, new, made = Path(d, "kept"), Path(d, "new"), Path(d, "made")
            kept.write_text("old")
            snap = rpl._tracked_snapshot([kept, new])
            kept.write_text("changed")
            new.write_text("x")
            made.write_text("y")
            rpl._restore(snap, [made])
            self.assertEqual(kept.read_text(), "old")
            self.assertFalse(new.exists())
            self.assertFalse(made.exists())


class AliasTests(unittest.TestCase):
    SRC = """#include "types.h"
extern s32 outer;
extern u8 inner;
#define OUT ((struct big_s *)&outer)

void f(void)
{
    req.id = (u8)outer;
    outer = -1;
    g(((struct big_s *)&outer)->x, OUT->y);
}
"""

    def test_pairs_come_from_same_address_relocations(self):
        st = state()
        st.symbols.update({"outer": (".sdata", 0x80409070), "inner": (".sdata", 0x80409073)})
        t = [(0x10, 109, "inner", 0, 1), (0x20, 109, "outer", 0, 1)]
        b = [(0x10, 109, "outer", 3, 1), (0x20, 109, "outer", 0, 1)]
        with mock.patch.object(rpl, "function_relocs", side_effect=[t, b]):
            self.assertEqual(rpl.alias_pairs(st, "f"), [("outer", "inner", 3)])

    def test_spellings_cover_base_local_extern_overlay_and_rebase(self):
        cands = dict(rpl.alias_spellings(self.SRC, "f", "outer", "inner", 3))
        base = "(*(__typeof__(outer) *)((u8 *)&inner - 0x3))"
        self.assertIn(f"req.id = (u8){base};", cands["alias outer use 1 as base-offset from inner (+0x3)"])
        local = cands["alias outer use 1 through a pointer local at inner"]
        self.assertIn(f"__typeof__(outer) *outer_at_inner = (__typeof__(outer) *)((u8 *)&inner - 0x3);", local)
        self.assertIn("req.id = (u8)(*outer_at_inner);", local)
        ext = cands["alias outer use 1: `(u8)outer` as a separate extern inner"]
        self.assertIn("req.id = inner;", ext)
        self.assertIn("outer = -1;", ext)
        self.assertIn("req.id = (*(__typeof__((u8)outer) *)&inner);",
                      cands["alias outer use 1: `(u8)outer` as an overlay read at inner"])
        rebased = cands["alias outer use 1: `(u8)outer` as inner, the other uses rebased on it"]
        self.assertIn("req.id = inner;", rebased)
        self.assertIn(f"{base} = -1;", rebased)
        # a bare whole-object store has no narrower access to rename
        self.assertFalse(any(k.startswith("alias outer use 2:") for k in cands))

    def test_parenthesised_cast_takes_the_outer_postfix(self):
        src = self.SRC.replace("req.id = (u8)outer;", "e = ((struct big_s *)outer)->ents;")
        labels = [label for label, _ in rpl.alias_spellings(src, "f", "outer", "inner", 3)]
        self.assertIn("alias outer use 1: `((struct big_s *)outer)->ents` as a separate extern inner", labels)

    def test_macro_uses_are_expanded_when_the_body_never_names_the_symbol(self):
        src = self.SRC.replace("    req.id = (u8)outer;\n    outer = -1;\n    g(((struct big_s *)&outer)->x, OUT->y);",
                               "    g(OUT->y);")
        (label, text), *_ = rpl.alias_spellings(src, "f", "outer", "inner", 3)
        self.assertIn("g(((struct big_s *)&(*(__typeof__(outer) *)((u8 *)&inner - 0x3)))->y);", text)
        self.assertIn("#define OUT ((struct big_s *)&outer)", text)

    def test_undeclared_inner_label_gets_an_extern(self):
        src = self.SRC.replace("extern u8 inner;\n", "")
        cands = dict(rpl.alias_spellings(src, "f", "outer", "inner", 3))
        text = cands["alias outer use 1: `(u8)outer` as a separate extern inner"]
        self.assertIn("extern __typeof__((u8)outer) inner;\n", text)
        self.assertLess(text.index("extern __typeof__"), text.index("void f(void)"))
        self.assertIn("extern u8 inner[];\n", cands["alias outer use 1 as base-offset from inner (+0x3)"])


class AcceptTests(unittest.TestCase):
    def test_rejects_any_fall_and_needs_a_gain(self):
        before = {"t": 99.0, "o": 100.0, "[.rodata-0]": 90.0}
        self.assertTrue(rpl._accepts(before, {"t": 100.0, "o": 100.0}, ["t"]))
        self.assertFalse(rpl._accepts(before, {"t": 100.0, "o": 99.0}, ["t"]))
        self.assertFalse(rpl._accepts(before, dict(before), ["t"]))
        self.assertTrue(rpl._accepts(before, {**before, "[.rodata-0]": 91.0}, ["t"]))


if __name__ == "__main__":
    unittest.main()
