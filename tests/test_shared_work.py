import os
import subprocess
import unittest
from pathlib import Path
from unittest import mock

from tools import shared_work


class SharedWorkTest(unittest.TestCase):
    def setUp(self):
        shared_work.shared_work.cache_clear()
        self.addCleanup(shared_work.shared_work.cache_clear)

    def test_override_wins(self):
        with mock.patch.dict(os.environ, {"LSW1_SHARED_WORK": "/tmp/lsw1-shared"}):
            self.assertEqual(shared_work.ledger_dir(), Path("/tmp/lsw1-shared/hillclimb"))
            self.assertEqual(shared_work.farm_dir(), Path("/tmp/lsw1-shared/permute-farm"))

    def test_worktrees_share_the_main_checkout_work_dir(self):
        env = {k: v for k, v in os.environ.items() if k != "LSW1_SHARED_WORK"}
        with mock.patch.dict(os.environ, env, clear=True):
            common = subprocess.run(["git", "rev-parse", "--path-format=absolute", "--git-common-dir"],
                                    cwd=shared_work.ROOT, capture_output=True, text=True)
            if common.returncode:
                self.skipTest("not a Git checkout")
            self.assertEqual(shared_work.shared_work(), Path(common.stdout.strip()).parent / "work")


if __name__ == "__main__":
    unittest.main()
