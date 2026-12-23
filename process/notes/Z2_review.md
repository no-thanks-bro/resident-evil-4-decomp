# Z2: what a first reader sees

24 files, drawn with Python's `random.Random(4)`: `sample(sorted files, 12)` of `src/` and then 12 of `src/modules/`, without
the files of the last functions. Drawn: atari_info, dmg, eflSifRpc, em_item, em_shield, esp0c, espgen10, ik, light03, obj_robo,
obj_trolley, sce_com; em1a_set, em46_set, pl_hunk, pl_wep11, 15, 44, 45, 50, 54, r20c, r500, r508.

General impression: the code reads like a programmer's; no empty comments, none about the compiler except the FAKE ones. What stops
a reader is numbers. Counts are of `src/` on 2026-12-23, by pattern (`grep`), so they are a size, not an exact number.

## Corrected and landed

- Objects: all kinds have a name in `cObjMgr::ID` (from the `Obj..._init` that each module puts into `ObjInitFunc`), used everywhere.
- Things of a room (door, box, rack, ...): `EM_ID_...` in `em.h`, from the classes that `cEmMgr::construct` makes. Left as numbers:
  `ps2trans.cpp`, which does not include `em.h`; comparisons in a `switch`.
- The eight comparisons "this weapon does nothing to things" stood 18 times in the same words: `IS_NO_DAMAGE_TO_THINGS` in `em.h`.
  Near copies with other weapons stay as they are (em_mine, em_switch, em_window, em27, em2a, em2b, em3c).
- `EVT_FUNC_CANCEL`: the fourth call of an event's function (`Event::RunEvtCancel`), was a bare 3.
- `OpenBoxType` has names, from what `OpenBoxMain` does with each; `SCE_TASK_ANY` / `SCE_LEVEL_ANY` for 20: `SceExec` looks for a free task.
- Casts to an enum that had the name already (EM_STATUS, cAtariInfo::PRIORITY, ACTION_FUNC_TYPE, ...): gone in 70 files.
- `#include "include_asm.h"` without use (33 files), `PI` defined a second time (8 files), runs of blank lines (17 files).
- In the drawn files: states of `r_no[1]` and of the giant statue, wrong comment in r508 (four old enemies stay, not five), names in r20c.

## Seen in many files, by kind

| kind | number | proposal |
| --- | --- | --- |
| `(SCE_PRIORITY)2`, `(SCE_LEVEL)20`, `SceExec(20,`, `(OpenBoxType)n` | about 1,000 + 670 + 790 + 190 in 170 files | ready: `python3 process/notes/Z2_constants.py $(git ls-files 'src/*.cpp')`, tried on the whole tree: 136 of 136 files identical. Run it when the lanes that rename members are done: it touches lines next to theirs |
| other casts of a number to an enum | about 1,700: ACTION_TYPE 206, ID_CLASS 203, ActionButton::DISP_FLAG 193, EM_WRAP_NO 141, EM_LIST_NO 126, ETCMODEL_ID 113, UP_CUT_ATTR 80, TEX_OWNER 78, SCC_MODE 73, SS_OPEN_FLAG 63, SS_ATTR_FLAG 54, EMW_NO 53, ... | one agent, enum by enum: read the function that takes the value, name what is clear from it, extend the script by a line. EM_WRAP_NO and EM_LIST_NO are plain numbers of a room: an `int` overload is not possible (the names are the game's), so leave the cast |
| weapon numbers: `dmg_info.kind == 0x..`, `wep_no == 0x..` | 313 in 39 files, 92 in 29 files | `enum WEP_NO`: `weaponTbl` in `item.cpp` gives item, weapon number and kind of bullet; the number is also that of the module `pl_wepNN`, whose class has the name (1 Fn57, 2 Ruger, 3 Mauser, 4 Xd9, 5 Civilian, 6 Government, 7 Shotgun, 8 Striker, 9 Sniper, 10 HkSniper, 11 Machinegun, 12 Tompson, 14 Mine, 15 Magnum, 16 Knife, 17 Vp70, 19 HandGre). `dmg_info.kind` seems to be the same number: prove it in `em_atck.cpp` first |
| item numbers: `ItemMgr.check(0x8E)`, `field_0x414 = 0x2A` | about 170 in 35 files | `enum ITEM_ID`: weapons from `weaponTbl` as above, the others from the item names in the message files of the disc; those not found keep `ITEM_8E` |
| `be_flag` with a bare bit | 2,157 in 251 files | an enum beside `cUnit::be_flag` / `cModel`: 0x2 is drawn, 0x10 has a shadow or is hit (to be checked), 0x20 moves, 0x800 goes on in an event. One agent reads the users of each bit, then a script; the member exists in several classes, so by class (`tools/members.py`) |
| `r_no[0] = 1; r_no[1] = 2;` and `setRno(1, 2, 0, 0)` | 2,481 in 65 files, 678 in 67 files | an enum for each table of functions, from the names of the functions in it (done in em_item, em_shield, obj_trolley). Worth it for the files whose functions have names, not for `Em35_R1_04` |
| flags of a room, `RSF_ON(pG->room_no, 3)`, `RMF_CK(8)` | 1,960 in 128 files, 1,186 in 92 files | an enum at the head of each room, named after what sets the flag. By hand, room by room; the largest gain for a reader of the rooms |
| numbers of sounds, areas, camera cuts and files of the room | 2,555 `SndCall`, 1,442 `DataAdr(pG->room_data, n)` | leave them: nothing on the disc names them. Only one base: 1,045 `EstSet(x, 0xFFFFFFFF` beside 1,033 `EstSet(x, -1`; and `0x14` beside `20` |
| functions of a box with five names for one thing | `openBox` 42 files; already open: `setBoxOpen` 20, `setOpenedBox` 16, `boxOpen` 9, `openedBox` 3, `boxOpened` 3; `boxFirst` 6 | `openBox` / `setOpenedBox` everywhere (static, so only the text changes). `boxOpen` reads like the opposite of what it is |
| the same body in two or more files | 70 bodies, 165 copies | not to be joined: a module is linked for itself and the game has each copy. Same name for same body instead: `Em2cGetAngle` / `Em2dGetAngle` are the game's, but `SetAxisMatrix` (camera) / `setAxes` (ps2snd), `gateMes0` (r101) / `lockedTask` (r504), `closeDoor` (r117) / `openBars` (r503) are ours |
| `f32` and `float` in one file | 21 files | `float`, as in 480 files |
| `(Vec*)p` where p is a `tagVec*` | up to 362 in 74 files | `Vec` is a typedef of `tagVec`, the cast does nothing: a script that takes only variables declared `tagVec*` |
| a file that does not say what it is | about 160 have no comment in the first 60 lines | one line at the top: for `emNN`, `rNNN`, `pl_wepNN`, `objNN`, `espNN` the number says nothing. `em1a_set` or `pl_wep44` cannot be guessed. Best as one table in `docs/` (number, what it is, evidence) and one line in each file |
| "It", "who", "his" as the first word of a comment | many | name the thing in the first comment of a file; the rest may say "it" |

Tried and not possible with the same bytes: `atari_info.off()` for `flag &= ~0x300` in `em_item` (73 such places in 29 files: another
register for the address), and one counter instead of two in `moveGondola` of r508.
