#!/usr/bin/env python3
"""Put a strict-only unit's literals at their retail `.rodata` offsets, from retail evidence.

`rodata_promote.py place UNIT [FN...]` runs the loop the 2026-12-03 promotions did by hand
(#395, #397, #399). Each round it builds the unit's object, reads objdiff's per-function
percent, and tries these repairs for every target function still below 100%:

    move      the function's retail pool starts inside an `unk_ADDR` placeholder: split the
              placeholder there, define the function (with the declarations right before it)
              between the halves, and trim the words its own pool now supplies (ngc_mtl #399)
    define    the function reads an `extern` label that lives in this unit's retail `.rodata`
              and the source does not define it: define it at its retail position, from the
              retail bytes, in place of the covering filler stub or placeholder words (cut #397)
    order     the function's pool holds retail's values in another order: give the local that
              first uses the value retail emits first a dead initializer at the top of the
              body, which makes GCC create that constant first (cut #397, force #373)
    sdata2    a const object of 8 bytes or less landed in `.sdata2`: keep it in `.rodata`
    merge     retail names an interior address `lbl_Y` that the source reaches as `lbl_X+k`,
              and no source file names `lbl_Y`: merge `lbl_Y` into `lbl_X` in symbols.txt
              (podrace_5 #395)

A repair is kept only when it compiles, no function of the unit loses objdiff percent, and a
target function gains (or the unit's `.rodata` section score rises while targets hold). The
loop stops when every target counts or a round keeps nothing. Without `--write` the source and
symbols.txt are restored afterwards; the log says what would change. Acceptance stays
`rodata_promote.py gate` after `bash build.sh`.

`words UNIT [LO HI]` lists retail against built `.rodata` word by word with the functions that
reference each word (`--runs`: only the differing runs). `objdiff UNIT [FN]` prints each
function below 100% (or the compact diff of FN).
"""
from __future__ import annotations

import difflib
import json
import re
import struct
import subprocess
import sys
import tempfile
from dataclasses import dataclass
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import rodata_layout as rl  # noqa: E402

ROOT, BUILD = rl.ROOT, rl.BUILD
ATTR = ' __attribute__((section(".rodata")))'


# --------------------------------------------------------------------------- objects

def target_obj(unit: str) -> Path:
    return BUILD / "obj" / f"{unit}.o"


def built_obj(unit: str) -> Path:
    return BUILD / "src" / f"{unit}.o"


def compile_unit(unit: str) -> str | None:
    """Rebuild the unit's object; the error text, or None when it compiled."""
    p = subprocess.run(["ninja", str(built_obj(unit).relative_to(ROOT))], cwd=ROOT,
                       capture_output=True, text=True)
    return None if p.returncode == 0 else (p.stdout + p.stderr)[-2000:]


def resplit() -> str | None:
    """Regenerate the dtk target objects after a symbols.txt edit."""
    p = subprocess.run(["ninja", "build/GL5E4F/config.json"], cwd=ROOT, capture_output=True, text=True)
    return None if p.returncode == 0 else (p.stdout + p.stderr)[-2000:]


def objdiff_unit_name(unit: str) -> str:
    try:
        units = json.loads((ROOT / "objdiff.json").read_text())["units"]
    except (OSError, ValueError, KeyError):
        return f"main/{unit}"
    return next((u["name"] for u in units if u["name"].split("/", 1)[-1] == unit), f"main/{unit}")


def scores(unit: str) -> dict[str, float]:
    """objdiff's percent for every symbol of the built object (functions and `[.section-N]`)."""
    import objdiff_compact as oc
    cli = oc.cli_path()
    if cli is None:
        raise SystemExit("objdiff-cli not found (build/tools/objdiff-cli); run bash build.sh")
    with tempfile.NamedTemporaryFile(suffix=".json") as tmp:
        p = subprocess.run([str(cli), "diff", "-p", str(ROOT), "-u", objdiff_unit_name(unit),
                            "-o", tmp.name, "--format", "json"], capture_output=True, text=True)
        if p.returncode:
            raise SystemExit(f"objdiff-cli diff failed: {(p.stderr or p.stdout).strip()[-400:]}")
        data = json.loads(Path(tmp.name).read_text())
    return {s["name"]: float(s["match_percent"]) for s in (data.get("right") or {}).get("symbols", [])
            if s.get("match_percent") is not None}


def rodata_bytes(path: Path) -> tuple[bytes, dict[int, list[str]]]:
    """(the object's `.rodata`, offset -> symbol names defined there)."""
    import verify_fn as vf
    elf = vf.Elf(path)
    ro = next((s for s in elf.sections if s.name == ".rodata"), None)
    if ro is None:
        return b"", {}
    names: dict[int, list[str]] = {}
    for s in elf.symbols:
        if s.shndx == ro.index and s.name and s.sym_type != rl.STT_SECTION:
            names.setdefault(s.value, []).append(s.name)
    return elf.section_bytes(ro), names


def function_relocs(path: Path, fn: str) -> list[tuple[int, int, str, int, int]]:
    """FN's relocations: (offset in the function, type, symbol, addend, symbol section index)."""
    import verify_fn as vf
    elf = vf.Elf(path)
    sym = elf.find_function(fn)
    if sym is None:
        return []
    end = sym.value + elf.symbol_extent(sym)
    out = []
    for r in elf.relocs.get(sym.shndx, []):
        if sym.value <= r.offset < end and r.sym < len(elf.symbols):
            s = elf.symbols[r.sym]
            name = s.name or elf.sections[s.shndx].name if s.shndx < len(elf.sections) else s.name
            out.append(((r.offset - sym.value) & ~3, r.rtype, name, r.addend, s.shndx))
    return sorted(out)


# --------------------------------------------------------------------------- source model

_HEX = r"[0-9A-Fa-f]"
_PLACEHOLDER = re.compile(
    rf"(?:/\* Retail \.rodata 0x{_HEX}+\.\.0x{_HEX}+[^*]*\*/\n)?"
    rf"static const u32(?:{re.escape(ATTR)})? unk_(?P<addr>{_HEX}{{8}})\[(?P<n>\d+)\]"
    rf"(?:{re.escape(ATTR)})? = \{{(?P<body>[^}}]*)\}};")
