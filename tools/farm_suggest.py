#!/usr/bin/env python3
"""Ask a model for a few source edits of one plateaued farm target, then score them.

    python3 tools/farm_suggest.py NAME --farm DIR --model-cmd 'claude -p --bare --model haiku --tools ""'

The unattended farm does not run this. Nothing is sent to a model unless --model-cmd
or LSW1_FARM_SUGGEST_CMD is set. The command reads the prompt on stdin and writes
candidates on stdout in this form, with no other text:

    ===CANDIDATE 1===
    <the target function's definition>
    ===CANDIDATE 2===
    <the target function's definition>
    ===END===

The prompt carries only the target function and the file-scope declarations it uses
(types, externs, prototypes, tables); each candidate is spliced back into the full base.c
with score_fn.splice_body before it is compiled. `--whole-file` restores the old exchange:
the whole base.c in the prompt and whole files back.

Each candidate is compiled with the target's compile.sh and scored with the permuter's
scorer, run with the permuter's own command-line defaults (the integer in output-N
directories). The assembly listing in the prompt is
verify_fn.render, the same TARGET/MINE rows score_fn.py --diff prints. A candidate that
compiles and scores at least as well as the seed (lower is better) is saved under
NAME/suggest/bases/ and as output-SCORE-N. The best of those replaces base.c, unless a
permuter is running for NAME: then the files stay under suggest/ and the next
farm_yield.prepare copies the best one into place. A score of 0 is an output-0*
directory, which plan.py already reports as the permuter-wins item.

Rounds, candidates, prompt bytes and the model-command timeout are bounded.
"""

from __future__ import annotations

import argparse
import contextlib
import io
import json
import os
import re
import shlex
import shutil
import subprocess
import sys
import tempfile
import time
from dataclasses import dataclass
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import farm_yield  # noqa: E402
import permute_objdump  # noqa: E402
import permute_review  # noqa: E402
import permute_setup as ps  # noqa: E402
import score_fn  # noqa: E402
import variant_search  # noqa: E402
import verify_fn as vf  # noqa: E402

ENV = "LSW1_FARM_SUGGEST_CMD"
DEFAULT_CANDIDATES = 8
MAX_CANDIDATES = 10
DEFAULT_ROUNDS = 1
DEFAULT_MAX_ROUNDS = 3
DEFAULT_PROMPT_BYTES = 48_000
DEFAULT_CANDIDATE_BYTES = 200_000
DEFAULT_TIMEOUT = 180
CANDIDATE = re.compile(r"^===CANDIDATE ([1-9][0-9]*)===$")
END = "===END==="
NAME = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*$")
NEEDED = ("base.c", "compile.sh", "target.o", "settings.toml", "permute.json")

# claude -p reads stdin when no prompt argument is given. --bare --tools "" keeps it
# from loading this checkout or editing files. Haiku is the cheap alias.
RECOMMENDED = 'claude -p --bare --model haiku --tools ""'


@dataclass
class Scored:
    score: int | None
    verdict: str
    exact: int | None
    target: int | None
    diff: str
    error: str | None


def parse_candidates(raw: str, expect: int, limit: int) -> list[str]:
    """The delimited block, or ValueError. Nothing before, between or after the markers."""
    if "\x00" in raw:
        raise ValueError("NUL in model output")
    if len(raw) > expect * limit + 4096:
        raise ValueError("model output exceeds the candidate size bound")
    raw = raw.replace("\r\n", "\n").replace("\r", "\n")
    lines = raw.splitlines()
    if lines and lines[-1] == "":
        raise ValueError("trailing blank line after the candidate block")
    if not lines or lines[-1] != END:
        raise ValueError("model output must end with ===END===")
    if any(line == END for line in lines[:-1]):
        raise ValueError("===END=== before the last line")
    bodies: list[str] = []
    buf: list[str] | None = None
    for line in lines[:-1]:
        mark = CANDIDATE.fullmatch(line)
        if mark:
            if buf is not None:
                bodies.append("\n".join(buf) + "\n")
            elif any(part.strip() for part in (buf or [])):
                raise ValueError("text before the first candidate")
            number = int(mark.group(1))
            if number != len(bodies) + 1:
                raise ValueError(f"candidate {number} is out of order")
            buf = []
            continue
        if buf is None:
            if line.strip():
                raise ValueError("text before the first candidate")
            continue
        if line.startswith("===CANDIDATE ") or line.startswith("===END"):
            raise ValueError("delimiter inside a candidate")
        buf.append(line)
    if buf is None:
        raise ValueError("no candidates")
    bodies.append("\n".join(buf) + "\n")
    if len(bodies) != expect:
        raise ValueError(f"expected {expect} candidates, got {len(bodies)}")
    if any(not text.strip() for text in bodies):
        raise ValueError("empty candidate")
    if any(len(text.encode()) > limit for text in bodies):
        raise ValueError("a candidate exceeds the size bound")
    if len(set(bodies)) != len(bodies):
        raise ValueError("duplicate candidate")
    return bodies


