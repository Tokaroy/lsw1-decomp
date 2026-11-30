#!/usr/bin/env python3
"""Rank the permuter farm's candidates by likely yield and prepare their directories.

`plan.py --farm-backlog` calls this; it is not normally run by hand. Evidence comes from the
farm's own queue logs (`queue*.log` under the farm directory: launch/finish/skip lines from
tools/permute_long.sh), its directories and the shared hillclimb ledger. Tiers, best first:

    fresh     the ledger now holds a better candidate than the farm directory was set up
              from: the old directory moves to archive/ and the queue sets it up again
    climbing  the last run lowered the best score: the best output becomes base.c (the
              old base is kept as base.prev.c), so the next run climbs from there
    new       never farmed: by estimated wrong instructions in powers of two (1, 2-3,
              4-7, ...), smallest first within each (small functions compile faster, so the
              permuter tries more per minute and the stall gate judges them sooner)
    flat      one run since the last change found nothing (it ran out its time or the
              stall gate stopped it): lowest best score first
    resting   left out: FLAT_LIMIT flat runs in a row, or the last setup failed, and the
              last attempt is under REST_DAYS old
    seedless  no candidate defines the function (no scored ledger snapshot, and neither the
              built unit object nor its C source defines it): left out of the queue;
              tools/farm_seed.py drafts one from the sweep before the farm starts, and a
              failed draft rests REST_DAYS

Events (refresh, reseed, redraft, suggest, suggest-install) go to `yield.log` in the farm
directory. A refresh, a suggest-install, or a suggest round that kept a candidate
restarts the flat count. `suggest` lines are model-suggestion rounds from
tools/farm_suggest.py (the unattended farm never writes them).
"""

from __future__ import annotations

import ast
import hashlib
import json
import shutil
import re
import time
from dataclasses import dataclass, field
from pathlib import Path

TIERS = ("fresh", "climbing", "new", "flat")
FLAT_LIMIT = 2      # flat runs in a row before a target rests
REST_DAYS = 7       # how long a resting target sits out
EVENTS = "yield.log"


@dataclass
class Run:
    started: float
    base: int | None = None
    best: int | None = None
    setup_failed: bool = False
    undefined: bool = False     # setup failed because the candidate does not define the function

    @property
    def improved(self) -> bool:
        return self.best is not None and self.base is not None and self.best < self.base


@dataclass
class History:
    runs: list[Run] = field(default_factory=list)
    refreshed: float = 0.0
    drafted: float = 0.0
    suggestions: list[dict] = field(default_factory=list)


def _int(text: str) -> int | None:
    return int(text) if text.isdigit() else None


def _stamp(text: str) -> float:
    try:
        return time.mktime(time.strptime(text[:19], "%Y-%m-%dT%H:%M:%S"))
    except ValueError:
        return 0.0


def history(farm: Path) -> dict[str, History]:
    """Per-target runs from every queue log in the farm, oldest first, and the last refresh."""
    out: dict[str, History] = {}
    pending: dict[str, Run] = {}
    for log in sorted(farm.glob("queue*.log")):
        last = None
        for line in log.read_text(errors="replace").splitlines():
            if line.startswith("  setup:") and last is not None and "is not defined in candidate.o" in line:
                last.undefined = True
                continue
            parts = line.split()
            if len(parts) < 2:
                continue
            kind, name = parts[0], parts[1]
            if kind == "launch" and len(parts) >= 3:
                pending[name] = Run(_stamp(parts[2]))
            elif kind in ("finish", "skip") and name in pending:
                run = pending.pop(name)
                fields = dict(p.split("=", 1) for p in parts[2:] if "=" in p)
                run.base, run.best = _int(fields.get("base", "")), _int(fields.get("best", ""))
                run.setup_failed = kind == "skip" and "setup-failed" in parts[2:]
                out.setdefault(name, History()).runs.append(run)
                last = run if run.setup_failed else None
    events = farm / EVENTS
    if events.is_file():
        for line in events.read_text().splitlines():
            parts = line.split()
            if len(parts) < 3:
                continue
            kind, name, when = parts[0], parts[1], parts[2]
            if kind not in ("refresh", "redraft", "suggest", "suggest-install"):
                continue
            h = out.setdefault(name, History())
            try:
                stamp = float(when)
            except ValueError:
                continue
            if kind == "redraft":
                h.drafted = max(h.drafted, stamp)
                continue
            if kind == "refresh":
                h.refreshed = max(h.refreshed, stamp)
                continue
            fields = dict(p.split("=", 1) for p in parts[3:] if "=" in p)
            if kind == "suggest-install":
                h.refreshed = max(h.refreshed, stamp)
                continue
            kept = _int(fields.get("kept", "")) or 0
            h.suggestions.append({"when": stamp, "kept": kept,
                                  "best": _int(fields.get("best", "")), "seed": _int(fields.get("seed", "")),
                                  "installed": fields.get("installed") == "1",
                                  "round": _int(fields.get("round", "")),
                                  "error": fields.get("error")})
            # A kept candidate is a new base, including one held until prepare while a job runs.
            if fields.get("installed") == "1" or kept > 0:
                h.refreshed = max(h.refreshed, stamp)
    return out


