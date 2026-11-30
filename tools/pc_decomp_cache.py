#!/usr/bin/env python3
"""Cached Ghidra decompiles of supported Japanese PC pairs, for task packs.

`ghidra_decompile.py cache-pc` runs one headless pass over every pair whose audit
verdict is `supported` and stores the bodies under the shared work directory
(`tools/shared_work.py`), keyed by the exe SHA256 and that pair list. Task packs
and `draft_fn.py` only read the cache. They never start Ghidra, and they write
nothing for a weak, partial, unchecked or missing pair.

The pack file is `jp_ghidra.c`. A short body is copied in; a long one is a pointer
at the shared file. When Ghidra or the exe is absent the pack still builds and the
file says the cache was not produced. Output stays local: it is retail-derived.
"""
from __future__ import annotations

import argparse
import hashlib
import importlib
import json
import os
import shutil
import sys
import time
from dataclasses import dataclass
from pathlib import Path


def _mod(name: str):
    """The same module object tests patch, whether this file is a package or a script."""
    if __package__:
        return importlib.import_module(f".{name}", __package__)
    here = str(Path(__file__).resolve().parent)
    if here not in sys.path:
        sys.path.insert(0, here)
    return importlib.import_module(name)


shared_work = _mod("shared_work")

# A normal function's decompile fits in the pack. Larger ones stay one shared file
# so hundreds of packs do not each copy a long body.
INLINE_LIMIT = 12_000
CACHE_DIRNAME = "pc-decompile"
PACK_NAME = "jp_ghidra.c"
BANNER_MARK = "32-bit MSVC x86"

BANNER = (
    "/* 32-bit MSVC x86 decompile of the Japanese PC 1.0 pair.\n"
    " * Struct offsets, calling convention and register use do not transfer.\n"
    " * Only control flow, constants and strings are evidence. Target assembly decides.\n"
    " * Reference only, never matching source. Keep local.\n"
    " */\n"
)

# Tool-written pack files start with one of these. A refresh may remove them when
# the pair is no longer supported; anything else in jp_ghidra.c is left alone.
_GENERATED_PREFIXES = (
    "/* 32-bit MSVC x86",
    "/* Ghidra decompile of the Japanese PC 1.0",
)

_pairs_memo: dict[tuple, list] = {}
_sha_memo: dict[tuple, str] = {}


@dataclass(frozen=True)
class Pair:
    gc_addr: int
    name: str
    pc_addr: int
    evidence: str
    audit: str

    @property
    def verdict(self) -> str:
        return self.audit.split(":", 1)[0].strip()


def cache_root() -> Path:
    return shared_work.shared_work() / CACHE_DIRNAME


def anchors_file() -> Path:
    return _mod("pc_gc_anchors").OUT_DIR / "gc_pc_anchors.tsv"


def _stat_key(path: Path) -> tuple:
    st = path.stat()
    return (str(path), st.st_mtime_ns, st.st_size)


def file_sha256(path: Path) -> str:
    key = _stat_key(path)
    hit = _sha_memo.get(key)
    if hit is not None:
        return hit
    digest = hashlib.sha256()
    with path.open("rb") as handle:
        for chunk in iter(lambda: handle.read(1 << 20), b""):
            digest.update(chunk)
    _sha_memo[key] = digest.hexdigest()
    return _sha_memo[key]


def parse_supported(text: str) -> list[Pair]:
    """Rows whose audit verdict is exactly `supported`. No other verdict is a pair."""
    rows: list[Pair] = []
    for line in text.splitlines():
        cols = line.split("\t")
        if len(cols) < 5 or not cols[0].startswith("0x") or not cols[2].startswith("0x"):
            continue
        audit = cols[4].strip()
        if audit.split(":", 1)[0].strip() != "supported":
            continue
        try:
            gc_addr, pc_addr = int(cols[0], 16), int(cols[2], 16)
        except ValueError:
            continue
        rows.append(Pair(gc_addr, cols[1], pc_addr, cols[3], audit))
    return rows


def supported_pairs() -> list[Pair]:
    path = anchors_file()
    if not path.is_file():
        return []
    key = _stat_key(path)
    hit = _pairs_memo.get(key)
    if hit is None:
        hit = parse_supported(path.read_text())
        _pairs_memo.clear()
        _pairs_memo[key] = hit
    return hit


