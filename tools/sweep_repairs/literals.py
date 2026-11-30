"""Literals for single `.rodata` pool labels.

ProDG emits a function's literals into a per-function `.rodata` pool, so retail has
labels such as `lbl_80190A2C` (0.5) that m2c drafts as `extern f32 lbl_X[];` and
`lbl_X[0]`, and string labels as `extern char lbl_X[];`. The extern and the literal
load the same value, but GCC orders and keeps literal constant-pool loads differently
(the `lis` order, and whether a value stays in a register across calls), so the label
form can plateau a few instructions short.

A pool is rewritten only when `rodata_layout.carve` agrees with the assembly directive
without a relocation hint. That classifier treats a printable run shorter than eight
characters as a float, so those strings stay labels. A `.double` whose bytes carve as
a string stays a label too: the directive and the bytes disagree.
"""
from __future__ import annotations

import re
import struct
from decimal import ROUND_DOWN, Decimal
from functools import lru_cache

from . import repair
from ._common import ROOT

ASM_DIR = ROOT / "build" / "GL5E4F" / "asm"
FLOAT_OBJ = re.compile(
    r"^# \.rodata:\S+ \| (0x[0-9A-Fa-f]+) \| size: 0x4\n\.obj (\w+), \w+\n\t\.float (\S+)\n\.endobj \2$",
    re.M)
# One directive, optional `.hidden`. Padding lives in the following gap object.
POOL_OBJ = re.compile(
    r"^# \.rodata:\S+ \| (0x[0-9A-Fa-f]+) \| size: (0x[0-9A-Fa-f]+)\n"
    r"\.obj (\w+), \w+\n"
    r"(?:\.hidden \3\n)?"
    r"\t(?P<dir>\.(?:string|double|float)) (?P<rest>.+)\n"
    r"\.endobj \3$",
    re.M)
EXTERN = re.compile(r"^extern (?:const )?f32 (\w+)\[\];[ \t]*\n", re.M)
EXTERN_CHAR = re.compile(r"^extern (?:const )?(?:char|u8) (\w+)\[\];[ \t]*\n", re.M)
EXTERN_F64 = re.compile(r"^extern (?:const )?f64 (\w+)\[\];[ \t]*\n", re.M)
_ESC = {"b": 8, "t": 9, "n": 10, "f": 12, "r": 13, "\\": 0x5C, '"': 0x22}


@lru_cache(maxsize=1)
def rodata_floats() -> dict[str, float]:
    """Every 4-byte `.rodata` object that holds exactly one `.float`, by label."""
    out: dict[str, float] = {}
    for path in ASM_DIR.rglob("*.s"):
        text = path.read_text(errors="replace")
        if ".float" not in text:
            continue
        for m in FLOAT_OBJ.finditer(text):
            try:
                value = float(m.group(3))
            except ValueError:
                continue
            bits = f32_bits(value)
            if bits and confirm_pool("f32", bits, int(m.group(1), 16)):
                out[m.group(2)] = struct.unpack(">f", bits)[0]
    return out


def decode_dtk_string(token: str) -> bytes | None:
    """Payload of one dtk `.string` token, without the terminating NUL."""
    if len(token) < 2 or token[0] != '"' or token[-1] != '"':
        return None
    raw, i, out = token[1:-1], 0, bytearray()
    while i < len(raw):
        if raw[i] != "\\":
            out.append(ord(raw[i]))
            i += 1
            continue
        if i + 1 >= len(raw):
            return None
        esc = raw[i + 1]
        if esc in _ESC:
            out.append(_ESC[esc])
            i += 2
            continue
        if esc not in "01234567":
            return None
        octal, i = esc, i + 2
        for _ in range(2):
            if i < len(raw) and raw[i] in "01234567":
                octal += raw[i]
                i += 1
            else:
                break
        value = int(octal, 8)
        if value > 255:
            return None
        out.append(value)
    return bytes(out)


