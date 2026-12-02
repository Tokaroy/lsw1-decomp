#!/usr/bin/env python3
"""Count strict-only functions: TU boundary check, retail-order definitions and the gate.

A strict-only function (strict verify passes, objdiff below 100%) is counted once its
unit's literals sit at the retail `.rodata` offsets. The steps, in the order that has paid
best (docs/strict_only_promotion.md):

    python3 tools/rodata_promote.py boundaries [--json]
        Ranged units whose `.rodata` start is not a TU start. A ProDG TU's `.rodata` is
        8-aligned and, when it includes VuMath.h, opens with the header copy. A start 4 mod 8
        with a copy 0x4C before it is one copy late (gcutscn); a start 4 mod 8 with the
        first copy inside the range means the head belongs to the previous TU (nuportal_gen,
        whose head is Nuanimbuffer.c's tail). Proposals are leads: apply them only with the
        gate below.

    python3 tools/rodata_promote.py order UNIT [--inline FN ...] [--write]
        Rewrite the unit's definitions in retail `.text` order. Placeholder and comment chunks
        stay attached to the definition after them. `--inline` marks functions `inline` so
        ProDG GCC defers them (strings at the definition, code and float pool at the end of
        file, output in prototype order) and lists the ordering rules they break.

    python3 tools/rodata_promote.py gate UNIT --base OLD_REPORT [--markdown]
        After `bash build.sh`: the whole DOL is byte-identical, no function's objdiff score
        fell against OLD_REPORT, every source function of UNIT strict-verifies, and the newly
        counted functions with their bytes. `--markdown` prints the PR evidence block. Exit
        status 1 on any failed gate.
"""
from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import rodata_anchors as ra  # noqa: E402
import rodata_layout as rl  # noqa: E402

HEADER_COPY = 0x4C  # "../nu2api.legogc/numath/ngc/VuMath.h" + "VuMtxInitRot NOT fully implemented!"


# --------------------------------------------------------------------------- boundaries

def boundary_issues(units: list[tuple[str, tuple[int, int] | None]], data: bytes, base: int) -> list[dict]:
    """Units whose `.rodata` start retail bytes place elsewhere. `units` is in link order."""
    def headers(lo, hi):
        return [a for a, _ in ra._strings(data, base, lo, hi, rl.HEADER_RE)]

    def paths(lo, hi):
        return [p for _, p in ra._strings(data, base, lo, hi, rl.PATH_RE)]

    ranged = [(u, r) for u, r in units if r]
    rows = []
    for i, (unit, (start, end)) in enumerate(ranged):
        if start % 8 == 0:
            continue
        prev = ranged[i - 1] if i else None
        row = {"unit": unit, "rodata": [start, end], "previous": prev[0] if prev else None}
        before = headers(start - HEADER_COPY - 8, start)
        inside = headers(start, end)
        if before and start - before[-1] <= HEADER_COPY + 4:
            row.update(kind="one header copy late", proposed_start=before[-1],
                       evidence=f"VuMath.h copy at 0x{before[-1]:08X}, 0x{start - before[-1]:X} "
                                f"before the 4-mod-8 start")
        elif inside:
            row.update(kind="head belongs to the previous TU", proposed_start=inside[0],
                       evidence=f"no VuMath.h copy at the 4-mod-8 start; first copy at 0x{inside[0]:08X}")
            if prev:
                row["previous_paths"] = paths(*prev[1])
        else:
            row.update(kind="start not 8-aligned", proposed_start=None,
                       evidence="no VuMath.h copy nearby; check the previous unit's tail by hand")
        rows.append(row)
    return rows


def boundary_rows() -> list[dict]:
    """boundary_issues() over splits.txt and the retail DOL."""
    import dol_compare
    units = ra.unit_order()
    ranges = [r for _, r in units if r]
    lo, hi = min(r[0] for r in ranges) - 0x100, max(r[1] for r in ranges)
    data = dol_compare.parse_dol(ra.DOL_PATH.read_bytes()).read(lo, hi - lo)
    return boundary_issues(units, data, lo)