def ledger_key(meta: dict) -> str:
    identity = {"function": meta["name"], "unit": meta["unit"], "compiled_symbol": meta.get("compiled_symbol")}
    return hashlib.sha256(json.dumps(identity, sort_keys=True).encode()).hexdigest()[:20]


def _score(text: str):
    try:
        return ast.literal_eval(text)
    except (ValueError, SyntaxError):
        return None


def ledger_improved(directory: Path, ledger: Path) -> bool:
    """Whether the ledger's best snapshot scores better than the one this directory came from."""
    try:
        meta = json.loads((directory / "permute.json").read_text())
    except (OSError, ValueError):
        return False
    source = meta.get("base_source", "")
    if "(score " not in source:
        return False   # set up from the unit source; a ledger record would be newer evidence
    used = _score(source.rsplit("(score ", 1)[1].rstrip(")"))
    best = None
    for path in (ledger / ledger_key(meta)).glob("[0-9]*.json"):
        try:
            rec = json.loads(path.read_text())
        except (OSError, ValueError):
            continue
        if rec.get("score") is not None and rec.get("sources") and (best is None or rec["score"] < best):
            best = rec["score"]
    try:
        return used is not None and best is not None and best < used
    except TypeError:
        return False


@dataclass
class Seeds:
    """Targets with a scored snapshot or a definition in the compiled unit sources."""
    ledger_names: set[str]
    source_names: set[str]

    def recorded(self, name: str) -> bool:
        return name in self.ledger_names

    def __call__(self, name: str) -> bool:
        return name in self.ledger_names or name in self.source_names


def seeds(src: Path, ledger: Path, objects: Path | None = None) -> Seeds:
    from verify_fn import Elf
    recorded = set()
    for path in ledger.glob("*/[0-9]*.json"):
        try:
            rec = json.loads(path.read_text())
        except (OSError, ValueError):
            continue
        if rec.get("score") is not None and rec.get("sources") and rec.get("function"):
            recorded.add(rec["function"])
    defined = set()
    for path in src.rglob("*.c"):
        obj = objects / path.relative_to(src).with_suffix(".o") if objects else None
        if obj and obj.is_file():
            defined.update(sym.name for sym in Elf(obj).function_symbols())
        else:
            # A checkout without built objects can still plan from C definitions.
            defined.update(re.findall(r"^[A-Za-z_][^\n;{}()=]*?\b(\w+)\s*\([^;{}]*\)\s*\{",
                                      path.read_text(errors="replace"), re.M))
    return Seeds(recorded, defined)


def best_output(directory: Path) -> tuple[int, Path] | None:
    best = None
    for out in directory.glob("output-*"):
        score = _int(out.name.split("-")[1]) if out.name.count("-") >= 2 else None
        if score is not None and (out / "source.c").is_file() and (best is None or score < best[0]):
            best = (score, out)
    return best


@dataclass
class Choice:
    name: str
    tier: str
    why: str
    key: tuple


