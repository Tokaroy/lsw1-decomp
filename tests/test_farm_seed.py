import contextlib
import io
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "tools"))
import farm_seed  # noqa: E402
import farm_yield as fy  # noqa: E402


class FarmSeed(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.farm = Path(tmp.name)

    def run_main(self, *argv, recover):
        out = io.StringIO()
        with mock.patch.object(farm_seed, "recover", side_effect=recover), \
                mock.patch("plan.farm_seedless", return_value=["a", "b", "c"]), contextlib.redirect_stdout(out):
            rc = farm_seed.main([*argv, "--farm", str(self.farm)])
        return rc, out.getvalue()

    def test_every_attempt_logs_a_redraft_and_failures_do_not_stop_the_rest(self):
        def recover(name, farm, minimum):
            if name == "b":
                raise ValueError("new sweep draft COMPILE-ERROR None/None")
            return "new sweep draft, MISMATCH 9/10"
        rc, out = self.run_main("--all", "--limit", "2", recover=recover)
        self.assertEqual(rc, 0)
        self.assertIn("a: new sweep draft, MISMATCH 9/10", out)
        self.assertIn("b: no seed: new sweep draft COMPILE-ERROR None/None", out)
        self.assertIn("farm_seed: 1 of 2 seeded", out)
        drafted = {n: h.drafted for n, h in fy.history(self.farm).items()}
        self.assertEqual(sorted(drafted), ["a", "b"])
        self.assertTrue(all(drafted.values()))

    def test_one_target_fails_with_rc_1(self):
        def recover(name, farm, minimum):
            raise ValueError("x has no C source")
        rc, _ = self.run_main("x", recover=recover)
        self.assertEqual(rc, 1)


if __name__ == "__main__":
    unittest.main()