def head_functions(unit: str, cut: int) -> list[str]:
    """Functions of UNIT whose `.rodata` references all fall before CUT (absolute)."""
    import verify_fn as vf
    target = rl.BUILD / "obj" / f"{unit}.o"
    if not target.is_file():
        return []
    start = rl.split_ranges(unit)[".rodata"][0]
    refs, _ = rl.object_refs(target, start, rl._symbol_sections())
    order = [s.name for s in sorted(vf.Elf(target).function_symbols(), key=lambda s: s.value)]
    late = next((n for n in order if any(a >= cut for a, _ in refs.get(n, []))), None)
    return order[:order.index(late)] if late else order


def _print_boundaries(rows: list[dict]) -> None:
    if not rows:
        print("every ranged unit starts 8-aligned")
        return
    for r in rows:
        prop = f"0x{r['proposed_start']:08X}" if r["proposed_start"] else "-"
        stake = r.get("strict_only_bytes", 0)
        print(f"{stake:7,}  {r['unit']:40} 0x{r['rodata'][0]:08X} -> {prop}  {r['kind']}")
        print(f"           {r['evidence']}")
        if r.get("head_functions"):
            print(f"    head functions (move to {r['previous']}; one without .rodata references "
                  f"may sit on either side): {' '.join(r['head_functions'])}")
        if r.get("previous_paths"):
            print(f"    __FILE__ strings in {r['previous']}: {', '.join(r['previous_paths'])}")


# --------------------------------------------------------------------------- order

def split_chunks(src: str) -> list[str]:
    """Top-level chunks: each ends at a depth-0 line ending in `;` or `}`, a directive or a blank."""
    chunks, cur, depth = [], [], 0
    for line in src.split("\n"):
        cur.append(line)
        code = re.sub(r"//.*|\"(?:\\.|[^\"\\])*\"|'(?:\\.|[^'\\])*'", "", line)
        depth += code.count("{") - code.count("}")
        st = line.strip()
        if depth == 0 and (st.endswith(";") or st.endswith("}") or st.startswith("#") or st == ""):
            chunks.append("\n".join(cur))
            cur = []
    if cur:
        chunks.append("\n".join(cur))
    return chunks


def definition_name(chunk: str) -> str | None:
    body = re.sub(r"/\*.*?\*/", "", chunk, flags=re.S).strip()
    if not body.endswith("}") or "{" not in body:
        return None
    head = body[:body.index("{")]
    if re.match(r"\s*(typedef|struct|union|enum)\b", head) or "=" in head:
        return None
    m = re.search(r"(\w+)\s*\([^()]*(\([^()]*\)[^()]*)*\)\s*$", head.strip())
    return m.group(1) if m else None


def reorder(src: str, order: list[str], inline: set[str] = frozenset()) -> tuple[str, list[str]]:
    """SRC with the definitions named in ORDER in that order; returns (text, names moved).

    Chunks between definitions (placeholders, comments, file-scope strings) travel with the
    definition after them; the run before the first definition stays in place. Definitions
    not in ORDER (static inline helpers) stay attached like any other chunk.
    """
    chunks = split_chunks(src)
    names = [n if (n := definition_name(c)) in order else None for c in chunks]
    if not any(names):
        return src, []
    first = next(i for i, n in enumerate(names) if n)
    k = first
    while k > 0 and not names[k - 1] and (chunks[k - 1].strip() == ""
                                          or chunks[k - 1].lstrip().startswith(("static const", "/*"))):
        k -= 1
    groups, seq, pend = {}, [], []
    for c, n in zip(chunks[k:], names[k:]):
        pend.append(c)
        if n:
            groups[n] = pend
            seq.append(n)
            pend = []
    wanted = [n for n in order if n in groups]
    out = list(chunks[:k])
    for n in wanted:
        g = groups[n]
        if n in inline and not re.match(r"\s*(/\*.*?\*/\s*)?inline\b", g[-1], re.S):
            g = g[:-1] + [re.sub(r"^(\s*(?:/\*.*?\*/\s*)?)", lambda m: m.group(1) + "inline ",
                                 g[-1].lstrip("\n"), count=1, flags=re.S)]
        out += g
    out += pend
    return "\n".join(out), [n for a, n in zip(seq, wanted) if a != n]


