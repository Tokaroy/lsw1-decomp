"""Evidence and ordering for kickoff's unattended plan path."""
from datetime import datetime
import hashlib
import json
from pathlib import Path

import farm_yield
import plan
import shared_work


CONTEXT = ("configure.py", "tools/prodg_cc.py", "tools/verify_fn.py",
           "config/GL5E4F/symbols.txt", "config/GL5E4F/splits.txt")


def saved_seeds(root, targets, ledger, cutoff):
    """Latest usable full-unit snapshot per target, in the current compilation context."""
    context = {p: hashlib.sha256((root / p).read_bytes()).hexdigest() for p in CONTEXT}
    seeds = {}
    for path in ledger.glob("*/[0-9]*.json"):
        try:
            record = json.loads(path.read_text())
            name = record["function"]
            if name not in targets:
                continue
            row = targets[name]
            report = record["report"]
            stamp = datetime.fromisoformat(record["timestamp"]).timestamp()
            existing = seeds.get(name)
            source = record["sources"][row["source_path"]]
            command = record["command"]
            candidate = command[4:] == ["--json"] or (
                len(command) == 7 and command[4:6] == ["--json", "--body"])
            if (stamp > cutoff or (existing and stamp <= existing["stamp"])
                    or record["unit"] != row["unit"] or record.get("compiled_symbol")
                    or not candidate or Path(command[1]).name != "score_fn.py"
                    or command[2] != name
                    or record.get("score") is None or report["function"] != name
                    or record["returncode"] not in {0, 1, 3}
                    or report["verdict"] not in {"MATCH", "MISMATCH", "MATCH (unverified references)"}
                    or not 0 <= report["exact_insns"] <= report["target_insns"]
                    or report["target_insns"] <= 0
                    or report["target_insns"] * 4 != row["size"]
                    or any(record["environment"].get(p) != context[p]
                           for p in CONTEXT if p != "tools/verify_fn.py")
                    or hashlib.sha256(source["text"].encode()).hexdigest() != source["sha256"]):
                continue
            current = record["environment"].get("tools/verify_fn.py") == context["tools/verify_fn.py"]
            seeds[name] = dict(stamp=stamp, path=path, source=source,
                               exact=report["exact_insns"], total=report["target_insns"],
                               strict=current and record["returncode"] == 0 and report["verdict"] == "MATCH",
                               current=current)
        except (OSError, ValueError, KeyError, TypeError, IndexError):
            # A shared writer may still be writing the newest attempt.
            continue
    return seeds


def shortlist(state, rows, owned, excluded, seeds, farm):
    """One function order across eligible items, with plan order as a tie breaker."""
    items = list(plan.active_items(state, state["claims"]))
    active_ids = {i["id"] for i, _ in items}
    for item_id, claim in state["claims"]["items"].items():
        if claim["mine"] and item_id not in active_ids:
            item = plan.find_item(state, item_id)
            if item and not item["closed"] and not item["blocked"]:
                items.append((item, False))
    reserved = set()
    owned = set(owned)
    for item_id, claim in state["claims"]["items"].items():
        if not claim["mine"]:
            item = plan.find_item(state, item_id)
            if item:
                reserved.update(item["functions"])
                if item["whole_units"]:
                    owned.update(item["units"])
    by_name = {r["name"]: r for r in rows if r["unit"] not in owned and r["name"] not in reserved}
    ranked = []
    for order, (item, _) in enumerate(items):
        for name in item["functions"]:
            if name in excluded or name not in by_name:
                continue
            row = by_name[name]
            seed = seeds.get(name)
            win = farm_yield.best_output(farm / name) if item.get("farm") else None
            next_step = state["parked"].get(name, "").partition("next:")[2].strip()
            ratio = seed["exact"] / seed["total"] if seed else None
            if win and win[0] == 0:
                tier, next_step = 0, "Port the farm result and verify it in the configured unit"
            elif seed and seed["strict"]:
                tier, next_step = 1, "Port the saved snapshot and verify it in the configured unit"
            elif seed and (ratio >= 0.90 or (next_step and ratio >= 0.80)):
                tier = 2 if row["size"] < plan.QUICK_SIZE else 3
                next_step = next_step or "Inspect the first strict difference in the saved seed"
            else:
                tier = 4
                next_step = "Score the saved seed once" if seed else "Establish one reproducible full-unit seed"
            ranked.append(((tier, -(ratio or 0), -row["size"], order, name),
                           dict(row, item=item["id"], tier=tier, seed=seed, next_step=next_step)))
    ordered = sorted(ranked, key=lambda pair: pair[0])
    unique = {}
    for _, row in ordered:
        unique.setdefault(row["name"], row)
    return list(unique.values())


def evidence(state, rows, owned, excluded, root, cutoff, sweep=(), sweep_dir=None):
    names = {n for stage in state["stages"] for item in stage["items"] for n in item["functions"]}
    targets = {r["name"]: r for r in rows if r["name"] in names and r["name"] not in excluded}
    seeds = saved_seeds(root, targets, shared_work.ledger_dir(), cutoff)
    for scored in sweep:
        name = scored.get("name")
        target = targets.get(name)
        if not target or name in seeds:
            continue
        exact, total = scored.get("exact"), scored.get("target")
        if (scored.get("verdict") not in {"MATCH", "MISMATCH"} or not isinstance(exact, int)
                or not isinstance(total, int) or not 0 <= exact <= total or not total
                or total * 4 != target["size"] or scored.get("unit") != target["unit"]
                or scored.get("source") != target["source_path"]):
            continue
        body = sweep_dir / name / "sweep_draft.c"
        if body.is_file() and body.stat().st_mtime <= cutoff:
            seeds[name] = dict(body=body, exact=exact, total=total, current=False, strict=False)
    ranked = shortlist(state, targets.values(), owned, excluded, seeds, shared_work.farm_dir())
    questions = {p["function"]: p["triage_question"] for p in plan.load_plan().get("parked", [])
                 if p.get("triage_question")}
    for row in ranked:
        if row["name"] in questions and row["seed"] and row["tier"] >= 2:
            row.update(triage=True, next_step=questions[row["name"]])
    return ranked