def prompt_for(source: str, scored: Scored, candidates: int, limit: int) -> str:
    diff = scored.diff.strip()
    header = (
        "Improve this C translation unit so the ProDG GCC build matches the GameCube target.\n"
        f"The permuter score is an integer; lower is better. The current score is {scored.score}.\n"
        f"Exact instructions: {scored.exact}/{scored.target}. Verdict: {scored.verdict}.\n"
        "\n"
        f"Return exactly {candidates} complete candidate files. Each one is the whole file\n"
        "after one specific edit: types, signedness, declaration order, temporaries, volatile,\n"
        "loop shape, or an inline helper. The candidates must differ from each other and from\n"
        "the current file. Do not include commentary, markdown fences or tool calls.\n"
        "\n"
        "The only bytes on stdout are:\n"
        "\n"
        "===CANDIDATE 1===\n"
        "<entire file>\n"
        "===CANDIDATE 2===\n"
        "<entire file>\n"
        "...\n"
        "===END===\n"
        "\n"
        "Assembly diff from score_fn.py --diff. Each row is TARGET then MINE. `!!` is a mismatch.\n"
        "\n"
    )
    tail = "\nCurrent source:\n\n" + source
    if not source.endswith("\n"):
        tail += "\n"
    return fit_prompt(header, diff, tail, limit)


def declared_names(item: permute_review.Item) -> set[str]:
    """Names a top-level item introduces: its own, struct/enum tags and enum constants."""
    names = {item.name.split()[-1]} if item.kind != "other" else set()
    toks = item.toks
    # Only a type item defines a tag; `struct T *` in a prototype's parameters only uses it.
    for i, tok in enumerate(toks[:-1] if item.kind in ("struct", "union", "enum", "typedef") else []):
        if tok in ("struct", "union", "enum") and permute_review.is_ident(toks[i + 1]):
            names.add(toks[i + 1])
    if item.kind == "enum" or (item.kind == "typedef" and "enum" in toks):
        names |= {t for t in toks if permute_review.is_ident(t)}
    return names


def used_names(toks: list[str]) -> set[str]:
    """Identifiers a token run refers to. Member names after `.`/`->` and the declarators
    inside a struct body (an identifier followed by `;`, `[`, `:` or `,`) are not uses."""
    names: set[str] = set()
    depth = 0
    for i, tok in enumerate(toks):
        if tok == "{":
            depth += 1
        elif tok == "}":
            depth = max(0, depth - 1)
        if not permute_review.is_ident(tok):
            continue
        if i and toks[i - 1] in (".", "->"):
            continue
        nxt = toks[i + 1] if i + 1 < len(toks) else ""
        if depth and nxt in (";", "[", ":", ",") and toks[i - 1] not in ("struct", "union", "enum"):
            continue
        names.add(tok)
    return names


