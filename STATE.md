# State

**Where we are: 18.57% in matching C/C++ (1,917 functions, 2026-12-23 01:42). Foundation done; `cselib`
complete. Running: `process/queue.md`, C10, E3, E8, E7, C6, D13, W1, D15, D2, E6, D12, E1, C3, G1 in lanes 1 to 14, D16 in lane 15, E9 in lane 16, T2 in lane 17. Then
the open parts of phase 1, and the other module files.**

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
  `sw x4, addiu` (2). **Not allowed** (not asked in earnest yet; collect how many functions need them first):
  `lw, lw, sw, sw, sd, addiu` (`process/parked/filter09/`) and `ABSF` without `volatile` (`em_*`: `r1_beetle`). :Lane 13 measures the evidence for these two and for `LIMIT_ANGLE` with `"$f4"` named as destroyed (`em10` 15, 1B, perhaps 01, 33). **`lw, lw, sw, sw, sd, addiu` stands in 21 functions
  of the boot ELF (38,600 bytes, list in `process/leads.md`): ask the user as soon as lane 13's note is there.** Before:: `Esp12_Trans` and the float `FILTER::draw_scrn` need the first too; `SetFreeWork` of `esp14` matches with the second.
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
| Two sister forms of the packet helper (`sd, sw, sw, addiu 16`; `sw x4, addiu 16`) | yes, 2026-12-23; no others |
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
