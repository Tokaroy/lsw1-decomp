#!/usr/bin/env python3
"""Compact reading of one function from `objdiff-cli diff --format json`.

One-shot objdiff JSON describes the whole unit. This keeps the mismatching
instruction ranges, a kind for each difference (opcode, register, immediate,
branch, relocation, symbol, insert, delete) and the first differing block.
It is shorter than `score_fn.py --diff`. It is not an acceptance check:
`verify_fn.py --strict-symbols` still decides a match, because an objdiff
percent can pass while that verifier fails.

`objdiff-cli` is optional. `load_diff` returns an error string when the
binary is missing or the diff fails, and the caller shows `score_fn.py --diff`.
"""

from __future__ import annotations

import json
import os
import re
import subprocess
from dataclasses import dataclass
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
MAX_RANGES = 8
_KIND_ORDER = ("opcode", "register", "immediate", "branch", "relocation", "symbol", "insert", "delete")
_REG = re.compile(r"^(?:r\d{1,2}|f\d{1,2}|cr\d|qr\d|lr|ctr|xer)$")
_WS = re.compile(r"\s+")
_HEX = re.compile(r"-?0x[0-9a-fA-F]+")


class CompactError(Exception):
    """The JSON parsed, but it has no usable diff for this symbol."""


@dataclass(frozen=True)
class DiffRange:
    start: int
    end: int
    kind: str
    target_first: str
    target_last: str
    mine_first: str
    mine_last: str


@dataclass(frozen=True)
class Summary:
    symbol: str
    match_percent: float | None
    instruction_rows: int
    mismatch_rows: int
    ranges: tuple[DiffRange, ...]
    first_row: int | None
    first_kind: str | None
    first_target: str
    first_mine: str
    block_start: int | None
    block_end: int | None
    block_mismatches: int


def cli_path() -> Path | None:
    """Project objdiff-cli, or OBJDIFF_CLI when that file is executable."""
    env = os.environ.get("OBJDIFF_CLI")
    candidates = [Path(env)] if env else []
    candidates.append(ROOT / "build" / "tools" / "objdiff-cli")
    for path in candidates:
        if path.is_file() and os.access(path, os.X_OK):
            return path
    return None


def load_diff(target: Path, base: Path, timeout: float = 60.0) -> tuple[dict | None, str | None]:
    """Run `objdiff-cli diff --format json`. `(payload, None)` or `(None, reason)`.

    `-1` is the retail object (JSON `left`) and `-2` is the candidate (JSON `right`).
    The CLI writes every symbol in the unit; `summarize` keeps one.
    """
    cli = cli_path()
    if cli is None:
        return None, "objdiff-cli not found (build/tools/objdiff-cli)"
    try:
        proc = subprocess.run(
            [str(cli), "-L", "error", "--no-color", "diff",
             "-1", str(target), "-2", str(base), "--format", "json", "-o", "-"],
            capture_output=True, timeout=timeout)
    except (OSError, subprocess.TimeoutExpired) as exc:
        return None, f"objdiff-cli failed ({exc})"
    if proc.returncode != 0:
        tail = proc.stderr.decode(errors="replace").strip().splitlines()
        detail = tail[-1] if tail else f"exit {proc.returncode}"
        return None, f"objdiff-cli failed ({detail})"
    try:
        payload = json.loads(proc.stdout)
    except json.JSONDecodeError as exc:
        return None, f"objdiff-cli returned invalid JSON ({exc})"
    if not isinstance(payload, dict):
        return None, "objdiff-cli JSON was not an object"
    return payload, None


