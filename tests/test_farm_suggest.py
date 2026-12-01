"""farm_suggest scores a fake model's candidates and records them on the farm."""
import json
import subprocess
import sys
import tempfile
import textwrap
import time
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "tools"))
import farm_suggest as fs  # noqa: E402
import farm_yield as fy  # noqa: E402
import permwatch as pw  # noqa: E402

T0 = time.mktime(time.strptime("2026-11-20T23:00:00", "%Y-%m-%dT%H:%M:%S"))
SEED = """typedef int s32;
struct node_s {
  s32 value;
};
extern s32 helper(s32);
extern s32 unused_thing(s32);
extern struct node_s other_node;
s32 (*dispatch[])(s32) = { Fn, unused_thing };
s32 Fn(s32 a)
{
  return helper(a);
}
"""


def fn_def(word):
    return f"s32 Fn(s32 a)\n{{\n  return {word}(a);\n}}\n"


def reply(*words):
    return "".join(f"===CANDIDATE {i}===\n{fn_def(w)}" for i, w in enumerate(words, start=1)) + "===END===\n"


def scored(score, diff="!!  TARGET  MINE\n"):
    if score is None:
        return fs.Scored(None, "ERROR", None, None, "", "compile failed")
    exact = 12 if score == 0 else 9
    verdict = "MATCH" if score == 0 else "MISMATCH"
    return fs.Scored(score, verdict, exact, 12, diff, None)


class Parse(unittest.TestCase):
    def block(self, *bodies):
        parts = []
        for i, body in enumerate(bodies, start=1):
            parts.append(f"===CANDIDATE {i}===\n{body}")
        parts.append("===END===\n")
        return "".join(parts)

    def test_accepts_an_exact_block(self):
        got = fs.parse_candidates(self.block("int a;\n", "int b;\n"), 2, 1000)
        self.assertEqual(got, ["int a;\n", "int b;\n"])

    def test_rejects_prose_fences_duplicates_and_the_wrong_count(self):
        good = self.block("int a;\n")
        for raw in ("note\n" + good, good + "\n", good.replace("===END===", "===END===\ntrailing"),
                    "```\n" + good, self.block("int a;\n", "int a;\n"), self.block("int a;\n", "int b;\n"),
                    "===CANDIDATE 2===\nint a;\n===END===\n", "===END===\n", ""):
            with self.assertRaises(ValueError):
                fs.parse_candidates(raw, 1, 1000)


class ScopedPrompt(unittest.TestCase):
    def test_declarations_follow_uses_transitively(self):
        decls, definition = fs.scoped_parts(SEED, "Fn")
        self.assertIn("typedef int s32;", decls)
        self.assertIn("extern s32 helper(s32);", decls)
        self.assertNotIn("unused_thing", decls)
        self.assertTrue(definition.startswith("s32 Fn(s32 a)"))
        self.assertTrue(definition.rstrip().endswith("}"))
        source = ("typedef int s32;\nstruct inner_s { s32 v; };\nstruct outer_s { struct inner_s in; };\n"
                  "extern struct outer_s table;\nextern s32 noise;\n"
                  "s32 Fn(void)\n{\n  return table.in.v;\n}\n")
        decls, _ = fs.scoped_parts(source, "Fn")
        for wanted in ("typedef int s32;", "struct inner_s", "struct outer_s", "extern struct outer_s table;"):
            self.assertIn(wanted, decls)
        self.assertNotIn("noise", decls)

    def test_a_recursive_function_keeps_its_own_prototype_users(self):
        source = "typedef int s32;\nextern s32 Fn(s32);\ns32 Fn(s32 a)\n{\n  return Fn(a - 1);\n}\n"
        decls, _ = fs.scoped_parts(source, "Fn")
        self.assertIn("Fn", decls)

    def test_a_prototype_parameter_tag_does_not_pull_in_every_prototype(self):
        source = ("typedef int s32;\nstruct pkt_s { s32 v; };\n"
                  "extern s32 Unrelated(struct pkt_s *);\nextern s32 AlsoUnrelated(struct pkt_s *);\n"
                  "s32 Fn(struct pkt_s *p)\n{\n  return p->v;\n}\n")
        decls, _ = fs.scoped_parts(source, "Fn")
        self.assertIn("struct pkt_s", decls)
        self.assertNotIn("Unrelated", decls)

    def test_other_definitions_are_prototypes_unless_static_or_inline(self):
        source = ("typedef int s32;\ns32 plain(s32 x)\n{\n  return x + 1;\n}\n"
                  "static s32 local(s32 x)\n{\n  return x + 2;\n}\n"
                  "s32 Fn(s32 a)\n{\n  return plain(a) + local(a);\n}\n")
        decls, _ = fs.scoped_parts(source, "Fn")
        self.assertIn("s32 plain(s32 x);", decls)
        self.assertNotIn("x + 1", decls)
        self.assertIn("x + 2", decls)

    def test_the_prompt_does_not_grow_with_the_file(self):
        filler = "".join(f"extern s32 unused_{i}(s32, s32, s32);\n" for i in range(2000))
        big = SEED.replace("extern s32 helper", filler + "extern s32 helper")
        self.assertGreater(len(big), 60_000)
        small = fs.scoped_prompt_for("Fn", SEED, scored(150), 1, 48_000)
        large = fs.scoped_prompt_for("Fn", big, scored(150), 1, 48_000)
        self.assertEqual(small, large)
        with self.assertRaises(ValueError):
            fs.prompt_for(big, scored(150), 1, 48_000)

    def test_splice_keeps_everything_but_the_function(self):
        out = fs.splice_candidate(SEED, "Fn", fn_def("better"))
        self.assertEqual(out, SEED.replace("return helper(a);", "return better(a);"))
        with self.assertRaises(ValueError):
            fs.splice_candidate(SEED, "Fn", "int other(void) { return 0; }\n")