def cache_key(exe_sha: str, pairs: list[Pair]) -> str:
    digest = hashlib.sha256()
    digest.update(b"pc-decompile-v1\n")
    digest.update(exe_sha.encode())
    digest.update(b"\n")
    for pair in sorted(pairs, key=lambda row: row.gc_addr):
        digest.update(f"{pair.gc_addr:08X}\t{pair.pc_addr:08X}\t{pair.evidence}\t{pair.audit}\n".encode())
    return digest.hexdigest()[:20]


def _by_name(pairs: list[Pair]) -> dict[str, Pair | None]:
    """Unique names only. A repeated name is not a pair we will guess."""
    found: dict[str, Pair | None] = {}
    for pair in pairs:
        found[pair.name] = None if pair.name in found else pair
    return found


def _find_exe() -> Path | None:
    return _mod("pc_gc_anchors").find_exe()


def current_key() -> str | None:
    """Key for the exe and supported list on disk, or None when either is missing."""
    exe = _find_exe()
    pairs = supported_pairs()
    if exe is None or not pairs:
        return None
    try:
        return cache_key(file_sha256(exe), pairs)
    except OSError:
        return None


def cache_dir(key: str | None = None) -> Path | None:
    key = current_key() if key is None else key
    if key is None:
        return None
    path = cache_root() / key
    manifest = path / "manifest.json"
    if not manifest.is_file():
        return None
    try:
        data = json.loads(manifest.read_text())
    except (OSError, ValueError):
        return None
    return path if data.get("key") == key else None


def _body_path(directory: Path, pair: Pair) -> Path:
    return directory / "bodies" / f"{pair.gc_addr:08X}.c"


def _body_sha(path: Path) -> str | None:
    if not path.is_file():
        return None
    try:
        return file_sha256(path)[:16]
    except OSError:
        return None


def stamp_token(name: str) -> str:
    """Identity of NAME's PC-decompile input, stored in the pack's asm.stamp.

    `none` for anything that is not a unique supported pair. Otherwise the cache
    key plus the body hash, or a stable absent/failed marker. A cache rebuild
    changes the token, so gap-1 refresh rewrites the pack file.
    """
    pair = _by_name(supported_pairs()).get(name)
    if pair is None:
        return "none"
    key = current_key()
    if key is None:
        return "supported:unavailable"
    directory = cache_root() / key
    manifest = _manifest(directory)
    if manifest is None:
        return f"supported:{key}:absent"
    failed = manifest.get("failed") or {}
    if f"0x{pair.gc_addr:08X}" in failed:
        return f"supported:{key}:failed"
    sha = _body_sha(_body_path(directory, pair))
    if sha is None:
        return f"supported:{key}:absent"
    return f"supported:{key}:{sha}"


def _manifest(directory: Path) -> dict | None:
    path = directory / "manifest.json"
    if not path.is_file():
        return None
    try:
        data = json.loads(path.read_text())
    except (OSError, ValueError):
        return None
    return data if isinstance(data, dict) else None


def _generated(path: Path) -> bool:
    try:
        head = path.read_text(encoding="utf-8", errors="replace")[:80]
    except OSError:
        return False
    return head.startswith(_GENERATED_PREFIXES)


def _evidence_block(pair: Pair) -> str:
    return (
        f"/* GC {pair.name} 0x{pair.gc_addr:08X} -> x86 0x{pair.pc_addr:08X}\n"
        f" * Pairing: {pair.evidence}\n"
        f" * Audit: {pair.audit}\n"
        " */\n"
    )


def render_pack(pair: Pair, body: str | None, pointer: Path | None, reason: str | None) -> str:
    parts = [BANNER, _evidence_block(pair), "\n"]
    if body is not None:
        parts.append(body if body.endswith("\n") else body + "\n")
        return "".join(parts)
    if pointer is not None:
        size = pointer.stat().st_size if pointer.is_file() else 0
        parts.append(
            f"/* Body is {size} bytes, over the {INLINE_LIMIT}-byte pack limit.\n"
            f" * Read it at: {pointer}\n"
            " */\n"
        )
        return "".join(parts)
    parts.append(
        f"/* No decompile in the batch cache ({reason}). Nothing was guessed.\n"
        " * Build the cache once with: python3 tools/ghidra_decompile.py cache-pc\n"
        " */\n"
    )
    return "".join(parts)


