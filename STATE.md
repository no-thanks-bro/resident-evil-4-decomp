# State

**Where we are: 43.04% in matching C/C++ (4,315 functions, 2026-12-23). The user asked to wrap up: nothing new is launched, the 14
running lanes finish and land. If this text still stands, the session was cut off before the last handoff: `tools/lane.sh status` first,
then launch every part marked `lane N` in `process/queue.md` again in its lane (playbook §1, step 3).**

## Next steps (for the new chat)

1. The hanging assembler is only half solved. Since fecd707 `tools/cc.py` stops and starts it again after 60, 120 and 300 s, but in lane 13 the
   source of `light08` still ran out of time (a landing failed; the next one went through). The same with `wep47` in lane 8.
   So it can hang several times in a row: find the cause (both are near-copies built in many images at once; is it load?).
2. Refill lanes from `process/queue.md`: the big enemies G5 to G9 and the parts D6, D9, D11, D17 to D20, then G10 to G19; parked functions last.
3. Lanes: 14 run well with the shared store (74 landings in an hour; load 35 to 70 in bursts, from `variants.py`). A landing takes 30 s to 2 minutes.
4. Shared headers (`em.h`, `em10.h`, `atari.h`, `player.h`): a change to them lands at once and alone. One lane was refused five times.
5. At the next checkpoint: `GlobalSwitch` in `include/global.h` (FAKE, 45 entry functions depend on it): which function stands there?

Look at: `tools/selftest.py` failed two build checks once ("nothing to do", "as before") right after a rebase; cause unknown. Two runs at the end, one right after a rebase, were fine (412 checks).

Question for the user (asked 2026-12-23, **not allowed until a yes**): may the asm of `AddST` / `AppendST` take the register number as a parameter
(`"r"(reg)` for `"r"(SCE_GS_ST)`, same six instructions)? With it `create_screen_tex` and `create_screen_tex_sci` (6,928 bytes, parked) match;
without it 98.9% and 99.7%.

Question for the user (asked 2026-12-23, **no test before a yes**): a test only, nothing landed, with a separate copy of the compiler without the rule
that joins one constant of two widths in a loop (`process/leads.md`, "One constant, two widths"; 5 functions of `em2b`, 3 of `em10`, perhaps `Em39WarpCk`).

Question for the user (not asked yet, **not allowed until a yes**): ordinary instructions inside the vector helpers of `esp_sub`: one `sw $8` at the end of
the length in `cEsp::CommonMove`; loops with `add`, `addi`, `and`, `bnez` in `EspCalcVertex2D` and `EspCalcVertex3D`. Show the exact text first.

Question for the user (not asked yet, **not allowed until a yes**): two copy helpers: a matrix (`lq` x4, `sq` x4, `addiu 64`; 4 functions of `ps2trans`,
two of them, `Trans_before` and `UpdateMtx`, match with it) and `lq` x3, `sq` x3 (`MotionMove`). No plain C++ form gives them (tested).
Best asked together with the other helper questions here, each with its exact text and what it brings.

Question for the user, only when it is worth it: a helper for `InsCLT` and `InsCLTNonTexture` (`lq, dsll32, or, sq, addiu 0x80`,
452 bytes). **Not allowed until a yes.** `getKeyFF`: `lwl/lwr` x4, `sw` x4, only there.

## What is known (measured during the set-up, December 2026)

- Boot ELF `SLUS_211.34`: 3,096,892 bytes, sha1 `98b2a702…` (`config/checksums.sha1`). `.text`
  0x100000–0x2EF91C (2.0 MB: game, Sony libraries, middleware). A real section table.
- It carries a symbol table (`.sndata`, SN Systems format) with 7,409 symbols, about 6,000 of
  them functions, with GCC 2 mangled C++ names: classes, members and parameter types.
- 135 distinct loadable code modules (`disc/modules/*.rel`) in `DATA/BIO4DAT.AFS`: enemies,
  weapons, player costumes, stages, the sub-screen. Many are near-copies (the `em10` … `em20`
  family, the weapons), so 18 MB of code hold about 3.4 MB of distinct code.
