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
SEED = "int seed;\n"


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
        body = "===CANDIDATE 1===\nint better;\n===CANDIDATE 2===\nint worse;\n===END===\n"
        self.assertEqual(self.invoke("Fn", "--candidates", "2", body=body), 0)
        self.assertEqual((self.target / "base.c").read_text(), "int better;\n")
        self.assertEqual((self.target / "base.prev.c").read_text(), SEED)
        outs = list(self.target.glob("output-100-*"))
        self.assertEqual(len(outs), 1)
        self.assertFalse(list(self.target.glob("output-200-*")))
        self.assertIn("int better;", (outs[0] / "source.c").read_text())
        meta = json.loads((self.target / "permute.json").read_text())
        self.assertEqual(meta["suggestion_rounds"], 1)
        self.assertEqual(meta["suggestion_kept"], 1)
        self.assertEqual(meta["reseeded_from"], outs[0].name)
        hist = fy.history(self.farm)["Fn"]
        self.assertEqual(hist.suggestions[0]["kept"], 1)
        self.assertEqual(hist.suggestions[0]["best"], 100)
        self.assertTrue(hist.suggestions[0]["installed"])
        prompt = self.capture.read_text()
        self.assertIn("int seed;", prompt)
        self.assertIn("!!", prompt)
        self.assertIn("===CANDIDATE 1===", prompt)
        (self.target / "overnight.log").write_text("base score = 150\n")
        row = pw.target(self.farm, "Fn", {}, 0)
        self.assertIn("model suggestions", "\n".join(pw.details_lines(self.farm, row)))
        self.assertIn("1 suggestion base kept", "\n".join(pw.details_lines(self.farm, row)))

    def test_a_match_is_output_zero(self):
        body = "===CANDIDATE 1===\nint matchme;\n===END===\n"
        self.assertEqual(self.invoke("Fn", "--candidates", "1", body=body), 0)
        self.assertTrue(any(self.target.glob("output-0-*")))

    def test_prompt_bound_truncates_the_diff_and_keeps_the_source(self):
        body = "===CANDIDATE 1===\nint better;\n===END===\n"
        self.assertEqual(self.invoke("Fn", "--candidates", "1", "--prompt-bytes", "900", body=body), 0)
        prompt = self.capture.read_text()
        self.assertLessEqual(len(prompt.encode()), 900)
        self.assertIn("int seed;", prompt)
        self.assertIn("truncated", prompt)

    def test_a_source_that_does_not_fit_does_not_call_the_model(self):
        body = "===CANDIDATE 1===\nint better;\n===END===\n"
        self.assertEqual(self.invoke("Fn", "--candidates", "1", "--prompt-bytes", "40", body=body), 2)
        self.assertFalse(self.capture.exists())
        self.assertFalse((self.farm / "yield.log").exists())

    def test_bad_model_output_is_a_recorded_round(self):
        self.assertEqual(self.invoke("Fn", "--candidates", "1", body="not a candidate\n"), 1)
        self.assertEqual((self.target / "base.c").read_text(), SEED)
        self.assertEqual(fy.history(self.farm)["Fn"].suggestions[0]["error"] if False else
                         (self.farm / "yield.log").read_text().split()[-1], "error=parse")
        self.assertEqual(len(fy.history(self.farm)["Fn"].suggestions), 1)

    def test_timeout_is_bounded(self):
        body = "===CANDIDATE 1===\nint better;\n===END===\n"
        started = time.monotonic()
        code = self.invoke("Fn", "--candidates", "1", "--timeout", "0.3", body=body, delay=5)
        self.assertEqual(code, 1)
        self.assertLess(time.monotonic() - started, 3)
        self.assertIn("error=timeout", (self.farm / "yield.log").read_text())

    def test_round_cap(self):
        body = "===CANDIDATE 1===\nint better;\n===END===\n"
        self.assertEqual(self.invoke("Fn", "--candidates", "1", "--max-rounds", "1", body=body), 0)
        self.assertEqual(self.invoke("Fn", "--candidates", "1", "--max-rounds", "1", body=body), 1)

    def test_missing_command_does_not_score(self):
        with mock.patch.object(fs, "score_text", side_effect=AssertionError("scored")):
            code = fs.main(["Fn", "--farm", str(self.farm)])
        self.assertEqual(code, 2)
        self.assertFalse((self.farm / "yield.log").exists())

    def test_a_running_target_keeps_the_base_until_prepare(self):
        body = "===CANDIDATE 1===\nint better;\n===END===\n"
        with mock.patch.object(fs, "score_text", side_effect=self.scores), \
                mock.patch.object(fs, "target_running", return_value=True):
            code = fs.main(["Fn", "--farm", str(self.farm), "--candidates", "1",
                            "--model-cmd", self.model(body)])
        self.assertEqual(code, 0)
        self.assertEqual((self.target / "base.c").read_text(), SEED)
        self.assertFalse(list(self.target.glob("output-*")))
        self.assertEqual((self.target / "suggest" / "bases" / "001.c").read_text(), "int better;\n")
        choices = fy.rank([("Fn", 0.9, 40)], self.farm, self.farm / "ledger", now=time.time())
        fy.prepare(choices, self.farm, now=time.time())
        self.assertEqual((self.target / "base.c").read_text(), "int better;\n")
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
