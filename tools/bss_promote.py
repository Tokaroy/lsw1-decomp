#!/usr/bin/env python3
"""Give a game unit its retail .bss range from its single-owner runs, with rollback.

    python3 tools/bss_promote.py UNIT              # dry run: the range, symbols and definitions
    python3 tools/bss_promote.py UNIT --apply      # edit, build, prove, keep or roll back
    python3 tools/bss_promote.py --all --apply     # every single-owner game unit, largest first

The data lane (docs/strategy.md). `tools/bss_owners.py` groups retail `.bss` symbols into
runs by the units whose assembly names them. For a unit whose game-region runs all have it
as the only owner and are contiguous, this

1. adds `.bss start:.. end:..` to the unit in `splits.txt`;
2. defines every retail symbol in one block, in address order, each with
   `__attribute__((section(".bss")))`: GNU as places `.lcomm` statics after explicit
   section data, and ProDG puts objects of 8 bytes or less in `.sbss`, so naming the
   section keeps declaration order and keeps small objects in `.bss`. ProDG also emits a
   variable declared earlier in the file first, so the block replaces the first file-scope
   `extern` of its symbols (or ends the file when there is none). A symbol the source
   declares `extern T NAME[]` is defined as `T NAME[SIZE / sizeof(T)]` (global); any other
   symbol as `static u8 NAME[SIZE]`;
3. builds, then keeps the change only when `verify_unit.py --sections .bss` proves the
   layout (size, symbol offsets and sizes, linked addresses), the DOL stays identical and
   no function's objdiff score falls. Anything else restores the three files.

A unit's range is its largest block of adjacent runs that starts and ends with a run only
it names: shared or unnamed runs between its own are its too (a TU's .bss is contiguous),
and shared runs at the edges stay out as dtk gap units, since their layout fits either
neighbour. A run only another unit names ends a block. Interior labels (a memset or stride that covers several dtk symbols)
need evidence and a symbols.txt merge first; the dry run lists small symbols to check.
"""

from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import bss_owners  # noqa: E402
from draft_fn import CPP  # noqa: E402

VERSION = "GL5E4F"
SPLITS = ROOT / "config" / VERSION / "splits.txt"
SYMBOLS = ROOT / "config" / VERSION / "symbols.txt"
REPORT = ROOT / "build" / VERSION / "report.json"
ATTR = '__attribute__((section(".bss")))'
MARK = "/* .bss: retail range, address order (tools/bss_promote.py) */"


def blocks(unit: str, rs: list[dict]) -> list[list[dict]]:
    """UNIT's candidate .bss ranges: maximal stretches of adjacent game runs that begin and end
    with a run only UNIT names and hold no run that only other units name. A TU's .bss is one
    contiguous range, so a run UNIT shares, or one nobody names, between two of its own runs
    is UNIT's too."""
    out: list[list[dict]] = []
    cur: list[dict] = []
    for r in rs:
        fits = r["region"] == "game" and (unit in r["owners"] or not r["owners"])
        if not fits or (cur and cur[-1]["end"] != r["start"]):
            out.append(cur)
            cur = []
        if fits:
            cur.append(r)
    out.append(cur)
    trimmed = []
    for b in out:
        own = [i for i, r in enumerate(b) if r["owners"] == frozenset({unit})]
        if own:
            trimmed.append(b[own[0]:own[-1] + 1])
    return trimmed


def plan(unit: str, rs: list[dict], symbols: dict[str, tuple[int, int]]) -> dict:
    """UNIT's .bss range and symbols, or {"refusal": why}.

    With several candidate blocks (another unit's run sits between UNIT's runs) the block with
    the most bytes only UNIT names wins: any one block is a sound split range, since what it
    leaves out becomes dtk gap units in the same linked order."""
    mine = [r for r in rs if r["region"] == "game" and unit in r["owners"]]
    if not mine:
        return {"refusal": "no game .bss run names the unit"}
    bs = blocks(unit, rs)
    if not bs:
        return {"refusal": "every run is shared with another unit"}
    best = max(bs, key=lambda b: sum(r["bytes"] for r in b if len(r["owners"]) == 1))
    start, end = best[0]["start"], best[-1]["end"]
    names = sorted((n for r in best for n in r["symbols"]), key=lambda n: symbols[n][0])
    pos = start
    for n in names:
        if symbols[n][0] != pos:
            return {"refusal": f"{n} at 0x{symbols[n][0]:08X} leaves 0x{symbols[n][0] - pos:X} B "
                               "untiled before it"}
        pos += symbols[n][1]
    small = [n for n in names if symbols[n][1] <= 8]
    shared_in = sorted(n for r in best if len(r["owners"]) > 1 for n in r["symbols"])
    left = [(r["start"], r["end"]) for r in mine if not start <= r["start"] < end]
    return {"unit": unit, "start": start, "end": end, "symbols": [(n, *symbols[n]) for n in names],
            "shared": left, "global": shared_in, "small": small}