- **Compiler: SN GCC 2.95.3 build 1.36**, `-G0 -g -fno-exceptions`: 58 of 64 samples match, the
  best other build 23 (`process/notes/F2_compiler.md`). Level per source file: boot ELF 129
  units `-O2`, 90 `-O1`, 46 on weak evidence (`opt` in `config/units.csv`); modules `-O1`,
  em40 to em4f `-O0`; `cselib` is C with `-O1 -G8`.
- The game's assembler was newer than the one we have; `tools/ps2as.py` makes up for the one
  known difference. Worth asking the user for a later SN build only if functions fail in a way
  that no source form explains.
- **100% = 10,194 distinct game functions, 4,816,676 bytes** (boot ELF about 1.46 MB, modules 3.36).
  Apart from it: 12 functions, 1,044 bytes, that are one block of vector assembly. Named: 77% of the boot ELF's functions, 24% of the modules'.
  Details and evidence: `process/notes/F1_inventory.md`.
- The boot ELF comes from 265 source files (`config/units.csv`, checked by `tools/units.py`);
  216 of the file names and 47 of the starts are guesses.
- Both are rebuilt byte-identical from assembly: the boot ELF from 268 unit objects, all 135
  modules from 321 source files, 21 of them shared (`process/notes/F4_modules.md`; 145 file
  names are guesses). The leftovers of functions the linker removed
  are made by `tools/deadstrip.py` (`process/notes/F3_rebuild.md`).
- Where the module bytes are: `em10` (one file, 31 modules, both levels) 803 KB, then `em39` 103, `em2d` 73,
  `em2c` 70, `em2b` 68, `em32` 61, `em36` 56, `em31` 56, `em35` 55, `em3f` 47; 303 files in all.
- Cost (F8, weapon files): first member of a family about 10 minutes, a near-copy about 0.1 turns and
  seconds of time per function; landing and repairs as much again.
- `em10`: a function costs about 2 turns and 3 minutes for both levels when it starts from `tools/draft0.py`
  (measured on states of 300 to 1,600 bytes).
- The build works on a copy in `build/tree/` and compares sources by content: a check takes 4 to 12 s, a
  whole landing about 30 s, `--clean` 42 s. `configure.py` always runs before `ninja`.
- `tools/classes.py NAME` shows a class; members of about 260 classes stand in `include/`, read from the
  code; types with `?` are guesses (`process/notes/F10_classes.md`). Module classes have no headers yet.
- No existing decompilation is used or looked at (`CLAUDE.md` §5).

## Decisions

