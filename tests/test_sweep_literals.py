import struct
import unittest
from tools import sweep  # noqa: F401  (puts tools/ on sys.path)
from sweep_repairs.literals import (
    c_f64, c_literal, confirm_pool, decode_dtk_string, float_literals, literal_from_obj,
)

FLOATS = {"lbl_A": -1.0, "lbl_B": 0.2, "lbl_C": 10430.378, "lbl_T": 1.0}


class LiteralTest(unittest.TestCase):
    def test_shortest_round_trip(self):
        self.assertEqual(c_literal(1.0), "1.0f")
        self.assertEqual(c_literal(-1.0), "-1.0f")
        self.assertEqual(c_literal(0.2), "0.2f")
        self.assertEqual(c_literal(10430.378), "10430.378f")
        self.assertEqual(c_literal(0.0), "0.0f")
        self.assertEqual(c_literal(3.4028235e38), "3.4028234e+38f")
        self.assertEqual(c_literal(-3.4028235e38), "-3.4028234e+38f")
        self.assertIsNone(c_literal(1e39))
        self.assertIsNone(c_literal(float("nan")))

    def test_all_then_each(self):
        body = ("extern f32 lbl_A[];\nextern const f32 lbl_B[];\n"
                "void f(void) {\n    g(lbl_A[0], lbl_B[0]);\n}\n")
        alts = float_literals(body, floats=FLOATS)
        self.assertEqual(alts[0], "void f(void) {\n    g(-1.0f, 0.2f);\n}\n")
        self.assertEqual(len(alts), 3)
        self.assertIn("g(-1.0f, lbl_B[0])", alts[1])
        self.assertIn("g(lbl_A[0], 0.2f)", alts[2])

    def test_tables_and_unknown_labels_stay(self):
        body = ("extern f32 lbl_T[];\nextern f32 lbl_U[];\n"
                "void f(void) {\n    g(lbl_T[1], &lbl_T, lbl_U[0]);\n}\n")
        self.assertEqual(float_literals(body, floats=FLOATS), [])

    def test_string_and_double_join_the_float_swap(self):
        pools = {"lbl_S": ("str", '"walkbackwards"'), "lbl_D": ("f64", "4503601774854144.0")}
        body = ("extern f32 lbl_A[];\nextern char lbl_S[];\nextern f64 lbl_D[];\n"
                "void f(void) {\n    g(lbl_A[0], lbl_S, lbl_D[0]);\n}\n")
        alts = float_literals(body, floats=FLOATS, pools=pools)
        self.assertEqual(alts[0],
                         "void f(void) {\n    g(-1.0f, \"walkbackwards\", 4503601774854144.0);\n}\n")
        self.assertEqual(len(alts), 4)

    def test_short_or_indexed_strings_stay(self):
        pools = {"lbl_S": ("str", '"walkbackwards"'), "lbl_H": ("str", '"hi"')}
        indexed = "extern char lbl_S[];\nvoid f(void) { g(lbl_S[0]); }\n"
        self.assertEqual(float_literals(indexed, floats={}, pools=pools), [])
        # The caller can hand in a short literal; the asm reader is what refuses it.
        bare = "extern u8 lbl_H[];\nvoid f(void) { g(lbl_H); }\n"
        self.assertIn('"hi"', float_literals(bare, floats={}, pools=pools)[0])


class ClassifyPoolTests(unittest.TestCase):
    def test_long_string_and_rejected_short_run(self):
        self.assertEqual(decode_dtk_string(r'"a\"b\\c\n\011"'), b'a"b\\c\n\t')
        long = b"walkbackwards\0"
        self.assertTrue(confirm_pool("str", long, 0x80100000))
        # 0.9f is 0x3F666666 ("?fff"); with the next word's zero it looks like a string.
        ambiguous = struct.pack(">f", 0.9) + b"\0"
        self.assertFalse(confirm_pool("str", ambiguous, 0x80100000))
        self.assertFalse(confirm_pool("str", b"walk\0", 0x80100000))
        self.assertFalse(confirm_pool("str", b".\0", 0x80100000))

    def test_double_rejected_when_it_carves_as_a_string(self):
        magic = struct.pack(">d", 4503601774854144.0)
        self.assertTrue(confirm_pool("f64", magic, 0x80100000))
        self.assertEqual(c_f64(4503601774854144.0), "4503601774854144.0")
        self.assertFalse(confirm_pool("f64", magic, 0x80100004))
        self.assertFalse(confirm_pool("f64", b"ABCDEFG\0", 0x80100000))

    def test_asm_object_checked_against_carve(self):
        block = (
            "# .rodata:0x0 | 0x80100000 | size: 0xE\n"
            ".obj lbl_S, global\n"
            '\t.string "walkbackwards"\n'
            ".endobj lbl_S\n"
        )
        self.assertEqual(literal_from_obj(block), ("lbl_S", "str", '"walkbackwards"'))
        short = block.replace("0xE", "0x5").replace("walkbackwards", "walk")
        self.assertIsNone(literal_from_obj(short))
        doubled = (
            "# .rodata:0x0 | 0x80100000 | size: 0x8\n"
            ".obj lbl_D, global\n"
            "\t.double 4503601774854144\n"
            ".endobj lbl_D\n"
        )
        self.assertEqual(literal_from_obj(doubled), ("lbl_D", "f64", "4503601774854144.0"))
        # b"ABCDEFG\0" printed as a double. carve calls those bytes a string.
        self.assertIsNone(literal_from_obj(
            "# .rodata:0x0 | 0x80100000 | size: 0x8\n"
            ".obj lbl_D, global\n"
            "\t.double 2393736.5412071943\n"
            ".endobj lbl_D\n"))


if __name__ == '__main__':
    unittest.main()