def add_split(text: str, unit: str, start: int, end: int) -> str:
    """splits.txt TEXT with a .bss range for UNIT after its other sections."""
    lines = text.splitlines(keepends=True)
    head = next((i for i, ln in enumerate(lines)
                 if not ln[:1].isspace() and ln.strip().rstrip(":").rsplit(".", 1)[0] == unit), None)
    if head is None:
        raise ValueError(f"{unit} has no splits.txt entry")
    i = head + 1
    while i < len(lines) and lines[i][:1].isspace() and lines[i].strip():
        if lines[i].split()[0] in (".bss", ".sbss"):
            if lines[i].split()[0] == ".bss":
                raise ValueError(f"{unit} already has a .bss range")
            break
        i += 1
    lines.insert(i, f"\t.bss        start:0x{start:08X} end:0x{end:08X}\n")
    return "".join(lines)


def extern_decl(src: str, name: str) -> re.Match | None:
    """The file-scope `extern T NAME...;` that declares NAME alone, if any."""
    return re.search(rf"^extern\s+(?P<t>[^;(=]*?)\b{re.escape(name)}\b(?P<dims>(?:\s*\[[^\]]*\])*)\s*;",
                     src, flags=re.M)


def header_externs(source: Path) -> str:
    """Reachable header declarations, with #line markers distinguishing headers from this TU."""
    cmd = [arg for arg in CPP if arg != "-P"]
    result = run(cmd + [str(source)])
    if result.returncode:
        return ""
    lines = []
    in_header = False
    for line in result.stdout.splitlines():
        if line.startswith("#"):
            marker = re.match(r'^# \d+ "([^"]+)"', line)
            in_header = bool(marker and marker[1].endswith(".h"))
        elif in_header and line.startswith("extern ") and line.endswith(";"):
            lines.append(line)
    return "\n".join(lines)


def definitions(src: str, syms: list[tuple[str, int, int]], shared: frozenset[str] = frozenset(),
                headers: str = "") -> list[str] | str:
    """One definition per symbol, or a refusal string. A SHARED symbol another unit also names
    is global even when this source never declares it."""
    out = []
    for name, _, size in syms:
        if re.search(rf"^(?!extern\b)[A-Za-z_][\w \t*]*\b{re.escape(name)}\s*(?:\[|;|=)", src, flags=re.M):
            return f"{name} is already defined in the source"
        m = extern_decl(src, name) or extern_decl(headers, name)
        if m is None:
            if re.search(rf"\b{re.escape(name)}\b", src):
                return f"{name} is used without a file-scope extern declaration"
            out.append(f"{'' if name in shared else 'static '}u8 {name}[0x{size:X}] {ATTR};")
            continue
        t, dims = m["t"].strip(), re.findall(r"\[([^\]]*)\]", m["dims"])
        if "," in t:
            return f"{name}'s declaration declares several names"
        if not dims:
            out.append(f"{t} {name} {ATTR};")
            continue
        rest = "".join(f"[{d}]" for d in dims[1:])
        first = dims[0].strip() or f"0x{size:X} / sizeof({t}{rest})"
        out.append(f"{t} {name}[{first}]{rest} {ATTR};")
    return out


def place_definitions(src: str, defs: list[str], names: list[str]) -> str:
    """SRC with DEFS in one block: where the first extern of NAMES stood (those externs go),
    else at the end. ProDG emits a variable declared earlier in the file before ones first
    seen later, so the block must not follow an extern of one of its own symbols."""
    found = [m for m in (extern_decl(src, n) for n in names) if m]
    block = MARK + "\n" + "\n".join(defs) + "\n"
    if not found:
        return src.rstrip("\n") + "\n\n" + block
    at = min(m.start() for m in found)
    for m in sorted(found, key=lambda m: -m.start()):
        end = m.end() + (src[m.end():m.end() + 1] == "\n")
        src = src[:m.start()] + src[end:]
    return src[:at] + block + src[at:]


def source_path(unit: str) -> Path | None:
    for ext in (".c", ".cpp"):
        p = ROOT / "src" / f"{unit}{ext}"
        if p.is_file():
            return p
    return None


def function_scores(report: dict) -> dict[str, float]:
    return {f["name"]: float(f.get("fuzzy_match_percent", 0.0))
            for u in report.get("units", []) for f in u.get("functions", [])}


def data_bytes(report: dict) -> int:
    return int(report.get("measures", {}).get("matched_data", 0))


def run(cmd: list[str]) -> subprocess.CompletedProcess:
    return subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)


def build() -> tuple[bool, str]:
    p = run(["tools/build-quiet"])
    return p.returncode == 0, build_error(p.stdout + p.stderr)


def build_error(out: str) -> str:
    """Why a build failed: dtk's cause, else the first compiler diagnostic, else the last line.
    OUT may name the full log (`Log: PATH`); that log is searched too."""
    log = re.search(r"Log: (\S+)", out)
    if log and Path(log[1]).is_file():
        out += "\n" + Path(log[1]).read_text(errors="replace")
    lines = [ln.strip() for ln in out.splitlines() if ln.strip()]
    for i, ln in enumerate(lines):
        if ln == "Caused by:" and i + 1 < len(lines):
            return lines[i + 1]
    diag = next((ln for ln in lines if re.search(r"\.(?:c|cpp|h):\d+: ", ln)), None)
    if diag:
        return re.sub(r"^.*?/src/", "src/", diag)
    return lines[-1] if lines else ""


