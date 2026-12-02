#!/usr/bin/env python3
"""Rank units with strict-only functions by the `.rodata` evidence retail already holds.

A strict-only function (strict verify passes, objdiff below 100%) counts once its unit owns
a `.rodata` range whose literals sit at retail offsets. This tool looks at every unit that
`rodata_layout.py gap` lists and reports, from retail relocations and bytes only:

    own span     first..last `.rodata` address that only this unit's code reaches
    bounds       the previous unit's last reference and the next unit's first (link order)
    header copy  a `VuMath.h` path string between the bounds; each including TU emits one
                 copy at the start of its `.rodata`, so it marks a TU start
    __FILE__     a `.c`/`.cpp` path string inside the own span (the unit's own path)

For a unit without a range it proposes one: from the header copy (else the first own
reference) to the end of the last own reference, provided no other unit's reference falls
inside. For a unit with a range it reports own references that fall outside it, which is
evidence that a boundary is wrong. Units are ranked by the strict-only bytes at stake.

    python3 tools/rodata_anchors.py [--json]       # ranked anchors and proposals
    python3 tools/rodata_anchors.py regress OLD NEW  # functions whose objdiff score fell

A proposal is a lead, not a change: apply it in `splits.txt` only when the anchor is
retail evidence, the relinked DOL is byte-identical and no function's score falls
(`regress` with the report saved before the change). Run `bash build.sh` first.
"""
from __future__ import annotations

import argparse
import bisect
import json
import re
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import rodata_layout as rl  # noqa: E402

DOL_PATH = rl.ROOT / "orig" / "GL5E4F" / "sys" / "main.dol"
SDK_PREFIX = "dolphin/"


class Symbols:
    """`.rodata` symbol extents from symbols.txt; an address's item ends where its symbol does."""

    def __init__(self, text: str):
        rows = []
        for line in text.splitlines():
            m = re.match(r"^\S+ = \.rodata:0x([0-9A-Fa-f]+);.*?size:0x([0-9A-Fa-f]+)", line)
            if m:
                rows.append((int(m[1], 16), int(m[2], 16)))
        rows.sort()
        self.starts = [a for a, _ in rows]
        self.rows = rows

    def end_of(self, addr: int) -> int:
        i = bisect.bisect_right(self.starts, addr) - 1
        if i >= 0:
            a, size = self.rows[i]
            if a <= addr < a + size:
                return a + size
        return addr + 4


def _strings(data: bytes, base: int, lo: int, hi: int, pattern: re.Pattern) -> list[tuple[int, str]]:
    out, off = [], max(lo - base, 0)
    end = min(hi - base, len(data))
    while off < end:
        n = rl._string_at(data, off)
        if n >= 8 and pattern.match(data[off:off + n]):
            out.append((base + off, data[off:off + n].decode()))
            off += (n + 4) & ~3
        else:
            off += 4
    return out


def analyse(units: list[tuple[str, tuple[int, int] | None]], reached: dict[int, set[str]],
            symbols: Symbols, data: bytes, base: int, stakes: dict[str, int]) -> list[dict]:
    """Anchors for every unit in `stakes`. `units` is (name, .rodata range or None) in .text order."""
    own: dict[str, list[int]] = defaultdict(list)
    shared: dict[str, list[int]] = defaultdict(list)
    for addr, us in reached.items():
        for u in us:
            (own if len(us) == 1 else shared)[u].append(addr)
    spans = {u: (min(a), max(symbols.end_of(x) for x in a)) for u, a in own.items() if a}
    order = [u for u, _ in units]
    rows = []
    for i, (unit, rng) in enumerate(units):
        if unit not in stakes:
            continue
        row = {"unit": unit, "bytes": stakes[unit], "range": list(rng) if rng else None}
        span = spans.get(unit)
        if span is None:
            row["status"] = "no own .rodata references"
            rows.append(row)
            continue
        prev_end = max((spans[u][1] for u in order[:i] if u in spans and spans[u][1] <= span[0]),
                       default=span[0])
        next_start = min((spans[u][0] for u in order[i + 1:] if u in spans and spans[u][0] >= span[1]),
                         default=span[1])
        headers = _strings(data, base, prev_end, span[0], rl.HEADER_RE)
        files = _strings(data, base, span[0], span[1], rl.PATH_RE)
        stem = unit.rsplit("/", 1)[-1]
        intruders = sorted({u for a, us in reached.items() if span[0] <= a < span[1]
                            for u in us if u != unit})
        row.update(own_span=list(span), bounds=[prev_end, next_start],
                   header_copy=headers[-1][0] if headers else None,
                   file_strings=[p for _, p in files],
                   own_file=any(p.rsplit("/", 1)[-1].rsplit(".", 1)[0] == stem for _, p in files),
                   shared_refs=len(shared.get(unit, [])), intruders=intruders)
        start = headers[-1][0] if headers else span[0]
        if rng:
            outside = [a for a in own[unit] if not rng[0] <= a < rng[1]]
            row["refs_outside_range"] = len(outside)
            row["status"] = ("range misses own references" if outside else "has range: layout work")
        elif intruders:
            row["status"] = "other units reference the span"
        elif any(r and r[0] < span[1] and start < r[1] for _, r in units if r):
            row["status"] = "span overlaps an existing range"
        else:
            row["proposed"] = [start, (span[1] + 3) & ~3]
            row["status"] = "proposed"
        rows.append(row)
    return sorted(rows, key=lambda r: -r["bytes"])