def summarize(payload: dict, symbol: str, mine_name: str | None = None) -> Summary:
    """One symbol from an objdiff diff object. `mine_name` is the candidate's symbol."""
    mine_name = mine_name or symbol
    left_obj = payload.get("left") or {}
    right_obj = payload.get("right") or {}
    left_symbols = left_obj.get("symbols") or []
    right_symbols = right_obj.get("symbols") or []
    left = _find_symbol(left_symbols, symbol)
    if left is None:
        raise CompactError(f"objdiff JSON has no symbol {symbol!r}")
    right = None
    paired = left.get("target_symbol")
    if isinstance(paired, int) and 0 <= paired < len(right_symbols):
        right = right_symbols[paired]
    if right is None or (mine_name != symbol and right.get("name") not in (None, mine_name, symbol)):
        right = _find_symbol(right_symbols, mine_name)
    if right is None:
        raise CompactError(f"objdiff JSON did not pair {symbol!r} with {mine_name!r}")
    left_rows = left.get("instructions") or []
    right_rows = right.get("instructions") or []
    count = max(len(left_rows), len(right_rows))
    kinds: list[str | None] = []
    target_text: list[str] = []
    mine_text: list[str] = []
    target_addr: list[int | None] = []
    target_mnem: list[str] = []
    branch_dests: set[int] = set()
    for i in range(count):
        lrow = left_rows[i] if i < len(left_rows) else {}
        rrow = right_rows[i] if i < len(right_rows) else {}
        lins = lrow.get("instruction") or None
        rins = rrow.get("instruction") or None
        kinds.append(_classify(lrow, rrow, left_symbols, right_symbols))
        target_text.append(_formatted(lins))
        mine_text.append(_formatted(rins))
        addr = _addr(lins)
        target_addr.append(addr)
        mnem = _mnemonic(lins)
        target_mnem.append(mnem)
        dest = _addr_field(lins, "branch_dest") if lins else None
        if dest is not None:
            branch_dests.add(dest)
    ranges = _ranges(kinds, target_text, mine_text)
    first = next((i for i, kind in enumerate(kinds) if kind), None)
    block_start = block_end = None
    block_mismatches = 0
    if first is not None:
        block_start, block_end = _block_bounds(first, target_addr, target_mnem, branch_dests)
        block_mismatches = sum(1 for i in range(block_start, block_end + 1) if kinds[i])
    percent = left.get("match_percent")
    if percent is None:
        percent = right.get("match_percent")
    return Summary(
        symbol=symbol,
        match_percent=float(percent) if isinstance(percent, (int, float)) else None,
        instruction_rows=count,
        mismatch_rows=sum(1 for kind in kinds if kind),
        ranges=tuple(ranges),
        first_row=first,
        first_kind=kinds[first] if first is not None else None,
        first_target=target_text[first] if first is not None else "",
        first_mine=mine_text[first] if first is not None else "",
        block_start=block_start,
        block_end=block_end,
        block_mismatches=block_mismatches,
    )


def format_summary(summary: Summary, max_ranges: int = MAX_RANGES) -> str:
    """Short text a matching child can read instead of the TARGET/MINE listing."""
    if summary.match_percent is None:
        percent = "n/a"
    else:
        percent = f"{summary.match_percent:.3f}%"
    lines = [
        f"compact: {summary.symbol}  objdiff {percent}  "
        f"{summary.mismatch_rows} mismatch rows, {len(summary.ranges)} ranges",
    ]
    if summary.first_row is None:
        lines.append("objdiff first: none")
    else:
        lines.append(
            f"objdiff first: #{summary.first_row} {summary.first_kind}  "
            f"target: {summary.first_target or '-'}  mine: {summary.first_mine or '-'}")
    if summary.block_start is not None and summary.block_end is not None:
        lines.append(
            f"first block: #{summary.block_start}-#{summary.block_end}  "
            f"{summary.block_mismatches} mismatches")
    shown = summary.ranges[:max_ranges]
    lines.extend(_format_range(item) for item in shown)
    extra = len(summary.ranges) - len(shown)
    if extra:
        lines.append(f"... {extra} more ranges")
    lines.append("note: acceptance is verify_fn.py --strict-symbols; an objdiff percent is not a match")
    return "\n".join(lines)


