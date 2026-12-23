# State

**Where we are: 94.06% in matching C/C++ (9,749 of 10,194 functions, 2026-12-23). The third session is over: no agent is running, everything is landed but
`r22c` in lane 12 (step 1).**

## Next steps (for the new chat)

1. **Lane 12 holds unlanded work: do not reset or drop it.** `src/modules/r22c.cpp` is written, all 59 functions; its agent was cut off by a network error (HTTP 403) before
   the end. By its last words everything matches, not checked again. Open: `s8 SceMesGetSelection()` (its change in `include/sce_com.h` and `src/sce_com.cpp`) breaks
   `leverEvent` of `r311`; the start of `.rodata` of `r22c` in `config/module_sections.csv` is off. `git diff` there, then sync, solve both, land.
2. Rooms not written yet: `r20d` `r208` `r209` (G17), `r300` `r318` (G18), `r502` `r513` (G26), about 158 KB. How a room goes: `process/notes/G16_rooms.md`.
3. Then "The tail" of the queue: H2 to H5 and H7, last H6, the `FAKE` places and the `goto`s without a mark. All files of the game were compared with the queue: none is unnamed.
4. Lanes: 12. With 16 the 5-hour usage limit was reached after about 3.5 hours and all agents were cut off. The PC itself carries 14 to 16.
   Never the same file in two parts; when a part is split, tell the running agent at once (`SendMessage`), and agents take on only files that their part names.
5. If the main session's shell stands in `.lanes/fix` after a landing: tell every new agent the full path of its lane.
6. `tools/verify.sh --clean` stopped once after 3 seconds ("did not come to its end") while another tool ran in the main folder; cause not known, the next run passed.
   Keep the whole output if it happens again. `tools/progress.py --units` takes minutes under load: do not wait for it.
7. Small things for the tail: the "WRONG after ..." notes of `deadstrip.py -v` (list in `process/leads.md`); `GlobalSwitch` in `include/global.h`.

## Open questions for the user (none is allowed before a yes)

| what | what it brings | asked |
| --- | --- | --- |
| The second compiler rule switched off in the build too (2 more bytes in the copy, disclosed in the README): `process/notes/S3_widths.md` | 14 functions, 11,388 bytes, match from plain source (17, 18,104 bytes with the em40 copies); all 6,717 matches of that time stay, all 345 objects byte-identical. After a yes: `tools/late_loads.py`, README, the 14 texts of `process/parked/`, `verify.sh --clean` | 2026-12-23 (third session): asked, never answered, so not allowed. `Em21EscapeCall` waits for it too (15 functions by now) |
| Three vector helpers with some ordinary instructions, exact texts in `process/parked/esp_sub/`: `SetLength2` (one `sw $8`); `ScreenPoints` in two forms, with and without texture coordinates (a loop: `addiu`, `add`, `and`, `addi`, `bnez`) | `cEsp::CommonMove` 472, `EspCalcVertex2D` 236, `EspCalcVertex3D` 264 bytes: each matches in a try | texts ready, not asked |
| `lq, dsll32, or, sq, addiu 0x80`; `lwl/lwr` x4, `sw` x4 | `InsCLT`, `InsCLTNonTexture` (452 bytes); `getKeyFF` | no |

Show the exact text of each helper when asking. Those of the last row are not written out yet.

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
| `AddST` / `AppendST` with the register number as a parameter (`"r"(reg)`); the matrix copy `lq` x4, `sq` x4, `addiu 64` (`PutMatrix`, text in `process/parked/ps2trans/`); the pose copy `lq` x3, `sq` x3 and pose clear `sq $0` x3 (texts in `process/parked/motion/MotionMove.cpp`) | yes, 2026-12-23 (part A4) |
| A test, nothing landed: a separate copy of the compiler without the rule that joins one constant of two widths in a loop | yes, 2026-12-23, test only (part S3); using it in the build needs a new yes |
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
- 2026-12-23, end of the second session: 52.55% (5,288 functions). `verify.sh --clean` PASS, 136 of 136, 38 s on the quiet PC; selftest OK, 425
  checks. 23 FAKE lines, 100 parked files. Finished in it: all weapon files, `em31` `em32` `em35` `em36` `em39` `em3f` `em2b` `em2c` `em2d` (but for a
  few functions), the player, objects, camera, light, loading.
- 2026-12-23, third session, first checkpoint: 62.02% (6,297 functions), 16 lanes, load 20 to 40. `verify.sh` PASS, 136 of 136, 29 s under load. 29 FAKE
  lines (3 new ones in `sce_at`: `on++` in `itemCreate` is the weakest, try it again in the tail). Read: `pl_npc`, `sce_at`, `mercenaries`: real C++.
- 2026-12-23, third session, second checkpoint: 67.35% (7,011 functions), 16 lanes. Enemies done but for `em4e` `em21` and the tail; rooms have begun. Part T4 closes a
  gap: a static function without a line in `config/symbols.csv` was not compared by name.
- 2026-12-23, third session, third checkpoint: 70.61% (7,374 functions), 16 lanes. Every function is now compared by name (`verify.sh` refuses one without a name); five were
  not, all matched. Data still asm: only `ss_cap`. Decided: stand-ins for functions the linker removed are invented code; they get `/* GUESS: ... */` and are counted (part T5).
- 2026-12-23, third session, fourth checkpoint: 80.71% (8,443 functions), 12 lanes. All enemies and all screens stand but for single functions. 47 `FAKE` places (33 at the
  second checkpoint: too many came with the tail), 27 `GUESS` places, both counted by `check_rules.py --list`. 15 functions wait for the second compiler rule.
- 2026-12-23, end of the third session: 94.06% (9,749 functions; it began at 52.55%). `verify.sh --clean` on 12a38fc: PASS, 136 of 136. 148 of the 160 room files have
  no `INCLUDE_ASM` left. 60 `FAKE`, 37 `GUESS`. Decided: a `goto` that only serves the match carries `FAKE`; the check gets an exception for the unused static of `r503` (G26).