def scoped_parts(source: str, name: str) -> tuple[str, str]:
    """(declarations the function uses, the function definition), both from SOURCE.

    The definition is SOURCE's own text. The declarations come from the same token parse
    permute_review uses, normalised: types, externs, prototypes, tables and the helpers the
    function reaches directly or through other declarations, in file order. Another function's
    definition is kept in full only when it is static or inline (the compiler may inline it);
    otherwise its prototype stands in."""
    try:
        fn = variant_search.find_function(source, name)
    except variant_search.VariantError as exc:
        raise ValueError(str(exc)) from exc
    definition = source[len(fn.before):len(source) - len(fn.tail) + 1]
    toks = permute_review.tokenize(definition)
    brace = toks.index("{") if "{" in toks else len(toks)
    # The definition's own name is not a use (dispatch tables list every function), unless the body recurses.
    needed = (used_names(toks[:brace]) - {name}) | used_names(toks[brace:])
    items = [it for it in permute_review.parse(source) if not (it.kind == "def" and it.name == name)]
    chosen: set[int] = set()
    changed = True
    while changed:
        changed = False
        for index, item in enumerate(items):
            if index in chosen or item.kind == "other" or not (declared_names(item) & needed):
                continue
            chosen.add(index)
            needed |= used_names(item.toks)
            changed = True
    lines = []
    for index in sorted(chosen):
        item = items[index]
        toks = item.toks
        if item.kind == "def" and not ({"static", "inline", "__inline", "__inline__"} & set(permute_review.header(toks))):
            toks = permute_review.header(toks) + [";"]
        text = permute_review.format_text(permute_review.sort_leading_qualifiers(permute_review.normalize(toks)))
        if text not in lines:  # the permuter's base repeats an extern once per use
            lines.append(text)
    return "\n".join(lines), definition


def splice_candidate(source: str, name: str, body: str) -> str:
    """SOURCE with its definition of NAME replaced by BODY (score_fn.splice_body)."""
    try:
        variant_search.find_function(body, name)
    except variant_search.VariantError as exc:
        raise ValueError(f"candidate does not define {name}") from exc
    try:
        with contextlib.redirect_stderr(io.StringIO()):
            return score_fn.splice_body(source, name, body)
    except variant_search.VariantError as exc:
        raise ValueError(str(exc)) from exc


def scoped_prompt_for(name: str, source: str, scored: Scored, candidates: int, limit: int) -> str:
    """The function-scoped prompt: the definition and the declarations it uses, not the file."""
    decls, definition = scoped_parts(source, name)
    header = (
        f"Improve the C function `{name}` so the ProDG GCC build matches the GameCube target.\n"
        f"The permuter score is an integer; lower is better. The current score is {scored.score}.\n"
        f"Exact instructions: {scored.exact}/{scored.target}. Verdict: {scored.verdict}.\n"
        "\n"
        f"Return exactly {candidates} replacement definitions of `{name}`. Each one is the complete\n"
        "function (signature and body) after one specific edit: types, signedness, declaration\n"
        "order, temporaries, volatile, loop shape, or an inline helper. The candidates must differ\n"
        "from each other and from the current function. Each is spliced into the file in place of\n"
        f"the current `{name}`; the declarations below stay as they are, so only add a file-scope\n"
        "declaration or static helper before the function if the edit needs a new one. Do not\n"
        "include commentary, markdown fences or tool calls.\n"
        "\n"
        "The only bytes on stdout are:\n"
        "\n"
        "===CANDIDATE 1===\n"
        "<function definition>\n"
        "===CANDIDATE 2===\n"
        "<function definition>\n"
        "...\n"
        "===END===\n"
        "\n"
        "Assembly diff from score_fn.py --diff. Each row is TARGET then MINE. `!!` is a mismatch.\n"
        "\n"
    )
    tail = f"\nDeclarations the function uses (unchanged):\n\n{decls}\n\nCurrent function:\n\n{definition}\n"
    return fit_prompt(header, scored.diff.strip(), tail, limit)


def fit_prompt(header: str, diff: str, tail: str, limit: int) -> str:
    """HEADER + DIFF + TAIL within LIMIT bytes: the diff is what gives way, never the source."""
    room = limit - len(header.encode()) - len(tail.encode())
    if room < 0:
        raise ValueError(f"source does not fit in the {limit}-byte prompt bound")
    encoded = diff.encode()
    note = ""
    if len(encoded) > room:
        note = "\n... diff truncated to fit the prompt bound ...\n"
        room -= len(note.encode())
        if room < 0:
            raise ValueError(f"source does not fit in the {limit}-byte prompt bound")
        diff = encoded[:room].decode(errors="ignore")
    text = header + diff + note + tail
    if len(text.encode()) > limit:
        raise ValueError(f"prompt is {len(text.encode())} bytes, bound is {limit}")
    return text


def objdump_command(directory: Path) -> str:
    match = re.search(r"(?m)^objdump_command\s*=\s*(.+?)\s*$", (directory / "settings.toml").read_text())
    if not match:
        raise vf.ToolError(f"{directory / 'settings.toml'} has no objdump_command")
    command = json.loads(match.group(1))
    if not isinstance(command, str) or not command:
        raise vf.ToolError(f"{directory.name}: objdump_command is empty")
    return command


