#!/usr/bin/env python3
"""Read-only terminal monitor for a permute_long.sh queue.

    python3 tools/permwatch.py                    # TUI over the permute_long.sh queue
    python3 tools/permwatch.py --once             # print one snapshot and exit
    python3 tools/permwatch.py --targets A B,C    # explicit targets instead of the queue
    python3 tools/permwatch.py --unit NAME        # queue launched with permute_long.sh --unit NAME
    python3 tools/permwatch.py --farm            # shared permuter farm

The header reads `N done · K matched · R running · B pending`. Targets come from the
queue log (everything launched or skipped since its last `start` line) plus the pending
`backlog.txt`, so targets added with `permute_long.sh --add` appear; `queue_targets.txt`
is the fallback for a queue that has not started, and `--targets` overrides all of it.
The state of each is read from its `overnight.log`, `output-*` directories, the queue
log's `finish` lines and the running `permute_setup.py --run` processes. Use ↑/↓ to
inspect a function's search and best saved variant, d to toggle details, and q to quit.
"""
import argparse
import curses
import glob
import json
import os
import re
import sys
import time
from functools import lru_cache
from pathlib import Path

if __package__:
    from . import permute_review, shared_work
else:
    import permute_review
    import shared_work

DEFAULT_ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "work", "permute")
DEFAULT_UNIT = "lsw1-permute"
FARM_UNIT = "lsw1-permute-farm"
ITER = re.compile(rb"iteration (\d+), (\d+) errors,[^\r\n]*?score = (\d+|inf)(?=[\b\r\n\t ]|$)")
BASE = re.compile(rb"base score = (\d+)")
SOURCES = re.compile(rb"Will try (\d+) different base sources")
FINITE = re.compile(rb"Will run for (\d+) iterations")


def queue_path(root, unit, stem, ext="txt"):
    suffix = "" if unit == DEFAULT_UNIT else f"-{unit}"
    return os.path.join(root, f"{stem}{suffix}.{ext}")


def queue_file(root, unit):
    return queue_path(root, unit, "queue_targets")


def read_lines(path):
    try:
        with open(path, errors="replace") as f:
            return [line.rstrip("\n") for line in f]
    except OSError:
        return []


def queue_log(root, unit):
    """(ordered targets, finish info, skipped) from the queue log since its last start line."""
    lines = read_lines(queue_path(root, unit, "queue", "log"))
    start = max((i for i, line in enumerate(lines) if line.startswith("start ")), default=-1)
    order, finish, skipped = [], {}, set()
    for line in lines[start + 1:]:
        w = line.split()
        if len(w) < 2 or w[0] not in ("launch", "finish", "skip", "requeue"):
            continue
        if w[0] == "requeue":
            if w[1] in order:
                order.remove(w[1])
            continue
        if w[1] not in order:
            order.append(w[1])
        if w[0] == "skip":
            skipped.add(w[1])
        elif w[0] == "finish":
            finish[w[1]] = dict(p.split("=", 1) for p in w[2:] if "=" in p)
    return order, finish, skipped


def queue_alive(root, unit):
    try:
        pid = int(read(queue_path(root, unit, "queue", "pid")).strip() or 0)
        return pid > 0 and os.path.exists(f"/proc/{pid}")
    except (ValueError, OSError):
        return False


def load_queue(root, unit, explicit):
    """Targets plus the queue-log facts. Explicit targets ignore the log and backlog."""
    if explicit:
        names = [n for item in explicit for n in item.split(",") if n]
        return {"targets": list(dict.fromkeys(names)), "finish": {}, "skipped": set(), "pending": set(),
                "launched": set(), "alive": False}
    order, finish, skipped = queue_log(root, unit)
    pending = [n.strip() for n in read_lines(queue_path(root, unit, "backlog")) if n.strip()]
    pending = [n for n in dict.fromkeys(pending) if n not in order]
    if not order and not pending:
        pending = list(dict.fromkeys(n.strip() for n in read_lines(queue_file(root, unit)) if n.strip()))
    return {"targets": order + pending, "finish": finish, "skipped": skipped, "pending": set(pending),
            "launched": set(order), "alive": queue_alive(root, unit)}


