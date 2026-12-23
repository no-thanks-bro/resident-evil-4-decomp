# N1: names for the members

## The tool

`tools/dk.sh python3 tools/members.py ...`
- `--top`: classes by uses of members without a name. `CLASS`: one line per member (uses; W written, C compared, A argument, & address, R read; functions; what it meets).
  `CLASS.field_0x10 CLASS.field_0x14 ... -n 12`: every use as its statement with the member as `_`, equal ones joined. Ask for 10 to 20 members in one call.
- `--rename -f LIST`: lines `CLASS OLD NEW   # what it is`. The text goes into the header behind the offset. `--dry` first: it refuses a name that the class, a base or a derived class has,
  or that is a macro. Where a parameter has the new name it writes `this->`. `LOOK` lines are for the eye: comments that name a member, code that is not compiled.
- How it knows the class: each use gets a name of its own in a copy of the source and the compiler complains with the class. So it is as sure as the compiler, also in macros, templates and parked functions
  (compiled in the place of their `INCLUDE_ASM`). Not covered: the files in C (`src/eml*.c`), code behind an `#if` that no build takes, `scratch/`.
- The index is kept (`build/members.pkl`, and `/cache/members.pkl` for all lanes): only changed functions are compiled again. From nothing 1 to 4 minutes, else about 15 s.

## How a part goes

1. `CLASS`, then the evidence of its members, the most used first. Write the list. A name needs one of: the name of a game function that sets, gets or passes it (`getGuard_r`, `setCharacter`), of a table or a
   constant of the game that goes into it (`pl_fs_tbl`, `gxCsScale[..]`), a computation that has one meaning (`x * x + z * z` of a difference), or a member with a name that it is copied to or from.
   Not enough: a local variable's name alone (we made it up), or a single use.
2. `--rename --dry`, look, `--rename`, correct what `LOOK` names, `tools/verify.sh` (all objects are compiled again when a shared header changes: 2 to 4 minutes), land.
3. The landing refuses with a conflict when another lane has touched one of the same lines. Do not resolve by hand: `process/after_rename.sh`.
4. Lines of shared classes go into `process/member_names.txt` (the script for the other lanes reads it). Classes that only one source file uses need no line there, unless a lane works in that file.
5. Members that become one array: `--rename` each to a name of its own (`shot_frame_a0`), then replace text. The tool does not see the last name: look yourself whether a base class has it (`cEm::yarare`),
   and whether a file has a static of that name (`face` in `pl_npc.cpp`): the compiler says it, `grep FAILED -A4` in the output of `verify.sh`; the lines "WRONG after" of `deadstrip` are no failure.
6. A member that stands in the fixed text of an assembly helper (`cParts::save_pos`, `save_ang`, `save_sca` in `SavePoseM()`): `--rename` does the source, the text in `tools/check_rules.py` is changed by hand,
   `tools/dk.sh python3 tools/selftest.py` must stay OK, and the landing needs `ALLOW_PROTECTED=1`.

Cost, measured: 185 members with about 21,000 uses in three landings; per member one screen of evidence (0.5 to 1 thousand tokens) and nothing else, the landing costs the same for 5 names or 100.
So take as many as are clear in one landing, one landing per class or two. Style: lower case with `_`, short, the game's own words (`no`, `ck`, `hokan`, `yarare`, `r_no`), as in `include/model.h`.

## Done, and left out on purpose

