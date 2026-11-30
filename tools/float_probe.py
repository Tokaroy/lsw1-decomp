"""One full-unit retry for scalar float-pool loads seen in retail assembly."""
from __future__ import annotations

import re
import struct
from pathlib import Path

import ls1_task_pack
import score_fn
from sweep_repairs import literals
from variant_search import VariantError, find_function

LOAD = re.compile(r"\blfs\s+f\d+,\s*(lbl_[0-9A-Fa-f]+)@l\(")
NON_CODE = re.compile(r"""//[^\n]*|/\*[\s\S]*?\*/|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'""")


def code_only(text: str) -> str:
    return NON_CODE.sub(lambda match: " " * len(match[0]), text)


def candidate(text: str, name: str, asm: str, unit_asm: str) -> tuple[str, dict[str, str]]:
    """Rewrite only the named function; other functions can still need the extern."""
    fn = find_function(text, name)
    loaded = set(LOAD.findall(asm))
    declared = set(literals.EXTERN.findall(code_only(fn.before)))
    body = code_only(fn.body)
    changes = {}
    for match in literals.FLOAT_OBJ.finditer(unit_asm):
        address, label, value = match.groups()
        if label not in loaded or label not in declared:
            continue
        token = rf"\b{label}\b"
        uses = list(re.finditer(token, body))
        scalar = list(re.finditer(rf"{token}\s*\[\s*0\s*\]", body))
        if not uses or len(uses) != len(scalar) or re.search(rf"&\s*(?:\(\s*)*{token}", body):
            continue
        try:
            bits = literals.f32_bits(float(value))
        except ValueError:
            continue
        if bits and literals.confirm_pool("f32", bits, int(address, 16)):
            literal = literals.c_literal(struct.unpack(">f", bits)[0])
            if literal is not None:
                changes[label] = literal
    edits = []
    for label, literal in changes.items():
        for match in re.finditer(rf"\b{label}\s*\[\s*0\s*\]", body):
            edits.append((match.start(), match.end(), f"({literal})"))
    rewritten = fn.body
    for start, end, replacement in sorted(edits, reverse=True):
        rewritten = rewritten[:start] + replacement + rewritten[end:]
    return fn.before + fn.head + rewritten + fn.tail, changes


def prepare(name: str, source: Path, body: Path | None) -> tuple[str | None, dict[str, str], str | None]:
    """Return a candidate and evidence, or a reason to leave the seed alone."""
    symbol = ls1_task_pack.resolve_target(name)
    asm, path = ls1_task_pack.locate_asm(symbol[1], symbol[2], name) if symbol else (None, None)
    if not asm:
        return None, {}, "target assembly is missing; refresh the build and task pack"
    text = source.read_text()
    if body:
        text = score_fn.splice_body(text, name, body.read_text())
    try:
        rewritten, evidence = candidate(text, name, asm, path.read_text())
    except VariantError as exc:
        return None, {}, str(exc)
    if not evidence:
        return None, {}, "no confirmed scalar float load; use the strict difference and task pack"
    return rewritten, evidence, None