def _lookup_pair(name: str, addr: int | None) -> Pair | None:
    pairs = supported_pairs()
    if addr is not None:
        for pair in pairs:
            if pair.gc_addr == addr:
                return pair
        return None
    return _by_name(pairs).get(name)


def install(name: str, task_dir: Path, addr: int | None = None) -> Path | None:
    """Write TASK_DIR/jp_ghidra.c for one supported pair. Never runs Ghidra.

    Returns the pack file, or None when NAME is not a supported pair (a previous
    generated file is removed in that case). Missing cache, exe or Ghidra becomes
    a short note in the file.
    """
    dest = Path(task_dir) / PACK_NAME
    pair = _lookup_pair(name, addr)
    if pair is None:
        if dest.is_file() and _generated(dest):
            dest.unlink()
        return None
    key = current_key()
    directory = cache_root() / key if key else None
    manifest = _manifest(directory) if directory is not None else None
    body_file = _body_path(directory, pair) if directory is not None else None
    text: str | None = None
    pointer: Path | None = None
    reason = "Japanese PC exe or supported-pair list is not available"
    if key is None:
        pass
    elif manifest is None:
        reason = "cache not built for this exe and pair list"
    elif body_file is not None and body_file.is_file():
        raw = body_file.read_text(encoding="utf-8", errors="replace")
        if len(raw.encode()) <= INLINE_LIMIT:
            text = raw
        else:
            pointer = body_file
        reason = None
    else:
        failed = (manifest.get("failed") or {}).get(f"0x{pair.gc_addr:08X}")
        reason = f"decompile failed: {failed}" if failed else "cache has no body for this address"
    dest.parent.mkdir(parents=True, exist_ok=True)
    dest.write_text(render_pack(pair, text, pointer, reason))
    return dest


def donor_lines(addr: int) -> list[str]:
    """Lines for donor_evidence.md. Empty unless ADDR is a supported pair."""
    pair = next((row for row in supported_pairs() if row.gc_addr == addr), None)
    if pair is None:
        return []
    return [
        f"`{PACK_NAME}` is the 32-bit MSVC x86 decompile of this supported pair"
        " (or a path to it, when the body is large).",
        "Struct offsets, calling convention and register use do not transfer;"
        " only control flow, constants and strings are evidence. Target assembly decides.",
        f"Audit: {pair.audit}.",
    ]


def _write_json(path: Path, data: dict) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    tmp = path.with_name(f".{path.name}.{os.getpid()}.tmp")
    tmp.write_text(json.dumps(data, indent=2) + "\n")
    tmp.replace(path)


def _complete(directory: Path, key: str, count: int) -> bool:
    data = _manifest(directory)
    return bool(data and data.get("key") == key and data.get("count") == count
                and (directory / "bodies").is_dir())


