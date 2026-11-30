"""Bounded, model-free decision for one saved retry seed."""

from __future__ import annotations

import json
import os
import re
import shutil
import signal
import subprocess
import sys
import tempfile
import time
from pathlib import Path

DEADLINE = 8.0
ROOT = Path(__file__).resolve().parent.parent


def save(path, record):
    temporary = path.with_suffix(".tmp")
    temporary.write_text(json.dumps(record, indent=2) + "\n")
    temporary.replace(path)


def dispatch(name, source, body, launched_at, tight):
    dispatched = time.time()
    launched_at = dispatched if launched_at is None else launched_at
    if not 0 < launched_at <= dispatched:
        raise ValueError("--launched-at must be a past epoch timestamp")
    if not re.fullmatch(r"[A-Za-z_][A-Za-z0-9_.$]*", name):
        raise ValueError("invalid function name")
    parent = ROOT / "work" / "retry-triage"
    parent.mkdir(parents=True, exist_ok=True)
    run = Path(tempfile.mkdtemp(prefix=name + "-", dir=parent))
    result = run / "decision.json"
    record = {"target": name, "source": str(Path(source).resolve()),
              "body": str(Path(body).resolve()) if body else None,
              "compile_cap": 1 if tight else 3, "compiles_dispatched": 0}
    save(result, record)
    stop_at = time.monotonic() + DEADLINE - (time.time() - launched_at)
    if time.monotonic() < stop_at:
        with subprocess.Popen([sys.executable, __file__, str(run)],
                              start_new_session=True) as worker:
            try:
                status = worker.wait(timeout=max(0, stop_at - time.monotonic()))
                failure = f"Retry worker exited with status {status}." if status else None
            except subprocess.TimeoutExpired:
                try:
                    os.killpg(worker.pid, signal.SIGKILL)
                except ProcessLookupError:
                    pass
                worker.wait()
                failure = "Retry worker hit its tool deadline."
        record = json.loads(result.read_text())
        if failure and "decision" not in record:
            record.update(decision="Defer this target", reason=failure)
    else:
        record.update(decision="Defer this target", reason="Dispatch budget elapsed before scoring.")
    if record["decision"] == "Defer this target":
        record["next"] = "Use python3 tools/next_target.py and choose the next ready target."
    record.update(startup_seconds=round(dispatched - launched_at, 3),
                  dispatch_to_decision_seconds=round(time.time() - launched_at, 3),
                  deadline_seconds=DEADLINE, model_calls=0)
    save(result, record)
    print(json.dumps({"record": str(result), **record}, indent=2, ensure_ascii=False))
    return 0


def score(record, run, label, body=None, source=None):
    import score_fn
    from verify_fn import EXIT_UNVERIFIED

    obj = run / f"{label}.o"
    command = [sys.executable, str(ROOT / "tools/score_fn.py"),
               record["target"], source or record["source"], "--no-queue", "--json", "-o", str(obj)]
    if body:
        command += ["--body", body]
    if source:
        command += ["--compiler", "prodg", "-I", str(Path(record["source"]).parent)]
    if record["compiles_dispatched"] >= record["compile_cap"]:
        raise RuntimeError("retry compile budget exhausted")
    record["compiles_dispatched"] += 1
    save(run / "decision.json", record)
    completed = subprocess.run(command, capture_output=True, text=True)
    (run / f"{label}.stderr").write_text(completed.stderr)
    report = json.loads(completed.stdout) if completed.stdout else None
    if report is None:
        return None
    save(run / f"{label}.score.json", report)
    return {"verdict": report["verdict"], "score": report["score"],
            "exact": report["exact_insns"], "total": report["target_insns"],
            "first_difference": next(iter(report["differences"]), None),
            "references": report["references"] if completed.returncode == EXIT_UNVERIFIED else [],
            "codegen": score_fn.codegen_hash(obj, record["target"]),
            "strict_status": completed.returncode}


