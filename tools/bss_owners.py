#!/usr/bin/env python3
"""Which split unit owns each retail .bss symbol, as contiguous runs (data lane, docs/strategy.md).

    python3 tools/bss_owners.py                 # region totals and the top single-owner units
    python3 tools/bss_owners.py --runs          # every run: range, bytes, symbols, referencing units
    python3 tools/bss_owners.py --unit auto/nusound3/ngc/NGCSound

A symbol's owners are the units whose retail assembly (build/GL5E4F/asm) names it in an
`@ha`, `@l` or `@sda21` operand. Consecutive symbols with the same owner set form a run. The
ldscript gathers `*(.bss) *(COMMON)` in link order, so a run below the SDK's first `.bss`
split is per-object `.bss` (a candidate split range for its single owner) and a run from
the COMMON start up is uninitialised globals. References are evidence, not proof: a TU
that is two split units, or a symbol reached only through a pointer, shows up as several
or no owners.
"""
from __future__ import annotations

import argparse
import collections
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SYMBOL = re.compile(r"^(\S+) = \.bss:0x([0-9A-Fa-f]+); // .*?size:0x([0-9A-Fa-f]+)", re.M)
OPERAND = re.compile(r"\b([A-Za-z_]\w*)(?:\+0x[0-9a-fA-F]+)?@(?:ha|l|sda21)\b")

# Retail layout (config/GL5E4F/ldscript.ld and splits.txt): game .bss, then the SDK's, then COMMON.
SDK_BSS_START = 0x802F34C0
COMMON_START = 0x8030FE80


def parse_symbols(text: str) -> dict[str, tuple[int, int]]:
    """symbols.txt text -> {name: (address, size)} for its .bss symbols."""
    return {m[1]: (int(m[2], 16), int(m[3], 16)) for m in SYMBOL.finditer(text)}


def owners(symbols: dict[str, tuple[int, int]], asm: dict[str, str]) -> dict[str, frozenset[str]]:
    """{symbol: units whose assembly names it}; asm maps unit -> assembly text."""
    refs: dict[str, set[str]] = collections.defaultdict(set)
    for unit, text in asm.items():
        for m in OPERAND.finditer(text):
            if m[1] in symbols:
                refs[m[1]].add(unit)
    return {name: frozenset(refs.get(name, ())) for name in symbols}


def region(address: int) -> str:
    if address >= COMMON_START:
        return "common"
    return "sdk" if address >= SDK_BSS_START else "game"


def runs(symbols: dict[str, tuple[int, int]], owned: dict[str, frozenset[str]]) -> list[dict]:
    """Address-ordered runs of consecutive symbols with one owner set, never crossing a region."""
    out: list[dict] = []
    for address, size, name in sorted((a, s, n) for n, (a, s) in symbols.items()):
        key = (owned[name], region(address))
        if out and (out[-1]["owners"], out[-1]["region"]) == key:
            out[-1]["end"] = address + size
            out[-1]["bytes"] += size
            out[-1]["symbols"].append(name)
        else:
            out.append({"start": address, "end": address + size, "bytes": size,
                        "symbols": [name], "owners": key[0], "region": key[1]})
    return out


def summary(rs: list[dict]) -> dict[tuple[str, str], int]:
    """Bytes per (region, none/one/many owners)."""
    tot: collections.Counter = collections.Counter()
    for r in rs:
        kind = "none" if not r["owners"] else "one" if len(r["owners"]) == 1 else "many"
        tot[(r["region"], kind)] += r["bytes"]
    return dict(tot)


def load_asm(asm_dir: Path) -> dict[str, str]:
    return {str(p.relative_to(asm_dir).with_suffix("")): p.read_text(errors="replace")
            for p in sorted(asm_dir.rglob("*.s"))}


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--version", default="GL5E4F")
    ap.add_argument("--runs", action="store_true", help="print every run")
    ap.add_argument("--unit", help="print the runs this unit references")
    ap.add_argument("--top", type=int, default=15)
    args = ap.parse_args(argv)
    asm_dir = ROOT / "build" / args.version / "asm"
    if not asm_dir.is_dir():
        print(f"{asm_dir} missing: run tools/build-quiet first", file=sys.stderr)
        return 1
    symbols = parse_symbols((ROOT / "config" / args.version / "symbols.txt").read_text())
    rs = runs(symbols, owners(symbols, load_asm(asm_dir)))

    def show(r: dict) -> None:
        who = "|".join(sorted(r["owners"])) or "-"
        print(f"{r['start']:#x}..{r['end']:#x} {r['bytes']:>9,} n={len(r['symbols']):<4} {r['region']:6} {who}")

    if args.runs or args.unit:
        for r in rs:
            if not args.unit or args.unit in r["owners"]:
                show(r)
        return 0
    for (reg, kind), b in sorted(summary(rs).items()):
        print(f"{reg:6} {kind:4} {b:>10,} B")
    single: collections.Counter = collections.Counter()
    count: collections.Counter = collections.Counter()
    for r in rs:
        if r["region"] == "game" and len(r["owners"]) == 1:
            (u,) = r["owners"]
            single[u] += r["bytes"]
            count[u] += 1
    print(f"game .bss with one owner: {len(single)} units")
    for u, b in single.most_common(args.top):
        print(f"  {u:45} {b:>9,} B  runs={count[u]}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
