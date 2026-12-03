# Strict-only promotion

A **strict-only** function passes `verify_fn.py --strict-symbols` but scores below 100% in
objdiff, so `matching_progress.py` does not count it. objdiff counts a literal only when it
sits at its retail section-relative `.rodata` offset, so the function waits on its unit's
`.rodata` layout, not on its code. Fixing the layout counts every strict-only function in
the unit at once, without matching new code.

**Measured rate.** The 2026-12-01 lead thread counted about 52 KB with this lane in seven
PRs (#349–#358) in about two hours. In the same week, hillclimb hand-matching runs
typically counted 0–1 functions each. Run this lane before hand-matching whenever
`kickoff.py` lists strict-only bytes.

## Loop

1. **Start.** Run `python3 tools/kickoff.py --start-lane strict-only`. It takes the unit with
   the most strict-only bytes that no other checkout claims and the parked table below does not
   list, claims it, saves the objdiff report to `work/report-before-LEAF.json` and prints this
   loop's commands for the unit. It refuses when a tracked source or config file is newer
   than the objdiff report (after a branch switch, say): run `bash build.sh` first. `--unit UNIT` names a unit. `kickoff.py` (the `strict-only` line),
   `rodata_layout.py gap` and `rodata_promote.py boundaries` show the whole ranking.
2. **Fix the TU boundaries first** (`boundaries`). A ProDG TU's `.rodata` is 8-aligned and
   opens with a `VuMath.h` header copy (0x4C bytes). Read the output this way:
   - *One header copy late*: the range starts 4 mod 8, and a copy ends right before it.
     Move the `.rodata` start back to the copy, and carry the copy as a placeholder or with
     `#include "numath/VuMath.h"`. Examples: gcutscn (#358), audio (#352).
   - *Head belongs to the previous TU*: no copy at the start, and the first copy is inside
     the range. The functions before that copy (the listed head functions) are the tail of
     the previous TU; its `__FILE__` names often confirm it. Move `.text` and `.rodata` to
     the copy, and move those functions into the previous unit's source or a new unit.
     Example: terrain/HVQM4 (#355).
   - *Several TUs in one unit*: `VuMath.h` copies sit inside the range. Run
     `python3 tools/rodata_promote.py split UNIT` to see the cut: one piece per copy, `.text`
     cut where each function's `.rodata` references fall, and functions without `.rodata`
     references placed by their `.data`/`.bss`/`.sdata`/`.sbss` references. `--write` rewrites
     `splits.txt`, `configure.py` (new pieces as `NonMatching`), `symbols.txt` (string symbols
     that cross a cut shrink) and the sources. The piece whose `__FILE__` matches keeps the unit
     name; the others are `UNIT_2`, `UNIT_3`, and so on. A head without a copy goes to the
     previous unit, with the declarations the moved code needs; when the previous source
     uses other types for the same names (nuqfnt: about 20 clashes with `nuportal_gen.c`),
     add `--head-unit` to put the head in a new `PREVIOUS_N` unit linked before UNIT instead.
     The head starts 4 mod 8, so as its own object any double it uses lands 4 bytes off:
     prefer appending when the head's functions use doubles (ps2dma's head went into `ngcapi.c`).
     A piece with no C definitions (all asm) gets no source file, since an empty object fails
     `dtk elf fixup`. Run it against target objects
     built from the original splits: after a failed build, restore `splits.txt` and rebuild
     before splitting again (`split` refuses a target object whose `.text` size disagrees
     with `splits.txt`). Example: `nuportal_gen` (four pieces and a tail for `NuHGobjEval`).
     `split UNIT --promote` runs the whole pass: base build, `--write`, configure and
     resplit, then per piece drop the old unit's placeholders and run `order`, `literals`,
     `asm-pools` and `place --write`, build and `gate` every piece. It keeps the split only
     when every gate exits 0 and a function is newly counted; otherwise it restores
     `splits.txt`, `symbols.txt`, `configure.py` and the sources, deletes the new pieces and
     rebuilds. `place` adds the `numath/VuMath.h` include for a piece whose `.rodata` opens
     with the copy, stripped-word placeholders for retail runs the build never emits, and an
     `inline` move for a public function whose strings precede its code (deferred inline).
   - A boundary moves only on this retail evidence (AGENTS.md: no split without it).
3. **Retail `.text` order.** Run `python3 tools/rodata_promote.py order UNIT --write`.
   Pools are emitted in definition order. Placeholder chunks stay with the definition that
   follows them.
4. **Deferred inline functions.** When a run of functions has its strings at their
   definitions but its code and float pools after everything else, mark them public
   `inline` (`order UNIT --inline FN... --write`). Then fix what it reports: define each
   one after all of its direct callers, and declare the prototypes in retail `.text` order.
   See [build configuration](build_config.md#deferred-inline-functions).
5. **Literals and placeholders.** Use literals instead of `extern lbl_` pool labels:
   `python3 tools/rodata_promote.py literals UNIT --write` rewrites `lbl[0]` float and double
   labels and bare string labels from the retail bytes, and lists the uses it left alone.
   Generate `static const unk_<ADDR>` placeholders for stripped and asm-only pools with
   `rodata_layout.py placeholders UNIT LO HI`. `python3 tools/rodata_promote.py asm-pools UNIT
   --write` does this for every run of pools that only functions without a C definition refer
   to, and puts each run before the first definition whose literals follow it. A string retail emits between a function's
   strings and its float pool goes in a function-scope `static const char[]` at the end of
   the body. Iterate with `python3 tools/rodata_layout.py diff UNIT` until the functions you
   want sit at retail offsets.

   Then run `python3 tools/rodata_promote.py place UNIT [FN...] --write`. It applies the
   placement edits that the hand-matched promotions needed: it splits an `unk_*` placeholder at
   a function's retail pool and moves the function and its declarations there (#399). It
   defines a `.rodata` label over its stub with the retail bytes and gives a local a dead
   initializer so the float pool follows retail order (#397). It also forces constants of
   8 bytes or less out of `.sdata2` and merges an interior label that no source spells into
   its outer symbol (#395). It keeps a candidate only when no function's score falls,
   rebuilds and repeats. It exits 0 when every target reaches 100%. `rodata_promote.py
   words UNIT [LO HI] [--runs]` and `objdiff UNIT [FN]` show what remains.
   When retail names an interior label `TY` that the build reaches as `BY+K` and other sources
   spell `TY`, so the merge does not apply (the alias-blocked class), `place` tries
   per-use spellings: `BY` as a base offset from `TY`, the same address through a pointer local,
   the whole access (`BY[N]`, `BY.f`, `(T)BY`, `((T *)BY)->f`) as a separate extern `TY`, as an
   overlay read at `TY`, and with the other uses rebased on `TY`. Object-like macros that name
   `BY` are expanded first. It keeps a spelling only when the function also strict-verifies.
6. **Symbols.** A string symbol sized over several strings makes strict verification
   report "MATCH (unverified references)". Shrink it to the string's own size, add
   `data:string`, and add a symbol for each following string.
7. **Gate.** Run `bash build.sh`, then
   `python3 tools/rodata_promote.py gate UNIT --base work/report-before.json --markdown`.
   It checks that the whole DOL is byte-identical, that no function's score fell, and that
   every source function in the unit strict-verifies. A function that scored below 100%
   before and after the change is a known code mismatch: the gate lists it but does not
   block on it, because objdiff does not count it. It also lists the newly counted
   functions and prints the PR evidence block. Ship only when it exits 0.
8. **Ship.** Open one PR per unit and add a row to gap 9 in
   [workflow gaps](workflow_gaps.md#9-strict-only-functions-wait-on-rodata-layout). Finish with
   `python3 tools/sprint_finish.py FN... --unit UNIT --merge`, naming the gate's newly counted
   functions. It marks the claim finished, and the claim keeps the unit from other runs while
   the PR is open. If the unit will not gate, revert it and add a row
   to the parked table with the blocker and the next idea.

## Unattended runs

Hillclimb runs add `--source-only`. It skips units whose `.rodata` start is wrong: hillclimb
holds any PR that changes `config/GL5E4F/splits.txt` or `symbols.txt` until someone reviews
it, so boundary moves belong to interactive threads, one unit per PR. A run works one unit at
a time, ships each gated unit as its own PR, and starts the lane again for the next unit while
`hillclimb budget` allows. When the lane prints that no unit is free, the run takes the plan's
next item. A unit that only needs a `symbols.txt` string split can still ship; its PR waits for
review.

## Parked units

The lane skips these units. Remove a row when its blocker is gone.

| Unit | Blocker and next idea |
|---|---|
| `sn/libc/stdlib/sn_stdlib` | Retail's pool double sits at section offset `0x204`. An 8-aligned ProDG object puts it at `0x200`, and GNU `as` cannot align at link time ([gap 9](workflow_gaps.md#9-strict-only-functions-wait-on-rodata-layout)). |
| `auto/nu3d/ngc/nugscn` | Its `.rodata` references interleave with `nufont_ngc` and `nuhgobj`. It needs three `.text` cuts that have retail evidence, but the reference-less stubs between them have none ([gap 9](workflow_gaps.md#9-strict-only-functions-wait-on-rodata-layout)). |
| `auto/nu3d/ngc/nufont_ngc` | The same `.text` cuts as `nugscn`. |
| `auto/game/obstacle_2` | `fn_800E2770` (92 B) MATCHes only on `lbl_8040B0D8.b`; retail names that address `lbl_8040B0DC`, and every spelling of the alias tried (`u8[]`, `s8[2]`, `u8[4]`, swapped stores) schedules its `stb` before the `sth`. The other `obstacle` pieces count every strict function. Next: a base-pointer macro (`(u8 *)lbl_8040B0DC - 4`) addressing both fields. The automatic alias repair (2026-12-03) tried 16 spellings; each that names the label changes the schedule. |
| `auto/game/main` | `fn_8009FB78` (1,832 B) is strict MATCH at 99.978%: retail loads `gPlayerPointers` at two sites, and the source names it at the first (three uses) but must keep `gPlayer1Pointer[1]` at the second, where the `gPlayerPointers` spelling costs the `r28` base and falls to 99.55%. All 64 spellings of the six uses were scored. Next: give the second site its own local (`struct main_player_s *p = gPlayerPointers[0];`) or a split declaration so it keeps the r28 schedule. The automatic alias repair (2026-12-03) tried 128 spellings; each that names the label changes the schedule. |
| `auto/nu3d/ngc/nurndr` | `fn_80024F68` is strict MATCH at 97.648%: retail cuts `lbl_803378CC` at `lbl_80337928` and `lbl_8033792C`. Merging the labels (size 0x71C0) breaks `nucamera` `fn_8002303C`, which names `lbl_80337924`; f32 stride arrays and a base-offset macro change the schedule. Next: declare the two cut words as their own externs in `nurndr` only and reorder the loads. The automatic alias repair (2026-12-03) tried 264 spellings, including one base-offset use per label for both labels; each that names the label changes the schedule. |
| `auto/gamelib/ngc/saveload` | `fn_800414F8` is strict MATCH at 99.895%: retail loads `lbl_8040A48C` and `lbl_8040A47C`, the low halves of two `u64` serials. Word assigns, a shifted `u64` and a union all move the `r9:r10` pair. Next: a `struct { u32 hi, lo; }` overlay read in retail order. The automatic alias repair (2026-12-03) tried 16 spellings; each that names the label changes the schedule. |
| `auto/game/podrace_5` | `fn_8014D7C8` is strict MATCH at 99.937%: retail names `lbl_80407300` inside `lbl_804072F4`, which C names. Next: a separate `extern` for the +0xC field with the store order kept. The automatic alias repair (2026-12-03) tried 16 spellings; the best, `ent = lbl_80407300` with `unk70C` rebased on it, reaches 156/158 with one `lis r23` scheduled late; each that names the label changes the schedule. |
| `auto/game/levels_3` | `KaminoEReset` is strict MATCH at 99.933%: retail loads `lbl_802DA6EC` inside `lbl_802DA6D8`; naming it in C drops the schedule to 126/150. Next: a pointer local to the +0x14 field. The automatic alias repair (2026-12-03) tried 77 spellings through the expanded `KAM` macro; each that names the label changes the schedule. |
| `auto/nu3d/ngc/nucamera` | `fn_80023628` is strict MATCH at 99.958%: retail loads `lbl_803132B4` inside the C-named `lbl_80313268`, so a merge would break the C name. Next: an `extern` for the +0x4C field. |
| `auto/nu3d/ngc/ngc_video` | `fn_800350B8` is strict MATCH at 99.979%: retail loads `lbl_80407F8E`, the second half of the C-named `lbl_80407F8C`. Next: a separate `u16` extern for the half-word. The automatic alias repair (2026-12-03) tried 6 spellings; each that names the label changes the schedule. |
| `auto/game/creature` | `fn_800AB534` is strict MATCH at 99.968%: retail loads `lbl_8040907F`, byte 3 of the C-named `lbl_8040907C`. Next: a separate `u8` extern. |
| `auto/nu3d/ngc/nuqfnt_ngc_2` | Four functions (732 B) are strict MATCH at 98.857–99.821%; their literals belong to one TU with `nudlistngc` and `nuqfnt_ngc`. Evidence: `lbl_80191CA4` is used by `nuqfnt_ngc` but sits inside `nudlistngc`'s data; the `0x80191D74` and `0x80191DD4` starts are 4 mod 8 while the range holds doubles at `DE8` and `E28`; a `VuMath.h` copy sits at `0x80191BBC`. Next: merge the three units into one TU over `.rodata` `0x80191BB0..0x80191E50` (the merged unit keeps asm `fn_8002B54C` and `fn_8002B978`). `split --promote` (2026-12-03) did not take it: `nudlistngc` and `nuqfnt_ngc` own no `.rodata`, `0x80191AC4..0x80191DD4` has no owner, and a TU start at `0x80191BB0` conflicts with the header copy at `0x80191BBC` (4 mod 8) while the range holds doubles, so the boundary needs retail evidence (a symbol map or the PC build's object order) first. |
| `auto/nufmv/ngc/nufmvmtl` | `fn_800485EC` is strict MATCH at 99.688%: the unit holds three TU pieces with header copies, and the built `.rodata` is 0x18 B against retail's 0x59C. Next: split at the copies, then add stripped-pool placeholders. |
| `auto/game/levels_7` | `split` cut `levels` at its six `VuMath.h` copies; `levels` … `levels_6` now match retail `.rodata` byte for byte. `levels_7` lacks 0x124 B of stripped data after its header; its only source function already matches, so no counted bytes wait on it. Next: a placeholder for the stripped words if a later function needs them. |

## Pitfalls seen

- Hoisting definitions can move a `#undef` above the bodies that use the macro. The call
  then compiles as an implicit function call (gcutscn `GCUT_SAMPLE`). Leave directives in
  place.
- A public `inline` function defined before one of its callers is inlined into it, and
  `__attribute__((noinline))` does not stop that. `order --inline` reports such callers.
- A 4-mod-8 range with a retail double inside cannot match from the start of an object:
  the boundary is wrong. Never pad around it.
- Old placeholder files carry filler stubs (`static inline ... unk_ADDR_stub(void) { return "~p0000C"; }`)
  whose strings stood in for 4- or 8-byte gaps. Once the layout reaches retail, replace each with the
  retail words (`__attribute__((section(".rodata")))` for 8 bytes or less) or the string the function
  really uses. Placeholder names can be 4 bytes off: check the first word against retail.
- Running `literals` over a file whose placeholders already cover the C pools duplicates every pool.
  Fix those layouts from a word-level diff instead: trim the placeholder words a function's pool
  supplies, cut a placeholder where a C function's pool sits inside it, or give a literal back to a
  function whose retail pool follows its strings (`KaminoEReset`).
- `literals` reads the split object `build/GL5E4F/obj/UNIT.o`. After a boundary move it
  refuses until `bash build.sh` has rebuilt that object at the new size.
- A const array of 8 bytes or less (a short string such as `"GP"`) goes to `.sdata2`. Keep
  it in `.rodata` with `__attribute__((section(".rodata")))`.
- `split` names each piece after its own `__FILE__` paths and prints a TU that has no
  functions as "folded in". Each piece gets a prototype for every function it calls in
  another piece; without one, an implicit `int` call turns a `u32` return into signed
  conversions with a different double constant (`fn_800376AC`).
- Hoisting keeps in place a declaration of a function the file declares in more than one
  form. A K&R `memset();` before a call emits `crclr cr1eq`; moving the prototyped
  declaration above that call breaks the match (`fn_80034008`).
- `order` adds prototypes for callbacks its moves leave undeclared, and prints a `macro:`
  warning when an `#undef` lands before its `#define`.
- Code at 100% that refers to an asm-only function's pool still needs that pool's bytes as
  a placeholder at the asm function's position.
- `order` hoists shared declarations (including `struct tag;` forward declarations) above
  the first body before it moves bodies.
- A split hoists shared declarations above the first body so `order` can move bodies. A
  `#define` used once moves with them: `va-ppc.h` needs its `_STDARG_H` define above the
  `#include`, or varargs functions fall from 100% to about 70%.
- Retail can emit a file's strings before every function's pool (nurndr: the `nudlist_gen.h`
  check, `__FILE__` and the stripped `NuRndrItem` messages). Named file-scope `static const char`
  arrays at those positions reproduce it; shrink the covering `symbols.txt` label to each
  string's size (with its NUL) so strict verification can check the reference.
- `order` can move a function below another function's local `#define` (force: the
  `lbl_80409410` cast macro of `fn_80126BF0`), so the next function reads the label through
  the macro and loses its `@sda21` load. Put the `#undef` back right after the function that
  owns the macro.
- Retail can emit one function's string ahead of earlier functions' pools (force:
  `RattleForce`'s `"LegShakeL"` before `fn_801261FC`). A named file-scope string at that
  position reproduces it.
- A pool constant that retail emits first although the code uses it later can come from a
  dead initializer: `fn_801220A8` matches with `f32 amount = 0.0f;` at the top, and its `0.0f`
  moves ahead of `1.0f`.
- A pool can still differ in order inside one function when GCC creates the constants in
  another order than retail. `NuAnimCurveSetApplyBlendToJoint2` (`nuportal_gen_3`) emits
  `1.0f` after `10430.378f`; retail has it right after `-1.0f`. Fixed (#381) by reading
  `-1.0f` and `1.0f` through `extern const f32 lbl_801907D4[], lbl_801907D8[];` with a
  `section(".rodata")` placeholder before the function carrying their words.
- A literal can change code that matched through an extern pool label: GCC keeps an extern
  label's address in a register across a loop, but folds a literal (pickups `fn_8013E34C`:
  `lis r24, lbl_801AED54@ha` hoisted). Keep the extern for the use and give it its bytes with
  `static const f32 name[1] __asm__("lbl_801AED54") __attribute__((section(".rodata"))) = { 0.2f };`
  at the retail position.
- `asm-pools` puts an asm-only function's pool before the first definition whose literals
  follow it. When another function's strings sit between them in retail (pickups: the
  `fn_8013EF38` strings after `fn_8013DB18`'s pool), move the placeholder to the asm
  function's `.text` position.
- A word C code reads through its retail label (`extern f32 lbl_ADDR[]`) is not emitted by
  that function, so `asm-pools` keeps it in the run (ngcapi `lbl_80192B78`, read by
  `fn_80037FEC`).