def instruction_text(cell: str) -> str:
    """Normalize one disassembly cell so objdiff and the verifier listing compare.

    Blank cells stay blank. Hex immediates use decimal. A branch displacement is
    `target` on both sides, because objdiff prints an address and the verifier
    prints `loc_`.
    """
    text = cell.strip()
    if not text or text == "-":
        return ""
    text = _WS.sub(" ", text.replace(",", " ")).lower()
    parts = text.split()
    if parts and parts[0].startswith("b"):
        kept = [parts[0]]
        for part in parts[1:]:
            token = part.split("(")[0]
            if token.startswith("loc_") or token.startswith("0x") or token.lstrip("-").isdigit():
                kept.append("target")
                if "(" in part:
                    kept[-1] = "target" + part[part.index("("):]
            else:
                kept.append(part)
        return " ".join(kept)
    return _HEX.sub(lambda match: str(int(match.group(0), 16)), text)


def same_first_mismatch(diff_target: str, diff_mine: str, compact_target: str, compact_mine: str) -> bool:
    """True when both columns of the first mismatch name the same instructions."""
    return (instruction_text(diff_target), instruction_text(diff_mine)) == (
        instruction_text(compact_target), instruction_text(compact_mine))


def _find_symbol(symbols: list, name: str) -> dict | None:
    found = [sym for sym in symbols if sym.get("name") == name and sym.get("instructions")]
    if found:
        return found[0]
    for sym in symbols:
        if sym.get("name") == name:
            return sym
    return None


def _formatted(ins: dict | None) -> str:
    if not ins:
        return ""
    return str(ins.get("formatted") or "")


def _mnemonic(ins: dict | None) -> str:
    if not ins:
        return ""
    for part in ins.get("parts") or []:
        opcode = part.get("opcode")
        if opcode and opcode.get("mnemonic"):
            return str(opcode["mnemonic"])
    formatted = _formatted(ins)
    return formatted.split(" ", 1)[0] if formatted else ""


def _addr(ins: dict | None) -> int | None:
    return _addr_field(ins, "address") if ins else None


def _addr_field(ins: dict | None, key: str) -> int | None:
    if not ins or ins.get(key) is None:
        return None
    try:
        return int(ins[key])
    except (TypeError, ValueError):
        return None


def _args(ins: dict | None) -> list:
    if not ins:
        return []
    return [part["arg"] for part in ins.get("parts") or [] if "arg" in part]


def _reloc_sig(ins: dict | None, symbols: list) -> tuple | None:
    if not ins:
        return None
    reloc = ins.get("relocation")
    if not isinstance(reloc, dict):
        return None
    index = reloc.get("target_symbol")
    name = None
    if isinstance(index, int) and 0 <= index < len(symbols):
        name = symbols[index].get("name")
    return (reloc.get("type_name") or reloc.get("type"), name, reloc.get("addend"))