def inline_problems(src: str, inline: set[str]) -> list[str]:
    """Deferred-inline rules SRC breaks: a caller defined after the callee, prototype order."""
    chunks = split_chunks(src)
    defs = [(definition_name(c), c) for c in chunks]
    pos = {n: i for i, (n, _) in enumerate(defs) if n}
    out = []
    for i, (name, body) in enumerate(defs):
        if not name:
            continue
        inner = body[body.index("{"):]
        for callee in inline:
            if callee != name and callee in pos and pos[callee] < i and re.search(rf"\b{callee}\s*\(", inner):
                out.append(f"{name} calls deferred {callee} but is defined after it: GCC inlines the call")
    proto = [m[1] for m in re.finditer(r"^[^\n#{}]*?\b(\w+)\s*\([^;{]*\)\s*;", src, re.M) if m[1] in inline]
    seen = list(dict.fromkeys(proto))
    retail = [n for n, _ in defs if n in inline]
    if seen and seen != [n for n in retail if n in seen]:
        out.append("deferred functions are output in first-declaration order: declare their "
                   "prototypes in retail .text order")
    return out


def retail_order(unit: str) -> list[str]:
    import verify_fn as vf
    target = rl.BUILD / "obj" / f"{unit}.o"
    return [s.name for s in sorted(vf.Elf(target).function_symbols(), key=lambda s: s.value)]


def source_path(unit: str) -> Path:
    for ext in (".c", ".cpp"):
        p = rl.ROOT / "src" / f"{unit}{ext}"
        if p.is_file():
            return p
    raise SystemExit(f"error: no source for {unit}")


# --------------------------------------------------------------------------- gate

def newly_counted(old: dict, new: dict) -> list[tuple[str, int]]:
    def scores(report):
        return {f["name"]: (f.get("fuzzy_match_percent", 0.0), int(f.get("size", 0)))
                for u in report.get("units", []) for f in u.get("functions", [])}
    a, b = scores(old), scores(new)
    return sorted((n, size) for n, (pct, size) in b.items()
                  if pct >= 100.0 and a.get(n, (0.0, 0))[0] < 100.0)


def matched_code(report: dict) -> int:
    return int(report.get("measures", {}).get("matched_code", 0))


def dol_identical() -> tuple[bool, str]:
    built = rl.BUILD / "main.dol"
    if not built.is_file():
        return False, "no build/GL5E4F/main.dol; run bash build.sh"
    out = subprocess.run([sys.executable, str(rl.ROOT / "tools" / "dol_compare.py"), str(built),
                          str(ra.DOL_PATH), "--linked-units"], capture_output=True, text=True).stdout
    line = next((ln for ln in out.splitlines() if ln.startswith("whole image:")), "whole image: ?")
    return line.startswith("whole image: 0 differing"), line


def strict_results(unit: str, names: list[str]) -> dict[str, str]:
    out = {}
    for n in names:
        p = subprocess.run([sys.executable, str(rl.ROOT / "tools" / "verify_fn.py"), "--quiet",
                            "--strict-symbols", "--unit", unit, n], capture_output=True, text=True)
        lines = (p.stdout + p.stderr).splitlines()
        line = next((ln for ln in lines if ln.startswith("RESULT:")), None)
        if line is None:
            err = next((ln for ln in lines if ln.lower().startswith("error")), f"exit {p.returncode}")
            if "stale" in err or "not built" in err:
                raise SystemExit(f"{err}\nrun bash build.sh before the gate")
            line = "RESULT: " + err
        out[n] = line.removeprefix("RESULT: ").strip()
    return out


