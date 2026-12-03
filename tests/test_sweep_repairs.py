"""The sweep repair registry: stage order, slot collisions and drop-in modules."""
import sys
import tempfile
import textwrap
import unittest
from pathlib import Path

from tools import sweep  # noqa: F401  (puts tools/ on sys.path)
import sweep_repairs


class RegistryTest(unittest.TestCase):
    def test_stage_order_matches_sweep(self):
        # The order sweep.py hard-coded before the split. A new repair may take any free
        # slot without editing this list; these keep their relative order.
        before = {
            "final": [],
            "frame": ["empty_frame", "frame_buffer", "frame_gap_buffer"],
            "scored": ["byte_strides", "base_pointer", "loop_guard", "index_loops", "countdown_loops",
                       "positive_guards", "switch_chain"],
            "variant": ["store_in_arms", "const_rodata", "both_rewrites", "wide_return", "void_callees",
                        "sorted_stores"],
            "variants": ["swap_stores", "switch_pivots", "float_positions", "volatile_locals", "int_callees",
                         "float_blocks"],
        }
        self.assertEqual(set(sweep_repairs.STAGES), set(before))
        for stage, names in before.items():
            got = [f.__name__ for f in sweep_repairs.stage(stage)]
            self.assertEqual([n for n in got if n in names], names, stage)
            self.assertEqual(sweep_repairs.stage(stage), sweep_repairs.stage(stage))

    def test_taken_slot_or_name_raises(self):
        reg = sweep_repairs.Registry()

        @reg.repair("scored", 10)
        def first(body):
            return body

        with self.assertRaisesRegex(ValueError, r"\('scored', 10\) is taken by first"):
            @reg.repair("scored", 10)
            def second(body):
                return body
        with self.assertRaisesRegex(ValueError, "already registered"):
            reg.repair("variant", 10)(first)
        with self.assertRaisesRegex(ValueError, "unknown repair stage"):
            reg.repair("nope", 10)
        self.assertEqual(reg.stage("scored"), (first,))

    def test_new_module_is_picked_up(self):
        with tempfile.TemporaryDirectory() as tmp:
            pkg = Path(tmp) / "fake_repairs"
            pkg.mkdir()
            (pkg / "__init__.py").write_text(textwrap.dedent("""\
                import sweep_repairs
                REGISTRY = sweep_repairs.Registry()
                repair = REGISTRY.repair
                REGISTRY.load(__path__, __name__)
            """))
            (pkg / "_helper.py").write_text("raise RuntimeError('helpers are not auto-imported')\n")
            (pkg / "late.py").write_text("from . import repair\n\n\n@repair('scored', 20)\n"
                                         "def late(body):\n    return body\n")
            (pkg / "early.py").write_text("from . import repair\n\n\n@repair('scored', 10)\n"
                                          "def early(body):\n    return body\n")
            sys.path.insert(0, tmp)
            try:
                import fake_repairs
                self.assertEqual([f.__name__ for f in fake_repairs.REGISTRY.stage("scored")], ["early", "late"])
            finally:
                sys.path.remove(tmp)
                for mod in [m for m in sys.modules if m == "fake_repairs" or m.startswith("fake_repairs.")]:
                    del sys.modules[mod]


class NearMissRepairTest(unittest.TestCase):
    def test_float_barriers_follow_each_float_assignment(self):
        from sweep_repairs.near_misses import float_barriers
        body = ("void f(f32 a) {\n    f32 temp_f0;\n    s32 i;\n\n"
                "    temp_f0 = a - lbl_X[0];\n    i = 1;\n    temp_f0 *= a;\n    g(temp_f0 == a);\n}\n")
        barrier = '\n    asm("" : "+f"(temp_f0));'
        self.assertEqual(float_barriers(body), [
            body.replace("lbl_X[0];", "lbl_X[0];" + barrier),
            body.replace("temp_f0 *= a;", "temp_f0 *= a;" + barrier)])
        self.assertEqual(float_barriers(body, limit=1), float_barriers(body)[:1])
        self.assertEqual(float_barriers(body.replace("f32 temp_f0", "s32 temp_f0")), [])

    def test_embedded_bases_read_through_the_embedded_pointer(self):
        from sweep_repairs.near_misses import embedded_bases
        # fn_8000F488 before #402: retail reads the size as 0x0(r31), not 0x1b0(r30).
        body = ("void *f(void *arg0) {\n    void *temp_r31;\n\n"
                "    (*(s32 *)((s8 *)(arg0) + (0x1B0))) = 1;\n"
                "    temp_r31 = arg0 + 0x1B0;\n"
                "    (*(s32 *)((s8 *)(arg0) + (0x1B0))) = 2;\n"
                "    g((*(s32 *)((s8 *)(arg0) + (0x1B0))), (*(s32 *)((s8 *)(arg0) + (0x1B4))));\n"
                "    h((*(s32 *)((s8 *)(arg0) + (0x18))));\n"
                "    return temp_r31;\n}\n")
        store = "(*(s32 *)((s8 *)(temp_r31) + (0x0))) = 2;"
        reads = "g((*(s32 *)((s8 *)(temp_r31) + (0x0))), (*(s32 *)((s8 *)(temp_r31) + (0x4))));"
        old_store = "(*(s32 *)((s8 *)(arg0) + (0x1B0))) = 2;"
        old_reads = "g((*(s32 *)((s8 *)(arg0) + (0x1B0))), (*(s32 *)((s8 *)(arg0) + (0x1B4))));"
        alts = embedded_bases(body)
        self.assertEqual(alts[0], body.replace(old_store, store).replace(old_reads, reads))
        self.assertEqual(alts[1], body.replace(old_reads, reads))
        self.assertEqual(alts[2], body.replace(old_store, store))
        # the store before the base, and +0x18 outside it, are never rewritten
        for alt in alts:
            self.assertIn("(*(s32 *)((s8 *)(arg0) + (0x1B0))) = 1;", alt)
            self.assertIn("h((*(s32 *)((s8 *)(arg0) + (0x18))));", alt)
        self.assertEqual(len(alts), len(set(alts)))
        self.assertEqual(len(embedded_bases(body, limit=2)), 2)

    def test_task_pack_prompt_names_both_fixes(self):
        from tools import ls1_task_pack
        text = ls1_task_pack.gen_prompt("fn_80000000", 0x80000000, 0x40, ".text", "", [], "")
        self.assertIn('asm("" : "+f"(x));', text)
        self.assertIn("addi rX, rBASE, 0xN", text)
        self.assertIn("tools/sweep_repairs/near_misses.py", text)


if __name__ == "__main__":
    unittest.main()
