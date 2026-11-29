"""The strict-gap tool only re-checks partially matched report functions."""
import unittest
import unittest.mock

from tools import strict_gap


class CandidateTests(unittest.TestCase):
    def test_only_partial_matches_in_range_are_candidates(self):
        report = {"units": [{"name": "main/u", "functions": [
            {"name": "full", "size": "8", "fuzzy_match_percent": 100.0},
            {"name": "gap", "size": "16", "fuzzy_match_percent": 99.4},
            {"name": "low", "size": "32", "fuzzy_match_percent": 40.0},
            {"name": "none", "size": "4"},
        ]}]}
        rows = strict_gap.candidates(report, 90.0)
        self.assertEqual([r["name"] for r in rows], ["gap"])
        self.assertEqual(rows[0]["size"], 16)


class RodataNoteTests(unittest.TestCase):
    def test_section_reloc_is_explained(self):
        note = strict_gap.rodata_note({
            "mappings": [[".rodata+0x4 -> lbl_80001234", "mapped"]],
            "differences": [],
        })
        self.assertIn(".rodata+N", note)
        self.assertIn("lbl_", note)
        self.assertIn(".rodata+0x4", note)
        self.assertIsNone(strict_gap.rodata_note({"mappings": [["foo = bar", "alias"]]}))

    def test_verified_caches_the_note(self):
        import json
        import tempfile
        from pathlib import Path
        report = {"units": [{"name": "main/u", "functions": [
            {"name": "a", "size": "8", "fuzzy_match_percent": 99.0}]}]}
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "report.json"
            path.write_text(json.dumps(report))
            with unittest.mock.patch.object(
                    strict_gap, "inspect",
                    return_value=(True, "literal reloc targets .rodata+N rather than the retail lbl_ symbol (x)")):
                self.assertEqual(strict_gap.verified(path, report), {"a"})
                self.assertIn("a", strict_gap.verified.notes)
            strict_gap.verified.notes = {}
            self.assertEqual(strict_gap.verified(path, report), {"a"})
            self.assertIn(".rodata+N", strict_gap.verified.notes["a"])


class CacheTests(unittest.TestCase):
    def test_verified_checks_each_name_once_per_report(self):
        import json, os, tempfile
        from pathlib import Path
        report = {"units": [{"name": "main/u", "functions": [
            {"name": "a", "size": "8", "fuzzy_match_percent": 99.0},
            {"name": "b", "size": "8", "fuzzy_match_percent": 98.0}]}]}
        calls = []
        check = lambda n: calls.append(n) or n == "a"
        with tempfile.TemporaryDirectory() as d:
            path = Path(d) / "report.json"
            path.write_text(json.dumps(report))
            self.assertEqual(strict_gap.verified(path, report, check=check), {"a"})
            self.assertEqual(strict_gap.verified(path, report, check=check), {"a"})
            self.assertEqual(calls, ["a", "b"])
            os.utime(path, ns=(1, 1))  # a rebuilt report invalidates the cache
            strict_gap.verified(path, report, check=check)
            self.assertEqual(calls, ["a", "b", "a", "b"])


if __name__ == "__main__":
    unittest.main()