_STUB = re.compile(
    rf"(?:/\* Retail \.rodata 0x(?P<lo>{_HEX}+)\.\.0x(?P<hi>{_HEX}+)[^*]*\*/\n)?"
    rf"static inline const char \*unk_(?P<addr>{_HEX}{{8}})_stub\(void\) \{{ return \"(?P<s>[^\"]*)\"; \}}")


@dataclass
class Placeholder:
    start: int      # text span in the source
    end: int
    addr: int       # retail address of the first word
    words: list[int]
    stub: bool = False

    @property
    def size(self) -> int:
        return len(self.words) * 4

    @property
    def hi(self) -> int:
        return self.addr + self.size


def _words(body: str) -> list[int]:
    return [int(w.strip(), 0) for w in body.split(",") if w.strip()]


def placeholders(src: str, retail: bytes = b"", base: int = 0) -> list[Placeholder]:
    """Word placeholders and filler stubs, at the retail address their words sit at.

    A placeholder's name can be 4 bytes off its words (an older generator named it after the
    item it replaced); with RETAIL given, the address is moved to where its words match.
    """
    out = []
    for m in _PLACEHOLDER.finditer(src):
        words = _words(m["body"])
        addr = int(m["addr"], 16)
        if retail and words:
            blob = b"".join(struct.pack(">I", w & 0xFFFFFFFF) for w in words)
            for delta in (0, -4, 4, -8, 8):
                off = addr + delta - base
                if 0 <= off and retail[off:off + len(blob)] == blob:
                    addr += delta
                    break
        out.append(Placeholder(m.start(), m.end(), addr, words))
    for m in _STUB.finditer(src):
        lo = int(m["lo"] or m["addr"], 16)
        size = (int(m["hi"], 16) - lo) if m["hi"] else (len(m["s"]) + 4) & ~3
        words = list(struct.unpack(f">{size // 4}I", retail[lo - base:lo - base + size])) \
            if retail and 0 <= lo - base and lo - base + size <= len(retail) else [0] * (size // 4)
        out.append(Placeholder(m.start(), m.end(), lo, words, stub=True))
    return sorted(out, key=lambda p: p.start)


def render_placeholder(addr: int, words: list[int]) -> str:
    if not words:
        return ""
    fmt = lambda w: "0" if w == 0 else f"0x{w:08X}"  # noqa: E731
    body = ",".join((" " if i % 8 else "\n    ") + fmt(w) for i, w in enumerate(words))
    attr = ATTR if len(words) * 4 <= 8 else ""
    return (f"/* Retail .rodata 0x{addr:08X}..0x{addr + len(words) * 4:08X} (stripped/unmatched pool). */\n"
            f"static const u32{attr} unk_{addr:08X}[{len(words)}] = {{{body},\n}};")


def split_placeholder(ph: Placeholder, lo: int, hi: int) -> tuple[str, str]:
    """The placeholder's words before LO and from HI on, each rendered (empty when none)."""
    a = (lo - ph.addr) // 4
    b = (hi - ph.addr + 3) // 4
    head = render_placeholder(ph.addr, ph.words[:max(a, 0)])
    tail = render_placeholder(ph.addr + b * 4, ph.words[b:]) if b < len(ph.words) else ""
    return head, tail


def function_group(src: str, fn: str) -> tuple[int, int, int] | None:
    """(start of the declarations before FN, start of FN's definition, end) as text offsets.

    The declarations are the non-definition chunks right before FN back to the previous
    definition or placeholder; they travel with it (#399 moved its struct and externs).
    """
    import rodata_promote as rp
    chunks = rp.split_chunks(src)
    pos, starts = 0, []
    for c in chunks:
        starts.append(pos)
        pos += len(c) + 1
    idx = next((i for i, c in enumerate(chunks) if rp.definition_name(c) == fn), None)
    if idx is None:
        return None
    k = idx
    while k > 0:
        prev = chunks[k - 1]
        body = prev.strip()
        if rp.definition_name(prev) or _PLACEHOLDER.search(prev) or _STUB.search(prev) \
                or body.startswith("#") or (body and not re.match(r"(extern|struct|union|typedef|enum|/\*|//)", body)):
            break
        k -= 1
    return starts[k], starts[idx], starts[idx] + len(chunks[idx])


# --------------------------------------------------------------------------- unit state

@dataclass
class State:
    unit: str
    base: int
    end: int
    retail: bytes
    retail_names: dict[int, list[str]]
    symbols: dict[str, tuple[str, int]]


def load_state(unit: str) -> State:
    ranges = rl.split_ranges(unit)
    if ".rodata" not in ranges:  # alias repairs still apply
        return State(unit, 0, 0, b"", {}, rl._symbol_sections())
    base, end = ranges[".rodata"][:2]
    data, names = rodata_bytes(target_obj(unit))
    return State(unit, base, end, data, names, rl._symbol_sections())


def retail_pool(st: State, fn: str, path: Path | None = None, base: int | None = None) -> list[tuple[int, int]]:
    """FN's literal loads into the unit's `.rodata`: sorted unique (offset, width)."""
    per_fn, _ = rl.object_refs(path or target_obj(st.unit), st.base if base is None else base, st.symbols)
    return sorted({(a - st.base, w) for a, w in per_fn.get(fn, []) if st.base <= a < st.end})


# --------------------------------------------------------------------------- repairs

def repair_move(st: State, src: str, fn: str) -> list[tuple[str, str]]:
    pool = retail_pool(st, fn)
    if not pool:
        return []
    first = pool[0][0] + st.base
    ph = next((p for p in placeholders(src, st.retail, st.base) if p.addr <= first < p.hi and not p.stub), None)
    grp = function_group(src, fn)
    if ph is None or grp is None:
        return []
    out = []
    for label, lo in (("with its declarations", grp[0]), ("definition only", grp[1])):
        lo, mid, hi = lo, grp[1], grp[2]
        moved = src[lo:hi].strip("\n")
        rest = src[:lo] + src[hi:]
        shift = (hi - lo) if lo < ph.start else 0
        if lo < ph.end and hi > ph.start:
            continue
        head, tail = split_placeholder(ph, first, first)
        piece = "\n\n".join(p for p in (head, moved, tail) if p)
        text = rest[:ph.start - shift] + piece + rest[ph.end - shift:]
        out.append((f"move {fn} ({label}) into unk_{ph.addr:08X} at 0x{first:08X}", text))
    return out


def trim_after_move(st: State, src: str, addr: int) -> str | None:
    """After a move, drop the words of the placeholder at ADDR that the moved pool now supplies."""
    _, names = rodata_bytes(built_obj(st.unit))
    want = f"unk_{addr:08X}"
    built = next((off for off, ns in names.items() if want in ns), None)
    if built is None:
        return None
    extra = built - (addr - st.base)
    if extra <= 0 or extra % 4:
        return None
    ph = next((p for p in placeholders(src) if p.addr == addr and not p.stub), None)
    if ph is None:
        return None
    _, tail = split_placeholder(ph, addr, addr + extra)
    return src[:ph.start] + tail + src[ph.end:]




def _value_text(ctype: str, raw: bytes) -> str | None:
    import rodata_promote as rp
    ctype = ctype.replace("const", "").strip()
    if ctype in ("char", "u8", "s8"):
        n = rl._string_at(raw, 0)
        if raw[n:n + 1] != b"\0":
            return None
        return rl._c_string(raw[:n])
    if ctype in ("f32", "float") and len(raw) % 4 == 0:
        vals = [rp.float_literal(raw[i:i + 4]) for i in range(0, len(raw), 4)]
        return None if None in vals else "{ " + ", ".join(vals) + " }"
    if ctype in ("f64", "double") and len(raw) % 8 == 0:
        vals = [rp.float_literal(raw[i:i + 8]) for i in range(0, len(raw), 8)]
        return None if None in vals else "{ " + ", ".join(vals) + " }"
    if ctype in ("u32", "s32", "int", "unsigned int") and len(raw) % 4 == 0:
        return "{ " + ", ".join(f"0x{w:08X}" for w in struct.unpack(f">{len(raw) // 4}I", raw)) + " }"
    return None


def _symbol_size(name: str) -> int | None:
    m = re.search(rf"^{re.escape(name)} = \.rodata:0x{_HEX}+;.*size:0x({_HEX}+)", rl.SYMBOLS.read_text(), re.M)
    return int(m[1], 16) if m else None


def repair_define(st: State, src: str) -> list[tuple[str, str]]:
    """Define the unit's own `.rodata` labels that a stub or placeholder stands in for.

    A filler stub (`unk_ADDR_stub`, an 8-byte "~pNNNNN" string) sized for a 4-byte item shifts
    every later pool (cut #397: `lbl_801ACAFC` before `fn_8011EC88`'s pool). Each extern label of
    this unit's range that the source reads but does not define is defined at its retail
    position from the retail bytes; a stub is replaced whole. A stub with no label becomes
    the retail words of its first 4 or 8 bytes.
    """
    out = []
    phs = placeholders(src, st.retail, st.base)
    covered = set()
    for m in re.finditer(r"^extern\s+(const\s+)?(?P<type>[\w ]+?)\s+(?P<name>\w+)\s*(?P<arr>\[\w*\])?\s*;", src, re.M):
        name = m["name"]
        sec, addr = st.symbols.get(name, (None, 0))
        if sec != ".rodata" or not st.base <= addr < st.end:
            continue
        if re.search(rf"^(?!extern)[^\n;(]*\b{re.escape(name)}\s*(\[\w*\])?\s*(__attribute__\S*\s*)?=", src, re.M):
            continue  # already defined here
        size = _symbol_size(name)
        if size is None:
            continue
        raw = st.retail[addr - st.base:addr - st.base + size]
        value = _value_text(m["type"], raw)
        if value is None:
            continue
        span = (size + 3) & ~3
        ph = next((p for p in phs if p.addr <= addr and addr + span <= p.hi), None)
        if ph is None:
            continue
        covered.add(ph.start)
        is_str = value.startswith('"')
        array = bool(m["arr"]) or is_str
        decl = f"const {m['type'].strip()} {name}{'[]' if array else ''}{ATTR} = " \
               f"{value if array or not value.startswith('{') else value[2:-2]};"
        head, tail = ("", "") if ph.stub else split_placeholder(ph, addr, addr + span)
        if ph.stub and addr != ph.addr:
            continue
        piece = "\n\n".join(p for p in (head, decl, tail) if p)
        text = src[:ph.start] + piece + src[ph.end:]
        if not m[1]:
            text = text.replace(m[0], m[0].replace("extern ", "extern const ", 1), 1)
        out.append((f"define {name} at 0x{addr:08X} from retail bytes", text))
    for ph in phs:
        if not ph.stub or ph.start in covered:
            continue
        for size in sorted({4, 8} & {4, 8, ph.size}):
            off = ph.addr - st.base
            words = list(struct.unpack(f">{size // 4}I", st.retail[off:off + size]))
            text = src[:ph.start] + render_placeholder(ph.addr, words) + src[ph.end:]
            out.append((f"replace stub unk_{ph.addr:08X}_stub with {size} retail bytes", text))
    return out


def _body_span(src: str, fn: str) -> tuple[int, int] | None:
    grp = function_group(src, fn)
    if grp is None:
        return None
    open_ = src.index("{", grp[1])
    return open_ + 1, grp[2]


def repair_order(st: State, src: str, fn: str) -> list[tuple[str, str]]:
    """Dead initializers that make GCC create FN's pool constants in retail order."""
    import rodata_promote as rp
    r = [(o, w) for o, w in retail_pool(st, fn) if w == 4]
    b_pool = rl.object_refs(built_obj(st.unit), st.base, st.symbols)[0].get(fn, [])
    data, _ = rodata_bytes(built_obj(st.unit))
    b = sorted({(a - st.base, w) for a, w in b_pool if w == 4 and 0 <= a - st.base < len(data)})
    rv = [st.retail[o:o + 4] for o, _ in r]
    bv = [data[o:o + 4] for o, _ in b]
    if sorted(rv) != sorted(bv) or rv == bv:
        return []
    j = next(i for i, (x, y) in enumerate(zip(rv, bv)) if x != y)
    lit = rp.float_literal(rv[j])
    span = _body_span(src, fn)
    if lit is None or span is None:
        return []
    lo, hi = span
    body = src[lo:hi]
    for spelled in re.findall(r"(?<![\w.])-?\d+\.\d*(?:e[-+]?\d+)?f\b", body):
        if struct.pack(">f", float(spelled[:-1])) == rv[j]:
            lit = spelled
            break
    first_line = re.search(r"\n([ \t]+)\S", body)
    indent = first_line[1] if first_line else "    "
    out = []
    # a local declared in a nested block with an initializer: hoist it with the literal
    for m in re.finditer(rf"^(?P<ind>[ \t]+)f32 (?P<name>\w+) = (?P<expr>[^;]+);", body, re.M):
        if len(m["ind"]) <= len(indent) or re.search(rf"^\s+f32\b[^;]*\b{m['name']}\b", body[:m.start()], re.M):
            continue
        new = body[:m.start()] + f"{m['ind']}{m['name']} = {m['expr']};" + body[m.end():]
        new = f"\n{indent}f32 {m['name']} = {lit};\n" + (new if new.startswith("\n") else "\n" + new)
        out.append((f"order {fn}: hoist {m['name']} with a dead {lit}", src[:lo] + new + src[hi:]))
    # a top-level local without an initializer
    for m in re.finditer(rf"^{indent}f32 (?P<name>\w+);", body, re.M):
        new = body[:m.start()] + f"{indent}f32 {m['name']} = {lit};" + body[m.end():]
        out.append((f"order {fn}: dead {lit} initializer on {m['name']}", src[:lo] + new + src[hi:]))
    return out


def repair_sdata2(st: State, src: str) -> list[tuple[str, str]]:
    import verify_fn as vf
    elf = vf.Elf(built_obj(st.unit))
    sd = next((s for s in elf.sections if s.name == ".sdata2"), None)
    if sd is None:
        return []
    names = {s.name for s in elf.symbols if s.shndx == sd.index and s.name}
    text, done = src, []
    for name in sorted(names):
        if not (name.startswith("unk_") or st.symbols.get(name, ("",))[0] == ".rodata"):
            continue
        m = re.search(rf"^((?:static )?const [\w ]+?\b{re.escape(name)}\s*(?:\[\w*\])*)(\s*=)", text, re.M)
        if m and "section(" not in text[m.start():text.find(";", m.start())]:
            text = text[:m.end(1)] + ATTR + text[m.end(1):]
            done.append(name)
    return [(f"keep {', '.join(done)} in .rodata (section attribute)", text)] if done else []


def repair_inline(st: State, src: str, fn: str) -> list[tuple[str, str]]:
    """FN's retail pool comes before the pools of definitions above it: ProDG emits a public
    `inline` function's strings at its definition but defers its code (step 4 of the loop).
    Define FN `inline` before the first chunk whose retail pool follows FN's, and move the
    file-scope prototypes it calls that are declared later to before it."""
    import rodata_promote as rp
    pool = retail_pool(st, fn)
    grp = function_group(src, fn)
    if not pool or grp is None or re.match(r"\s*(static|inline)\b", src[grp[1]:grp[2]]):
        return []
    at = pool[0][0] + st.base
    per_fn, _ = rl.object_refs(target_obj(st.unit), st.base, st.symbols)
    spots = [ph.start for ph in placeholders(src, st.retail, st.base) if ph.addr > at and ph.start < grp[1]]
    for f, lst in per_fn.items():
        offs = [a for a, _ in lst if st.base <= a < st.end]
        g = function_group(src, f) if offs and f != fn else None
        if g and min(offs) > at and g[1] < grp[1]:
            spots.append(g[0])
    if not spots:
        return []
    pos = min(spots)
    body = src[grp[1]:grp[2]].strip("\n")
    rest = src[:grp[0]] + src[grp[2]:]
    used = set(re.findall(r"\b([A-Za-z_]\w*)\s*\(", body))
    protos = []
    for m in re.finditer(r"^[A-Za-z_][^\n#{}=;]*\([^\n{}=;]*\)[ \t]*;[ \t]*\n", rest, re.M):
        declared = set(re.findall(r"\b(\w+)\s*\(", m[0]))
        if m.start() > pos and (declared & used) - {fn}:
            protos.append(m)
    for m in reversed(protos):
        rest = rest[:m.start()] + rest[m.end():]
    head = "".join(m[0] for m in protos) + src[grp[0]:grp[1]].strip("\n")
    piece = (head.strip("\n") + "\n" if head.strip() else "") + "inline " + body
    text = rest[:pos].rstrip("\n") + "\n\n" + piece + "\n\n" + rest[pos:].lstrip("\n")
    return [(f"define {fn} inline before its retail pool successor (deferred code, strings first)", text)]


VUMATH_COPY = b"../nu2api.legogc/numath/ngc/VuMath.h\0"


def repair_header(st: State, src: str) -> list[tuple[str, str]]:
    """Retail `.rodata` opens with the `VuMath.h` copy but the source does not include it (a
    piece cut from a unit whose first TU had no copy): include it after the first include."""
    if not st.retail.startswith(VUMATH_COPY) or '"numath/VuMath.h"' in src:
        return []
    line = '#include "numath/VuMath.h"\n'
    # the header declares the error prologue; a file-scope prototype of its own would clash
    src = re.sub(r"^(?:extern[ \t]+)?[^\n;{}()]*\(\s*\*\s*fn_80009948\s*\([^;{}]*\)\s*\)\s*\([^;{}]*\)\s*;[ \t]*\n",
                 "", src, flags=re.M)
    m = re.search(r"^#include [^\n]*\n", src, re.M)
    text = src[:m.end()] + line + src[m.end():] if m else line + src
    return [("include numath/VuMath.h (retail .rodata opens with its copy)", text)]


def repair_gap(st: State, src: str) -> list[tuple[str, str]]:
    """A retail word run the build does not emit at all (a stripped function's pool, or a TU
    head after a split): a placeholder with those words. Positions, one candidate each: before
    the definition that emits the built word where the run is missing, before the first
    definition whose retail pool follows the run, before the first definition of the file (a
    run at the TU start), and at the end of the file when nothing follows."""
    import rodata_promote as rp
    built, _ = rodata_bytes(built_obj(st.unit))
    words = lambda d: [d[i:i + 4] for i in range(0, len(d) - len(d) % 4, 4)]  # noqa: E731
    sm = difflib.SequenceMatcher(None, words(st.retail), words(built), autojunk=False)

    def firsts(path):
        per_fn, _ = rl.object_refs(path, st.base, st.symbols)
        return {f: min(a for a, _ in lst) - st.base for f, lst in per_fn.items() if lst}
    first, bfirst = firsts(target_obj(st.unit)), firsts(built_obj(st.unit))
    first_def = next((n for c in rp.split_chunks(src) if (n := rp.definition_name(c))), None)
    out = []
    for op, a1, a2, b1, b2 in sm.get_opcodes():
        if op != "delete":
            continue
        lo, hi = a1 * 4, a2 * 4
        if re.search(rf"\bunk_{st.base + lo:08X}\b", src, re.I):
            continue  # already a placeholder by that name: a move or trim is the repair
        vals = [int.from_bytes(st.retail[o:o + 4], "big") for o in range(lo, hi, 4)]
        text = render_placeholder(st.base + lo, vals)
        names = [f for _, f in sorted((o, f) for f, o in bfirst.items() if o >= b1 * 4)[:1]]
        names += [f for _, f in sorted((o, f) for f, o in first.items() if o >= hi)]
        if lo == 0 and first_def:
            names.append(first_def)
        seen, found = set(), False
        for f in names:
            grp = function_group(src, f)
            if grp is None:
                continue
            found = True
            if grp[0] in seen:
                continue
            seen.add(grp[0])
            new = src[:grp[0]].rstrip("\n") + "\n\n" + text + "\n\n" + src[grp[0]:].lstrip("\n")
            out.append((f"placeholder for the unemitted retail run 0x{st.base + lo:08X}..0x{st.base + hi:08X} "
                        f"before {f}", new))
            if len(seen) == 3:
                break
        if not found:
            out.append((f"placeholder for the unemitted retail run 0x{st.base + lo:08X}..0x{st.base + hi:08X} "
                        "at the end", src.rstrip("\n") + "\n\n" + text + "\n"))
    return out


def alias_pairs(st: State, fn: str) -> list[tuple[str, str, int]]:
    """(BY, TY, K): the build reaches `BY+K` where retail names the interior label `TY`."""
    t = function_relocs(target_obj(st.unit), fn)
    b = function_relocs(built_obj(st.unit), fn)
    if [x[:2] for x in t] != [x[:2] for x in b]:
        return []
    out: list[tuple[str, str, int]] = []
    for (_, _, ty, ta, _), (_, _, by, ba, _) in zip(t, b):
        if ty == by or ty not in st.symbols or by not in st.symbols:
            continue
        (ts, taddr), (bs, baddr) = st.symbols[ty], st.symbols[by]
        if ts == bs and taddr + ta == baddr + ba and taddr > baddr and (by, ty, taddr - baddr) not in out:
            out.append((by, ty, taddr - baddr))
    return out


def _postfix_end(text: str, i: int) -> int:
    """End of the postfix expression (`[...]`, `.f`, `->f`) that starts with the name ending at I."""
    while True:
        m = re.match(r"\s*(?:\.|->)\s*[A-Za-z_]\w*", text[i:])
        if m:
            i += m.end()
            continue
        m = re.match(r"\s*\[", text[i:])
        if not m:
            return i
        depth, j = 0, i + m.end() - 1
        for j in range(j, len(text)):
            depth += {"[": 1, "]": -1}.get(text[j], 0)
            if depth == 0:
                break
        else:
            return i
        i = j + 1


_CAST_BEFORE = re.compile(r"\(\s*(?:(?:const|volatile|unsigned|signed|struct)\s+)*[A-Za-z_]\w*\s*\**\s*\)\s*$")


def _declared(src: str, name: str) -> str | None:
    """'array', 'object' or None for NAME's file-scope declaration in SRC."""
    m = re.search(rf"^(?:extern|static)?[^;(\n]*\b{re.escape(name)}\b\s*(\[)?[^;\n]*;", src, re.M)
    if not m:
        return None
    return "array" if m[1] else "object"


def alias_spellings(src: str, fn: str, by: str, ty: str, k: int) -> list[tuple[str, str]]:
    """Rewrites that make FN reach BY+K through TY: per use of BY, and for all uses at once.

    base: `(*(__typeof__(BY) *)((u8 *)&TY - K))` in place of BY (the reloc names TY and the
    other fields fold to TY-K+off); local: the same address in a pointer local; extern: the whole
    access (`BY[N]`, `BY.f`, `(T)BY`) spelled as TY, with an extern of that type if the file has
    none; overlay: the access read through `*(__typeof__(ACCESS) *)&TY`. The objdiff score and
    the strict verifier decide which (if any) keeps retail's schedule.
    """
    span = _body_span(src, fn)
    grp = function_group(src, fn)
    if span is None or grp is None:
        return []
    lo, hi = span
    body = src[lo:hi]
    if not re.search(rf"\b{re.escape(by)}\b", body):
        body = expand_macros(src, body, by)
    uses = [m for m in re.finditer(rf"\b{re.escape(by)}\b", body)]
    if not uses:
        return []
    kind = _declared(src, ty)
    tref = f"{ty}[0]" if kind == "array" else ty
    addr = f"((u8 *)&{ty} - 0x{k:X})"
    base = f"(*(__typeof__({by}) *){addr})"
    local = f"{by}_at_{ty}"
    extern_ty = "" if kind else f"extern u8 {ty}[];\n"

    def emit(new_body: str, decls: str = "", local_decl: bool = False) -> str:
        if local_decl:
            new_body = f"\n    __typeof__({by}) *{local} = (__typeof__({by}) *){addr};" + new_body
        text = src[:lo] + new_body + src[hi:]
        return text[:grp[1]] + decls + text[grp[1]:] if decls else text

    def access(m: re.Match) -> tuple[int, int]:
        end = _postfix_end(body, m.end())
        cast = _CAST_BEFORE.search(body[:m.start()])
        start = cast.start() if cast and not body[:m.start()].rstrip().endswith(("&", "*")) else m.start()
        if cast and end == m.end() and body[:start].rstrip().endswith("(") and body[end:].lstrip().startswith(")"):
            start = body[:start].rstrip().rindex("(")  # `((T *)BY)->f`: the access is the outer postfix
            end = _postfix_end(body, body.index(")", end) + 1)
        return start, end

    out: list[tuple[str, str]] = []
    sets = [[m] for m in uses] + ([uses] if len(uses) > 1 else [])
    for ms in sets:
        where = f"{by} use {uses.index(ms[0]) + 1}" if len(ms) == 1 else f"all {len(ms)} uses of {by}"

        def sub(repl) -> str:
            text, last = [], 0
            for m in ms:
                a, b = repl(m)
                text += [body[last:a[0]], b]
                last = a[1]
            return "".join(text) + body[last:]

        out.append((f"alias {where} as base-offset from {ty} (+0x{k:X})",
                    emit(sub(lambda m: ((m.start(), m.end()), base)), extern_ty)))
        out.append((f"alias {where} through a pointer local at {ty}",
                    emit(sub(lambda m: ((m.start(), m.end()), f"(*{local})")), extern_ty, True)))
        accs = [access(m) for m in ms]
        if any(e == m.end() and s == m.start() for (s, e), m in zip(accs, ms)) and k:
            continue  # a bare whole-object use has no narrower access to rename
        exprs = [body[s:e] for s, e in accs]
        if len(set(exprs)) > 1:
            continue
        expr = exprs[0]
        decl = "" if kind else f"extern __typeof__({expr}) {ty};\n"
        for spelled in dict.fromkeys([ty, tref]):
            it = iter(accs)
            out.append((f"alias {where}: `{expr}` as a separate extern {spelled}",
                        emit(sub(lambda m: (next(it), spelled)), decl)))
            if len(ms) == 1 and len(uses) > 1:
                # rebase: this access names TY and every other use is TY-K (retail derives the
                # outer base from the inner label's register, podrace_5's `subi r19, r28, 0xc`)
                acc, parts, last = accs[0], [], 0
                for m in uses:
                    a, b = (acc, spelled) if m is ms[0] else ((m.start(), m.end()), base)
                    parts += [body[last:a[0]], b]
                    last = a[1]
                out.append((f"alias {where}: `{expr}` as {spelled}, the other uses rebased on it",
                            emit("".join(parts) + body[last:], decl)))
        it = iter(accs)
        out.append((f"alias {where}: `{expr}` as an overlay read at {ty}",
                    emit(sub(lambda m: (next(it), f"(*(__typeof__({expr}) *)&{ty})")), extern_ty)))
    return out


def expand_macros(src: str, body: str, name: str) -> str:
    """BODY with each object-like macro whose expansion names NAME written out in place."""
    for m in re.finditer(rf"^#define[ \t]+([A-Za-z_]\w*)[ \t]+(.*\b{re.escape(name)}\b.*)$", src, re.M):
        body = re.sub(rf"\b{m[1]}\b", lambda _: m[2].strip(), body)
    return body


MAX_CROSS = 600


def repair_alias(st: State, src: str, fn: str) -> list[tuple[str, str]]:
    """Single-pair spellings, then (for two interior labels of one symbol) one base-offset use per pair."""
    out: list[tuple[str, str]] = []
    pairs = alias_pairs(st, fn)
    for by, ty, k in pairs:
        out += alias_spellings(src, fn, by, ty, k)
    if len(pairs) == 2 and pairs[0][0] == pairs[1][0]:
        (by, t1, k1), (_, t2, k2) = pairs
        span = _body_span(src, fn)
        if span:
            lo, hi = span
            body = src[lo:hi]
            uses = [m.span() for m in re.finditer(rf"\b{re.escape(by)}\b", body)]
            combos = [(a, b) for a in uses for b in uses if a != b][:MAX_CROSS]
            ext = "".join(f"extern u8 {t}[];\n" for t in (t1, t2) if not _declared(src, t))
            grp = function_group(src, fn)
            for a, b in combos:
                parts = sorted([(a, f"(*(__typeof__({by}) *)((u8 *)&{t1} - 0x{k1:X}))"),
                                (b, f"(*(__typeof__({by}) *)((u8 *)&{t2} - 0x{k2:X}))")])
                new, last = [], 0
                for (s0, e0), r in parts:
                    new += [body[last:s0], r]
                    last = e0
                text = src[:lo] + "".join(new) + body[last:] + src[hi:]
                if ext:
                    text = text[:grp[1]] + ext + text[grp[1]:]
                out.append((f"alias {by} uses {uses.index(a) + 1} and {uses.index(b) + 1} as base-offsets "
                            f"from {t1} and {t2}", text))
    return out


def merge_candidates(st: State, fn: str) -> list[tuple[str, str, int]]:
    """(Y, X, k): retail reaches `Y`, the build `X+k` at the same address, and no source names Y."""
    t = function_relocs(target_obj(st.unit), fn)
    b = function_relocs(built_obj(st.unit), fn)
    if [x[:2] for x in t] != [x[:2] for x in b]:
        return []
    out = []
    for (_, _, ty, ta, _), (_, _, by, ba, _) in zip(t, b):
        if ty == by or ty not in st.symbols or by not in st.symbols:
            continue
        (ts, taddr), (bs, baddr) = st.symbols[ty], st.symbols[by]
        if ts != bs or taddr + ta != baddr + ba or taddr <= baddr:
            continue
        hit = subprocess.run(["grep", "-rlw", "--include=*.c", "--include=*.h", ty, "src", "include"],
                             cwd=ROOT, capture_output=True, text=True).stdout.strip()
        if not hit and (ty, by, taddr - baddr) not in out:
            out.append((ty, by, taddr - baddr))
    return out


def merged_symbols(text: str, inner: str, outer: str) -> str | None:
    lines = text.split("\n")
    pat = lambda n: re.compile(rf"^{re.escape(n)} = (\.\w+):0x({_HEX}+);(.*)$")  # noqa: E731
    i = next((k for k, ln in enumerate(lines) if pat(outer).match(ln)), None)
    j = next((k for k, ln in enumerate(lines) if pat(inner).match(ln)), None)
    if i is None or j is None:
        return None
    mo, mi = pat(outer).match(lines[i]), pat(inner).match(lines[j])
    so, si = re.search(r"size:0x([0-9A-Fa-f]+)", mo[3]), re.search(r"size:0x([0-9A-Fa-f]+)", mi[3])
    if not so or not si:
        return None
    a, b = int(mo[2], 16), int(mi[2], 16)
    size = max(a + int(so[1], 16), b + int(si[1], 16)) - a
    lines[i] = lines[i].replace(f"size:0x{so[1]}", f"size:0x{size:X}", 1)
    del lines[j]
    return "\n".join(lines)


# --------------------------------------------------------------------------- loop

def _accepts(before: dict[str, float], after: dict[str, float], targets: list[str]) -> bool:
    for n, v in before.items():
        if not n.startswith("[") and after.get(n, 0.0) < v - 1e-6:
            return False
    t0 = sum(before.get(n, 0.0) for n in targets)
    t1 = sum(after.get(n, 0.0) for n in targets)
    if t1 > t0 + 1e-6:
        return True
    ro0 = max((v for n, v in before.items() if n.startswith("[.rodata")), default=0.0)
    ro1 = max((v for n, v in after.items() if n.startswith("[.rodata")), default=0.0)
    return abs(t1 - t0) <= 1e-6 and ro1 > ro0 + 1e-6


def default_targets(unit: str, cur: dict[str, float]) -> list[str]:
    """Functions below 100% that already pass strict verification (the strict-only ones)."""
    import rodata_promote as rp
    below = [n for n, v in cur.items() if not n.startswith("[") and v < 100.0]
    return [n for n, r in rp.strict_results(unit, below).items() if r == "MATCH"]


def place(unit: str, fns: list[str], write: bool, rounds: int = 12, log=print) -> int:
    import rodata_promote as rp
    path = rp.source_path(unit)
    orig_src, orig_syms = path.read_text(), rl.SYMBOLS.read_text()
    err = compile_unit(unit)
    if err:
        log(f"error: {unit} does not compile:\n{err}")
        return 1
    st = load_state(unit)
    cur = scores(unit)
    targets = fns or default_targets(unit, cur)
    log(f"{unit}: targets " + (", ".join(f"{n} {cur.get(n, 0):.3f}%" for n in targets) or "none"))
    kept: list[str] = []
    syms_changed = False
    try:
        for _ in range(rounds):
            todo = [n for n in targets if cur.get(n, 0.0) < 100.0]
            if not todo:
                break
            progress = False
            for fn in todo:
                src = path.read_text()
                cands = repair_move(st, src, fn) + repair_order(st, src, fn)
                cands = repair_header(st, src) + cands + repair_inline(st, src, fn)
                cands += repair_define(st, src) + repair_sdata2(st, src) + repair_gap(st, src)
                cands += repair_alias(st, src, fn)
                for label, text in cands:
                    path.write_text(text)
                    if compile_unit(unit):
                        path.write_text(src)
                        log(f"  no   {label}: does not compile")
                        continue
                    if label.startswith("move "):
                        addr = int(label.rsplit("0x", 1)[1], 16)
                        trimmed = trim_after_move(st, text, addr)
                        if trimmed and trimmed != text:
                            path.write_text(trimmed)
                            if compile_unit(unit):
                                path.write_text(text)
                                compile_unit(unit)
                    new = scores(unit)
                    if _accepts(cur, new, targets) and label.startswith("alias ") \
                            and rp.strict_results(unit, [fn])[fn] != "MATCH":
                        path.write_text(src)
                        compile_unit(unit)
                        log(f"  no   {label}: {fn} {new.get(fn, 0):.3f}% but not a strict MATCH")
                        continue
                    if _accepts(cur, new, targets):
                        log(f"  keep {label}: " + ", ".join(f"{n} {cur.get(n, 0):.3f} -> {new.get(n, 0):.3f}"
                                                           for n in targets if new.get(n) != cur.get(n)))
                        cur, progress = new, True
                        kept.append(label)
                        break
                    path.write_text(src)
                    compile_unit(unit)
                    log(f"  no   {label}: no gain or a function fell")
                if progress:
                    break
                for inner, outer, k in merge_candidates(st, fn):
                    sym_text = rl.SYMBOLS.read_text()
                    merged = merged_symbols(sym_text, inner, outer)
                    if merged is None:
                        continue
                    rl.SYMBOLS.write_text(merged)
                    err = resplit() or compile_unit(unit)
                    new = scores(unit) if not err else {}
                    label = f"merge {inner} into {outer} (+0x{k:X}) in symbols.txt"
                    if not err and _accepts(cur, new, targets):
                        log(f"  keep {label}: {fn} {cur.get(fn, 0):.3f} -> {new.get(fn, 0):.3f}")
                        cur, progress, syms_changed = new, True, True
                        kept.append(label)
                        st = load_state(unit)
                        break
                    rl.SYMBOLS.write_text(sym_text)
                    resplit()
                    log(f"  no   {label}")
                if progress:
                    break
            if not progress:
                break
    finally:
        if not write:
            path.write_text(orig_src)
            if rl.SYMBOLS.read_text() != orig_syms:
                rl.SYMBOLS.write_text(orig_syms)
                resplit()
            compile_unit(unit)
    left = [n for n in targets if cur.get(n, 0.0) < 100.0]
    log(f"kept {len(kept)} repairs; {len(targets) - len(left)}/{len(targets)} targets at 100%"
        + (f"; below: {', '.join(f'{n} {cur.get(n, 0):.3f}%' for n in left)}" if left else ""))
    if write and kept:
        log(f"wrote {path.relative_to(ROOT)}" + (" and config/GL5E4F/symbols.txt" if syms_changed else "")
            + f"; next: bash build.sh && python3 tools/rodata_promote.py gate {unit} --base BEFORE.json")
    return 0 if not left else 2


# --------------------------------------------------------------------------- TU split pipeline

_ANY_PLACEHOLDER = re.compile(
    r"\n*(?:/\* Retail \.rodata [^*]*\*/\n)?(?:static const u32[^=;{]*\bunk_\w+\[\d*\][^=;{]*= \{[^}]*\};"
    r"|static inline const char \*unk_\w+_stub\(void\) \{[^}]*\})\n")


def strip_placeholders(src: str) -> tuple[str, int]:
    """SRC without its `unk_*` placeholders and filler stubs. After a split they describe the
    old unit's layout; `asm-pools` and `place` regenerate the ones the pieces need."""
    out, n = _ANY_PLACEHOLDER.subn("\n", src)
    return out, n


def build(log_name: str) -> bool:
    log = ROOT / "work" / f"{log_name}.log"
    log.parent.mkdir(exist_ok=True)
    with log.open("w") as fh:
        return subprocess.run(["bash", "build.sh"], cwd=ROOT, stdout=fh, stderr=subprocess.STDOUT).returncode == 0


def _tracked_snapshot(paths: list[Path]) -> dict[Path, str | None]:
    return {p: (p.read_text() if p.exists() else None) for p in paths}


def _restore(snap: dict[Path, str | None], created: list[Path]) -> None:
    for p, text in snap.items():
        if text is None:
            p.unlink(missing_ok=True)
        else:
            p.write_text(text)
    for p in created:
        p.unlink(missing_ok=True)


def promote_split(unit: str, joins: list[int] = (), head_unit: bool = False, log=print) -> int:
    """Split UNIT at its header copies and promote every piece; keep it only if it gates and counts.

    Steps: build for the base report; `split --write` (symbol shrinks included); per piece,
    drop the old placeholders, then `order`, `literals`, `asm-pools` and `place --write`; `bash
    build.sh`; `gate` for every piece. Any failed step, a changed DOL, a failed gate or no newly
    counted function rolls splits.txt, symbols.txt, configure.py and the sources back and
    rebuilds.
    """
    import rodata_promote as rp
    leaf = unit.rsplit("/", 1)[-1]
    if not build(f"split-{leaf}-before"):
        log("error: the build fails before the split; see work/split-*-before.log")
        return 1
    base = ROOT / "work" / f"split-{leaf}-before.json"
    base.write_text(rl.REPORT.read_text())
    src_dir = rp.source_path(unit).parent
    before_files = set(src_dir.iterdir())
    cfg = ROOT / "configure.py"
    snap = _tracked_snapshot([rl.SPLITS, rl.SYMBOLS, cfg, *sorted(p for p in before_files if p.is_file())])
    ok = False
    try:
        names: list[str] = []
        if rp.apply_split(rp.join_pieces(rp.split_plan(unit), list(joins)), True, head_unit, names) != 0:
            return 1
        subprocess.run(["python3", "configure.py"], cwd=ROOT, capture_output=True, check=True)
        if resplit():
            log("error: dtk split failed after the split")
            return 1
        for piece in names:
            path = rp.source_path(piece)
            text, n = strip_placeholders(path.read_text())
            path.write_text(text)
            log(f"{piece}: dropped {n} old placeholders")
            if compile_unit(piece) is None:
                rp.main(["order", piece, "--write"])
                if compile_unit(piece) is not None:
                    path.write_text(text)
                    log(f"  {piece}: retail order does not compile; kept the source order")
            for cmd in (["literals", piece, "--write"], ["asm-pools", piece, "--write"]):
                if compile_unit(piece) is None:
                    rp.main(cmd)
            err = compile_unit(piece)
            if err:
                log(f"error: {piece} does not compile:\n{err}")
                return 1
            place(piece, [], True, log=lambda m: log("  " + m))
        if not build(f"split-{leaf}-after"):
            log("error: the build fails after the split; see work/split-*-after.log")
            return 1
        results = {}
        for piece in names:
            log(f"gate {piece}:")
            results[piece] = rp.gate(piece, base, False)
        gained = rp.newly_counted(json.loads(base.read_text()), json.loads(rl.REPORT.read_text()))
        ok = all(r == 0 for r in results.values()) and bool(gained)
        log(f"newly counted: {len(gained)} functions, {sum(b for _, b in gained):,} B")
        if not gained:
            log("nothing newly counted")
        return 0 if ok else 1
    finally:
        if not ok:
            log("rolling the split back")
            _restore(snap, [p for p in src_dir.iterdir() if p not in before_files])
            subprocess.run(["python3", "configure.py"], cwd=ROOT, capture_output=True)
            build(f"split-{leaf}-rollback")
        else:
            log(f"kept the split of {unit}; gated against {base.relative_to(ROOT)}")


# --------------------------------------------------------------------------- inspection

def word_rows(unit: str, lo: int | None = None, hi: int | None = None) -> list[str]:
    """Retail and built `.rodata` word by word, with the names and referencing functions."""
    st = load_state(unit)
    built, bnames = rodata_bytes(built_obj(unit))

    def refs(path):
        per_fn, _ = rl.object_refs(path, st.base, st.symbols)
        m: dict[int, set[str]] = {}
        for f, lst in per_fn.items():
            for a, _ in lst:
                m.setdefault((a - st.base) & ~3, set()).add(f)
        return m

    rr, br = refs(target_obj(unit)), refs(built_obj(unit))
    lo = 0 if lo is None else lo
    hi = max(len(st.retail), len(built)) if hi is None else hi
    rows = []
    for o in range(lo & ~3, hi, 4):
        rw, bw = st.retail[o:o + 4].hex(), built[o:o + 4].hex()
        lab = lambda names, refs_: (",".join(names.get(o, []))[:28] + " " + ",".join(sorted(refs_.get(o, ())))[:40]).strip()  # noqa: E731
        rows.append(f"+0x{o:04X} {'  ' if rw == bw else '!='} R {rw:8} {lab(st.retail_names, rr):58} | B {bw:8} {lab(bnames, br)}")
    return rows


def word_runs(unit: str) -> list[str]:
    st = load_state(unit)
    built, _ = rodata_bytes(built_obj(unit))
    w = lambda d: [d[i:i + 4] for i in range(0, len(d), 4)]  # noqa: E731
    sm = difflib.SequenceMatcher(None, w(st.retail), w(built), autojunk=False)
    return [f"{op:8} retail +0x{a1 * 4:04X}..+0x{a2 * 4:04X}  built +0x{b1 * 4:04X}..+0x{b2 * 4:04X}  "
            f"r={st.retail[a1 * 4:a2 * 4][:16].hex()} b={built[b1 * 4:b2 * 4][:16].hex()}"
            for op, a1, a2, b1, b2 in sm.get_opcodes() if op != "equal"]


def objdiff_rows(unit: str, fn: str | None = None) -> list[str]:
    if fn:
        import objdiff_compact as oc
        payload, err = oc.load_diff(target_obj(unit), built_obj(unit))
        return [err] if err else oc.format_summary(oc.summarize(payload, fn)).splitlines()
    cur = scores(unit)
    return [f"{v:8.3f}%  {n}" for n, v in sorted(cur.items(), key=lambda x: x[1]) if v < 100.0]