def running(targets):
    """Map running target -> process start time."""
    live = {}
    for cmd in glob.glob("/proc/[0-9]*/cmdline"):
        try:
            with open(cmd, "rb") as f:
                c = f.read()
            if b"permute_setup.py" not in c or b"--run" not in c:
                continue
            start = os.stat(os.path.dirname(cmd)).st_ctime
        except OSError:
            continue
        for t in targets:
            if t.encode() + b"\0" in c:
                live[t] = min(live.get(t, start), start)
    return live


def read(path, tail=False, n=8192):
    try:
        with open(path, "rb") as f:
            if tail:
                f.seek(0, 2)
                f.seek(max(0, f.tell() - n))
            return f.read(n)
    except OSError:
        return b""


def target(root, t, live, now, info=None):
    d = os.path.join(root, t)
    log = os.path.join(d, "overnight.log")
    header = read(log)
    m = BASE.search(header)
    base = int(m.group(1)) if m else None
    its = ITER.findall(read(log, tail=True))
    outputs = [(score, Path(o)) for o in glob.glob(os.path.join(d, "output-*"))
               if (score := permute_review.output_score(Path(o))) is not None]
    output = min(outputs, default=None)
    best = output[0][0] if output else None
    if best is not None and base is not None:
        best = min(best, base)
    info = info or {"finish": {}, "skipped": set(), "pending": set(), "launched": set(), "alive": False}
    fin = info["finish"].get(t)
    if fin:
        if base is None and fin.get("base", "?").isdigit():
            base = int(fin["base"])
        if fin.get("best", "none").isdigit():
            best = int(fin["best"]) if best is None else min(best, int(fin["best"]))
    if best == 0:
        state = "match"
    elif t in live:
        state = "running"
    elif t in info["pending"]:
        state = "queued"
    elif t in info["launched"] and fin is None and t not in info["skipped"]:
        state = "running" if info["alive"] else "done"
    elif fin is not None or t in info["skipped"] or os.path.exists(log):
        state = "done"
    else:
        state = "queued"
    elapsed = int(now - live[t]) if t in live else 0
    sources = SOURCES.search(header)
    finite = FINITE.search(header)
    return {"name": t, "state": state, "base": base, "best": best if best is not None else base,
            "iters": int(its[-1][0]) if its else 0, "elapsed": elapsed,
            "errors": int(its[-1][1]) if its else 0, "recent": [score.decode() for _, _, score in its[-6:]],
            "random": bool(sources) or b"Defaulting to randomization" in header,
            "sources": int(sources[1]) if sources else None, "limit": int(finite[1]) if finite else None,
            "output": output[1] if output else None}


def hm(seconds):
    return f"{seconds // 3600}h{seconds // 60 % 60:02d}m"


def bar(done, total, width):
    width = max(4, width)
    filled = int(width * done / total) if total else 0
    return "━" * filled + "─" * (width - filled)


def progress(root, info):
    now = time.time()
    targets = info["targets"]
    live = running(targets)
    rows = [target(root, t, live, now, info) for t in targets]
    finished = sum(r["state"] in ("match", "done") for r in rows)
    matched = sum(r["state"] == "match" for r in rows)
    active = sum(r["state"] == "running" for r in rows)
    pending = sum(r["state"] == "queued" for r in rows)
    improved = [r for r in rows if r["state"] in ("running", "done") and r["base"] and r["best"] < r["base"]]
    lead = max(improved, key=lambda r: 1 - r["best"] / r["base"], default=None)
    status = f"{active} running"
    if lead:
        status += f" · best gain {lead['name']} {lead['base']}→{lead['best']}"
    if not active and not pending:
        status = "All targets finished"
    return finished, matched, len(rows), status, rows, active, pending


def headline(finished, matched, active, pending):
    return f"{finished} done · {matched} matched · {active} running · {pending} pending"


def line(r, details, name_width=32):
    glyph = {"match": "✓", "running": "●", "done": "·", "queued": "○"}[r["state"]]
    score = "no score" if r["base"] is None else f"{r['base']}→{r['best']}"
    if r["state"] == "queued":
        score = "queued"
    s = f"{glyph} {r['name'][:name_width]:<{name_width}} {score:>11}"
    if details and r["state"] == "running":
        s += f"  {r['iters']:>7,} it  {hm(r['elapsed'])}"
    return s