def _classify(left: dict, right: dict, left_symbols: list, right_symbols: list) -> str | None:
    left_ins = left.get("instruction")
    right_ins = right.get("instruction")
    left_kind = left.get("diff_kind") or "DIFF_NONE"
    right_kind = right.get("diff_kind") or "DIFF_NONE"
    if left_kind == "DIFF_NONE" and right_kind == "DIFF_NONE":
        return None
    if left_ins and not right_ins:
        return "delete"
    if right_ins and not left_ins:
        return "insert"
    found: list[str] = []
    if _mnemonic(left_ins) != _mnemonic(right_ins):
        found.append("opcode")
    left_args, right_args = _args(left_ins), _args(right_ins)
    left_marks, right_marks = left.get("arg_diff") or [], right.get("arg_diff") or []
    flagged = any(isinstance(mark, dict) and "diff_index" in mark for mark in left_marks + right_marks)
    count = max(len(left_args), len(right_args))
    for i in range(count):
        arg_l = left_args[i] if i < len(left_args) else {}
        arg_r = right_args[i] if i < len(right_args) else {}
        marked = (
            (i < len(left_marks) and isinstance(left_marks[i], dict) and "diff_index" in left_marks[i])
            or (i < len(right_marks) and isinstance(right_marks[i], dict) and "diff_index" in right_marks[i])
        )
        if arg_l == arg_r:
            continue
        if flagged and not marked:
            continue
        found.extend(_arg_kind(arg_l, arg_r, left_ins, right_ins, left_symbols, right_symbols))
    if not found:
        if _addr_field(left_ins, "branch_dest") != _addr_field(right_ins, "branch_dest"):
            found.append("branch")
        elif _reloc_sig(left_ins, left_symbols) != _reloc_sig(right_ins, right_symbols):
            sig_l = _reloc_sig(left_ins, left_symbols)
            sig_r = _reloc_sig(right_ins, right_symbols)
            if sig_l and sig_r and sig_l[0] == sig_r[0] and sig_l[1] != sig_r[1]:
                found.append("symbol")
            else:
                found.append("relocation")
        else:
            found.append("immediate")
    return "+".join(kind for kind in _KIND_ORDER if kind in found)


def _arg_kind(left_arg: dict, right_arg: dict, left_ins, right_ins, left_symbols, right_symbols) -> list[str]:
    if left_arg.get("reloc") or right_arg.get("reloc"):
        sig_l = _reloc_sig(left_ins, left_symbols)
        sig_r = _reloc_sig(right_ins, right_symbols)
        if sig_l and sig_r and sig_l[0] == sig_r[0] and sig_l[1] != sig_r[1]:
            return ["symbol"]
        return ["relocation"]
    opaque_l, opaque_r = left_arg.get("opaque"), right_arg.get("opaque")
    if opaque_l is not None or opaque_r is not None:
        if _REG.match(str(opaque_l or "")) or _REG.match(str(opaque_r or "")):
            return ["register"]
    if "branch_dest" in left_arg or "branch_dest" in right_arg:
        return ["branch"]
    return ["immediate"]


def _is_terminator(mnemonic: str) -> bool:
    """A branch that does not fall through. Calls (`bl`, `bctrl`) stay in the block."""
    if not mnemonic.startswith("b"):
        return False
    if mnemonic in {"bl", "bla"} or mnemonic.endswith("l"):
        return False
    return True


def _block_bounds(index: int, addresses: list[int | None], mnemonics: list[str], dests: set[int]) -> tuple[int, int]:
    starts = [0]
    for i in range(1, len(addresses)):
        previous = mnemonics[i - 1]
        addr = addresses[i]
        if _is_terminator(previous) or (addr is not None and addr in dests):
            starts.append(i)
    start = max(s for s in starts if s <= index)
    later = [s for s in starts if s > index]
    end = (later[0] - 1) if later else len(addresses) - 1
    return start, end


def _ranges(kinds: list[str | None], target: list[str], mine: list[str]) -> list[DiffRange]:
    ranges: list[DiffRange] = []
    i = 0
    while i < len(kinds):
        kind = kinds[i]
        if not kind:
            i += 1
            continue
        end = i
        while end + 1 < len(kinds) and kinds[end + 1] == kind:
            end += 1
        ranges.append(DiffRange(i, end, kind, target[i], target[end], mine[i], mine[end]))
        i = end + 1
    return ranges


def _format_range(item: DiffRange) -> str:
    target = item.target_first or "-"
    mine = item.mine_first or "-"
    if item.end != item.start:
        if item.target_last and item.target_last != item.target_first:
            target = f"{item.target_first or '-'} .. {item.target_last}"
        if item.mine_last and item.mine_last != item.mine_first:
            mine = f"{item.mine_first or '-'} .. {item.mine_last}"
        span = f"#{item.start}-#{item.end}"
    else:
        span = f"#{item.start}"
    return f"{span} {item.kind}  target: {target}  mine: {mine}"
