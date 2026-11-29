#!/usr/bin/env python3
"""The work directory every checkout of this repository shares.

Each worktree has its own ignored `work/`, which is deleted with the worktree. Results that
later runs build on (the hillclimb candidate ledger, permuter farm output) live instead in the
main checkout's `work/`, found through `git rev-parse --git-common-dir`, so a park's best
candidate outlives the run that found it. `LSW1_SHARED_WORK` overrides the location; outside a
Git checkout this checkout's own `work/` is used.
"""

from __future__ import annotations

import os
import subprocess
from functools import lru_cache
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


@lru_cache(maxsize=None)
def shared_work() -> Path:
    override = os.environ.get("LSW1_SHARED_WORK")
    if override:
        return Path(override).expanduser().resolve()
    try:
        common = subprocess.run(["git", "rev-parse", "--path-format=absolute", "--git-common-dir"],
                                cwd=ROOT, capture_output=True, text=True, check=True).stdout.strip()
    except (OSError, subprocess.CalledProcessError):
        return ROOT / "work"
    return Path(common).parent / "work"


def ledger_dir() -> Path:
    """Hillclimb candidate snapshots (`tools/hillclimb.py`), shared by every checkout."""
    return shared_work() / "hillclimb"


def farm_dir() -> Path:
    """Output of the unattended permuter farm: one decomp-permuter directory per function."""
    return shared_work() / "permute-farm"


if __name__ == "__main__":
    print(shared_work())
