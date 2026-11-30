import unittest

from tools import kickoff  # noqa: F401 -- adds tools to the import path
from tools.float_probe import candidate

LABEL = "lbl_80190824"
DECL = f"extern f32 {LABEL}[];\n"
ASM = f"lfs f0, {LABEL}@l(r9)"
POOL = f"# .rodata:0x0 | 0x80190824 | size: 0x4\n.obj {LABEL}, global\n\t.float 0\n.endobj {LABEL}"


class FloatProbeTests(unittest.TestCase):
    def test_rewrites_only_target_scalar_reads(self):
        other = f"f32 Other(void) {{ return {LABEL}[0]; }}\n"
        target = f"f32 Fn(void) {{ /* {LABEL}[0] */ return {LABEL}[ 0 ]; }}\n"
        text = DECL + other + target
        edited, evidence = candidate(text, "Fn", ASM, POOL)
        self.assertEqual(evidence, {LABEL: "0.0f"})
        self.assertEqual(edited, text.replace(f"{LABEL}[ 0 ]", "(0.0f)"))

    def test_abstains_on_address_index_and_missing_target_evidence(self):
        for body, asm, pool in [
            (f"{LABEL}[0] + consume(& ({LABEL}[0]))", ASM, POOL),
            (f"{LABEL}[1]", ASM, POOL),
            (f"{LABEL}[0]", "", POOL),
            (f"{LABEL}[0]", ASM, POOL.replace("size: 0x4", "size: 0x8")),
        ]:
            with self.subTest(body=body, asm=asm, pool=pool):
                text = DECL + f"f32 Fn(void) {{ return {body}; }}\n"
                self.assertEqual(candidate(text, "Fn", asm, pool), (text, {}))