# The scorer settings of `permuter.py DIR` with no scoring flags. They are not the
# `Scorer`/`Options` constructor defaults: `--no-ignore-branch-targets` is a store_false flag,
# so the command line scores with ign_branch_targets=True while `Options` says False. Passing
# the constructor default rescored Action_EngageOpponent's output-630 at 639 (2026-12-01).
PERMUTER_SCORER = dict(stack_differences=False, algorithm="difflib", debug_mode=False, ign_branch_targets=True)


def permuter_score(directory: Path, obj: Path) -> int:
    """The integer decomp-permuter writes into output-N, via its own scorer."""
    checkout = ps.permuter_checkout()
    if not (checkout / "src" / "scorer.py").is_file():
        raise vf.ToolError(f"decomp-permuter not found at {checkout}; run bash tools/fetch_permuter.sh")
    if str(checkout) not in sys.path:
        sys.path.insert(0, str(checkout))
    from src.scorer import Scorer
    scorer = Scorer(str(directory / "target.o"), objdump_command=objdump_command(directory), **PERMUTER_SCORER)
    score, _digest = scorer.score(str(obj))
    return int(score)


def score_text(directory: Path, text: str) -> Scored:
    """Compile with the farm directory's compile.sh and score that object."""
    meta = json.loads((directory / "permute.json").read_text())
    with tempfile.TemporaryDirectory(prefix="farm_suggest_") as tmp:
        src, obj = Path(tmp) / "cand.c", Path(tmp) / "cand.o"
        src.write_text(text)
        compiled = subprocess.run(["bash", str(directory / "compile.sh"), str(src), "-o", str(obj)],
                                  capture_output=True, text=True)
        if compiled.returncode != 0:
            err = (compiled.stdout + compiled.stderr).strip()
            return Scored(None, "ERROR", None, None, "", err[-1500:] or "compile failed")
        try:
            score = permuter_score(directory, obj)
            args = permute_objdump.verify_args(meta["name"], obj, meta.get("compiled_symbol"))
            rep, target, mine, tdis, mdis, *_rest = vf.verify(args)
        except (vf.ToolError, OSError, ValueError, subprocess.SubprocessError) as exc:
            return Scored(None, "ERROR", None, None, "", str(exc).strip()[-1500:])
    listing = "\n".join(vf.render(rep, target, mine, tdis, mdis, False))
    return Scored(score, rep.verdict, rep.exact_insns, rep.target_insns, listing, None)


def seed_text(directory: Path) -> str:
    """base.c, or the best saved output when that score is already lower than the base."""
    text = (directory / "base.c").read_text()
    best = farm_yield.best_output(directory)
    if best is None:
        return text
    header = (directory / "overnight.log").read_bytes()[:4000] if (directory / "overnight.log").is_file() else b""
    match = re.search(rb"base score = (\d+)", header)
    base_score = int(match.group(1)) if match else None
    if base_score is None or best[0] < base_score:
        return (best[1] / "source.c").read_text()
    return text


def target_running(name: str) -> bool:
    import permwatch
    if permwatch.running([name]):
        return True
    needle = name.encode() + b"\0"
    for cmd in Path("/proc").glob("[0-9]*/cmdline"):
        try:
            data = cmd.read_bytes()
        except OSError:
            continue
        if b"permuter.py" in data and needle in data:
            return True
    return False


def write_output(directory: Path, score: int, text: str) -> Path:
    """The same output-SCORE-N layout decomp-permuter writes. The counter skips existing dirs."""
    ctr = 1
    while True:
        dest = directory / f"output-{score}-{ctr}"
        try:
            dest.mkdir()
            break
        except FileExistsError:
            ctr += 1
    (dest / "source.c").write_text(text)
    (dest / "score.txt").write_text(f"{score}\n")
    return dest


def install_base(directory: Path, text: str, output: Path) -> None:
    if (directory / "base.c").read_text() != text:
        shutil.copyfile(directory / "base.c", directory / "base.prev.c")
        (directory / "base.c").write_text(text)
        (directory / "base_plain.c").unlink(missing_ok=True)
    meta_path = directory / "permute.json"
    meta = json.loads(meta_path.read_text())
    meta.update(focus_regions=0, reseeded_from=output.name)
    meta_path.write_text(json.dumps(meta, indent=2) + "\n")


