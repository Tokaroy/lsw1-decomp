import json
import sys
import tempfile
import time
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "tools"))
import farm_yield as fy  # noqa: E402

T0 = time.mktime(time.strptime("2026-11-20T23:00:00", "%Y-%m-%dT%H:%M:%S"))


def stamp(days: float) -> str:
    return time.strftime("%Y-%m-%dT%H:%M:%S-07:00", time.localtime(T0 + days * 86400))


class FarmYield(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.farm, self.ledger = Path(tmp.name) / "farm", Path(tmp.name) / "ledger"
        self.farm.mkdir()
        self.log = []

    def run_(self, name, days, base, best, setup_failed=False):
        self.log.append(f"launch {name} {stamp(days)} timeout=7200.000s")
        self.log.append(f"skip {name} setup-failed" if setup_failed else
                        f"finish {name} rc=124 base={base} best={best} secs=7200")
        (self.farm / "queue-lsw1-permute-farm.log").write_text("\n".join(["start x"] + self.log) + "\n")

    def target(self, name, outputs=(), score=None):
        d = self.farm / name
        d.mkdir()
        (d / "base.c").write_text("base\n")
        source = f"/x/work/hillclimb/k/0001.json (score {score})" if score else "src/a.c"
        meta = {"name": name, "unit": "u", "compiled_symbol": None, "base_source": source, "focus_regions": 1}
        (d / "permute.json").write_text(json.dumps(meta))
        for o in outputs:
            (d / o).mkdir()
            (d / o / "source.c").write_text(f"{o}\n")
        return d

    def ledger_record(self, name, score):
        d = self.ledger / fy.ledger_key({"name": name, "unit": "u", "compiled_symbol": None})
        d.mkdir(parents=True, exist_ok=True)
        n = len(list(d.iterdir())) + 1
        (d / f"{n:04d}.json").write_text(json.dumps({"function": name, "score": score,
                                                    "sources": {"src/a.c": {"text": ""}}}))

    def rank(self, cands, days=0.5):
        return [(c.name, c.tier) for c in fy.rank(cands, self.farm, self.ledger, now=T0 + days * 86400)]

    def test_history_pairs_launches_with_results(self):
        self.run_("a", 0, 50, 40)
        self.run_("b", 0, None, None, setup_failed=True)
        h = fy.history(self.farm)
        self.assertTrue(h["a"].runs[0].improved)
        self.assertEqual((h["a"].runs[0].base, h["a"].runs[0].best), (50, 40))
        self.assertTrue(h["b"].runs[0].setup_failed)

    def test_tiers_order_fresh_climbing_new_flat_and_rest(self):
        self.target("fresh", score="[1, 5]")
        self.ledger_record("fresh", [1, 9])
        self.ledger_record("fresh", [1, 2])
        self.target("climb", ["output-40-1"])
        self.run_("climb", 0, 50, 40)
        self.target("flat1")
        self.run_("flat1", 0, 30, 30)
        self.target("tired")
        self.run_("tired", -1, 30, 30)
        self.run_("tired", 0, 30, 30)
        self.run_("broken", 0, None, None, setup_failed=True)
        cands = [("tired", .9, 400), ("flat1", .9, 400), ("new_big", .95, 4000), ("new_small", .9, 400),
                 ("climb", .9, 400), ("fresh", .9, 400), ("broken", .99, 100)]
        self.assertEqual(self.rank(cands), [("fresh", "fresh"), ("climb", "climbing"),
                                            ("new_small", "new"), ("new_big", "new"), ("flat1", "flat")])
        later = [n for n, _ in self.rank(cands, days=8)]
        self.assertIn("tired", later)
        self.assertIn("broken", later)

    def test_prepare_reseeds_climbers_once_and_archives_fresh(self):
        climb = self.target("climb", ["output-45-1", "output-40-2"])
        self.run_("climb", 0, 50, 40)
        self.target("fresh", score="[1, 5]")
        self.ledger_record("fresh", [1, 2])
        choices = fy.rank([("climb", .9, 400), ("fresh", .9, 400)], self.farm, self.ledger, now=T0)
        fy.prepare(choices, self.farm, now=T0)
        self.assertEqual((climb / "base.c").read_text(), "output-40-2\n")
        self.assertEqual((climb / "base.prev.c").read_text(), "base\n")
        self.assertEqual(json.loads((climb / "permute.json").read_text())["focus_regions"], 0)
        fy.prepare(choices, self.farm, now=T0)   # nothing new to climb from: no second reseed
        self.assertEqual((climb / "base.prev.c").read_text(), "base\n")
        self.assertFalse((self.farm / "fresh").exists())
        self.assertEqual(len(list((self.farm / "archive").iterdir())), 1)
        # the refresh restarts the target: it ranks as new, whatever ran before
        self.assertEqual(self.rank([("fresh", .9, 400)], days=1), [("fresh", "new")])

    def test_functions_without_a_candidate_stay_out(self):
        src = self.farm.parent / "src"
        src.mkdir()
        (src / "a.c").write_text("void in_src(void) {}\nvoid caller(void) { only_called(); }\n"
                                 "#if 0\n#endif\nextern void declared(int a);\n")
        self.ledger_record("in_ledger", [1, 2])
        self.run_("only_called", 0, None, None, setup_failed=True)
        self.log.append("  setup: error: 'only_called' is not defined in candidate.o")
        (self.farm / "queue-lsw1-permute-farm.log").write_text("\n".join(["start x"] + self.log) + "\n")
        cands = [(n, .9, 400) for n in ("in_src", "in_ledger", "nowhere", "only_called", "declared")]
        seeded = fy.seeds(src, self.ledger)
        ranked = fy.rank(cands, self.farm, self.ledger, now=T0 + 30 * 86400, seeded=seeded)
        self.assertEqual(sorted(c.name for c in ranked), ["in_ledger", "in_src"])
        self.assertTrue(fy.history(self.farm)["only_called"].runs[-1].undefined)
        # The seedless ones are the farm_seed.py list; a failed draft rests REST_DAYS.
        def seedless(days):
            return sorted(c.name for c in fy.rank(cands, self.farm, self.ledger, now=T0 + days * 86400,
                                                  seeded=seeded, include_seedless=True) if c.tier == "seedless")
        self.assertEqual(seedless(30), ["declared", "nowhere", "only_called"])
        fy.event(self.farm, "redraft", "nowhere", int(T0 + 30 * 86400))
        self.assertEqual(seedless(31), ["declared", "only_called"])
        self.assertEqual(seedless(38), ["declared", "nowhere", "only_called"])

    def test_a_drafted_seed_ranks_new_from_its_recovered_closeness(self):
        d = self.target("drafted")
        meta = json.loads((d / "permute.json").read_text())
        (d / "permute.json").write_text(json.dumps({**meta, "recovered_ratio": 0.99}))
        self.run_("drafted", -2, None, None, setup_failed=True)
        fy.event(self.farm, "refresh", "drafted", int(T0 - 86400))
        [c] = fy.rank([("drafted", .5, 400)], self.farm, self.ledger, now=T0,
                      seeded=fy.Seeds({"drafted"}, set()))
        self.assertEqual((c.tier, c.why), ("new", "~1 wrong insns, 400 B"))


if __name__ == "__main__":
    unittest.main()