def dol_identical() -> tuple[bool, str]:
    p = run([sys.executable, "tools/dol_compare.py", f"build/{VERSION}/main.dol",
             f"orig/{VERSION}/sys/main.dol", "--linked-units"])
    line = next((ln for ln in p.stdout.splitlines() if ln.startswith("whole image:")), "whole image: ?")
    return line.startswith("whole image: 0 differing"), line


def apply(p: dict) -> tuple[bool, str]:
    """Edit, build and prove P's unit; restore every file unless all checks pass."""
    unit = p["unit"]
    src_path = source_path(unit)
    if src_path is None:
        return False, "no source file"
    src = src_path.read_text()
    defs = definitions(src, p["symbols"], frozenset(p.get("global", ())), header_externs(src_path))
    if isinstance(defs, str):
        return False, defs
    before = json.loads(REPORT.read_text())
    splits = SPLITS.read_text()
    try:
        SPLITS.write_text(add_split(splits, unit, p["start"], p["end"]))
    except ValueError as exc:
        return False, str(exc)
    src_path.write_text(place_definitions(src, defs, [n for n, _, _ in p["symbols"]]))

    def restore(why: str) -> tuple[bool, str]:
        SPLITS.write_text(splits)
        src_path.write_text(src)
        build()
        return False, why

    ok, line = build()
    if not ok:
        return restore(f"build failed: {line}")
    proof = run([sys.executable, "tools/verify_unit.py", unit, "--sections", ".bss"])
    if proof.returncode:
        return restore((proof.stdout + proof.stderr).strip().splitlines()[-1])
    same, line = dol_identical()
    if not same:
        return restore(f"DOL changed: {line}")
    after = json.loads(REPORT.read_text())
    old, new = function_scores(before), function_scores(after)
    fell = sorted(n for n, pct in old.items() if new.get(n, 0.0) < pct)
    if fell:
        return restore(f"{len(fell)} function score(s) fell: {', '.join(fell[:4])}")
    gain = data_bytes(after) - data_bytes(before)
    return True, f"+{gain:,} B data"


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("units", nargs="*", help="units, as in splits.txt without the extension")
    ap.add_argument("--all", action="store_true", help="every unit with a single-owner game run")
    ap.add_argument("--apply", action="store_true", help="edit, build and prove; roll back on failure")
    args = ap.parse_args(argv)
    if not (ROOT / "build" / VERSION / "asm").is_dir() or not REPORT.is_file():
        print("build/GL5E4F missing: run tools/build-quiet first", file=sys.stderr)
        return 1
    symbols = bss_owners.parse_symbols(SYMBOLS.read_text())
    asm = bss_owners.load_asm(ROOT / "build" / VERSION / "asm")
    rs = bss_owners.runs(symbols, bss_owners.owners(symbols, asm))
    units = list(args.units)
    if args.all:
        sizes: dict[str, int] = {}
        for r in rs:
            if r["region"] == "game" and len(r["owners"]) == 1:
                (u,) = r["owners"]
                sizes[u] = sizes.get(u, 0) + r["bytes"]
        units += [u for u, _ in sorted(sizes.items(), key=lambda kv: -kv[1]) if u not in units]
    if not units:
        ap.error("name a unit or pass --all")
    kept = 0
    for unit in units:
        if not source_path(unit):
            print(f"{unit}: skip (no source unit)")
            continue
        ranges = re.search(rf"^{re.escape(unit)}\.\w+:\n((?:[ \t]+\S.*\n)+)", SPLITS.read_text(), flags=re.M)
        if ranges and re.search(r"^\s+\.bss\s", ranges[1], flags=re.M):
            print(f"{unit}: skip (already has a .bss range)")
            continue
        p = plan(unit, rs, symbols)
        if "refusal" in p:
            print(f"{unit}: refused: {p['refusal']}")
            continue
        size = p["end"] - p["start"]
        notes = []
        if p["shared"]:
            notes.append("runs left out: " + ", ".join(f"0x{a:08X}..0x{b:08X}" for a, b in p["shared"]))
        if p["small"]:
            notes.append("objects of 8 B or less (check for interior labels): " + ", ".join(p["small"][:6]))
        head = f"{unit}: .bss 0x{p['start']:08X}..0x{p['end']:08X} ({size:,} B, {len(p['symbols'])} symbols)"
        if not args.apply:
            print(head + ("; " + "; ".join(notes) if notes else ""))
            continue
        ok, why = apply(p)
        kept += ok
        print(f"{head}: {'KEPT ' + why if ok else 'rolled back: ' + why}"
              + ("; " + "; ".join(notes) if notes else ""), flush=True)
    if args.apply:
        print(f"kept {kept} of {len(units)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