- **Goal in numbers:** every distinct game function once, boot ELF and modules together.
  Libraries (Sony, middleware, the C runtime) stay asm and do not count. `cselib` (Capcom's own sound code, 0.3%) counts.
- The hash check covers the boot ELF and all 135 modules.
- **Vector-unit code:** the compiler cannot produce these instructions, so the original must have
  used inline assembly helpers. Allowed only as small named helpers (`include/vu0math.h`,
  `vu0packet.h`; 11 of them explain 929 of 969 such functions). 12 functions that are nothing
  else are in neither side of the main number, but reported apart: asm never counts as done.
- **Six asm helpers with ordinary instructions are allowed** (user, 2026-12-22; `CLAUDE.md` §4), because
  the original had them: `LIMIT_ANGLE` (certain: `addi` stands 133 times in the boot ELF's game code
  against 53,149 `addiu`, 127 of them its line; a named function in em40), `ABSF`, the `abs.s` macro,
  `sqrt.s`, `MTXClear`, the packet helper `sd, sd, addiu`. Exact text in `check_rules.py` (part A1).
  Two sister forms of the packet helper are allowed since 2026-12-23: `sd, sw, sw, addiu` (18 functions) and
  `sw x4, addiu` (2). **Also allowed on 2026-12-23**
  (evidence in `process/notes/S2_helpers.md`; built in with cb3a423): `LIMIT_ANGLE` with `"$f4"` named as destroyed;
  `ABSF` with `"memory"` and without `volatile`; the texture coordinate helper `lw, lw, sw, sw, sd, addiu` (90 places in
  21 functions, 38,600 bytes; ten plain C++ forms failed).
  Any further one needs the user's yes: park the function as matching text and put the question in the report.
- **The compiler's alias rule: the changed copy is allowed** (user, 2026-12-23), disclosed in the README. The game's
  compiler does not have a rule that build 1.36 has (`process/notes/F2_compiler.md`, "A rule that is too much"):
  plain globals are loaded after member stores. In a test copy without the rule (3 bytes changed) plain source matched in
  all five places tried and all 652 matches of that time stayed. Probably the game had a later SN build; the public
  collection has none. In the build since 97fe6f2 (`tools/late_loads.py`; the 1,178 matches of that time all stayed); if a real
  later build turns up, it replaces the copy.
- Every lane lands its own work; there is no build agent. Reasons: `process/lessons.md`.

## Approvals by the user

| what | state |
| --- | --- |
| Compilers: GCC-based PS2 builds (Sony ee-gcc, SN ProDG) from the public collection `decompme/compilers` | yes, 2026-12-22 |
| `decomp-permuter` (public tool, for nearly finished functions only) | yes, 2026-12-22 (`simonlindholm/decomp-permuter`) |
| Six asm helpers of the original, exact text fixed in the checker | yes, 2026-12-22 |
| Two sister forms of the packet helper (`sd, sw, sw, addiu 16`; `sw x4, addiu 16`) | yes, 2026-12-23 |
| Corrected compiler notes for `LIMIT_ANGLE` (`"$f4"`) and `ABSF` (`"memory"`, no `volatile`); the texture coordinate helper (`lw, lw, sw, sw, sd, addiu 16`) | yes, 2026-12-23; no others |
| A second form of the texture coordinate helper: the same six instructions with `otw->vif1_ptr` itself as the operand (`AppendST`, in since d6e8ed5) | yes, 2026-12-23 |
| A copy of the compiler with the one alias rule switched off, disclosed in the README | yes, 2026-12-23 |
| Publishing on GitHub, every landing pushed at once | yes, 2026-12-22: remote `origin`, public. The remote URL carries the account's name in front of `github.com` because the PC knows more than one login; keep it that way |

## Tools

`tools/selftest.py` proves the compare tools (no compiler needed). Set-up notes: `process/notes/setup_tools_analysis.md`, `process/notes/setup_tools_harness.md`.
Build: `tools/dk.sh --build`, `python tools/extract.py`, `tools/verify.sh`.

## Progress log (one line per checkpoint)

- 2026-12-22: set up; foundation F1-F7 and F9; 0.601% (225 functions).
- 2026-12-23 00:33: 5.078% (1,085 functions), 14 lanes. `verify.sh --clean` PASS, 136 of 136, 52 s. 5 FAKE places
  (`em` 2, `esp17`, `esp49`, `ps2mtx`), 34 parked files, 9 of them late loads. Three landed files read: real C++; many
  members of `cEm10` are still called by their offset (`field_0x…`), to be named when their use is known.
- 2026-12-23 01:30: 17.208% (1,850 functions), 16 lanes. `verify.sh --clean` PASS, 136 of 136, 97 s under load. 8 FAKE
  places, 47 parked files. The PC was at full load (about 80 jobs for 20 cores): the containers now share 16 cores, a build
  uses 8 jobs, and no lane is added before part T2 (shared compile results) is done.
- 2026-12-23 02:37: 26.864% (2,582 functions), 18 lanes. `verify.sh --clean` PASS, 136 of 136, 207 s under load. 14 FAKE lines, 74 parked
  files. A push was held back by a commit with local time; a hook now stores the times in UTC after a rebase.
- 2026-12-23, end of the session: 31.54% (3,235 functions). `verify.sh --clean` PASS, 136 of 136, 37 s on the quiet PC; selftest OK, 412 checks
  in two lanes. 14 FAKE lines, 98 parked files.
- 2026-12-23, second session, first checkpoint: 38.70% (3,819 functions), 14 lanes, load 40 to 55. `verify.sh` PASS, 136 of 136, 102 s under load.
  Three landed files read (`em_shield`, `em39`, `pl_wep33`): real C++; members of enemies still often called by offset.
- 2026-12-23, second checkpoint: 41.93% (4,190 functions), 14 lanes. `verify.sh` PASS, 136 of 136, 23 s. 19 FAKE lines, 88 parked files.
  For the tail: `deadstrip.py -v` says "WRONG after SetFreeWork" for `esp14`, `esp42`: a removed function there is not right yet (the bytes are).