def classify(name: str, ratio: float, size: int, farm: Path, ledger: Path, hist: dict[str, History],
             now: float | None = None, seeded: Seeds | None = None) -> Choice | None:
    """The tier for one candidate, or None while it rests or has no candidate."""
    now = time.time() if now is None else now
    d, h = farm / name, hist.get(name, History())
    runs = [r for r in h.runs if r.started >= h.refreshed]
    if d.is_dir() and ledger_improved(d, ledger):
        return Choice(name, "fresh", "ledger has a better candidate", (ratio * -1, size))
    last = runs[-1] if runs else None
    failed = last and last.setup_failed and best_output(d) is None
    wrong = (1 - ratio) * size / 4
    key = (max(round(wrong), 1).bit_length(), size)
    if seeded is not None and (not d.is_dir() or failed) and not seeded(name):
        if h.drafted and now - h.drafted < REST_DAYS * 86400:
            return None
        return Choice(name, "seedless", "needs a compiling draft", (h.drafted, *key))
    if failed and last.undefined and seeded is not None and seeded(name):
        return Choice(name, "fresh", "candidate now available after undefined symbol", (-ratio, size))
    if not runs:
        meta = d / "permute.json"
        if meta.is_file():
            ratio = json.loads(meta.read_text()).get("recovered_ratio", ratio)
            wrong = (1 - ratio) * size / 4
            key = (max(round(wrong), 1).bit_length(), size)
        if not d.is_dir() or h.refreshed:
            return Choice(name, "new", f"~{wrong:.0f} wrong insns, {size} B", key)
    rested = last is None or now - last.started >= REST_DAYS * 86400
    if last and last.setup_failed:
        return Choice(name, "flat", "setup failed, retrying after rest", (1 << 30, size)) if rested else None
    if last and last.improved:
        return Choice(name, "climbing", f"{last.base} -> {last.best}", (last.best, size))
    flat = 0
    for r in reversed(runs):
        if r.improved:
            break
        flat += 1
    if flat >= FLAT_LIMIT and not rested:
        return None
    best = last.best if last and last.best is not None else (last.base if last else None)
    return Choice(name, "flat", f"{flat} flat run(s)", (best if best is not None else 1 << 29, size))


def rank(candidates: list[tuple[str, float, int]], farm: Path, ledger: Path,
         now: float | None = None, seeded: Seeds | None = None,
         include_seedless: bool = False) -> list[Choice]:
    """candidates: (name, closeness ratio, size in bytes). Returns the ones not resting and not
    seedless, best first; seeded None treats every function as having a candidate."""
    hist = history(farm) if farm.is_dir() else {}
    chosen = [c for c in (classify(n, r, s, farm, ledger, hist, now, seeded) for n, r, s in candidates) if c]
    tiers = (*TIERS, "seedless") if include_seedless else TIERS
    return sorted((c for c in chosen if c.tier in tiers), key=lambda c: (tiers.index(c.tier), c.key, c.name))


def _install_pending_suggestion(farm: Path, directory: Path, now: float) -> None:
    """Install a base that farm_suggest held back while this target was running.

    The model command stays out of the farm. This only copies a source the suggestion
    tool already scored and left under NAME/suggest/bases/.
    """
    try:
        meta = json.loads((directory / "permute.json").read_text())
    except (OSError, ValueError):
        return
    if not any(not item.get("used") for item in meta.get("suggest_pending") or []):
        return
    import farm_suggest
    farm_suggest.install_pending(directory, now)


def event(farm: Path, *words) -> None:
    with (farm / EVENTS).open("a") as f:
        f.write(" ".join(str(w) for w in words) + "\n")


def archive_directory(d: Path, now: float) -> None:
    dest = d.parent / "archive" / f"{d.name}-{int(now)}-{time.time_ns()}"
    dest.parent.mkdir(parents=True, exist_ok=True)
    d.rename(dest)


def prepare(choices: list[Choice], farm: Path, now: float | None = None) -> None:
    """Archive fresh targets' directories (the queue sets them up again from the ledger) and
    make climbing targets' best output their new base."""
    now = time.time() if now is None else now
    for c in choices:
        d = farm / c.name
        if c.tier == "fresh" and d.is_dir():
            archive_directory(d, now)
            event(farm, "refresh", c.name, int(now))
        elif c.tier == "climbing" and d.is_dir():
            best = best_output(d)
            meta_path = d / "permute.json"
            try:
                meta = json.loads(meta_path.read_text())
            except (OSError, ValueError):
                meta = None
            if best is not None and meta is not None and meta.get("reseeded_from") != best[1].name:
                shutil.copyfile(d / "base.c", d / "base.prev.c")
                shutil.copyfile(best[1] / "source.c", d / "base.c")
                (d / "base_plain.c").unlink(missing_ok=True)   # the output has no PERM focus macros
                meta.update(focus_regions=0, reseeded_from=best[1].name)
                meta_path.write_text(json.dumps(meta, indent=2) + "\n")
                event(farm, "reseed", c.name, int(now), best[0])
        if d.is_dir():
            _install_pending_suggestion(farm, d, now)
