#!/usr/bin/env python3
"""List functions that strictly match but score below 100% in the objdiff report.

objdiff reads a float or string literal reloc that targets a section symbol (`.rodata+0x4`)
differently from the retail `lbl_` symbol, so a function the strict verifier accepts can sit at
99.9% and not count in `matched_functions`. This tool re-checks every report function between
`--min-percent` and 100% with `verify_fn.py --strict-symbols` against the current build and
reports the ones that pass. Run `bash build.sh` first; the objects are not rebuilt here.

    python3 tools/strict_gap.py
    python3 tools/strict_gap.py --json

The result is an addition to the objdiff figures, never a replacement: the report and
`matching_progress.py` keep their definition of matched. It does not touch splits or the oracle.
"""
from __future__ import annotations

import argparse
import contextlib
import io
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import verify_fn as vf  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
REPORT = ROOT / "build" / "GL5E4F" / "report.json"


def candidates(report: dict, min_percent: float) -> list[dict]:
    out = []
    for unit in report.get("units", []):
        for fn in unit.get("functions", []):
            pct = fn.get("fuzzy_match_percent")
            if pct is not None and min_percent <= pct < 100:
                out.append({"name": fn["name"], "unit": unit["name"], "size": int(fn.get("size", 0)),
                            "percent": pct})
    return sorted(out, key=lambda r: (r["unit"], r["name"]))


def rodata_note(report: dict) -> str | None:
    """Why a strict match can still sit under 100% in objdiff, or None when this report
    does not show a `.rodata` section reloc."""
    texts: list[str] = []
    for item in report.get("mappings") or []:
        if isinstance(item, (list, tuple)) and item:
            texts.append(str(item[0]))
        elif isinstance(item, str):
            texts.append(item)
    for diff in report.get("differences") or []:
        if diff.get("kind") == "reloc" and diff.get("detail"):
            texts.append(str(diff["detail"]))
    hits = [text for text in texts if ".rodata" in text]
    if not hits:
        return None
    return ("literal reloc targets .rodata+N rather than the retail lbl_ symbol; "
            f"objdiff stays under 100% until the pool matches ({hits[0]})")


def inspect(name: str) -> tuple[bool, str | None]:
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf), contextlib.redirect_stderr(io.StringIO()):
        code = vf.main([name, "--strict-symbols", "--json", "--allow-stale", "--quiet"])
    note = None
    try:
        note = rodata_note(json.loads(buf.getvalue()))
    except ValueError:
        pass
    return code == 0, note


def strict_match(name: str) -> bool:
    return inspect(name)[0]


CACHE_NAME = "strict_verified.json"


def report_key(report_path: Path) -> str:
    st = report_path.stat()
    return f"{st.st_mtime_ns}:{st.st_size}"


def verified(report_path: Path = REPORT, report: dict | None = None, min_percent: float = 90.0,
             check=None) -> set[str]:
    """Names of sub-100% report functions that pass the strict verifier, cached beside the
    report (`strict_verified.json`) until the next build rewrites it. The first call after a
    build checks every candidate (about 10 s); later calls read the cache.

    The default check also stores a `.rodata` reloc note per passing name on `verified.notes`.
    A caller-supplied check leaves that empty and does not change the cache format."""
    own = check is None
    notes: dict[str, str] = {}

    def default(name: str) -> bool:
        ok, note = inspect(name)
        if note:
            notes[name] = note
        return ok

    run = default if own else check
    report = report if report is not None else json.loads(report_path.read_text())
    key = report_key(report_path)
    cache_path = report_path.parent / CACHE_NAME
    checked: dict[str, bool] = {}
    cached_notes: dict[str, str] = {}
    try:
        cached = json.loads(cache_path.read_text())
        if cached.get("report") == key:
            checked = cached.get("checked", {})
            cached_notes = dict(cached.get("notes") or {})
    except (OSError, ValueError):
        pass
    names = [r["name"] for r in candidates(report, min_percent)]
    missing = [n for n in names if n not in checked]
    if missing:
        checked.update({n: run(n) for n in missing})
        if own:
            cached_notes.update(notes)
        payload: dict = {"report": key, "checked": checked}
        if own:
            payload["notes"] = cached_notes
        try:
            cache_path.write_text(json.dumps(payload, indent=1))
        except OSError:
            pass
    verified.notes = {n: cached_notes[n] for n in names if checked.get(n) and cached_notes.get(n)} if own else {}
    return {n for n in names if checked.get(n)}


verified.notes = {}


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--min-percent", type=float, default=90.0, help="lowest objdiff percent to re-check")
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args(argv)
    if not REPORT.is_file():
        print("error: no build/GL5E4F/report.json; run bash build.sh", file=sys.stderr)
        return 2
    report = json.loads(REPORT.read_text())
    rows = candidates(report, args.min_percent)
    ok = verified(REPORT, report, args.min_percent)
    passed = [dict(r) for r in rows if r["name"] in ok]
    for row in passed:
        note = verified.notes.get(row["name"])
        if note:
            row["rodata"] = note
    total = {"functions": len(passed), "bytes": sum(r["size"] for r in passed), "checked": len(rows)}
    if args.json:
        print(json.dumps({"strict_only": passed, **total}, indent=2))
        return 0
    for r in passed:
        note = f"  {r['rodata']}" if r.get("rodata") else ""
        print(f"{r['name']:<40}{r['size']:>#8x}  {r['percent']:.2f}%  {r['unit']}{note}")
    measures = report.get("measures", {})
    mf, mc = int(measures.get("matched_functions", 0)), int(float(measures.get("matched_code", 0)))
    print(f"\n{total['functions']} of {total['checked']} sub-100% functions pass the strict verifier "
          f"({total['bytes']:,} bytes).")
    print(f"objdiff matched: {mf:,} functions, {mc:,} bytes; with these: {mf + total['functions']:,} "
          f"functions, {mc + total['bytes']:,} bytes.")
    if passed:
        print("rodata: a strict match stays under 100% in objdiff when a literal reloc targets "
              "`.rodata+N` instead of the retail `lbl_` symbol. "
              "python3 tools/rodata_layout.py diff UNIT")
    return 0


if __name__ == "__main__":
    sys.exit(main())