class ScorerSettings(unittest.TestCase):
    def test_permuter_score_uses_the_permuters_command_line_defaults(self):
        """`permuter.py DIR` scores with ign_branch_targets=True (a store_false flag), not the
        constructor default; Action_EngageOpponent's output-630 rescored at 639 without it."""
        with tempfile.TemporaryDirectory() as tmp:
            checkout, farm = Path(tmp) / "permuter", Path(tmp) / "Fn"
            (checkout / "src").mkdir(parents=True)
            farm.mkdir()
            (checkout / "src" / "__init__.py").write_text("")
            (checkout / "src" / "scorer.py").write_text(textwrap.dedent("""
                CALLS = []
                class Scorer:
                    def __init__(self, target, **kwargs):
                        CALLS.append((target, kwargs))
                    def score(self, obj):
                        return 7, "digest"
            """))
            (farm / "settings.toml").write_text('objdump_command = "dump --dir x"\n')
            with mock.patch.object(fs.ps, "permuter_checkout", return_value=checkout), \
                    mock.patch.dict(sys.modules):
                sys.modules.pop("src", None)
                sys.modules.pop("src.scorer", None)
                sys.path.insert(0, str(checkout))
                try:
                    self.assertEqual(fs.permuter_score(farm, Path("cand.o")), 7)
                    calls = sys.modules["src.scorer"].CALLS
                finally:
                    sys.path.remove(str(checkout))
            target, kwargs = calls[0]
            self.assertEqual(target, str(farm / "target.o"))
            self.assertEqual(kwargs, {"stack_differences": False, "algorithm": "difflib", "debug_mode": False,
                                      "ign_branch_targets": True, "objdump_command": "dump --dir x"})

    def test_the_constants_match_a_local_permuter_checkout(self):
        main = fs.ps.permuter_checkout() / "src" / "main.py"
        if not main.is_file():
            self.skipTest("no decomp-permuter checkout")
        text = main.read_text()
        flag = text[text.index('"--no-ignore-branch-targets"'):][:200]
        self.assertIn('action="store_false"', flag)
        self.assertNotIn('"--stack-diffs",\n        dest="stack_differences",\n        action="store_false"', text)
        self.assertIn('default="difflib"', text)