`cCoord`, `cModel`, `cEm`, `EM_LIST`, `MOTION_INFO`, `YARARE_INFO`, `cAtariInfo`, `cParts`, `cPlWep`, `cPlayer`, `cSubChar`, `GLOBAL_WORK`, `SYSTEM_SAVE`, `ID_UNIT`, `cEffectCore`, `cEsp`, `cObjWep`: the members used most.
- `cPlayer` 0x4D0 to 0x500 and `cSubChar` 0x67C to 0x688 are work space whose meaning changes with the action: `work0` ... `work7`, `work_f`, `work_vec`.
- `cModel` 0x15C is four members now: `shadow_fade`, `field_0x15d` (the vector unit gets 1 for 0, else 0; what it does with it is not known), `overlay_kind`, `field_0x15f` (goes with it, nothing on the PS2 reads them), then `overlay_rate`.
- `GLOBAL_WORK` 0x00 and 0x04 are only read, 0x7ED1 and 0xB3B8 only cleared or tested once, 0x1C0, 0x7EB0 and 0xB344 are places where a `memset` or a copy begins; `cSceSys` 0x00, 0x6F the same. No name.
- `EM2B_WORK` 0x744 (while it runs, r_no[1] = 6 is allowed; looks like a wait the wrong way round); `EM2C_WORK` 0x66C, 0x670, 0x828 (only written), 0x680 (only counts down);
  `EM2D_WORK` 0x683 (effects ended at death, nothing makes them), 0x685 (only written).
- The screens (N7), not clear: `SUB_SCREEN` 0x23C (never written) and 0x248 (its sum with the address), 0x226 (`STATUS_FLAG_23` before), 0x32D, 0x334 (one write each); `ID_UNIT` 0x05, 0x07 and
  the same two in `ID_DATA_1`, `ID_DATA_2` (0x06, 0x08), `IDSystem` 0x08 (the largest 0x05 of its units); `Message` 0x71 (command 0x0D sets it, nobody reads it); `OptionScreen` 0x0E (`SAVE_FLAG_05`, how the knife is raised).
- Not clear: `cAtariInfo` 0x2A, 0x30, 0x60, `YARARE_INFO` 0x34 (a square of a distance, only `GetWepTargetList`: from the line of the shot in `yarareShotCk`, from its start in `emLineAtCk`).

## Sharing out the rest

One lane per row, so that no two rename in one class. The numbers are uses of members without a name.
| part | classes | uses, members |
| --- | --- | --- |
| N2 | `EM10_WORK`, members 0x000 to about 0x2FF (`tools/members.py EM10_WORK -n 255` shows the offsets) | half of 9,648, 255 |
| N3 | `EM10_WORK`, the rest: begins when N2 has landed its last list, or takes only offsets above 0x300 and lands in turn with N2 | the other half |
| N4 | `EM39_WORK`, `EM32_WORK`, `EM38_WORK`, `EM31_WORK` | 2,080, 205 |
| N5 | `EM2C_WORK`, `EM2D_WORK`, `EM2B_WORK` | 1,796, 176 |
| N6 | `EM35_WORK`, `EM36_WORK`, `EM3C_WORK`, `EM3F_WORK`, `EM_SHIELD_WORK`, the other `cEm..` and `EM.._WORK` | 1,100, about 180 |
| N7 | `SUB_SCREEN`, `ID_UNIT` (rest), `IDSystem`, `ID_DATA_1`, `ID_DATA_2`, `OptionScreen`, `Message`, the `ss_...` classes | 1,900, about 200 |
| N8 | `GLOBAL_WORK`, `SYSTEM_SAVE`, `SAVE_ITEM`, `RESET_KEEP`, `EMI_POINT`, `cSceSys`, `SCE_AT_...` | 1,000, about 110 |
| N9 | `cModel` (split 0x15C first), `cModelInfo`, `cModelData`, `cPlayer`, `cSubChar`, `cPl...`, `cObjWep`, `cLight...`, `AtEffInfo`, `TEX...`, cameras, effects | 2,200, about 350 |

After these about 1,650 members are looked at; expect a third to stay `field_0x..` (padding, one use, no meaning to be seen). The `EM.._WORK` classes are easier than they look: siblings use the same words
(`target_dist`, `sub_route`, `neck_ang`, `motion2`), so read the header of a sibling that has names (`include/em30.h`, `include/em34.h`) first.
