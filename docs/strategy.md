# Matching strategy

The plan from here to 100% code, then data. [`config/plan.toml`](../config/plan.toml)
holds the stages and items in order; `python3 tools/plan.py` prints the current stage,
each item's bytes left (from `build/GL5E4F/report.json`), claims and the next item.
[C matching](code_matching_workflow.md) decides how a candidate is proved. The previous
phase plan (SDK import, whole-binary splits, draft-and-climb) is in
[strategy history](history/strategy_2026-11-10.md).

## Rule

Work the plan's next unclaimed item: `python3 tools/kickoff.py` names it and
`kickoff.py --start --item ID` claims it. Go off plan only when Ellie asks, when a tooling
fix unlocks more plan bytes than the item itself, or when Dolphin runtime evidence is
asked for or needed to resolve an ambiguity. State an off-plan choice and its reason in
the PR; tools record off-plan attempts as such.

## Where it starts (revision 1, 2026-11-11, main 7db800a)

Code 354,044 / 1,591,228 bytes (22.25%), 2,375 / 4,192 functions. Data 127,502 /
2,617,734 bytes (4.9%). The SDK donor queue is exhausted; what is left is game and Nu2
code compiled with ProDG GCC 2.95, plus HVQM4, the debugger driver and libsn.

## What the order rests on

