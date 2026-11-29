#!/usr/bin/env bash
# Unattended permuter farm: works the plan's parked near misses on idle CPU, spending no tokens.
#
#   tools/permute_farm.sh [--until HH:MM | --hours H] [--slots N|auto] [--jobs N] [--per H]
#                         [--stall MIN] [--seed N] [--limit N] [--dry-run]
#
# Run it from a checkout kept for the farm (a detached worktree of origin/main that nothing else
# edits; the hillclimb service on star makes one). Each start fast-forwards that checkout to
# origin/main, builds it, points its work/permute at the shared farm directory
# (`python3 tools/shared_work.py`/permute-farm, which outlives worktrees) and queues
# `plan.py --farm-backlog --prepare` with tools/permute_long.sh under the unit lsw1-permute-farm.
# The backlog is ranked by likely yield (tools/farm_yield.py): targets the ledger has since
# improved are set up again, targets still climbing restart from their best output, plateaued
# ones rest. --until ends the queue at that local time (a night window; TZ applies), --hours
# runs for a fixed time. --slots auto uses the cores left idle over a 5 s sample, at most 7.
# --stall (default 20) gives a target's slot to the next one when its best score has not
# dropped for that many minutes, so stuck targets cycle out and climbers keep going up to
# --per hours (default 3). --limit (default: every ranked target) caps the backlog.
# --seed N (default 100, 0 to skip) first drafts candidates for up to N seedless targets
# (tools/farm_seed.py, output in $farm/seed.log; seconds each, 30 minutes at most); the
# window shrinks by the time it takes.
# A match (output-0*) surfaces as the plan item permuter-wins, which kickoff offers first;
# porting it is ordinary verified work.
# A start while the unit is still running does nothing.
set -euo pipefail

slots=auto jobs=2 hours=8 until= per=3 stall=20 seed=100 limit= dry=0
while [ $# -gt 0 ]; do
    case $1 in
        --slots) slots=$2; shift 2 ;;
        --jobs) jobs=$2; shift 2 ;;
        --hours) hours=$2; until=; shift 2 ;;
        --until) until=$2; shift 2 ;;
        --per) per=$2; shift 2 ;;
        --stall) stall=$2; shift 2 ;;
        --seed) seed=$2; shift 2 ;;
        --limit) limit=$2; shift 2 ;;
        --dry-run) dry=1; shift ;;
        -h|--help) sed -n '2,23p' "$0" | sed 's/^# \{0,1\}//'; exit 0 ;;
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
if [ -n "$until" ]; then
    end=$(date -d "$until" +%s) || { echo "permute_farm: bad --until $until" >&2; exit 2; }
    now=$(date +%s)
    [ "$end" -gt "$now" ] || end=$(date -d "tomorrow $until" +%s)
    hours=$(awk -v s=$((end - now)) 'BEGIN { printf "%.2f", s / 3600 }')
    if awk -v h="$hours" 'BEGIN { exit !(h > 12) }'; then
        echo "permute_farm: outside the night window (ends $until in ${hours}h)"
        exit 0
    fi
    if awk -v h="$hours" 'BEGIN { exit !(h < 0.5) }'; then
        echo "permute_farm: under half an hour left before $until"
        exit 0
    fi
fi
if [ "$slots" = auto ]; then
    # Busy cores from a 5 s /proc/stat sample: the load average lags a queue that just ended.
    read -r _ u1 n1 s1 i1 w1 q1 sq1 st1 _ </proc/stat
    sleep 5
    read -r _ u2 n2 s2 i2 w2 q2 sq2 st2 _ </proc/stat
    free=$(awk -v n="$(nproc)" -v busy=$(( (u2+n2+s2+q2+sq2+st2) - (u1+n1+s1+q1+sq1+st1) )) \
        -v idle=$(( (i2+w2) - (i1+w1) )) \
        'BEGIN { t = busy + idle; b = t ? n * busy / t : n; f = n - int(b + 0.999); print (f > 0 ? f : 0) }')
    slots=$(( free / jobs ))
    [ "$slots" -le 7 ] || slots=7
    if [ "$slots" -lt 1 ]; then
        echo "permute_farm: no free cores (load $(cut -d' ' -f1 /proc/loadavg) on $(nproc))"
        exit 0
    fi
fi
if [ "$dry" = 0 ] && [ "$seed" -gt 0 ]; then
    # A failed draft rests a week (farm_yield redraft events).
    timeout -k 60 1800 nice -n 10 python3 tools/farm_seed.py --all --limit "$seed" \
        --farm "$farm" >>"$farm/seed.log" 2>&1 || echo "permute_farm: farm_seed.py failed, see $farm/seed.log" >&2
    tail -n 1 "$farm/seed.log"
    if [ -n "$until" ]; then
        hours=$(awk -v s=$((end - $(date +%s))) 'BEGIN { printf "%.2f", s / 3600 }')
        if awk -v h="$hours" 'BEGIN { exit !(h < 0.5) }'; then
            echo "permute_farm: under half an hour left before $until after seeding"
            exit 0
        fi
    fi
fi
[ -n "$limit" ] || limit=100000
prep=(--prepare)
[ "$dry" = 0 ] || prep=()
# The ranking with each target's tier and reason: $farm/yield-plan.txt.
ranked=$(python3 tools/plan.py --no-remote --farm-backlog --explain "${prep[@]}" 2>"$farm/yield-plan.txt") \
    || { echo "permute_farm: plan.py --farm-backlog failed:" >&2; tail -n 5 "$farm/yield-plan.txt" >&2; exit 1; }
tail -n 1 "$farm/yield-plan.txt"
awk '{ print $1 }' "$farm/yield-plan.txt" | head -n -1 | head -n "$limit" | sort | uniq -c | tr '\n' ' '; echo
mapfile -t targets < <(printf '%s\n' "$ranked" | sed '/^$/d' | head -n "$limit")
if [ "${#targets[@]}" = 0 ]; then
    echo "permute_farm: no parked near misses to farm"
    exit 0
fi
echo "permute_farm: ${#targets[@]} targets, $slots slots x -j $jobs, up to ${per}h each, stall ${stall}m, ${hours}h total"
args=(--unit "$UNIT" --jobs "$jobs" --total "$hours" --stall "$stall")
[ "$dry" = 1 ] && args+=(--dry-run)
exec bash tools/permute_long.sh "${args[@]}" "$slots" "$per" "${targets[@]}"