def confirm_pool(kind: str, data: bytes, address: int) -> bool:
    """True when `rodata_layout.carve` classifies DATA the way the directive claims.

    `kind` is `str`, `f64` or `f32`. Strings are accepted only when `carve` calls the
    bytes a string with no width hint, which requires eight or more printable
    characters. A shorter run is the float case in that classifier (for example
    0.9f reads as "?fff"), so it is not rewritten. A double whose bytes carve as a
    string is refused.
    """
    import rodata_layout as rl

    if not data or address < 0:
        return False
    if kind == "str":
        # No width hint: a run under 8 characters is classified as a float, not a string.
        items = rl.carve(data, address)
        text = [it for it in items if it.kind != "zero"]
        if len(text) != 1 or text[0].kind not in ("str", "header", "path") or text[0].offset != 0:
            return False
        return data[text[0].size:] == bytes(len(data) - text[0].size)
    if kind == "f64":
        if len(data) != 8 or address % 8:
            return False
        if any(it.kind in ("str", "header", "path")
               for it in rl.carve(data, address, {0: (0, {"use"})})):
            return False
        items = rl.carve(data, address, {0: (8, {"use"})})
        return len(items) == 1 and items[0].kind == "f64" and items[0].data == data
    if kind == "f32":
        if len(data) != 4:
            return False
        items = rl.carve(data, address, {0: (4, {"use"})})
        return len(items) == 1 and items[0].kind == "f32" and items[0].data == data
    return False


def c_f64(value: float) -> str | None:
    """Shortest C double literal that rounds to VALUE's bits."""
    try:
        bits = struct.pack(">d", value)
    except (OverflowError, struct.error):
        return None
    exact = struct.unpack(">d", bits)[0]
    if exact != exact:
        return None
    for digits in range(1, 18):
        text = "%.*g" % (digits, exact)
        try:
            if struct.pack(">d", float(text)) == bits:
                if not re.search(r"[.eE]", text):
                    text += ".0"
                return text
        except (OverflowError, ValueError):
            continue
    return None


def _c_string(payload: bytes) -> str | None:
    import rodata_layout as rl
    if b"\0" in payload:
        return None
    return rl._c_string(payload)


def literal_from_obj(text: str) -> tuple[str, str, str] | None:
    """`(label, kind, C literal)` for one `.obj` block, or None when carve disagrees."""
    m = POOL_OBJ.search(text)
    if not m:
        return None
    address, size = int(m.group(1), 16), int(m.group(2), 16)
    label, directive, rest = m.group(3), m.group("dir"), m.group("rest")
    if directive == ".string":
        payload = decode_dtk_string(rest)
        if payload is None or size < len(payload) + 1 or size - len(payload) - 1 > 3:
            return None
        padded = payload + b"\0" + bytes(size - len(payload) - 1)
        if not confirm_pool("str", padded, address):
            return None
        literal = _c_string(payload)
        return (label, "str", literal) if literal else None
    if directive == ".double" and size == 8:
        try:
            value = float(rest)
            data = struct.pack(">d", value)
        except (ValueError, OverflowError, struct.error):
            return None
        if not confirm_pool("f64", data, address):
            return None
        literal = c_f64(value)
        return (label, "f64", literal) if literal else None
    return None


@lru_cache(maxsize=1)
def rodata_pools() -> dict[str, tuple[str, str]]:
    """Single-item `.rodata` strings and doubles `carve` confirms, as (kind, C literal)."""
    out: dict[str, tuple[str, str]] = {}
    if not ASM_DIR.is_dir():
        return out
    for path in ASM_DIR.rglob("*.s"):
        text = path.read_text(errors="replace")
        if ".string" not in text and ".double" not in text:
            continue
        for m in POOL_OBJ.finditer(text):
            item = literal_from_obj(m.group(0))
            if item:
                out[item[0]] = (item[1], item[2])
    return out


FLT_MAX = 3.4028234663852886e38


def f32_bits(value: float) -> bytes | None:
    """VALUE rounded to single precision, as C rounds a float literal; None past FLT_MAX.

    dtk prints FLT_MAX as 3.4028235e38, a double just above it, which C still rounds to
    FLT_MAX but struct.pack rejects.
    """
    if value != value:
        return None
    if FLT_MAX < abs(value) < 3.4028236e38:
        value = FLT_MAX if value > 0 else -FLT_MAX
    try:
        return struct.pack(">f", value)
    except (OverflowError, struct.error):
        return None