- **Near misses are residue, not a stage.** The 56 functions at 90% or better (14,668
  bytes) share no fixable cause: 55 have equal frames and none differ in relocations.
  They differ by one to three instructions of scheduling or register order, and about
  a dozen are recorded plateaus of earlier sprints and permuter runs
  ([batch history](phase3_batches.md#sprints-of-2026-11-0708-handoff)). They are worked
  inside their item, with permuter bursts.
- **Mechanical repairs have stopped converting.** #117 improved 130 drafts by 5,018
  exact instructions and matched nothing. The two largest blocker classes are source
  shape, which no regex repair can recover:
  `reloc:symbol+offset` and `frame:smaller-same-gprs`. On the 2026-12-01 sweep they
  hold 78 and 117 unmatched functions, nearly all below 80% exact. The table class
  spreads over about 60 base symbols, with at most 9 users each, so a type written once
  fixes one or two instructions in a few functions, not a match
  ([gap 33](workflow_gaps.md#33-table-and-frame-sweep-classes-are-tags-not-causes)).
- **Callee prototypes block callers.** Recorded plateaus wait on callee signatures
  (`fn_8014BEB0`, `fn_8009EC80`), and the sweep's prototype repairs work only when a
  prototype exists. 33 unmatched functions have ten or more unmatched callers each
  (`fn_8006DCD4` 84, `NuFsqrt` 72, `fn_8001384C` 39). So the plan runs bottom-up
  through the call graph: engine, then shared game layers, then the game units.
- **Evidence is uneven.** JP PC 1.0 pairs cover 525 targets (458 KB), mostly in
  `levels`, `obstacle` and `config`; OpenSaga name leads cover 196 (168 KB), mostly AI
  and Nu2 ([PC builds](research.md#pc-builds), [OpenSaga](symbol_donors/opensaga_matching.md)).
- **Yield is measured, not assumed.** The one bench is 29 functions in 0.6 active hours
  on small `levels` functions; unit sprints have closed about 24 functions each. The
  average function left is about 680 bytes against about 150 in those sprints, so expect
  fewer functions per hour. Every item run is benched (`kickoff.py --start --item`), and
  `plan.py` reports bytes per active hour per stage so the order can be corrected.
  How a run works is measured too: [workflow metrics](workflow_metrics.md) track matched
  bytes per child-hour and its causes (compile-error rate, distinct hypotheses before a
  park, park recovery). Children follow the
  [matching brief](sprint_workflow.md#matching-brief), which raised matched bytes per
  child-hour 39× on 2026-11-12.

## Stages

Bytes and functions are as of revision 3 for stages 0 and 1 and revision 1 for the rest;
`plan.py` prints the live figures. A stage is
done when each function of each item is matched in the report or parked with a reason in
`plan.toml`.

| Stage | Targets | Code bytes | Functions | Depends on |
|---|---|---:|---:|---|
| 0 SDK residue | SN debugger and CodeWarrior runtime, HVQM4 decoder, SDK leftovers | 28,672 | 46 | nothing; CodeWarrior, so it runs alongside stage 1 |
| 1 Engine core | prototype hubs, then `nucore`, `numath`, `rtl`, `nusound3`, `nungc`, `nufmv`, newlib, SN tail | 99,184 + hubs | 197 | source-unit scaffolding for `rnc`, `nuheap`, `nugraph_2`, `NGCStreaming2`, `HVQM4PlayerEx` ([gap 8](workflow_gaps.md#8-functions-without-a-source-unit-are-not-swept)) |
| 2 Nu3d engine | `auto/nu3d/*`, `nu3dx/nuanim` | 152,100 | 272 | stage 1 prototypes; vector, matrix and material types; `nuportal_gen` scaffold |
| 3 Objects, AI, camera | `apiobject`, `aisys`, `aiscript`, `gameai`, `gameaiscript`, `socksys` | 189,208 | 264 | `include/game` object and AI types ([game structs](game_structs.md)); `aiscript` scaffold |
| 4 Gamelib and GUI | `audio`, `apimenu`, `apisave`, `saveload`, `gcutscn`, `terrain`, `debris` | 202,700 | 273 | stages 1–3 types |
| 5a Smaller game units | `main`, `pickups`, `turret`, `rtlif`, `credits`, `cut`, `chris`, `creature`, `podrace` | 149,292 | 225 | stages 1–4 |
| 5b Levels | `auto/game/levels`, eight address slices | 163,176 | 252 | stages 1–4 |
| 5c Obstacle | `auto/game/obstacle`, eight address slices | 164,328 | 176 | stages 1–4; `ForceCode` and `ApplyGravity` are hubs |
| 5d Config and force | both units have no source file yet | 91,484 | 64 | scaffolding; JP PC pairs cover 63 KB |
| 7 Data | everything not promoted with its code | 2,490,232 | – | unit promotion; `.rodata` ownership |

Stage 0 comes first because it needs neither ProDG nor the Nu2 prototypes, and each of
its items has a donor or a parked candidate; finishing it closes the CodeWarrior side.
Its items can run beside stage-1 items.

Large units are sliced into items of about 20 KB so one child can finish one. Items
overlap only where a hub function also belongs to its unit's item.

The revision 9 `nurndr-nugscn` follow-up verifies the 624-byte texture-animation
loader and records two measured `nugscn` plateaus. Revision 10 parks the `nustream`
and `nuspecial` plateaus; the three `nurndr` functions remain in the item, and the
stage order is unchanged.

## Data lane (stage 7)

Measured 2026-12-03 on main 161a466b: data is 6.7% matched (175,430 of 2,617,726 B).

| Section | Total | Matched |
|---|---:|---:|
| `.bss` | 2,140,596 | 114,892 |
| `.data` | 313,855 | 30,555 |
| `.rodata` | 146,232 | 69,791 |
| `.sdata`, `.sbss`, `.sdata2` | 17,043 | 2,523 |

`.bss` is 82% of all data, so the lane starts there.

**Where ProDG puts zero data.** The ldscript gathers `*(.bss) *(COMMON)` in link order, so
retail `.bss` has three regions:

- game objects from `0x801FD080`;
- the SDK's splits from `0x802F34C0`;
- COMMON from `0x8030FE80`.

A ProDG probe (`-O2`) shows where each kind of declaration lands:

- `static` arrays go to `.bss` in declaration order with no extra alignment;
- a static of 8 bytes or less goes to `.sbss`;
- uninitialised globals become COMMON;
- `= {0}` globals go to `.data`.

So the game region is per-object statics, one contiguous range per TU in link order, and the
COMMON region is uninitialised globals.

**Ownership.** `python3 tools/bss_owners.py` groups `.bss` symbols into runs by the split
units whose retail assembly names them:

| Region | One owner | Several | None |
|---|---:|---:|---:|
| game | 931,040 | 62,665 | 14,979 |
| SDK | 34,858 | 652 | 81,603 |
| COMMON | 618,186 | 328,395 | 68,125 |

Among the 38 single owners in the game region, the largest are:

| Unit | Bytes | Runs |
|---|---:|---:|
| `ngcapi` | 434,436 | 2 |
| `NGCSound` | 90,112 | 1 |
| `audio` | 80,112 | 1 |
| `socksys` | 65,563 | 1 |
| `ngc_mtl` | 35,016 | 2 |
| `nurndr` | 34,948 | 2 |
| `credits` | 30,720 | 1 |

Run boundaries are candidate `.bss` split ranges. They are evidence only and still need the
[BSS layout policy](build_config.md#bss-layout-policy) checks.

**Order of work, by bytes per unit of effort:**

1. **Game `.bss` ranges** (931 KB). `python3 tools/bss_promote.py --all --apply` does each
   single-owner unit:
   - it adds the unit's block of runs to `splits.txt`;
   - it defines the block's symbols in address order with retail sizes;
   - it keeps the change only when the layout, linked image and scores pass.

   The pilot was `NGCSound` (`0x80299C20..0x802B0C20`, by hand).
2. **COMMON** (618 KB single-owner). This needs a decision on how dtk and objdiff attribute
   COMMON symbols to a unit before any split. The build config rules out borrowing another
   game's common-BSS recipe without evidence.
3. **`.rodata`** (76 KB left). It comes with the strict-only lane: TU starts, pool order and
   stripped-pool placeholders ([strict-only promotion](strict_only_promotion.md)).
4. **`.data`** (283 KB). Mostly the two `auto_03` blobs (272 KB) of tables. The
   2026-11-04 survey rated them slow table work, so they come last.

**What the pilot settled** (2026-12-03, NGCSound; rules in
[BSS layout policy](build_config.md#bss-layout-policy)):

- **Shared globals.** `lbl_802AFC20` is a global defined in a unit's `.bss`, not COMMON:
  `-fno-common` and an explicit `section(".bss")` give the same layout. Which unit defines a
  shared object at a TU edge is layout-equivalent, so the script leaves edge runs as gap units
  and bridges shared runs only between a unit's own runs.
- **Small `.bss` objects.** `lbl_80299C20` (8 B) was an interior label of one 0x16000 array
  (`memset(.., 0x16000)` and `mulli 0x58`); `symbols.txt` now has the merged object. Small
  objects with no such evidence are kept in `.bss` by the explicit section.
- **Statics only asm reads.** ProDG keeps unreferenced statics.
- **Counting.** objdiff counts `.bss` before `.text` is complete, matching by name only, so the
  verifier gates every promotion.

`tools/bss_promote.py --all --apply` then promoted 24 more units: data 175,782 →
890,202 B ([metrics](workflow_metrics.md#game-bss-promotion)). The 14 units it rolls back
each name their blocker: unaligned boundaries, alignment sizes, link-order cycles and
declarations to move. The next data step is those, then COMMON.

`.bss` bytes count as data, not code, so this lane does not move `matching_progress.py`'s
code figure.

## How an item is worked

One item per thread, one PR, its own worktree, branch `t3/plan-<item>`.

1. `kickoff.py --start --item ID` claims the item, records the baseline and opens the
   bench run. `--item next` picks the plan's next item; with `--budget-minutes` of 30 or less
   it picks one a short run can finish ([gap 34](workflow_gaps.md#34-short-runs-took-items-they-could-not-finish)). `next_target.py`, `hillclimb.py`, `sweep_permute.py` and the near-miss lane
   default to the item's functions.
2. Type before climbing: give the item's global tables and shared structs real types
   (confirmed against target accesses), write missing inline helpers, and confirm the
   prototypes of its callees. Then rerun the sweep on the item's units.
3. Climb what remains with `score_fn.py`, JP PC bodies, OpenSaga evidence, Ghidra and
   permuter bursts of 180 s. Park a function that plateaus with its best score, the
   remaining mismatch and the next hypothesis.
4. Promote a unit whose code is complete when its data permits; otherwise record what
   data it still needs, for stage 7.
5. `sprint_finish.py` closes the bench. The PR states matched bytes and functions from
   `matching_progress.py`.

## Runtime and SDK routes

Revision 3 left no code item blocked: every runtime piece has a donor, an upstream
source or plain ProDG C. Stage 6 is gone, so the stage numbers skip from 5 to 7.

- **Debugger driver** (stage 0, `8018A10C..8018AB8C`, 2,688 bytes): done in #120, ported
  from MSSB's CC0 `DebuggerDriver.c` and promoted
  ([debugger driver](sdk_import.md#debugger-driver-range-8018a10c8018ab8c)).
- **SN debugger and CodeWarrior runtime** (stage 0, item `cw-runtime`): #122 promoted
  SN's `ppcdown` debugger assembly, the `tealeaf` ABI bridges and `__init_cpp`
  (5,140 bytes). MSSB's MetroTRK turned out to be a different debugger, so `ppcdown` was
  rebuilt as `asm` from LSW1's own bytes, with per-entry evidence
  ([runtime follow-up](sn_runtime.md#codewarrior-runtime-and-debugger-follow-up)).
  Revision 6 replaces the residual auto unit with
  `dolphin/TRK_MINNOW_DOLPHIN/exception`: 54 assembly entries / 6,752 bytes are
  promoted with exact boundaries and per-entry evidence. The only remaining
  conversion, `__cvt_fp2unsigned`, is parked at 16/18 instructions after bounded
  address-materialization experiments; the existing C cast remains the candidate.
- **HVQM4 decoder** (stage 0, `dolphin/hvqm4/*`, 24,032 bytes): **promoted**. The
  CC0 MK:DA donor carries LSW1's HVQM4 1.5 build; split into the five retail TUs, all
  43 functions verify ([HVQM4 sound TUs](sdk_import.md#hvqm4-sound-tus)).
- **SDK leftovers** (stage 0, 3,256 bytes): `Pad`, `dvdfs`, the `.init` stubs,
  `__DVDLowTestAlarm` and the `GXGetFifo*` stubs; per-function version drift against
  dolsdk2004.
- **newlib** (stage 1, 13,036 bytes): what was called libsn is mostly newlib 1.8.2
  stdio and stdlib (`sprintf` at `801541B4`, `vfprintf`, ...) in unnamed pad blocks. Name
  the functions inside each block without moving its ends, then import them the way
  `src/sn/` was ([SN runtime](sn_runtime.md#not-imported) lists the known failures).
  #138 imported 22 units this way. The 12 functions left (`malloc`, `free`, `strtod`
  and the SN `vfprintf` rewrite) have no upstream source and are hand-match work.
- **SN tail** (stage 1, 8,524 bytes): the libsn console and syscall stubs after the
  debugger driver are ordinary ProDG C (standard prologues, calls to `InitializeUART`
  and `WriteUARTN`); `cosf`, `fabsf` and `copysignf` are newlib libm. `_exit` is the crt
  word `.long 0; blr`. An assembly body is acceptable only where the retail bytes show
  the original was assembly (non-ABI register use, data words), with that evidence
  recorded per function. The item also holds `801531E8..80154168` (3,968 bytes,
  split out by #122), which opens with an SN `__va_arg`-style routine and needs its
  entries found first. #139 promoted the libsn stubs, `fabsf` and `copysignf`; five
  more float units match strictly but wait on `.sdata2` split ranges, and the two
  `rem_pio2` functions are parked at 200/212 on `two_over_pi`'s SDA addressing.
  `801531E8..80154168`, `8018CAFC..8018CB9C` and `_exit` are still unattempted.
- **Data** (stage 7): most comes with promoting units. The rest needs data splits per
  section ([build configuration](build_config.md)); there is no data-matching lane yet.

## Revising the plan

`plan.py` says when the plan needs revision: an unmatched report function no item
covers, an item naming a unit or function the report lacks, a stage left with only
claimed, parked or blocked work, or no open item free for a new run. Revise
`plan.toml` (bump `revision`), this file and the PR together. Never reorder to chase a
score; reorder on evidence such as measured yield, a new donor or a type that unlocks
another stage.

Revision 16 (2026-11-26) rebuilds the plan around unattended hillclimb runs; see
[unattended runs](#unattended-runs). Earlier revision notes (5 to 15) are in
[plan revisions](history/plan-revisions.md).

## Unattended runs

Most item runs are now unattended hillclimb threads of about an hour (Codex and Gemini;
Sonnet was dropped from this project after its runs stopped within minutes). The plan is
shaped so such a run always has somewhere useful to go:

- **Stages are a priority, not a gate.** Quick work anywhere comes before large functions:
  quick items (data, or a function under 0x180 bytes) in alongside and current stages, then
  quick items in later stages, then the retry lane, then the remaining current-stage items,
  then the remaining later-stage items. A run never waits on a stage held by claims.
- **Retry lane.** `parked-retry` collects parked functions at 85% or better that have not
  been retried, closest first. Parking one again replaces its reason with a `retried:` note
  and takes it out of the lane, so near misses get exactly one fresh attempt.
- **Claims expire.** A `--start` claim lasts 3 hours unless `sprint_finish.py` marks it
  finished; a finished claim holds while its PR is open, for at most 6 hours. A crashed or
  abandoned run no longer blocks an item.
- **A plateau is not the end of a run.** Park it, commit, and move to the next function or
  rerun kickoff for the next item. A run that matched nothing still ships its parks as a
  `config/plan.toml` PR; `no-change` throws that work away.
- **Nothing goes back to Ellie.** An unattended run asks no questions and files no Dolphin
  requests; matching needs no names or runtime evidence. What it cannot finish is a park
  with its best score and next hypothesis, which the lanes below pick up.
- **Candidates outlive the run.** `hillclimb.py` snapshots go to the main checkout's
  `work/hillclimb` (`tools/shared_work.py`), not the run's worktree, so a later attempt or the
  permuter starts from a park's best candidate instead of from scratch.
- **The permuter farm climbs without tokens.** `tools/permute_farm.sh` runs nightly on
  star's idle cores from its own checkout and works every parked function at 85% or better,
  for up to 3 hours per target instead of a 180 s burst. A stall gate frees a target's slot
  for the next one once its best score has not dropped for 20 minutes, so stuck functions
  cycle out quickly and climbers keep running. `plan.py --farm-backlog` ranks by likely
  yield (`tools/farm_yield.py`): functions the ledger has since improved start over from the
  better candidate, functions still climbing restart from their best output, never-farmed
  ones follow, grouped by estimated wrong instructions and smallest first within a group,
  and functions that plateaued or stalled twice rest for a week. Before ranking, the farm
  drafts candidates for parked functions that no committed source or ledger snapshot defines
  (`tools/farm_seed.py`: a sweep draft spliced into the unit, kept at 85% or closer; a miss
  rests a week), and a setup that fails is archived rather than left to look ready. A farm match becomes the item `permuter-wins`, which ranks ahead of everything: port it from
  `permute_review.py NAME --root FARM` and verify it like any other match; kickoff skips the
  sweep precondition for it and prints those commands.

## Rules that do not change

- The strict verifier, pinned compilers and the retail DOL are the oracle. Never weaken
  them, change pins, or move a split to improve a score.
- VERIFIED is not PROMOTED. Promotion needs unit sections, relocations and linked retail
  ranges with no regression. Renames are not matching progress.
- Donor code and generated C are evidence; a function counts only after it matches
  strictly with this game's compiler.
- Raw experiment logs and proprietary artifacts stay under the ignored `work/`.