class FarmSuggest(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.farm = Path(tmp.name)
        self.target = self.farm / "Fn"
        self.target.mkdir()
        (self.target / "base.c").write_text(SEED)
        (self.target / "compile.sh").write_text("#!/bin/sh\n")
        (self.target / "target.o").write_bytes(b"")
        (self.target / "settings.toml").write_text('objdump_command = "x"\n')
        (self.target / "permute.json").write_text(json.dumps({"name": "Fn", "focus_regions": 1}) + "\n")
        self.capture = self.farm / "prompt.txt"

    def scores(self, directory, text):
        if "better" in text:
            return scored(100)
        if "matchme" in text:
            return scored(0)
        if "worse" in text:
            return scored(200)
        if "bad" in text:
            return scored(None)
        return scored(150, diff="!!  lwz r3,0(r4)   addi r3,r3,1\n" + ("x" * 5000))

    def model(self, body, delay=0):
        path = self.farm / "model.py"
        path.write_text(textwrap.dedent(f"""
            import pathlib, sys, time
            pathlib.Path({str(self.capture)!r}).write_text(sys.stdin.read())
            time.sleep({delay})
            sys.stdout.write({body!r})
        """))
        return f"{sys.executable} {path}"

    def invoke(self, *args, body, delay=0):
        with mock.patch.object(fs, "score_text", side_effect=self.scores), \
                mock.patch.object(fs, "target_running", return_value=False):
            return fs.main([*args, "--farm", str(self.farm), "--model-cmd", self.model(body, delay)])

    def test_keeps_a_better_candidate_and_permwatch_shows_the_mode(self):
        spliced = fs.splice_candidate(SEED, "Fn", fn_def("better"))
        self.assertEqual(self.invoke("Fn", "--candidates", "2", body=reply("better", "worse")), 0)
        self.assertEqual((self.target / "base.c").read_text(), spliced)
        self.assertEqual((self.target / "base.prev.c").read_text(), SEED)
        outs = list(self.target.glob("output-100-*"))
        self.assertEqual(len(outs), 1)
        self.assertFalse(list(self.target.glob("output-200-*")))
        self.assertEqual((outs[0] / "source.c").read_text(), spliced)
        self.assertIn("typedef int s32;", spliced)  # the whole file, not just the function
        meta = json.loads((self.target / "permute.json").read_text())
        self.assertEqual(meta["suggestion_rounds"], 1)
        self.assertEqual(meta["suggestion_kept"], 1)
        self.assertEqual(meta["reseeded_from"], outs[0].name)
        hist = fy.history(self.farm)["Fn"]
        self.assertEqual(hist.suggestions[0]["kept"], 1)
        self.assertEqual(hist.suggestions[0]["best"], 100)
        self.assertTrue(hist.suggestions[0]["installed"])
        prompt = self.capture.read_text()
        self.assertIn("return helper(a);", prompt)
        self.assertIn("!!", prompt)
        self.assertIn("===CANDIDATE 1===", prompt)
        (self.target / "overnight.log").write_text("base score = 150\n")
        row = pw.target(self.farm, "Fn", {}, 0)
        self.assertIn("model suggestions", "\n".join(pw.details_lines(self.farm, row)))
        self.assertIn("1 suggestion base kept", "\n".join(pw.details_lines(self.farm, row)))

    def test_the_prompt_is_the_function_and_its_declarations_not_the_file(self):
        self.assertEqual(self.invoke("Fn", "--candidates", "1", body=reply("better")), 0)
        prompt = self.capture.read_text()
        self.assertIn("return helper(a);", prompt)
        self.assertIn("extern s32 helper(s32);", prompt)
        self.assertIn("typedef int s32;", prompt)
        self.assertNotIn("unused_thing", prompt)  # the dispatch table is not a use of Fn
        self.assertNotIn("struct node_s", prompt)
        self.assertNotIn("other_node", prompt)

    def test_a_candidate_may_add_a_declaration_and_redeclared_ones_are_dropped(self):
        body = ("===CANDIDATE 1===\nextern s32 helper(s32);\nextern s32 better_new(s32);\n"
                "s32 Fn(s32 a)\n{\n  return better_new(a);\n}\n===END===\n")
        self.assertEqual(self.invoke("Fn", "--candidates", "1", body=body), 0)
        base = (self.target / "base.c").read_text()
        self.assertEqual(base.count("extern s32 helper(s32);"), 1)
        self.assertIn("extern s32 better_new(s32);", base)
        self.assertIn("return better_new(a);", base)
        self.assertIn("extern struct node_s other_node;", base)

    def test_a_candidate_must_define_the_function(self):
        body = "===CANDIDATE 1===\nextern s32 better_new(s32);\n===END===\n"
        self.assertEqual(self.invoke("Fn", "--candidates", "1", body=body), 1)
        self.assertEqual((self.target / "base.c").read_text(), SEED)
        self.assertIn("error=parse", (self.farm / "yield.log").read_text())

    def test_a_source_without_the_function_does_not_call_the_model(self):
        (self.target / "base.c").write_text("int seed;\n")
        self.assertEqual(self.invoke("Fn", "--candidates", "1", body=reply("better")), 2)
        self.assertFalse(self.capture.exists())

    def test_whole_file_mode_sends_and_takes_whole_files(self):
        (self.target / "base.c").write_text("int seed;\n")
        body = "===CANDIDATE 1===\nint better;\n===END===\n"
        self.assertEqual(self.invoke("Fn", "--candidates", "1", "--whole-file", body=body), 0)
        self.assertEqual((self.target / "base.c").read_text(), "int better;\n")
        self.assertIn("Current source:", self.capture.read_text())
        self.assertIn("int seed;", self.capture.read_text())

    def test_a_match_is_output_zero(self):
        self.assertEqual(self.invoke("Fn", "--candidates", "1", body=reply("matchme")), 0)
        self.assertTrue(any(self.target.glob("output-0-*")))

    def test_prompt_bound_truncates_the_diff_and_keeps_the_function(self):
        bare = fs.scoped_prompt_for("Fn", SEED, scored(150, diff=""), 1, 10_000)
        bound = len(bare.encode()) + 300
        self.assertEqual(self.invoke("Fn", "--candidates", "1", "--prompt-bytes", str(bound), body=reply("better")), 0)
        prompt = self.capture.read_text()
        self.assertLessEqual(len(prompt.encode()), bound)
        self.assertIn("return helper(a);", prompt)
        self.assertIn("truncated", prompt)

    def test_a_source_that_does_not_fit_does_not_call_the_model(self):
        self.assertEqual(self.invoke("Fn", "--candidates", "1", "--prompt-bytes", "40", body=reply("better")), 2)
        self.assertFalse(self.capture.exists())
        self.assertFalse((self.farm / "yield.log").exists())

    def test_bad_model_output_is_a_recorded_round(self):
        self.assertEqual(self.invoke("Fn", "--candidates", "1", body="not a candidate\n"), 1)
        self.assertEqual((self.target / "base.c").read_text(), SEED)
        self.assertEqual((self.farm / "yield.log").read_text().split()[-1], "error=parse")
        self.assertEqual(len(fy.history(self.farm)["Fn"].suggestions), 1)

    def test_timeout_is_bounded(self):
        started = time.monotonic()
        code = self.invoke("Fn", "--candidates", "1", "--timeout", "0.3", body=reply("better"), delay=5)
        self.assertEqual(code, 1)
        self.assertLess(time.monotonic() - started, 3)
        self.assertIn("error=timeout", (self.farm / "yield.log").read_text())

    def test_round_cap(self):
        self.assertEqual(self.invoke("Fn", "--candidates", "1", "--max-rounds", "1", body=reply("better")), 0)
        self.assertEqual(self.invoke("Fn", "--candidates", "1", "--max-rounds", "1", body=reply("better")), 1)

    def test_missing_command_does_not_score(self):
        with mock.patch.object(fs, "score_text", side_effect=AssertionError("scored")):
            code = fs.main(["Fn", "--farm", str(self.farm)])
        self.assertEqual(code, 2)
        self.assertFalse((self.farm / "yield.log").exists())

    def test_a_running_target_keeps_the_base_until_prepare(self):
        spliced = fs.splice_candidate(SEED, "Fn", fn_def("better"))
        with mock.patch.object(fs, "score_text", side_effect=self.scores), \
                mock.patch.object(fs, "target_running", return_value=True):
            code = fs.main(["Fn", "--farm", str(self.farm), "--candidates", "1",
                            "--model-cmd", self.model(reply("better"))])
        self.assertEqual(code, 0)
        self.assertEqual((self.target / "base.c").read_text(), SEED)
        self.assertFalse(list(self.target.glob("output-*")))
        self.assertEqual((self.target / "suggest" / "bases" / "001.c").read_text(), spliced)
        choices = fy.rank([("Fn", 0.9, 40)], self.farm, self.farm / "ledger", now=time.time())
        fy.prepare(choices, self.farm, now=time.time())
        self.assertEqual((self.target / "base.c").read_text(), spliced)
        self.assertTrue(list(self.target.glob("output-100-*")))
        self.assertTrue(fy.history(self.farm)["Fn"].refreshed)

    def test_a_kept_suggestion_clears_a_flat_rest(self):
        log = self.farm / "queue-lsw1-permute-farm.log"
        stamp = time.strftime("%Y-%m-%dT%H:%M:%S-07:00", time.localtime(T0))
        lines = ["start x"]
        for _ in range(2):
            lines.append(f"launch Fn {stamp} timeout=10s")
            lines.append("finish Fn rc=124 base=150 best=150 secs=10")
        log.write_text("\n".join(lines) + "\n")
        self.assertEqual(fy.rank([("Fn", 0.9, 40)], self.farm, self.farm / "ledger", now=T0 + 10), [])
        fy.event(self.farm, "suggest", "Fn", int(T0 + 20), "round=1", "kept=1", "best=100", "seed=150", "installed=1")
        ranked = fy.rank([("Fn", 0.9, 40)], self.farm, self.farm / "ledger", now=T0 + 30)
        self.assertEqual([(c.name, c.tier) for c in ranked], [("Fn", "new")])


if __name__ == "__main__":
    unittest.main()