@lru_cache(maxsize=32)
def candidate_changes(name, base_path, source_path, base_mtime, source_mtime):
    """The modification times keep cached diffs valid when the farm reseeds or writes an output."""
    base = base_path.read_text(errors="replace")
    source = source_path.read_text(errors="replace")
    declarations = permute_review.declaration_diff(base, source, name)
    body = permute_review.body_diff(base, source, name)
    changed = [line for line in (body or [])[2:] if line.startswith(("+", "-"))]
    return declarations, changed, body is not None


def details_lines(root, row):
    name = row["name"]
    folder = Path(root) / name
    lines = [f"{name} · {row['state']}"]
    if row["state"] == "queued":
        return lines + ["Waiting for a slot."]
    try:
        meta = json.loads((folder / "permute.json").read_text())
    except (OSError, ValueError):
        meta = {}
    if not isinstance(meta, dict):
        meta = {}
    mode = []
    if row["random"]:
        mode.append("random source rewrites")
    if row["sources"] is not None:
        count = row["sources"]
        mode.append(f"{count:,} base {'variant' if count == 1 else 'variants'}")
    if row["limit"] is not None:
        mode.append(f"enumerating {row['limit']:,} macro variants")
    if focus := meta.get("focus_regions"):
        mode.append(f"{focus} marked focus {'region' if focus == 1 else 'regions'}")
    seed = meta.get("reseeded_from")
    if isinstance(seed, str) and (seed_score := permute_review.output_score(Path(seed))):
        mode.append(f"seeded from score {seed_score[0]}")
    rounds = meta.get("suggestion_rounds")
    if isinstance(rounds, int) and rounds > 0:
        mode.append("model suggestions")
        kept = meta.get("suggestion_kept")
        if isinstance(kept, int):
            mode.append(f"{kept} suggestion {'base' if kept == 1 else 'bases'} kept")
    if mode:
        lines.append("Search · " + " · ".join(mode))
    if row["iters"]:
        lines.append(f"{row['iters']:,} {'attempt' if row['iters'] == 1 else 'attempts'} · "
                     f"{row['errors']:,} compile {'error' if row['errors'] == 1 else 'errors'}")
        lines.append("Recent scores · " + "  ".join("error" if s == "inf" else s for s in row["recent"]))
    if not row["output"]:
        return lines + ["No saved variant yet." if row["state"] == "running" else "No saved variant."]
    output = row["output"]
    score = permute_review.output_score(output)[0]
    base, source = folder / "base.c", output / "source.c"
    lines.append(f"Best saved variant · score {score} vs current seed")
    try:
        decls, body, found = candidate_changes(meta.get("compiled_symbol") or name, base, source,
                                               base.stat().st_mtime_ns, source.stat().st_mtime_ns)
    except OSError:
        return lines + ["Source comparison unavailable."]
    if decls:
        changes = ", ".join(f"{permute_review.KIND_LABEL[d['kind']]} {d['name']}" for d in decls[:3])
        extra = f" and {len(decls) - 3} more" if len(decls) > 3 else ""
        lines.append(f"Declarations · {changes}{extra}")
    if body:
        lines.extend(body[:4])
        if len(body) > 4:
            lines.append(f"… {len(body) - 4} more changed lines")
    elif decls:
        change = decls[0]
        for key, sign in (("removed", "-"), ("added", "+")):
            if change[key]:
                lines.append(f"{sign} {' '.join(change[key][0].split())}")
    if not found:
        lines.append("Function body unavailable for comparison.")
    elif not body and not decls:
        lines.append("No source changes against this seed.")
    return lines


