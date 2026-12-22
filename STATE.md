# State

**Where we are: set up, nothing decompiled yet (0%). F1 done. Running:
phase 0 of `process/queue.md`, parts F5, F2, F3 and F4 in lanes 1 to 4.**

## What is known (measured during the set-up, December 2026)

- Boot ELF `SLUS_211.34`: 3,096,892 bytes, sha1 `98b2a702…` (`config/checksums.sha1`). `.text`
  0x100000–0x2EF91C (2.0 MB: game, Sony libraries, middleware). A real section table.
- It carries a symbol table (`.sndata`, SN Systems format) with 7,409 symbols, about 6,000 of
  them functions, with GCC 2 mangled C++ names: classes, members and parameter types.
- 135 distinct loadable code modules (`disc/modules/*.rel`) in `DATA/BIO4DAT.AFS`: enemies,
  weapons, player costumes, stages, the sub-screen. Many are near-copies (the `em10` … `em20`
  family, the weapons), so 18 MB of code hold about 3.4 MB of distinct code.
- Compiler: GCC 2.9x family, C++, SN linker. Exact build and flags unknown: part F2.
- **100% = 10,206 distinct game functions, 4,817,720 bytes**: boot ELF 4,153 / 1,459,172,
  modules 6,053 / 3,358,548. Named: 77% of the boot ELF's functions, 24% of the modules'.
  Details and evidence: `process/notes/F1_inventory.md`.
- The boot ELF comes from 265 source files (`config/units.csv`, checked by `tools/units.py`);
  216 of the file names and 47 of the starts are guesses.
- The boot ELF's code holds 1,523 leftovers of 8 bytes from functions the linker removed; the
  rebuild must reproduce them (`Image.residue` in `tools/image.py`).
- No existing decompilation is used or looked at (`CLAUDE.md` §5).

## Decisions

- **Goal in numbers:** every distinct game function once, boot ELF and modules together.
  Libraries (Sony, middleware, the C runtime) stay asm and do not count. `cselib` (Capcom's own sound code, 0.3%) counts.
- The hash check covers the boot ELF and all 135 modules.
- Every lane lands its own work; there is no build agent. Reasons: `process/lessons.md`.

## Approvals by the user

| what | state |
| --- | --- |
| Compilers: GCC-based PS2 builds (Sony ee-gcc, SN ProDG) from the public collection `decompme/compilers` | yes, 2026-12-22 |
| `decomp-permuter` (public tool, for nearly finished functions only) | yes, 2026-12-22 (`simonlindholm/decomp-permuter`) |
| Publishing on GitHub, every landing pushed at once | yes, 2026-12-22: remote `origin`, public. The remote URL carries the account's name in front of `github.com` because the PC knows more than one login; keep it that way |

## Tools

`tools/selftest.py` proves the compare tools (no compiler needed). Set-up notes: `process/notes/setup_tools_analysis.md`, `process/notes/setup_tools_harness.md`.
Build: `tools/dk.sh --build`, `python tools/extract.py`, `tools/verify.sh`.

## Progress log (one line per checkpoint)

- 2026-12-22: set up.