def assembly_question(record, run, park):
    import pack_asm

    name = record["target"]
    seed = record["seed"]
    fact = park.get("triage_question")
    first = seed["first_difference"]
    references = [ref["reference"] for ref in seed["references"] if ref["status"].startswith("unverified")]
    # PowerPC mulli (primary opcode 7) with a differing register names a concrete stride question.
    words = re.fullmatch(r"([0-9A-Fa-f]{8}) vs ([0-9A-Fa-f]{8})", first["detail"]) if first else None
    stride = words and all(int(word, 16) >> 26 == 7 for word in words.groups())
    if not (fact or references or stride):
        return False
    asm = pack_asm.ensure_asm(name, ROOT / "work", asm_only=True)
    if not asm.is_file():
        return False
    if fact:
        address_range = park["triage_range"]
        gate = park["triage_compile_if"]
    else:
        lines = re.findall(r"^/\* ([0-9A-Fa-f]{8}) [^\n]*?\*/[ \t]*([^\n]+)", asm.read_text(), re.M)
        if stride:
            index = first["index_t"]
            fact = "Which source value supplies the retail stride multiply, and which subsequent accesses use its result?"
            gate = ("Save the index, stride, base, and first consumption of the result. "
                    "Compile if a specific source expression can preserve the retail index or base lifetime.")
        else:
            reference = references[0]
            retail_label = reference.rsplit(" = ", 1)[-1]
            index = next((i for i, (_, insn) in enumerate(lines)
                          if re.search(rf"(?<![\w.$]){re.escape(retail_label)}(?![\w.$])", insn)), None)
            fact = f"What retail object and offset does the access to {retail_label} resolve to?"
            gate = "Save the object, offset and access width. Compile if one source expression can reproduce the reference."
        if index is None or not 0 <= index < len(lines):
            return False
        address_range = f"0x{lines[max(0, index-4)][0]}–0x{lines[min(len(lines)-1, index+8)][0]}"
    record.update(decision="Answer one question", question=fact, artifact=str(asm),
                  assembly_range=address_range, save_to=str(run / "evidence.md"), compile_if=gate)
    return True


def work(run):
    import float_probe
    import plan
    import score_fn
    import sprint_metrics
    from verify_fn import EXIT_MATCH, EXIT_UNVERIFIED

    result = run / "decision.json"
    record = json.loads(result.read_text())
    name = record["target"]
    parks = plan.load_plan().get("parked", [])
    park = next((row for row in reversed(parks) if row["function"] == name), {})
    record["park_history"] = park.get("reason")
    for key in ("source", "body"):
        if record[key]:
            saved = run / f"seed-{key}.c"
            shutil.copyfile(record[key], saved)
            record[f"saved_{key}"] = str(saved)
    record["seed"] = score(record, run, "seed", body=record.get("saved_body"))
    if Path(record["source"]).read_bytes() != Path(record["saved_source"]).read_bytes():
        record.update(seed=None, decision="Defer this target", reason="Unit source changed during seed scoring.")
        save(result, record)
        return 0
    save(result, record)
    seed = record["seed"]
    if seed is None:
        record.update(decision="Defer this target", reason="Seed scoring failed. See seed.stderr.")
    elif seed["strict_status"] == EXIT_MATCH:
        record.update(decision="Try a match", reason="Seed strictly matches. Use normal verification for acceptance.")
    elif assembly_question(record, run, park):
        pass
    elif (record["compile_cap"] > 1
          and (sprint_metrics.near_miss(seed["exact"], seed["total"])
               or seed["strict_status"] == EXIT_UNVERIFIED)
          and not score_fn.unit_mw_settings(Path(record["source"]))
          and score_fn.default_compiler(Path(record["source"])) == "prodg"):
        rewritten, evidence, reason = float_probe.prepare(
            name, Path(record["saved_source"]),
            Path(record["saved_body"]) if record["body"] else None)
        if rewritten is not None:
            candidate = run / "float-probe.c"
            candidate.write_text(rewritten)
            record.update(experiment="Replace confirmed scalar float-pool loads", literals=evidence,
                          candidate=str(candidate))
            record["candidate_score"] = score(record, run, "probe", source=str(candidate))
            if record["candidate_score"] and record["candidate_score"]["strict_status"] == EXIT_MATCH:
                reason = "Probe strictly matches. Use normal verification for acceptance."
            else:
                reason = "Compare the saved scores and extend only with new evidence and one specific experiment."
            record.update(decision="Try a match", reason=reason)
        else:
            record.update(decision="Defer this target", reason=reason)
    else:
        record.update(decision="Defer this target", reason="No supported edit or specific evidence question within this pass.")
    save(result, record)
    return 0


if __name__ == "__main__":
    sys.exit(work(Path(sys.argv[1])))