def draw(screen, root, unit, explicit):
    curses.curs_set(0)
    accent = normal = removed = 0
    if curses.has_colors():
        curses.start_color()
        curses.use_default_colors()
        # ANSI palette entries inherit the terminal's active theme, including light mode.
        curses.init_pair(1, curses.COLOR_GREEN, -1)
        curses.init_pair(2, curses.COLOR_CYAN, -1)
        curses.init_pair(3, curses.COLOR_RED, -1)
        accent, normal = curses.color_pair(1), curses.color_pair(2)
        removed = curses.color_pair(3)
    screen.bkgd(" ", curses.color_pair(0))
    screen.timeout(2000)
    show_details = True
    selected = None
    first = 0
    style = {"match": accent | curses.A_BOLD, "running": normal, "done": curses.A_DIM, "queued": curses.A_DIM}
    order = {"match": 0, "running": 1, "queued": 2, "done": 3}
    while True:
        screen.erase()
        height, width = screen.getmaxyx()
        finished, matched, total, status, rows, active, pending = progress(root, load_queue(root, unit, explicit))
        content_width = min(106, max(4, width - 4))
        left = max(0, (width - content_width) // 2)
        rows.sort(key=lambda r: order[r["state"]])
        index = next((i for i, r in enumerate(rows) if r["name"] == selected), None)
        if index is None and rows:
            index = next((i for i, r in enumerate(rows) if r["state"] == "running"), 0)
            selected = rows[index]["name"]
        lines = [("Permuter", curses.A_BOLD), ("", 0),
                 (bar(finished, total, content_width), accent),
                 (headline(finished, matched, active, pending), 0), (status, normal)]
        detail = details_lines(root, rows[index]) if show_details and index is not None else []
        detail = detail[:max(0, height - len(lines) - 5)]
        room = max(1, height - len(lines) - len(detail) - (3 if detail else 2))
        if index is not None:
            first = min(first, index, max(0, len(rows) - room))
            first = max(first, index - room + 1)
        name_width = min(32, max(8, content_width - 40))
        for i, row in enumerate(rows[first:first + room], start=first):
            attr = style[row["state"]] | (curses.A_REVERSE if i == index else 0)
            lines.append((line(row, True, name_width), attr))
        if detail:
            lines.append(("", 0))
            detail_style = {"+": accent, "-": removed}
            lines.append((detail[0], curses.A_BOLD))
            lines.extend((s, detail_style.get(s[:1], 0)) for s in detail[1:])
        hint = "d hide details" if show_details else "d details"
        lines.append((f"↑/↓ select · {hint} · q quit", curses.A_DIM))
        top = max(0, (height - len(lines) - 1) // 2)
        for offset, (text, attr) in enumerate(lines):
            if top + offset >= height - 1:
                break
            try:
                screen.addnstr(top + offset, left, text, min(content_width, max(0, width - left - 1)), attr)
            except curses.error:
                pass
        screen.refresh()
        key = screen.getch()
        if key in (ord("q"), ord("Q"), 27):
            return
        if key in (ord("d"), ord("D")):
            show_details = not show_details
        if index is not None and key in (curses.KEY_UP, curses.KEY_DOWN, ord("k"), ord("j")):
            step = -1 if key in (curses.KEY_UP, ord("k")) else 1
            selected = rows[min(max(0, index + step), len(rows) - 1)]["name"]


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--once", action="store_true", help="print a snapshot without opening a TUI")
    parser.add_argument("--details", action="store_true", help="include search and candidate details in --once output")
    parser.add_argument("--targets", nargs="+", metavar="NAME", help="targets to watch (space or comma separated)")
    parser.add_argument("--unit", help="permute_long.sh --unit name whose queue to read")
    directory = parser.add_mutually_exclusive_group()
    directory.add_argument("--root", default=DEFAULT_ROOT, help="permute work directory (default work/permute)")
    directory.add_argument("--farm", action="store_true", help="watch the shared permuter farm")
    args = parser.parse_args(argv)
    root = str(shared_work.farm_dir()) if args.farm else os.path.normpath(args.root)
    unit = args.unit or (FARM_UNIT if args.farm else DEFAULT_UNIT)
    info = load_queue(root, unit, args.targets)
    if not info["targets"]:
        print(f"permwatch: no targets; {queue_file(root, unit)} is missing or empty. "
              "Launch with tools/permute_long.sh or pass --targets.", file=sys.stderr)
        return 2
    if args.once:
        finished, matched, total, status, rows, active, pending = progress(root, info)
        print(f"Permuter  {headline(finished, matched, active, pending)}")
        print(bar(finished, total, 40))
        print(status)
        for r in rows:
            print(line(r, True))
            if args.details:
                for detail in details_lines(root, r)[1:]:
                    print(f"    {detail}")
    else:
        try:
            curses.wrapper(draw, root, unit, args.targets)
        except KeyboardInterrupt:
            pass
    return 0


if __name__ == "__main__":
    sys.exit(main())