def gate(unit: str, base: Path, markdown: bool) -> int:
    old, new = json.loads(base.read_text()), json.loads(rl.REPORT.read_text())
    ok_dol, dol_line = dol_identical()
    fell = ra.regress(old, new)
    src = source_path(unit).read_text()
    names = [n for n in retail_order(unit) if n in {definition_name(c) for c in split_chunks(src)}]
    strict = strict_results(unit, names)
    bad = {n: r for n, r in strict.items() if r != "MATCH"}
    gained = newly_counted(old, new)
    before, after = matched_code(old), matched_code(new)
    layout = rl.unit_layout(unit)
    aligned = sum(1 for f in layout.get("functions", []) if f["aligned"])
    total = len(layout.get("functions", []))
    order_ok = layout.get("text_order", {}).get("same")
    ok = ok_dol and not fell and not bad
    if markdown:
        print("## Matching evidence")
        print(f"- `bash build.sh`: {dol_line}.")
        print(f"- `rodata_anchors.py regress` against `{base.name}`: {len(fell)} functions fell.")
        print(f"- `verify_fn.py --quiet --strict-symbols --unit {unit}`: "
              + (f"MATCH for all {len(names)} source functions." if not bad else
                 f"{len(bad)} of {len(names)} not MATCH: " + ", ".join(f"`{n}` ({r})" for n, r in bad.items())))
        print(f"- Newly at 100% ({len(gained)} functions, {sum(s for _, s in gained):,} B): "
              + ", ".join(f"`{n}`" for n, _ in gained) + ".")
        print(f"- Matched code {before:,} → {after:,} B ({after - before:+,}).")
        print(f"- `rodata_layout.py diff {unit}`: {aligned}/{total} functions with literals at retail "
              f"offsets; text order {'matches retail' if order_ok else 'differs from retail'}.")
    else:
        print(f"dol      {'ok ' if ok_dol else 'BAD'} {dol_line}")
        print(f"regress  {'ok ' if not fell else 'BAD'} {len(fell)} fell")
        for u, f, a, b in fell:
            print(f"           {u} {f}: {a:.2f} -> {b:.2f}")
        print(f"strict   {'ok ' if not bad else 'BAD'} {len(names) - len(bad)}/{len(names)} MATCH")
        for n, r in bad.items():
            print(f"           {n}: {r}")
        print(f"counted  +{len(gained)} functions, {sum(s for _, s in gained):+,} B; matched code "
              f"{before:,} -> {after:,} ({after - before:+,})")
        for n, s in gained:
            print(f"           {n} {s}")
        print(f"layout   {aligned}/{total} at retail offsets; text order "
              f"{'ok' if order_ok else 'differs'}")
    return 0 if ok else 1


# --------------------------------------------------------------------------- main

def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("boundaries", help="units whose .rodata start retail places elsewhere")
    p.add_argument("--json", action="store_true")
    p = sub.add_parser("order", help="rewrite definitions in retail .text order")
    p.add_argument("unit")
    p.add_argument("--inline", nargs="*", default=[], help="functions retail defers (mark inline)")
    p.add_argument("--write", action="store_true")
    p = sub.add_parser("gate", help="DOL, regress, strict verify and counted bytes after a build")
    p.add_argument("unit")
    p.add_argument("--base", type=Path, required=True, help="report.json saved before the change")
    p.add_argument("--markdown", action="store_true")
    args = ap.parse_args(argv)

    if args.cmd == "boundaries":
        rows = boundary_rows()
        stakes = {u["unit"]: u["bytes"] for u in rl.group(rl.gap_rows())} if rl.REPORT.is_file() else {}
        for r in rows:
            r["strict_only_bytes"] = stakes.get(r["unit"], 0)
        rows.sort(key=lambda r: -r["strict_only_bytes"])
        for r in rows:
            if r["kind"] == "head belongs to the previous TU":
                r["head_functions"] = head_functions(r["unit"], r["proposed_start"])
        if args.json:
            print(json.dumps(rows, indent=2))
        else:
            _print_boundaries(rows)
        return 0
    if args.cmd == "order":
        path = source_path(args.unit)
        src = path.read_text()
        text, moved = reorder(src, retail_order(args.unit), set(args.inline))
        problems = inline_problems(text, set(args.inline)) if args.inline else []
        print(f"{len(moved)} definitions out of retail .text order" if moved else "definitions already in retail .text order")
        for p in problems:
            print(f"  inline: {p}")
        if args.write and text != src:
            path.write_text(text)
            print(f"wrote {path.relative_to(rl.ROOT)}")
        return 0
    return gate(args.unit, args.base, args.markdown)


if __name__ == "__main__":
    sys.exit(main())
