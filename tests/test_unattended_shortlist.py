"""Run the unattended kickoff CLI against a fixed dispatch snapshot."""
from contextlib import ExitStack, redirect_stdout
import hashlib
import io
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

from tools import kickoff as ko
import unattended_shortlist as ranking


class UnattendedKickoffTests(unittest.TestCase):
    def setUp(self):
        stack = self.enterContext(ExitStack())
        self.root = Path(stack.enter_context(tempfile.TemporaryDirectory()))
        self.ledger = self.root / "ledger"
        self.farm = self.root / "farm"
        self.now = 1000
        self.baseline = self.root / "work/sprint_baseline.json"
        self.rows = []
        self.state = {"current": "game", "parked": {}, "claims": {"items": {}},
                      "stages": [{"id": "game", "closed": False, "alongside": False, "items": []}]}
        self.context = {}
        for relative in ranking.CONTEXT:
            path = self.root / relative
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(relative)
            self.context[relative] = hashlib.sha256(path.read_bytes()).hexdigest()
        for obj, key, kwargs in (
            (ko, "ROOT", {"new": self.root}),
            (ko, "build_state", {"return_value": {"ready": True}}),
            (ko, "plan_status", {"return_value": self.state}),
            (ko.plan, "load_plan", {"return_value": {}}),
            (ko.nt, "collect", {"return_value": (self.rows, 0)}),
            (ko.nt, "owned_units", {"return_value": {"owned"}}),
            (ko.sf, "BASELINE", {"new": self.baseline}),
            (ko.sf, "verify", {"return_value": False}),
            (ko.sf, "record_baseline", {"side_effect": self.record_baseline}),
            (ko.sb, "start", {}),
            (ko.sb, "append", {}),
            (ko.plan, "claims_dir", {"return_value": self.root / "claims"}),
            (ranking.shared_work, "ledger_dir", {"return_value": self.ledger}),
            (ranking.shared_work, "farm_dir", {"return_value": self.farm}),
            (ko.time, "time", {"side_effect": lambda: self.now}),
        ):
            stack.enter_context(patch.object(obj, key, **kwargs))
        self.claim = stack.enter_context(patch.object(ko.plan, "claim"))

    def record_baseline(self, queue, allow_behind, extra):
        ko.metrics.write_state(self.baseline, {
            "queue": queue, "strict_baseline": dict.fromkeys(queue, False), **extra})
        return 0

    def add(self, name, unit, size, *, farm=False, exact=None):
        row = {"name": name, "unit": unit, "size": size, "source_path": f"src/{unit}.c"}
        self.rows.append(row)
        self.state["stages"][0]["items"].append({
            "id": unit, "closed": False, "blocked": False, "min_size": size, "functions": [name],
            "units": [unit], "whole_units": True, "farm": farm,
        })
        if exact is not None:
            self.attempt(row, exact, 900)
        return row

    def attempt(self, row, exact, timestamp, *, corrupt=False):
        from datetime import datetime, timezone

        name, unit, path = row["name"], row["unit"], row["source_path"]
        text = f"int {name}(void) {{ return {exact}; }}"
        digest = hashlib.sha256(text.encode()).hexdigest()
        dest = self.ledger / name / f"{timestamp}.json"
        dest.parent.mkdir(parents=True, exist_ok=True)
        dest.write_text(json.dumps({
            "function": name, "unit": unit, "environment": self.context, "score": [1], "returncode": 1,
            "timestamp": datetime.fromtimestamp(timestamp, timezone.utc).isoformat(),
            "command": ["python3", "tools/score_fn.py", name, "work/seed.c", "--json"],
            "sources": {path: {"text": text, "sha256": "wrong" if corrupt else digest}},
            "report": {"function": name, "verdict": "MISMATCH", "exact_insns": exact,
                       "target_insns": row["size"] // 4},
        }))

    def kickoff(self, *args):
        with redirect_stdout(io.StringIO()) as output:
            self.assertEqual(ko.main(["--unattended", "--allow-behind", "--no-remote", *args]), 0)
        return output.getvalue()

    def test_farm_then_fast_then_productive_hard_then_evidence_only(self):
        self.add("win", "farm-item", 400, farm=True)
        output = self.farm / "win/output-0-1/source.c"
        output.parent.mkdir(parents=True)
        output.write_text("candidate")
        fast = self.add("fast", "fast-item", 80, exact=19)
        self.attempt(fast, 18, 950)
        self.attempt(fast, 2, 970, corrupt=True)
        self.attempt(fast, 2, 3000)
        self.add("hard", "hard-item", 800, exact=165)
        self.state["parked"]["hard"] = "best 165/200: mismatch; next: trace the pointer alias"
        self.add("blocked", "unknown-item", 64)
        self.add("owned_target", "owned", 64, exact=16)
        self.add("claimed_target", "claimed", 64, exact=16)
        self.state["claims"]["items"]["claimed"] = {"mine": False}

        preview = self.kickoff()
        self.assertIn("Ready: 3 targets, 400 B", preview)
        self.assertIn("farm-item / win", preview)
        self.assertFalse(self.baseline.exists())
        self.assertIn("queue head: win", self.kickoff("--start", "--launched-at", "995"))
        self.now += 60
        self.assertIn("fast (80 B, saved score 18/20)", self.kickoff(
            "--checkpoint", "defer", "--evidence", "resolve the declaration conflict first"))
        self.now += 60
        self.assertIn("trace the pointer alias", self.kickoff(
            "--checkpoint", "defer", "--evidence", "recover the load width from its caller"))
        self.now += 60
        self.assertIn("Continue hard", self.kickoff(
            "--checkpoint", "continue", "--evidence", "the caller proves width; try unsigned halfword"))
        self.now += 60
        out = self.kickoff("--checkpoint", "defer", "--evidence", "locate the second alias in the caller")
        self.assertIn("No claim offered", out)
        self.assertIn("blocked (64 B, saved score unknown)", out)
        self.assertEqual(json.loads(self.baseline.read_text())["queue"], ["win", "fast", "hard"])
        self.assertEqual([call.args[0] for call in self.claim.call_args_list],
                         ["farm-item", "fast-item", "hard-item"])

    def test_final_checkpoint_keeps_queue_and_skips_rotation(self):
        self.add("first", "first-item", 80, exact=19)
        self.add("next_candidate", "next-item", 80, exact=18)
        self.kickoff("--start", "--launched-at", "995")
        self.now += 60
        with patch.object(ko.sf, "verify", return_value=True):
            out = self.kickoff("--checkpoint", "verified", "--handoff")
        self.assertIn("Handoff window", out)
        base = json.loads(self.baseline.read_text())
        self.assertEqual(base["queue"], ["first"])
        self.assertEqual(base["unattended"]["outcomes"]["first"]["status"], "verified")
        self.assertIsNone(base["unattended"]["active"])
        self.claim.assert_called_once_with("first-item")