def build(timeout: int = 60, force: bool = False) -> int:
    """Decompile every supported pair in one headless Ghidra pass. Packs do not call this."""
    import fcntl

    gd = _mod("ghidra_decompile")
    pc_gc_anchors = _mod("pc_gc_anchors")

    exe = pc_gc_anchors.find_exe()
    if exe is None:
        print("error: the Japanese PC exe is not present here or in the primary checkout"
              " (docs/research.md#pc-builds)", file=sys.stderr)
        return 2
    try:
        gd.find_analyze_headless()
    except SystemExit as exc:
        print(exc, file=sys.stderr)
        return 2
    problem = pc_gc_anchors.ensure_tables(exe)
    if problem:
        print(f"error: {problem}", file=sys.stderr)
        return 2
    _pairs_memo.clear()
    pairs = supported_pairs()
    if not pairs:
        print("error: no supported pairs in gc_pc_anchors.tsv", file=sys.stderr)
        return 2
    key = cache_key(file_sha256(exe), pairs)
    root = cache_root()
    root.mkdir(parents=True, exist_ok=True)
    lock_path = root / ".build.lock"
    with lock_path.open("a") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        dest = root / key
        if not force and _complete(dest, key, len(pairs)):
            print(f"pc decompile cache ready: {dest} ({len(pairs)} supported pairs)")
            return 0
        started = time.perf_counter()
        try:
            if not gd.pc_ready():
                print("importing the Japanese PC exe (about 2 minutes)...")
                rc = gd.cmd_setup_pc(argparse.Namespace(
                    force=False, analysis_timeout=1800, max_cpu=gd.shared_jobs.default_jobs()))
                if rc:
                    return rc
            gd.check_location()
            _exe, tables, names = gd.pc_context()
            apply = gd.write_pc_names(tables, names)
            staging = root / f".{key}.partial"
            if staging.exists():
                shutil.rmtree(staging)
            bodies = staging / "bodies"
            bodies.mkdir(parents=True)
            jobs = staging / "jobs.txt"
            jobs.write_text("".join(
                f"0x{pair.pc_addr:08X}={_body_path(staging, pair)}\n" for pair in pairs))
            print(f"decompiling {len(pairs)} supported pairs in one Ghidra pass...")
            log = gd.headless(
                ["-process", exe.name, "-noanalysis", *(apply or ["-readOnly"]),
                 "-postScript", "ExportFunctionDecomp.java", "--create", "--jobs", str(jobs),
                 str(timeout)],
                quiet=False, stream=True, project=(gd.PC_PROJECT_DIR, gd.PC_PROJECT_NAME))
            if apply:
                gd.PC_STAMP.write_text(hashlib.sha1(gd.PC_NAMES.read_bytes()).hexdigest())
        except SystemExit as exc:
            print(exc, file=sys.stderr)
            return 1
        failed: dict[str, str] = {}
        wrote = 0
        for line in log.splitlines():
            if "ExportFunctionDecomp.java>" not in line:
                continue
            msg = line.split("> ", 1)[-1].replace("(GhidraScript)", "").strip()
            if msg.startswith("wrote "):
                wrote += 1
            elif msg.startswith("error:"):
                # "error: decompile failed for 0xADDR: reason" or "error: function not found: 0xADDR"
                addr = ""
                for token in msg.replace(":", " ").split():
                    if token.lower().startswith("0x") and len(token) >= 4:
                        addr = token
                        break
                if addr:
                    failed[addr.lower()] = msg
        # Map failures recorded by x86 address back to the GC address the pack looks up.
        by_pc = {f"0x{pair.pc_addr:08x}": pair for pair in pairs}
        failed_gc = {}
        for addr, message in failed.items():
            pair = by_pc.get(addr)
            if pair is not None and not _body_path(staging, pair).is_file():
                failed_gc[f"0x{pair.gc_addr:08X}"] = message
        missing = [pair for pair in pairs
                   if f"0x{pair.gc_addr:08X}" not in failed_gc
                   and not _body_path(staging, pair).is_file()]
        for pair in missing:
            failed_gc[f"0x{pair.gc_addr:08X}"] = "no output"
        elapsed = time.perf_counter() - started
        _write_json(staging / "manifest.json", {
            "version": 1,
            "key": key,
            "exe_sha256": file_sha256(exe),
            "count": len(pairs),
            "wrote": wrote,
            "failed": failed_gc,
            "seconds": round(elapsed, 3),
        })
        if dest.exists():
            shutil.rmtree(dest)
        staging.rename(dest)
        _sha_memo.clear()
        print(f"pc decompile cache: {wrote} bodies, {len(failed_gc)} failed,"
              f" {elapsed:.1f}s, {dest}")
        return 0 if not failed_gc else 1


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("command", choices=("status",), nargs="?", default="status")
    args = parser.parse_args(argv)
    if args.command == "status":
        pairs = supported_pairs()
        key = current_key()
        directory = cache_dir(key) if key else None
        print(f"supported pairs: {len(pairs)}")
        print(f"cache key: {key or 'unavailable'}")
        if directory is None:
            print("cache: absent")
            return 0
        data = _manifest(directory) or {}
        print(f"cache: {directory}")
        print(f"wrote: {data.get('wrote')}  failed: {len(data.get('failed') or {})}"
              f"  seconds: {data.get('seconds')}")
        return 0
    return 2


if __name__ == "__main__":
    sys.exit(main())
