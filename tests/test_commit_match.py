"""A strict apply commits the match so a wrap-up does not drop it."""
import os
import shutil
import subprocess
import tempfile
import unittest
import unittest.mock
from pathlib import Path

from tools import score_fn


class CommitMatchTests(unittest.TestCase):
    def setUp(self):
        self.tmp = Path(tempfile.mkdtemp())
        self.addCleanup(shutil.rmtree, self.tmp)
        self.env = {**os.environ, "GIT_AUTHOR_NAME": "Test", "GIT_AUTHOR_EMAIL": "test@example.com",
                    "GIT_COMMITTER_NAME": "Test", "GIT_COMMITTER_EMAIL": "test@example.com"}
        subprocess.check_call(["git", "init", "-q"], cwd=self.tmp)
        self.source = self.tmp / "src.c"
        self.source.write_text("int old(void) { return 0; }\n")
        subprocess.check_call(["git", "add", "src.c"], cwd=self.tmp)
        subprocess.check_call(["git", "commit", "-q", "-m", "test: commit fixture"], cwd=self.tmp, env=self.env)
        (self.tmp / "work").mkdir()
        (self.tmp / "work/sprint_baseline.json").write_text("{}")
        self.saved = {k: os.environ.get(k) for k in ("LSW1_NO_COMMIT", "LSW1_COMMIT_MATCHES")}

    def tearDown(self):
        for key, value in self.saved.items():
            if value is None:
                os.environ.pop(key, None)
            else:
                os.environ[key] = value

    def test_apply_commits_only_the_matched_file(self):
        os.environ.pop("LSW1_NO_COMMIT", None)
        other = self.tmp / "other.c"
        other.write_text("int other(void) { return 1; }\n")
        subprocess.check_call(["git", "add", "other.c"], cwd=self.tmp)
        self.source.write_text("int fn_A(void) { return 1; }\n")
        with unittest.mock.patch.dict(os.environ, self.env, clear=False):
            subject = score_fn.commit_verified_match(self.source, "fn_A", self.tmp)
        self.assertEqual(subject, "feat(match): verify fn_A")
        log = subprocess.check_output(["git", "log", "-1", "--format=%s"], cwd=self.tmp, text=True)
        self.assertEqual(log.strip(), subject)
        staged = subprocess.check_output(["git", "diff", "--cached", "--name-only"], cwd=self.tmp, text=True)
        self.assertEqual(staged.strip(), "other.c")
        self.assertIn("fn_A", self.source.read_text())

    def test_other_uncommitted_edits_block_the_commit(self):
        os.environ.pop("LSW1_NO_COMMIT", None)
        before = "int old(void) { return 0; }\nint draft(void) { return 2; }\n"  # unverified draft
        self.source.write_text(before + "int fn_A(void) { return 1; }\n")
        with unittest.mock.patch.dict(os.environ, self.env, clear=False):
            self.assertIsNone(score_fn.commit_verified_match(self.source, "fn_A", self.tmp, before=before))
            clean = "int old(void) { return 0; }\n"
            self.assertEqual(score_fn.commit_verified_match(self.source, "fn_A", self.tmp, before=clean),
                             "feat(match): verify fn_A")

    def test_no_baseline_does_not_commit(self):
        (self.tmp / "work/sprint_baseline.json").unlink()
        os.environ.pop("LSW1_COMMIT_MATCHES", None)
        self.source.write_text("int fn_A(void) { return 1; }\n")
        self.assertIsNone(score_fn.commit_verified_match(self.source, "fn_A", self.tmp))
        log = subprocess.check_output(["git", "log", "-1", "--format=%s"], cwd=self.tmp, text=True)
        self.assertEqual(log.strip(), "test: commit fixture")


if __name__ == "__main__":
    unittest.main()