def install_pending(directory: Path, now: float) -> bool:
    """Copy the best unused suggest/bases file onto base.c. Returns whether it did."""
    meta_path = directory / "permute.json"
    try:
        meta = json.loads(meta_path.read_text())
    except (OSError, ValueError):
        return False
    pending = [item for item in meta.get("suggest_pending") or [] if isinstance(item, dict)]
    best_out = farm_yield.best_output(directory)
    best_score = best_out[0] if best_out else None
    choice = None
    for item in pending:
        if item.get("used") or not isinstance(item.get("score"), int):
            continue
        if best_score is not None and item["score"] > best_score:
            continue
        if choice is None or (item["score"], item.get("path", "")) < (choice["score"], choice.get("path", "")):
            choice = item
    if choice is None:
        return False
    src = directory / str(choice.get("path", ""))
    try:
        text = src.read_text()
    except OSError:
        choice["used"] = True
        meta_path.write_text(json.dumps(meta, indent=2) + "\n")
        return False
    if (directory / "base.c").read_text() == text:
        choice["used"] = True
        meta_path.write_text(json.dumps(meta, indent=2) + "\n")
        return False
    output = write_output(directory, choice["score"], text)
    install_base(directory, text, output)
    meta = json.loads(meta_path.read_text())
    # This round's other candidates are already on disk; do not rotate them over the best.
    for item in meta.get("suggest_pending") or []:
        item["used"] = True
    meta_path.write_text(json.dumps(meta, indent=2) + "\n")
    farm_yield.event(directory.parent, "suggest-install", directory.name, int(now), f"score={choice['score']}")
    return True


def public_error(text: str) -> str:
    text = re.sub(r"(?i)(api[_-]?key|token|authorization|bearer)\s*[=:]\s*\S+", r"\1=<redacted>", text)
    text = re.sub(r"\b[A-Za-z0-9_\-]{40,}\b", "<redacted>", text)
    return " ".join(text.split())[:180]


def run_model(command: str, prompt: str, timeout: float) -> subprocess.CompletedProcess[str]:
    return subprocess.run(shlex.split(command), input=prompt, text=True, capture_output=True,
                          timeout=timeout, cwd=ps.ROOT)


def load_meta(directory: Path) -> dict:
    meta = json.loads((directory / "permute.json").read_text())
    if not isinstance(meta, dict):
        raise ValueError("permute.json is not an object")
    return meta


def save_meta(directory: Path, meta: dict) -> None:
    (directory / "permute.json").write_text(json.dumps(meta, indent=2) + "\n")


def log_round(farm: Path, name: str, now: float, round_no: int, kept: int,
              best: int | None, seed: int | None, installed: bool, error: str | None = None) -> None:
    words = ["suggest", name, int(now), f"round={round_no}", f"kept={kept}",
             f"best={best if best is not None else 'none'}", f"seed={seed if seed is not None else 'none'}",
             f"installed={1 if installed else 0}"]
    if error:
        words.append(f"error={error}")
    farm_yield.event(farm, *words)


def change_summary(name: str, before: str, after: str) -> list[str]:
    try:
        body = permute_review.body_diff(before, after, name)
        decls = permute_review.declaration_diff(before, after, name)
    except (ValueError, re.error):
        return []
    lines = []
    if decls:
        lines.append("declarations: " + ", ".join(
            f"{permute_review.KIND_LABEL[d['kind']]} {d['name']}" for d in decls[:4]))
    if body:
        lines.extend(body[:6])
    return lines


def build_prompt(name: str, source: str, seed: Scored, candidates: int, prompt_bytes: int,
                 whole_file: bool) -> str:
    if whole_file:
        return prompt_for(source, seed, candidates, prompt_bytes)
    return scoped_prompt_for(name, source, seed, candidates, prompt_bytes)


