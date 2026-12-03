"""Near-miss repairs: the two fixes the 2026-12-03 near-miss children made by hand.

- `float_barriers`: an empty `asm("" : "+f"(x))` after a float assignment keeps the
  value in its own register and stops GCC from folding or rescheduling it (#403,
  fn_800AC8C8: 130/140 → 140/140 with two barriers).
- `embedded_bases`: field reads through a pointer to an embedded struct (`p = q + 0x1B0`)
  that m2c wrote back through the outer base, `*(T *)((s8 *)q + 0x1B0)`. Retail loads
  them through the embedded pointer (#402, fn_8000F488: `lwz r5, 0x0(r31)`, not
  `0x1b0(r30)`).
"""

from __future__ import annotations

import re

from . import repair

FLOAT_DECL = re.compile(r"^[ \t]+(?:register[ \t]+)?(?:f32|f64|float|double)[ \t]+(?P<v>\w+)"
                        r"(?:[ \t]+asm\(\"\w+\"\))?;$", re.M)


@repair("variants", 70)
def float_barriers(body: str, limit: int = 12) -> list[str]:
    """BODY with `asm("" : "+f"(v));` after one assignment of a float local, per assignment,
    at most LIMIT forms in source order. A compound assignment counts; a declaration with
    an initialiser does not (the barrier would have to follow the whole declaration list)."""
    floats = {m["v"] for m in FLOAT_DECL.finditer(body)}
    out = []
    if not floats:
        return out
    stmt = re.compile(r"^(?P<ind>[ \t]+)(?P<v>" + "|".join(sorted(floats)) +
                      r")[ \t]*(?:[-+*/]?=)(?!=)[^;{}]*;[ \t]*$", re.M)
    for m in stmt.finditer(body):
        barrier = f'\n{m["ind"]}asm("" : "+f"({m["v"]}));'
        if body[m.end():].startswith(barrier):
            continue
        out.append(body[:m.end()] + barrier + body[m.end():])
        if len(out) == limit:
            break
    return out


BASE = re.compile(r"^[ \t]+(?P<t>\w+) = (?:\((?:[\w ]+\*)\)[ \t]*)?\(?(?P<x>\w+)\)? \+ "
                  r"(?P<n>0x[0-9A-Fa-f]+|\d+);$", re.M)
ACCESS = r"\(\((?:s8|u8|char) \*\)\s*\(?{x}\)?\s*\+\s*\(?(?P<m>0x[0-9A-Fa-f]+|\d+)\)?\)"


def _rebase(body: str, start: int, t: str, x: str, n: int, span: int, which) -> str:
    """BODY with the accesses `((s8 *)X + M)` after START, N <= M < N + SPAN, chosen by
    WHICH(index, is_store), written through T as `((s8 *)T + (M - N))`."""
    pat = re.compile(ACCESS.format(x=re.escape(x)))
    out, pos, i = [body[:start]], start, 0
    for m in pat.finditer(body, start):
        off = int(m["m"], 0)
        if not n <= off < n + span:
            continue
        store = bool(re.match(r"\)*\s*=(?!=)", body[m.end():]))
        if which(i, store):
            out += [body[pos:m.start()], f"((s8 *)({t}) + (0x{off - n:X}))"]
            pos = m.end()
        i += 1
    return "".join(out) + body[pos:]


@repair("variants", 80)
def embedded_bases(body: str, limit: int = 8, span: int = 0x100) -> list[str]:
    """For each `t = x + N;` pointer local, BODY with the later accesses `((s8 *)x + M)`
    (N <= M < N + SPAN) rewritten through `t`: all of them, only the reads, only the
    stores, then each one alone, at most LIMIT forms in all."""
    out: list[str] = []
    for b in BASE.finditer(body):
        t, x, n = b["t"], b["x"], int(b["n"], 0)
        if t == x or not n:
            continue
        count = len([m for m in re.finditer(ACCESS.format(x=re.escape(x)), body[b.end():])
                     if n <= int(m["m"], 0) < n + span])
        forms = [lambda i, s: True, lambda i, s: not s, lambda i, s: s]
        forms += [(lambda k: lambda i, s: i == k)(k) for k in range(count)]
        for which in forms:
            alt = _rebase(body, b.end(), t, x, n, span, which)
            if alt != body and alt not in out:
                out.append(alt)
                if len(out) == limit:
                    return out
    return out
