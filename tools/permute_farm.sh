#!/usr/bin/env bash
# Unattended permuter farm: works the plan's parked near misses on idle CPU, spending no tokens.
#
#   tools/permute_farm.sh [--slots N] [--jobs N] [--hours H] [--per H] [--limit N] [--dry-run]
#
# Run it from a checkout kept for the farm (a detached worktree of origin/main that nothing else
# edits; the hillclimb service on star makes one). Each start fast-forwards that checkout to
# origin/main, builds it, points its work/permute at the shared farm directory
# (`python3 tools/shared_work.py`/permute-farm, which outlives worktrees) and queues
# `plan.py --farm-backlog` with tools/permute_long.sh under the unit lsw1-permute-farm.
# Permuter setup takes each function's best candidate from the shared hillclimb ledger.
# A match (output-0*) surfaces as the plan item permuter-wins, which kickoff offers first;
# porting it is ordinary verified work (`verify_fn.py NAME --build --strict-symbols`).
# A start while the unit is still running does nothing.
set -euo pipefail

slots=6 jobs=2 hours=20 per=2 limit=40 dry=0
while [ $# -gt 0 ]; do
    case $1 in
        --slots) slots=$2; shift 2 ;;
        --jobs) jobs=$2; shift 2 ;;
        --hours) hours=$2; shift 2 ;;
        --per) per=$2; shift 2 ;;
        --limit) limit=$2; shift 2 ;;
        --dry-run) dry=1; shift ;;
        -h|--help) sed -n '2,15p' "$0" | sed 's/^# \{0,1\}//'; exit 0 ;;
        *) echo "permute_farm: unknown argument $1" >&2; exit 2 ;;
    esac
done

UNIT=lsw1-permute-farm
cd "$(dirname "$(realpath "$0")")/.."

if systemctl --user is-active --quiet "$UNIT"; then
    echo "permute_farm: $UNIT is still running"
    exit 0
fi
if [ -n "$(git status --porcelain --untracked-files=no)" ]; then
    echo "permute_farm: $(pwd) has tracked changes; the farm checkout must stay clean" >&2
    exit 1
fi
git fetch -q origin main
git checkout -q --detach origin/main

farm=$(python3 tools/shared_work.py)/permute-farm
mkdir -p "$farm" work
if [ -d work/permute ] && [ ! -L work/permute ]; then
    echo "permute_farm: work/permute is a real directory; move it aside first" >&2
    exit 1
fi
ln -sfn "$farm" work/permute

if [ "$dry" = 0 ]; then
    bash build.sh >"$farm/build.log" 2>&1 || { echo "permute_farm: build failed, see $farm/build.log" >&2; exit 1; }
fi
mapfile -t targets < <(python3 tools/plan.py --no-remote --farm-backlog | head -n "$limit")
if [ "${#targets[@]}" = 0 ]; then
    echo "permute_farm: no parked near misses to farm"
    exit 0
fi
echo "permute_farm: ${#targets[@]} targets, $slots slots x -j $jobs, ${per}h each, ${hours}h total"
args=(--unit "$UNIT" --jobs "$jobs" --total "$hours")
[ "$dry" = 1 ] && args+=(--dry-run)
exec bash tools/permute_long.sh "${args[@]}" "$slots" "$per" "${targets[@]}"
