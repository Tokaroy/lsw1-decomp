#!/usr/bin/env python3
"""Draft farm seeds for seedless targets: functions no candidate defines.

    python3 tools/farm_seed.py NAME --farm DIR               # one target
    python3 tools/farm_seed.py --all --farm DIR --limit 8    # plan.py's seedless list, in order

For each target, reuse the shared sweep draft or run a fresh m2c sweep draft with its repairs,
splice it into the unit source, set the farm directory up in a scratch copy and keep it only
when the preprocessed base scores at --min-ratio (default plan.RETRY_RATIO) or closer. A strict
match is published as output-0-1 for the permuter-wins lane. Every attempt logs `redraft NAME
TS` to the farm's yield.log, so a failed draft rests REST_DAYS before the next try.
"""
import argparse
import json
import sys
import tempfile
import time
from pathlib import Path

import farm_yield
import permute_setup as ps
import shared_work
import sweep


def near(row: dict, minimum: float) -> bool:
    return (row.get("verdict") in ("MATCH", "MISMATCH") and bool(row.get("target"))
            and row["exact"] / row["target"] >= minimum)


def draft(name: str, unit: str, size: int, minimum: float) -> tuple[str, str]:
    source = ps.vf.source_for_unit(unit)
    if source is None or source.suffix != ".c":
        raise ValueError(f"{unit} has no C source")
    rel = str(source.relative_to(ps.ROOT))
    saved = shared_work.shared_work() / "sweep" / name / "sweep_draft.c"
    if saved.is_file():
        row, body = sweep.score_draft(name, rel, saved.read_text())
        if near(row, minimum):
            return body, "shared sweep draft"
    row = sweep.sweep_one(dict(name=name, source=rel, unit=unit, size=size))
    if not near(row, minimum):
        raise ValueError(f"new sweep draft {row['verdict']} {row.get('exact')}/{row.get('target')}")
    return (sweep.OUT / name / "sweep_draft.c").read_text(), "new sweep draft"


def recover(name: str, farm: Path, minimum: float) -> str:
    entry = ps.vf.SymbolTable().function(name)
    unit = ps.vf.lookup_unit(entry.addr)
    dest = farm / name
    if dest.is_dir():
        runs = farm_yield.history(farm).get(name, farm_yield.History()).runs
        if not runs or not runs[-1].setup_failed or farm_yield.best_output(dest):
            raise ValueError("existing setup has not failed or already has output")
    with tempfile.TemporaryDirectory(dir=farm, prefix=".redraft-") as tmp:
        tmp = Path(tmp)
        # This command runs in its own process. Keep sweep scratch out of ongoing sweeps.
        sweep.OUT = tmp / "sweep"
        sweep._CONTEXTS.clear()   # cached context paths point into the last target's scratch
        body, origin = draft(name, unit, entry.size, minimum)
        candidate = tmp / "seed.c"
        candidate.write_text(body)
        stage = tmp / name
        meta = ps.setup(name, stage, None, None, shared_work.ledger_dir(), False, candidate)
        rep = ps.base_score(stage)
        if not near(dict(verdict=rep.get("verdict"), exact=rep.get("exact_insns"),
                         target=rep.get("target_insns")), minimum):
            raise ValueError(f"preprocessed base {rep.get('verdict')} {rep.get('exact_insns')}/{rep.get('target_insns')}")
        meta.update(base_source=origin, recovered_ratio=rep["exact_insns"] / rep["target_insns"])
        (stage / "permute.json").write_text(json.dumps(meta, indent=2) + "\n")
        candidate.rename(stage / "seed.c")
        (stage / "settings.toml").write_text(ps.settings_toml(name, dest.resolve()))
        if rep["verdict"] == "MATCH":
            # A strict sweep match needs no random search. Publish it for the port lane.
            win = stage / "output-0-1"
            win.mkdir()
            (win / "source.c").write_bytes((stage / "base.c").read_bytes())
            (win / "score.txt").write_text("0\n")
        if dest.exists():
            farm_yield.archive_directory(dest, time.time())
        stage.rename(dest)
    farm_yield.event(farm, "refresh", name, int(time.time()))
    return f"{origin}, {rep['verdict']} {rep['exact_insns']}/{rep['target_insns']}"


def attempt(name: str, farm: Path, minimum: float) -> bool:
    """recover() with a result line and a redraft event either way."""
    try:
        print(f"{name}: {recover(name, farm, minimum)}", flush=True)
        ok = True
    except (OSError, ValueError, KeyError, ps.vf.ToolError) as exc:
        print(f"{name}: no seed: {str(exc).strip().splitlines()[-1] if str(exc).strip() else type(exc).__name__}",
              flush=True)
        ok = False
    farm_yield.event(farm, "redraft", name, int(time.time()))
    return ok


def main(argv=None):
    import plan
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("name", nargs="?")
    parser.add_argument("--all", action="store_true", help="plan.py's seedless farm targets")
    parser.add_argument("--limit", type=int, default=8, help="with --all, at most this many (default 8)")
    parser.add_argument("--farm", required=True, type=Path)
    parser.add_argument("--min-ratio", type=float, default=plan.RETRY_RATIO)
    args = parser.parse_args(argv)
    if bool(args.name) == args.all:
        parser.error("give NAME or --all")
    names = plan.farm_seedless(farm=args.farm)[:args.limit] if args.all else [args.name]
    ok = sum(attempt(n, args.farm, args.min_ratio) for n in names)
    print(f"farm_seed: {ok} of {len(names)} seeded")
    return 0 if args.all or ok else 1


if __name__ == "__main__":
    sys.exit(main())