def run_round(name: str, farm: Path, command: str, candidates: int, prompt_bytes: int,
              candidate_bytes: int, timeout: float, now: float, whole_file: bool = False) -> int:
    directory = farm / name
    missing = [part for part in NEEDED if not (directory / part).is_file()]
    if missing:
        print(f"farm_suggest: {directory} is missing {', '.join(missing)}", file=sys.stderr)
        return 1
    previous = len(farm_yield.history(farm).get(name, farm_yield.History()).suggestions)
    round_no = previous + 1
    source = seed_text(directory)
    seed = score_text(directory, source)
    if seed.score is None:
        print(f"farm_suggest: {name}: seed does not score: {public_error(seed.error or '')}", file=sys.stderr)
        return 1
    try:
        prompt = build_prompt(name, source, seed, candidates, prompt_bytes, whole_file)
    except ValueError as exc:
        print(f"farm_suggest: {name}: {exc}", file=sys.stderr)
        return 2
    print(f"{name}: seed score {seed.score}; prompt {len(prompt.encode())} bytes "
          f"({'whole file' if whole_file else 'function scoped'}, source {len(source.encode())} bytes)")
    suggest = directory / "suggest"
    suggest.mkdir(exist_ok=True)
    (suggest / f"round-{round_no:03d}-prompt.txt").write_text(prompt)
    try:
        proc = run_model(command, prompt, timeout)
    except subprocess.TimeoutExpired:
        log_round(farm, name, now, round_no, 0, None, seed.score, False, "timeout")
        print(f"farm_suggest: {name}: model command timed out after {timeout:g}s", file=sys.stderr)
        return 1
    except (OSError, ValueError) as exc:
        print(f"farm_suggest: {name}: model command failed: {public_error(str(exc))}", file=sys.stderr)
        return 1
    raw = proc.stdout or ""
    (suggest / f"round-{round_no:03d}.out").write_text(raw[: candidate_bytes * candidates + 4096])
    if proc.returncode != 0:
        log_round(farm, name, now, round_no, 0, None, seed.score, False, "model")
        print(f"farm_suggest: {name}: model command exited {proc.returncode}: "
              f"{public_error(proc.stderr or proc.stdout or '')}", file=sys.stderr)
        return 1
    try:
        texts = parse_candidates(raw, candidates, candidate_bytes)
        if not whole_file:
            texts = [splice_candidate(source, name, text) for text in texts]
            if len(set(texts)) != len(texts):
                raise ValueError("two candidates splice to the same file")
        if any(text == source for text in texts):
            raise ValueError("a candidate is identical to the seed")
    except ValueError as exc:
        log_round(farm, name, now, round_no, 0, None, seed.score, False, "parse")
        print(f"farm_suggest: {name}: {exc}", file=sys.stderr)
        return 1
    scored: list[tuple[str, Scored]] = []
    for index, text in enumerate(texts, start=1):
        result = score_text(directory, text)
        scored.append((text, result))
        detail = result.error if result.score is None else f"score {result.score} {result.verdict} {result.exact}/{result.target}"
        print(f"{name}: candidate {index}: {public_error(detail or '')}")
    kept = [(text, result) for text, result in scored if result.score is not None and result.score <= seed.score]
    best = min((result.score for _text, result in kept), default=None)
    running = target_running(name)
    bases = suggest / "bases"
    bases.mkdir(exist_ok=True)
    (bases / "000.c").write_text(source)
    pending = []
    outputs = []
    for index, (text, result) in enumerate(kept, start=1):
        path = bases / f"{index:03d}.c"
        path.write_text(text)
        item = {"path": str(path.relative_to(directory)), "score": result.score, "used": False}
        pending.append(item)
        if not running:
            outputs.append(write_output(directory, result.score, text))
        for line in change_summary(name, source, text):
            print(f"{name}: kept {result.score}: {line}")
    installed = False
    meta = load_meta(directory)
    meta["suggestion_rounds"] = round_no
    meta["suggestion_kept"] = len(kept)
    meta["suggestion_seed"] = seed.score
    if running:
        meta["suggest_pending"] = pending
        print(f"{name}: permuter is running; {len(kept)} base(s) held under {bases} until the next farm prepare")
    elif kept:
        winner = min(range(len(kept)), key=lambda i: (kept[i][1].score, i))
        install_base(directory, kept[winner][0], outputs[winner])
        meta = load_meta(directory)
        meta["suggestion_rounds"] = round_no
        meta["suggestion_kept"] = len(kept)
        meta["suggestion_seed"] = seed.score
        for item in pending:
            item["used"] = True
        meta["suggest_pending"] = pending
        installed = True
        print(f"{name}: installed score {kept[winner][1].score} as {outputs[winner].name} and base.c "
              f"(seed {seed.score})")
    else:
        meta["suggest_pending"] = []
        print(f"{name}: no candidate scored {seed.score} or better")
    save_meta(directory, meta)
    log_round(farm, name, now, round_no, len(kept), best, seed.score, installed)
    if best == 0 and any(path.is_dir() for path in directory.glob("output-0*")):
        print(f"MATCH {name}: score 0 is a farm win (plan item permuter-wins).")
        print(f"port: python3 tools/permute_review.py {name} --root {farm}")
    elif best == 0:
        print(f"{name}: score 0 is held until prepare publishes output-0*")
    return 0


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("name", help="farm target directory name")
    parser.add_argument("--farm", type=Path, help="farm directory (default: the shared permute-farm)")
    parser.add_argument("--model-cmd", help=f"command that reads the prompt on stdin (or ${ENV})")
    parser.add_argument("--candidates", type=int, default=DEFAULT_CANDIDATES,
                        help=f"candidates required from the model, 1..{MAX_CANDIDATES} (default {DEFAULT_CANDIDATES})")
    parser.add_argument("--rounds", type=int, default=DEFAULT_ROUNDS, help="rounds to run now (default 1)")
    parser.add_argument("--max-rounds", type=int, default=DEFAULT_MAX_ROUNDS,
                        help=f"rounds recorded for this target, including earlier ones (default {DEFAULT_MAX_ROUNDS})")
    parser.add_argument("--prompt-bytes", type=int, default=DEFAULT_PROMPT_BYTES,
                        help=f"prompt size bound (default {DEFAULT_PROMPT_BYTES})")
    parser.add_argument("--candidate-bytes", type=int, default=DEFAULT_CANDIDATE_BYTES,
                        help=f"per-candidate size bound (default {DEFAULT_CANDIDATE_BYTES})")
    parser.add_argument("--timeout", type=float, default=DEFAULT_TIMEOUT, help=f"model command timeout in seconds (default {DEFAULT_TIMEOUT})")
    parser.add_argument("--whole-file", action="store_true",
                        help="send the whole base.c and take whole files back (default: the target function and "
                             "the declarations it uses, spliced back into base.c)")
    parser.add_argument("--show-prompt", action="store_true", help="print the prompt and exit; do not run a model")
    args = parser.parse_args(argv)
    if not NAME.fullmatch(args.name):
        parser.error("NAME must be a C identifier")
    if not 1 <= args.candidates <= MAX_CANDIDATES:
        parser.error(f"--candidates must be 1..{MAX_CANDIDATES}")
    if args.rounds < 1 or args.max_rounds < 1 or args.prompt_bytes < 1 or args.candidate_bytes < 1 or args.timeout <= 0:
        parser.error("rounds, sizes and timeout must be positive")
    import shared_work
    farm = (args.farm or shared_work.farm_dir()).resolve()
    if not farm.is_dir():
        print(f"farm_suggest: no farm directory {farm}", file=sys.stderr)
        return 1
    command = args.model_cmd or os.environ.get(ENV, "")
    if args.show_prompt:
        directory = farm / args.name
        source = seed_text(directory)
        seed = score_text(directory, source)
        if seed.score is None:
            print(f"farm_suggest: {args.name}: seed does not score: {public_error(seed.error or '')}", file=sys.stderr)
            return 1
        try:
            sys.stdout.write(build_prompt(args.name, source, seed, args.candidates, args.prompt_bytes,
                                          args.whole_file))
        except ValueError as exc:
            print(f"farm_suggest: {exc}", file=sys.stderr)
            return 2
        return 0
    if not command.strip():
        print("farm_suggest: no model command. Pass --model-cmd or set "
              f"{ENV}. Suggested, once that CLI is logged in:\n  {RECOMMENDED}", file=sys.stderr)
        return 2
    code = 0
    for _ in range(args.rounds):
        done = len(farm_yield.history(farm).get(args.name, farm_yield.History()).suggestions)
        if done >= args.max_rounds:
            print(f"farm_suggest: {args.name}: {done} suggestion rounds already recorded "
                  f"(--max-rounds {args.max_rounds})", file=sys.stderr)
            return 1
        code = run_round(args.name, farm, command, args.candidates, args.prompt_bytes,
                         args.candidate_bytes, args.timeout, time.time(), args.whole_file)
        if code != 0:
            return code
    return code


if __name__ == "__main__":
    sys.exit(main())