def unit_order() -> list[tuple[str, tuple[int, int] | None]]:
    out = []
    for line in rl.SPLITS.read_text().splitlines():
        if line and not line[0].isspace() and line.endswith(":") and line != "Sections:":
            unit = line[:-1].rsplit(".", 1)[0]
            ranges = rl.split_ranges(unit)
            if ".text" in ranges and not unit.startswith(SDK_PREFIX):
                out.append((unit, ranges.get(".rodata"), ranges[".text"][0]))
    out.sort(key=lambda u: u[2])
    return [(u, r) for u, r, _ in out]


def regress(old: dict, new: dict) -> list[tuple[str, str, float, float]]:
    def scores(report):
        return {(u["name"], f["name"]): f.get("fuzzy_match_percent", 0.0)
                for u in report.get("units", []) for f in u.get("functions", [])}
    a, b = scores(old), scores(new)
    # A split change moves functions between units; follow a function to its new unit
    # when its name is unique in the new report, so a moved function is compared, not lost.
    by_name: dict[str, list[float]] = defaultdict(list)
    for (_, f), v in b.items():
        by_name[f].append(v)

    def after(u, f):
        if (u, f) in b:
            return b[(u, f)]
        return by_name[f][0] if len(by_name.get(f, ())) == 1 else 0.0
    return sorted((u, f, a[(u, f)], after(u, f)) for u, f in a
                  if after(u, f) < a[(u, f)] - 1e-6)


def _print(rows: list[dict]) -> None:
    hx = lambda v: f"0x{v:08X}"  # noqa: E731
    for r in rows:
        line = f"{r['bytes']:7,}  {r['unit']:40} {r['status']}"
        if "proposed" in r:
            line += f"  {hx(r['proposed'][0])}..{hx(r['proposed'][1])}"
        print(line)
        if "own_span" in r:
            ev = [f"own {hx(r['own_span'][0])}..{hx(r['own_span'][1])}",
                  f"bounds {hx(r['bounds'][0])}..{hx(r['bounds'][1])}"]
            if r["header_copy"]:
                ev.append(f"header copy {hx(r['header_copy'])}")
            if r["own_file"]:
                ev.append("own __FILE__")
            if r["shared_refs"]:
                ev.append(f"{r['shared_refs']} shared refs")
            if r["intruders"]:
                ev.append("intruders " + ",".join(r["intruders"][:3]))
            if r.get("refs_outside_range"):
                ev.append(f"{r['refs_outside_range']} refs outside range")
            print("           " + "; ".join(ev))
    total = sum(r["bytes"] for r in rows if "proposed" in r)
    print(f"\nproposals cover {total:,} strict-only bytes")


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--json", action="store_true")
    sub = ap.add_subparsers(dest="cmd")
    p = sub.add_parser("regress", help="functions whose objdiff score fell between two reports")
    p.add_argument("old", type=Path)
    p.add_argument("new", type=Path)
    args = ap.parse_args(argv)
    if args.cmd == "regress":
        fell = regress(json.loads(args.old.read_text()), json.loads(args.new.read_text()))
        for u, f, a, b in fell:
            print(f"{u} {f}: {a:.2f} -> {b:.2f}")
        print(f"{len(fell)} functions fell")
        return 1 if fell else 0
    if not rl.REPORT.is_file() or not DOL_PATH.is_file():
        print("error: needs build/GL5E4F/report.json and the retail DOL; run bash build.sh", file=sys.stderr)
        return 2
    import dol_compare
    stakes = {u["unit"]: u["bytes"] for u in rl.group(rl.gap_rows())}
    dol = rl.Dol()
    lo = min(a for a in dol.reached) if dol.reached else 0
    hi = max(dol.reached) + 4 if dol.reached else 0
    retail = dol_compare.parse_dol(DOL_PATH.read_bytes())
    data = retail.read(lo, hi - lo)  # Dol.reached holds .rodata targets only
    rows = analyse(unit_order(), dol.reached, Symbols(rl.SYMBOLS.read_text()), data, lo, stakes)
    print(json.dumps(rows, indent=2)) if args.json else _print(rows)
    return 0


if __name__ == "__main__":
    sys.exit(main())