def c_literal(value: float) -> str | None:
    """Shortest C float literal that rounds to VALUE's single-precision bits."""
    bits = f32_bits(value)
    if bits is None:
        return None
    exact = struct.unpack(">f", bits)[0]
    for digits in range(1, 10):
        # Rounded, then truncated toward zero: near FLT_MAX only the truncated form stays
        # in range, so old GCC does not warn that the literal overflows a float.
        rounded = "%.*g" % (digits, exact)
        truncated = "%.*e" % (digits - 1, Decimal(exact).quantize(
            Decimal(1).scaleb(Decimal(exact).adjusted() - digits + 1), rounding=ROUND_DOWN))
        for text in (rounded, truncated):
            if abs(float(text)) <= FLT_MAX and f32_bits(float(text)) == bits:
                if not re.search(r"[.e]", text):
                    text += ".0"
                return text + "f"
    return None


def to_literal(body: str, label: str, literal: str, kind: str = "f32") -> str:
    if kind == "str":
        body = re.sub(rf"^extern (?:const )?(?:char|u8) {label}\[\];[ \t]*\n", "", body, flags=re.M)
        return re.sub(rf"\b{label}\b", literal, body)
    decl = "f64" if kind == "f64" else "f32"
    body = re.sub(rf"^extern (?:const )?{decl} {label}\[\];[ \t]*\n", "", body, flags=re.M)
    return re.sub(rf"\b{label}\[0\]", literal, body)


def _scalar_uses(body: str, label: str) -> bool:
    """Every use of LABEL is `LABEL[0]` (the declaration is the other mention)."""
    uses = len(re.findall(rf"\b{label}\b", body)) - 1
    return uses > 0 and uses == len(re.findall(rf"\b{label}\[0\]", body))


def _string_uses(body: str, label: str) -> bool:
    """Every use of LABEL is the bare name, not an index or an address-of expression."""
    uses = len(re.findall(rf"\b{label}\b", body)) - 1
    bare = len(re.findall(rf"\b{label}\b(?!\s*\[)", body))
    return uses > 0 and bare == uses and f"&{label}" not in body


@repair("final", 50)
def float_literals(body: str, name="", asm="", unit="", floats=None, pools=None, limit: int = 6) -> list[str]:
    """All confirmed pool labels as literals, then each label alone (at most LIMIT forms).

    A float or double qualifies only when every use in BODY is `label[0]`: an address
    or another index means a table. A string qualifies when every use is the bare name.
    `pools` maps a label to `(kind, C literal)` with kind `str` or `f64`; omitted, it is
    read from retail assembly and kept only when `confirm_pool` agrees.
    """
    floats = rodata_floats() if floats is None else floats
    if pools is None and (EXTERN_CHAR.search(body) or EXTERN_F64.search(body)):
        pools = rodata_pools()
    pools = pools or {}
    swaps: list[tuple[str, str, str]] = []
    for m in EXTERN.finditer(body):
        label = m.group(1)
        if label not in floats or not _scalar_uses(body, label):
            continue
        literal = c_literal(floats[label])
        if literal:
            swaps.append((label, literal, "f32"))
    for m in EXTERN_F64.finditer(body):
        label = m.group(1)
        item = pools.get(label)
        if not item or item[0] != "f64" or not _scalar_uses(body, label):
            continue
        swaps.append((label, item[1], "f64"))
    for m in EXTERN_CHAR.finditer(body):
        label = m.group(1)
        item = pools.get(label)
        if not item or item[0] != "str" or not _string_uses(body, label):
            continue
        swaps.append((label, item[1], "str"))
    if not swaps:
        return []
    every = body
    for label, literal, kind in swaps:
        every = to_literal(every, label, literal, kind)
    out = [every]
    if len(swaps) > 1:
        out += [to_literal(body, label, literal, kind) for label, literal, kind in swaps[:limit - 1]]
    return out
