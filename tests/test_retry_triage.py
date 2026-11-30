import contextlib
import io
import json
import tempfile
import time
import unittest
from pathlib import Path
from unittest.mock import patch

from tools import retry_triage


class RetryTriageTests(unittest.TestCase):
    def test_expired_dispatch_preserves_seed_and_skips_worker(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            seed = root / "unit.c"
            seed.write_text("int target(void) { return 0; }\n")
            with (patch.object(retry_triage, "ROOT", root),
                  patch.object(retry_triage.subprocess, "Popen") as launch,
                  contextlib.redirect_stdout(io.StringIO()) as output):
                retry_triage.dispatch("target", seed, None, time.time() - 9, tight=True)
            record = json.loads(output.getvalue())
            self.assertEqual(record["decision"], "Defer this target")
            self.assertEqual(record["source"], str(seed))
            self.assertEqual(record["compiles_dispatched"], 0)
            self.assertEqual(record["compile_cap"], 1)
            self.assertGreaterEqual(record["startup_seconds"], 9)
            self.assertEqual(json.loads(Path(record["record"]).read_text())["decision"], record["decision"])
            launch.assert_not_called()
