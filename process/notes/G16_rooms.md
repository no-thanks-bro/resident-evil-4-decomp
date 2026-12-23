# G16: how a room file is built (`src/modules/rXXX.cpp`)

About 120 files of one kind. Work in this order: `newunit.py modules/rXXX`, then

    tools/dk.sh python3 tools/draft_room.py r111 --file > scratch/r111.cpp      (15 s; the whole file, half of it matches as it is)

Define the work memory (below), run it again: the members get their names. Copy it to `src/modules/`, name the functions, `try.py --all`.

## The file

- `RxxxInit`, `RxxxMain` (called every frame), then the static tasks and what they call. The task functions have no names in the game.
- `static RXXX_WORK* pWork;` in `.bss`, filled at the start: `(RXXX_WORK*)mem_calloc(sizeof(RXXX_WORK), NULL, 0, true, 13, 16)`. A size of
  1 = an empty struct. Members are mostly `cEmWrap` (0xC each), `cSat*`, sound numbers, `cEm*`.
- Other statics without a value stand behind `pWork` in `.bss`: define them at file level behind it, not `static` inside a function
  (those come first; r112).
- `st1.cpp` ... `st5.cpp`: the table of the rooms of a stage, `_prolog`, `_unresolved`.

## `.rodata`: the headers leave literals, in the order of the `#include` lines

| bytes | header |
| --- | --- |
| `""` (8 zero bytes) | `noname.h` (which header of the game it was is not known) |
| "bad_alloc" | `new.h` |
| "vector" | `vector.h` |
| `ff ff ff ff 0 0 0 0` | `fade_white.h`, not `fade.h` (units that fade have it or not) |
| "HALT %s(%d)\n", "D:/ps2/Bio4/Prog/flag_rsf.h" | `flag_rsf.h`, once per room; nearly every room has it |

- Put these first and in the game's order; all other headers are free. `draft_room.py` reads the order from the file's start.
- **The borders between two rooms in `.rodata` are often wrong** in `config/module_sections.csv`: a room without a name in its first literal was
  given the end of the one before. Every room begins with the marks of the table: a second "HALT ... flag_rsf.h" at the end of a room is the
  start of the next (r10d and r10e were parts of r10c; r20f, only seen when r20e gave its own data). Correct the column `.rodata`.
- The three `cManager<cLight>::create` at the end of the code come from `light.h`: include it (in its normal place) exactly when they are there.
  It has nothing to do with "bad_alloc": some rooms have only one of the two.

## Forms that come again and again

- Flags: `RSF_CK / RSF_ON / RSF_OFF(pG->room_no, n)` (kept in the saved game), `RMF_..(n)` (until the next room), `STA_`, `SCF_`, `SYS_`, `SPF_`,
  `DPF_` with their enums; `Flg_ck(pG->field_0x1d0, n)` = a place of the type "flag" is touched.
- A task: `SceExec(20, (void*)task, NULL, 0, (SCE_PRIORITY)2, NULL);`, in it `for (;;) { ...; SceSleep(1); }` or `while (!x) { SceSleep(1); }`, at the end
  `SceExit();`. `SceAtDataSet_exec(no, (SCE_LEVEL)20, 0, (void*)task, NULL, 1)` = when the player touches place `no`.
- Boxes and shelves: `SceSetItemEvent(at, item, cut, se, (void*)openBox, (void*)setOpenedBox, (void*)arg, false)`: the first one
  opens it before the player's eyes (`OpenBoxMain(.., false, ..)`, or a loop with `SceSleep`), the second one is for a room where it is open already (`true`).
- A file of the room: `DataAdr(pG->room_data, n)`.
- `(u8)(Rnd() % 30) * 5 + 90` for a waiting time.
- Fades: `FadeOut(no, time)`, `FadeIn(no, time)` of `fade.h` (`memset` twice, one 0xFF).
- `room_sub.h` has what several rooms share: `mesBottom()`, `setPosAng(model, pos, ang)`. `cMes.DeleteAll()`; `evt->CancelCut(n)`.
- A `switch (evt->func_no)` that tests ==1, <2, ==2, ==3 has all four cases: write `case EVT_FUNC_BEGIN: break;` too, also when it is empty.
- A door or lid that turns: `for (;;) { p->ang.y += v; if (p->ang.y > end) { p->ang.y = end; break; } SceSleep(1); }`, the end value set
  inside the `if`. With the assignment behind the loop the compiler moves the numbers out of the loop.
- Saved -1 as `lui 0xFFFF, ori 0xFFFF` = the member is `u32` and the text says 0xFFFFFFFF; `addiu -1` = it is `int`.
- Two or three small tables next to each other whose labels are 2 bytes apart are one array.
- `Vec` that is cleared with `sq` first = written with `= { x, y, z }`; single `swc1` without it = members set one by one.
- r113 (r103 at night) and r118 use functions of r103 and r108: `r103.h`, `r108.h`.

## Found with the village

- A global read again behind a second test (`pG` twice in a row in the asm of one condition chain) can be an inner loop: `while (RMF_CK(2)) { SceSleep(1); } if (wait == 0) ...` instead of an `if` around it (r11d).
- A float constant loaded into `$f20` before the `int` locals: a local `float range = 30000.0f;` in front of them, given to an inline (r11d).
- Virtual slots of an enemy: `cEm10`, 8 bytes each from `setNoSuspend` 0x30, `setItem` 0x38, `checkThrow` 0x48, `setHand` 0x50 ... `setFindPL` 0x68, `setR11DMotion` 0xC0, `ckTakeAway` 0x118 (r11d).
- Two loops with one counter: declare `u32 i;` once in front, not in each `for` (r11d).
- `Global.member = pWork->x` with `lw pWork; lui Global; lw x`: `WORK* work = pWork; Global.member = work->x;` (r119).
- `Vec v = { ... }` in an inline function gets its address in an `s` register when it is used twice; written out in the function it does not (r119).
- The giant (`em2b.h`): `setPos(&pos, ang)`, `setEventDie()`, `ckParasite()`, `ckSit()`; the walls he breaks set the flags `RMF_CK(0)` on (r119, r11e).
- An `s` register too low or too high for the number of an array in a loop: `int no = param;` behind the tables, changed after that (r10f).
- `x % n` of a value made in an `if`/`else`: the `%` stands in both branches (`frame = (i * 450 + 150) % 4500;`), the compiler joins them (r10f).
- A table of `s16` pairs on the stack that is copied by a loop with a test of the address (`andi 7`) = a local array of a struct of two `s16`.
- A room may have its marks in another order: r11f begins with `""` and `ff ff ff ff` (`noname.h`, `fade_white.h`) in front of "bad_alloc"; they stood at the end of
  r11e, behind its jump table.
- Pointers in single words of the stack that are read again after each call (no `s` register, not 8-byte aligned) = separate variables handed as `&x` to an inline
  function (`setStay(&em0, obj)`, r11e).
- A constant in an `s` register before `FlgOnStatus`: `evt->CancelCut(n)`. A second function `case 3:` of `evt->func_no` = the event was cancelled.
- `vector<FILTER*>::reserve` among the inline functions at the end = `filter.h` (it brings "vector" with it; r101).
- A call at the end of two branches that the game has once and ours twice (`b` behind the call): the line after it stands in both branches (r101 `gateEnd`).
- 0x10 or 0x20 bytes of the stack that nothing uses: `Vec` variables that the function declares and no longer needs (r101 `bellTask`).
- `pPL->cCoord::matUpdate(); CamCtrl.qfps.setPlayerLocation(..); CamCtrl.roomInit();` puts the camera behind a player who was moved (r101).
- `lui %hi(pG)` made anew in the middle of a block without a label (ours keeps it in an `s` register from further up): a macro with `do { } while (0)`
  stands there (r100 `ReadEmData`). `sw s1` where ours stores `v0`: `pWork->x = obj = SetObjSmd(..)` (r100).
- `cEm em;` as a local variable, only to carry a data file (`_$_3OTW`, `_vt$5cUnit` at its end): `em.field_0x480 = SearchEmModule(id)->data` (r100).
- A float loaded at the top of a function although it is used far below: a `float` variable, not `const` (a `const` is folded; r100 `musicTask`).
- The enemies' `field_0x7ec5 >= 4` = hard; `((cEm10*)em)->setEvtMotion(adr, 0, 0, 0)` = table + 0xB0.

## Found with the castle

- `em_ctrl.h` (complete, in every stage module): `cEmPatrol`, `cEmGuard`, `cEmRouteRun`, `cEmRouteExec` = `SetPatrol(no, pos, num, level, flag)` ... in the work
  memory, 0x220 bytes each (`cEmGuard` 0x240); `ROUND_LIMIT(x, min, max)`.
- `room.h`: `isEasy()`.
- `Vec pos[2] = {...}` in a function: `lq/sq` when it is not `const`, `ldl/ldr` when it is `const`.
- **An endless loop that has its first test at the top, `b` back at the end** (ours turned it round, `SceSleep` comes first): leave it with `goto end`
  (or `return` when nothing follows), not `break`: `for (;;) { if (!x) { goto end; } ...; SceSleep(1); } end:`.
- `beqz x, false; ...; li v0, 1; b end; false: v0 = 0` = `if (!x) { return false; } ...; return true;`.
- A switch over the number of a list (`pG->em_list_no`) with two equal cases has the body twice in the source.
- A second pair of vectors on the stack place of the first: the first one stands in a block `{ Vec pos = ...; pPL->setPos(pos); }`.
- A copy `v1 = v0` of `SetObjSmd(...)` in each case of a switch: one variable declared in front of the switch.
- A loop with its exit in the middle that is not turned round (`beq exit ... SceSleep, b top`; constants loaded before the loop) = `do { if (x) break;
  SceSleep(1); } while (1);`. `for (;;)` and `while` with the same body are turned round (`b middle` before the loop, the test at the end).
- Something `static` that is filled from a call and has its address (`lui`) loaded before the call: the types differ (`static cModel* p = SmdGetObjPtr(n)`).
- A local table filled with values from a call or a file and then copied as a whole (`ld ld ld ld, sd sd sd sd`): plain arrays, `u32 tbl[10][6] = {...}`;
  with a struct inside the compiler clears it with `memset` first.
- The virtual functions of an enemy with id 0x10 to 0x20 (`ckFindPL` = table + 0x60): `((cEm10*)em)->ckFindPL()`.
- Two uses of the same `u32 i` in several loops of one function (it keeps an `s` register where none is needed) = one declaration at the top.
- `sce_obj.h`: `cSceObj` moves a model from one place to another (`initMove1_pos`, `initMove1_ang`, then `move()` each frame until it is false).
- `include/st1.h` declares the rooms of the village; the table of the rooms needs `roomdata.h` in front of `read.h` (else `swl/swr`).
- `x = fRand0_1() * A + B` that goes through a second register (`mul.s f0; add.s f20, f0, f1`; ours has `f20` in both) = the local is `const float x`.
- `draft_room.py` no longer grows without end (it took a jump forwards for a loop, seen with r100 and r202); a whole big room is drafted in seconds.
- A pointer of a loop (`em = &pWork->em[no]`) whose address is made in `v0`/`v1` and only then goes to `s0` (ours has `lw s0; sll s0`): one variable, declared
  at the top of the function, for several loops (r216).
- `lw obj; <address of a table>; lwc1 x; li y; lwc1 z; lwc1 ang` in front of the first store: all are arguments of one inline function
  (`setPosAng(em, x, y, z, ang)`, r216).
- `evt->getFrame() == evt->getMaxFrame() - 10` (the frame is loaded first); with the members themselves the order is the other one (r228).
- A constant kept in an `s` register from the top of a function to a loop, and written out in the calls between: `u32 item = 0x80;` (r21b).
- The door that the two push open together stands in r210 and r219.


## Found with r201, r202, r212, r214 (part G17)

- **Loops**: `if (x != true) { do { ... } while (x != true); }` = plain `while (x != true)`. A task that begins with a jump into the middle
  is `for (;;) { while (!cond) SceSleep(1); ...; }`, not `if (cond) ... else SceSleep(1)`. A counter that is raised in the test:
  `while (ckGoto() && ++time < 120)`.
- **Two equal calls at the end of a branch are written out twice** when the original has a jump into the first one: `RSF_ON(...); break;` in
  each branch and not once behind the loop (r212 drillStopTask); `return` instead of `break` in r201 moveGate.
- **Registers swapped between a counter and a constant, in a function with two loops**: one `u32 i;` at the top for both loops instead of
  `for (u32 i` twice (r212 checkSwitch, chainTask; r214 hallEmTask).
- **`daddu $a3, $v0` behind `getPtr()`**: a pointer variable that two blocks use (`cEm10* em;` in front of both `if`s, r212 initRoom).
- **A compiler-made constant that ours shares with an equal one** (or the other way round): the original has it in a variable of its own,
  set directly in front of the loop or in a block of the `case` (r202 catapultTask, r214 move).
- **Stack 0x10 too small or too big**: a `Vec` in an inner block shares its place with others, one at the top of the function does not. Move it.
- `switch` on `SceMesGetSelection()`: `slti 2`, `slti -1` = the cases -1, 0 and 2 leave, 1 goes on, without `default`; `slti 2` only = `case 2: default:`.
- `Vec pos = (Vec){ a / b, ... }; rock->pos = pos;` is a value that is made first and then copied with lq/sq (r202 setRock).
- Offsets that look like others: `+0x210` of a model is `light_info.mask`, `+0x439` is `dmg_info.time`, `+0x3F0` of a scenery object is
  `((cObjScr*)obj)->rotate.speed`, `pG+0x7ED6` / `+0x7EDA` are `pl_life` / `sub_life`, `pG+0x50` file 8 and 9 is the invisible hit model.
- Angles in tables: `7.57f * (PI / 180.0f)` and `255.0f * (PI / 180.0f)` give the bits of the game.
- `atari_info.flag |= 0x200` behind an `addiu 0x320` is one of the inlines of `atari_info.h`: `onOba`, `offOba`, `onSca`, `offSca`.
- An inline member function must stand in the class **behind** the ones it calls; if not, the called one is in the object as a function of its own (r20e, `try.py`: "36 functions, the game has 35").
- Tests ==1, ==0, ==2 without `slti`: `switch` on a `u32` (r20e getFenceNo).
- A table of two dimensions in a class, `j * 32 + (i * 96 + this)` with the whole offset in the load: the element is a class with accessors, `place[i][j].getPiece()`, `.setPiece(no)`, not the member itself (r20e, cPuzzle20e: 83.5% and 95.4% -> MATCH at once).
- `.rodata` of r212 begins 8 bytes earlier, with `noname.h`; corrected in `config/module_sections.csv`.
- `room_sub.h`: `setPosAng` exists for models and for `cEmWrap`, with three numbers or with a `Vec`; `mesBottom()` is the long sum in front of `SceMesSet`.

## Found with r400 to r40f

- The rooms of the mercenaries (`r400`, `r402`, `r403`, `r404`) are copies of each other: `setLadder`, `setEnemy`, `resetEnemy`, `deleteEnemies`, `slideRope`,
  the filling of `MercSysInitWork`. Take the text from there.
- "Is he dead": `CkEmDie(no)`, back to life: `ClearEmDie(no)` (`global.h`); a count of them is `u32 num = 0; if (CkEmDie(a)) { num++; } ...`.
- `sltiu` behind `SceCountEmAlive` or `ckDmgWeapon`: the result goes into a `u32` first (the functions themselves return `int` and `u8`; do not change them).
- 8 zero bytes in front of "HALT" are not always `noname.h`: when the next address is a multiple of 16 and the room has a jump table or `Vec` tables in its literals,
  they are the gap between two files. `try.py --all --data` then says "0x18 apart, in the original 0x20".
- `addiu v, v, 0x320; lhu 0x1E(v)`: `pPL->atari_info.offSca()`, `offOba()`, `onSca()`, `onOba()`.
- `RSF_CK(room, no)` with a number from a table (`flag_no[i]`): the inline function behind it takes the number first (`flag_rsf.h`; r11b).
- `pPL->setPos(x, y, z)`, `setAng(x, y, z)` of `model.h`: the three constants are loaded before the first `swc1`.
- `draft_room.py` drops stores of `u8`/`s16` into a list line (`pG->em_list[n].pos_x = ...`): when a function of the draft is shorter than the game's, look at the asm.
- `SQ_DIST_XZ(&a, &b)` of `em.h` for a comparison of two distances.
- Turning objects: `((cObjScr*)SmdGetObjPtr(n))->rotate.speed`; tables of floats that one function reads (`lui; lwc1 %lo`) are `static float x = ...;`.

## Found with r500 on

- `SceSetItemEvent` with a drawer: `PSVECScale(&pos, &pos_add, 1.0f / 30.0f)`, 30 times `PSVECAdd` on `obj->pos` and `obj->parts->ang`: `r326.cpp` (`openBoxMain`), r51b.
- `switch (evt->func_no)`: tests `bltz`, `slti 3`, `==3` = `case BEGIN: case MOVE: case END: break; case 3:` (one group). Tests ==1, <2, ==2, ==3 with nothing in them = the
  middle case had something that came to nothing: `case EVT_FUNC_MOVE: switch (evt->cut) { } break;` (r51d).
- `slti v0, cut, 17; bnez end` in a switch with two cases = a third, empty case below them.
- A wait for something in the enemy's work memory (`beqz v0`; `addiu v1, v0, 0x4D0`; `beqz v1`): `em = ..getPtr(); if (em) { wk = &em->wk; if (wk && wk->x) { break; } }`.
- `xori 1; movn` behind a call that gives `bool` = a small inline function with `if (f() == true) { return true; } return false;`.
- A room with a switch table: its `.rodata` begins on 16 bytes, so a `""` in front of `ff ff ff ff` or "HALT" belongs to it (r512, r514, r51c).
- `mtc1` of a constant **behind** the load of the other operand, and the constant first in `add.s f0, f0, f1` (`speed += 10.0f` gives it second):
  a local `float accel = 10.0f;` declared at the top of the function, before calls or a `switch` (`fallMove` in r332; r226 has the same function).
- `RSF_CK` with a number from a table (`tbl[i]`) where the table is read before `pG->room_no`: a helper with the number first,
  `ckRoomFlag(no, pG->room_no)` (r332).
- Values of a `const float` table that are loaded in front of a loop: the formula is a macro (`LERP`), not an inline function (r332).
- A constant that stays in the loop (`jal f; li v1, 1; bne v0, v1`) and ours goes to an `s` register in front of it: the original loop had more text, equal ends that the
  compiler joined: `SceSleep(1); continue;` in one branch and `SceSleep(1);` again behind it (r510 `doorMesTask`).

- A constant that ours keeps in an `s` register over a call because a `case` compares with it again: the call with its question is a small inline function
  (`mesSelect(no)` = `cMes.MesSet(...)`, `return SceMesGetSelection();`, r503).
- A local array of `cEmWrap` with a loop that does nothing at the end of the function: the empty destructor, it is in `em_wrap.h` now (r508).
- A `static` function that nothing calls, although the game has its code (r503 `eventTask`): write it plainly, without a mark. `tools/check_rules.py` compares
  it at its address in the module and lets it pass on a MATCH; it refuses it in `src/` outside of the modules.
- Two constants of a loop with their registers swapped: the same formula written out in both branches of the `if`, `frame = (i * 450 + 150) % 4500` (r508).
- `lui a1, func; li a0, 20; addiu a1` (the address starts before the first argument) behind a loop: what follows the loop stands **in** it,
  `for (;;) { if (x) { ...; SceExec(..); SceExit(); break; } SceSleep(1); }` (r51e; r31c has the same function).
- `r51e` and `r31c`: the class with the count down (`countStart`, `countEnd`, `setPause`, `setDisp`, `isTimeOut`) is the same text.
- `if (Rnd() & 1) x++; else x = 1;` that ours makes with `movz`: `if ((Rnd() & 1) == 0) { x = 1; break; } x++; break;` (r51e).
- `moveLever(obj, from, to)` of r518 is the short form of r223/r224: same `(up && *p < to) || (!up && *p > to)`, the start value of the
  speed in the declaration, the address before `accel = lever_accel` (a `static float` in `.data`).
- `setPosAng(cModel*, x, y, z, ang_y)` in `room_sub.h`: `setPos` + `setAng` with one `Vec` (the player set to a place, r518).
- `lhu 0x33E(barrel)` without `addiu 0x320` first: `barrel->atari_info.flag &= ~0x200`, not `offOba()`.
- `sltu; movz` between two constants (r500 `itemEmTask`): `time < N ? A : B` with the smaller side first, not `time > N-1 ? B : A`.
- A task that counts down and also waits for something: `while (wait != 0) { wait--; if (..) break; SceSleep(1); }` (r500).
- `s0`/`s1` swapped between random numbers in one long task (r500 `voiceTask`): it is a question of which uses share a variable. Write the
  function once with a letter for each use and let a small script make all the groupings as `--variants`; here one variable held the
  chance and the count, one the waits, and the last wait had its own.
- The list of enemies: `pG->em_list[em.getPtr()->list_no].flag &= ~2` lets the enemy come again; r500 has its own `SceDestroyEm` with it.
- `& 4; movz 0` on byte 0x151 of an effect: `((cEsp06*)esp)->isEnd()`.
- A clamp with `bltz; ...; slti 7; movz` whose maximum is only worked out behind the `bltz` = a macro (`CLAMP` in r51f), not an inline function.
- `a * b + c` with only two registers swapped: write `c + a * b` (r51f `setCursor`). `list = &tbl[no]` with `addu no, tbl` the other way round: use `tbl[no].x` (r51c `voiceTask`).
- Two tests of a bool in one `return a && b`, original `li v0, 1` in front of a `li v0, 0`: `if (a && b) { return true; } return false;`.
- The enemies of a fight: `EmMgr.getArrayNum()` (not `num`) in the loop, or everything after it has other registers (r50a, r203 `bgmTask`).
- A room with arrays of `Vec` in its functions starts its `.rodata` on 16 bytes too (r532); the zero bytes in front of it are then its own `noname.h`.
  The first bytes of `.rodata` name the headers: 8 zero bytes = `noname.h`, `ff ff ff ff 0 0 0 0` = `fade_white.h`, `bad_alloc` = `new.h`, `HALT` = `flag_rsf.h`.
- **A room of stage 5 is often a copy of an earlier one**: r505 of r103 (cesspit, bgm), r506 of r505, r507 of r106 (doors, animals), r50f of r20c (grating, enemies), the
  start of r506 and r50e of r512. `similar.py` or the literals (`0x52`, `et06000.fcv`) show it; take the text and change the numbers.
- A search loop (`for (i..) { em = GetEmPtrFromList(no[i]); if (em && em->ckFindPL()) { break; } }` in an endless one) that the game enters by `b` with `i++` at its top:
  `cEm10* em;` is declared at the top of the function, not in the loop (r505).
- `srav; xori 1; andi 1` where the game has only `srav; andi 1`: write `(flag & (1 << i)) == 0`, not `!(flag & (1 << i))` (r507).
- `li 1; movz zero; copy` for `(x & 0x10) ? 1 : 0` (ours `srl 4; andi 1`): `else if (x & 0x10) { no = 1; } else { no = 0; }` (r507).
- `li v1, 0x24; xori; movz a1, v1` in the cases of a `switch`: one `int se = -1;` at the top of the function, set to -1 again in the later case (r50f).
- A float that is one unit beside the number (`-0.72999996f`) = a sum of two in the source: `0.69f - 1.42f` (r506; which two is not known).
- A function that `EvtMgr.SetFunc` gets is `static` when the module's symbols do not name it (r50e).
- Dead enemies of the first visit: `SetEmDie(no)` of `global.h`, one line each (r504 to r507).

### Found with r502

- Written, 43 of 44 functions; `itemTask` is parked (`process/parked/r502/`).
- `mtc1 $zero; swc1` three times for `x = y = z = 0.0f` where ours has `sw $zero`: the lines stand in the function itself, not in an inline helper.
- Something `static` is set before a comparison with 1 in both branches of an `if` (`found = 1;` twice, one per branch): then `r_no[0] == 1` compares with it.
- `lui; addiu` of an address made anew at each place in a loop although it is a constant: it was taken out of the loop and got no `s` register. Which one gets it
  is a question of the number of uses (`-da`, the numbers of `f.lreg`).
- `EmFarDelete` of `em_wrap.cpp` has near-copies in r502 (`deleteFarEm`): `static float radius = 1000.0f;` inside the block, never in an inline function
  (that gives the function a copy of its own).
- `cObj*` static that is filled from `SmdGetObjPtr` with its `lui` in front of the call: `static cModel*`.

## Found with the island

- `.rodata` of a file with a jump table (or a table of 16 bytes) starts on 16 bytes: 8 zero bytes in front of such a room are the gap, not `noname.h`.
- A room without anything in `.rodata` hardly exists: when the column is empty, its "HALT ... flag_rsf.h" was counted to a neighbour. `st3` begins with
  `ff ff ff ff 0 0 0 0` and `""` (`fade_white.h`, `noname.h`).
- A copy `v1 = v0` of a pointer in front of a virtual call = one variable for several such places, declared at the top of the function.
- `(x != 0) == true` with an `sltu` in between = `bool ok = f() != 0; if (ok == true)`.
- An index of a table `state + no * 4`: the order of the two in the text decides which is loaded first; if both loads come before the address of another
  argument, they are variables (r307).
- A value of a table of answers is read in front of the inner loop = a pointer to the element in the loop, `const X* p = &tbl[i].lamp[j];` (r307).
- `switch` over four values with a jump table although two or three ranges would do: a `case 0: break;` is missing.
- The enemy of a room by its number: `((cEm10*)em.getPtr())->ckR305BomberEnable()`, `((cEm36*)em.getPtr())->setR307Appear()`: the table entry names the class.
- r224: `atari_info.on()`, `off()` (both bits, 0x300). A speed or a limit that stands in an `f2x` register over a loop is a `float` variable at the top.
  A loop that ends with stores (`ang.x = end;`): when only two registers are swapped, put the stores in front of the `break`.
  `pPL->cModel::motionSet(..)` where the game calls the one of `cModel` with five arguments.
- r225: a room's own lift = the text of `SceElevator` (`sce_com.cpp`) with small changes; two loops with a counter there have a counter each (`for (int i`).
  `lui; addiu a0, a0, %lo(leonJacket)` made anew for each use = one pointer variable that is set twice.
- `moveLever(obj, start, end, is_ang, mode)` of r223 is the general form of the one in r224 (there `int is_ang = 0;` stays as a variable: it makes the compiler
  forget that `speed` is 0, and explains the unused acceleration 0.008f in the table).
- r21d: its first 8 zero bytes were the gap in front of a file with a jump table; the next room starts on 16 bytes too, so r220 has no `noname.h` either.
  Tables with a name in the module's symbols (`data_tbl`, `em_set_pos1`) are not `static`: `asm/modules/<module>/symbols.txt` lists the names.
- An `s` register less than the game has, or a limit loaded at another place: one `obj` or `i` for the whole function (r21a, r21d), a `float speed = 10.0f;` in front of the loop (r223).
- `li v0, 1; sb` inside a loop that holds 1 in an `s` register anyway: a variable that is set twice (`no = pos_no[i]; if (no == 0) { no = 1; pos_no[i] = no; }`, r223).
- `mult; lw pWork; addu; addiu +offset` for `pWork->trap[i]`: the element is `this` of an inline method (`pWork->trap[i].init(&tbl[i])`, r21d).
- `beqz -> li v0, 0` at the very end of a function that gives `bool`: `if (!x) { return false; } ...` first (r223).

- `lui s1, %hi(pG)` at the very top of an end function (`CamCtrl.Comeback(0); SceEventEnd(0); if (RSF_CK...)`), ours has it behind the first call:
  an empty `if (RMF_CK(0)) { }` in front (r327).
- A group "setEm, used = 1, list number" that reads `tbl[i].no` again for every line: a macro, not an inline function (r327).
- Numbers or `pG`/`RoomData` move out of a long loop, the game keeps them inside: look for `if (flag) { n++; } else if (...) { ... }` and write it
  `if (!flag) { if (...) { ... } } else { n++; }` (r206 ashleyTask, 87% -> MATCH at once); `if (a && b)` as two nested `if` does the same
  (r204 gateTask). A loop whose exit test must stay in the middle: leave it with `goto` behind the loop instead of `break`.
- `float rate = 0.22f;` as a variable of its own when the number is loaded before the member it is multiplied with (r213 chainMove).
- `Vec pos` in the same stack place as the two colours of a fade: the `FadeSet` stands in an inline function (r206 changePlayer).
- `atari_info`: `off()/on()` = 0x300, `offOba()/onOba()` = 0x200. One `for (u32 i ...)` for each loop, no shared `u32 i` at the top.
- A table value loaded before `pG->room_no`: `inline u32 isAgain(GLOBAL_WORK* g, int no) { return RSF_CK(g->room_no, no); }` (r205).
- A loop with its test at the top and `b top` at the bottom, where `for (;;) { if (c) { break; } SceSleep(1); }` puts the `SceSleep` in front: the exit stands in an
  `else`: `if (!c) { SceSleep(1); } else { break; }`, both exits of a loop the same way; for a loop with `isActive()` also `do { } while (1)` (r301).
- Registers of the block behind a `break` are not taken out of the loop (`lui v0, pPL` stands in it): the block was moved behind the loop; the same with
  `for (;;) { if (ok) { ...; break; } SceSleep(1); }` instead of `while (!ok) { SceSleep(1); } ...` (r301).
- `getRoomSavePtr` called before the constructors of `cEmWrap`: `RSF_ON` stands above the declarations (r301).
- `li v0, 12; sll v0, v0, 2` in front of a second use, the first one is folded (`0x30(v0)`): the number is a local variable of the block,
  `int sat = 12;`, handed to the inline function; written as a number in the call it is folded in both. At the top of the function it takes an
  `s` register (`li s1, 0x1F` for `RSF_CK` + `RSF_ON`: `int flag = 31;`). `li a1, 0x13; andi a1, a1, 0xFF` = the same with a `u8` parameter (r31b).
- Loops over a fixed table with `slt i, s2`: `int num = 25; for (int i = 0; i < num; i++)`, one `num` for the loops of the function (r31b).
- A `u8` of the stack that is loaded where it is used (`lbu t1, 0x108(sp)`) = the parameter is `int` (r31b). `abs.s f0, f0` = `fabsf`.
- `ff ff ff ff 0 0 0 0` (`fade_white.h`) at the end of a room belongs to the next one: a start of `.rodata` at an address with 8 at the end is suspicious (r31a, r31b).
- A loop `for (;;) { ... if (x) break; SceSleep(1); }` whose end test the game leaves in the middle, while ours has it at the bottom (`bc1f` back instead of `bc1t` out,
  one instruction less): a variable declared inside the loop body keeps the compiler from turning the loop (`cParts* parts = ...;`, r227). The other way round, an inline
  function with a body of its own in the loop hinders it: write its lines out (r227 `lookSwitch`).
- `li s1, 120; mtc1 s1; cvt.s.w; div.s` with a number that ours works out itself (`7500.0f / 120`): the number is a `u32` variable (`u32 time = 120; float speed = 7500.0f / time;`);
  with `int` the compiler folds it (r222).
- `li s1, 0` of a loop behind the constants of the loop: the step is a `float accel = -15.0f;` in front of the loop (r222).
- `bgtz v0, end; addiu v0, v0, -1` with one `sw` for both ways: `if (x > 0) { x--; } else { ...; x = 210; }`, not `if (x <= 0)` (r222).

## Found with r209

- `SceMesGetSelection()` returns `s8` (the header has it now): `daddu s0, v0` without `sll; sra` = `s8 sel = SceMesGetSelection();`, handed on as it is.
  Where a jump table takes the answer without `sll; sra`: `int sel = SceMesGetSelection(); switch (sel)`.
- `lui %hi(pWork)` made anew behind some calls in one branch of an `if`/`else`, ours keeps it in an `s` register from the test: that branch
  is the **second** one in the source (a label stands in front of it), also when the first one was joined with an equal block further on (door0Task).
- `x = 1` stored through a register that an earlier test loaded, with a jump into the same store further down: both tests are written the same way round (`if (x == 0) { side = 1; } else { .. }`).
- An address made anew in the middle of straight code and a counter that is 0 but not folded: something with a loop note and no code stands there, `do { } while (0)`
  (setRouteA; FAKE). Around real code it doubles the uses of the variables in it and turns the registers.
- Two `s` registers swapped and `tools/lreg.py` shows priorities that nearly meet (194.1 against 192.3): put single groups of lines into `do { .. } while (0)`
  as `--variants`; the variables used in it count twice there. In the game such a group was a macro (bridgeTask, 91.5% -> MATCH; FAKE).
- A loop whose block with the exit is long and stays in front, `SceSleep; b top` at the end: `goto end` out of it (bridge2End).
- `mult; lw pWork; addu s0, v0; lw 0x6A4` for a member of an array element: an inline member function (`turn_door[door].satOn()`).

## Found with r104, r105, r117

- `beq no, 1; beqz no; beq no, 2` without a `slti` in front = `switch` over a `u32` (r104).
- A pointer to a member in an `s` register for two calls in a row = both calls in one condition, `if (em.isAlive() == 0 || em.ckFindPL() == 1)`; the other way round:
  ours keeps `&em[0]` in `s` registers over the calls and the game makes it anew: `else { if (a != 1 || b != 1) { return false; } ... }` instead of
  `else if (a == 1 && b == 1) { ... } else { return false; }` (r104).
- `sltu s1, zero, v0` in the delay slot of `bnez v0`: `bool skip = FLAG_CK(..) != 0; if (FLAG_CK(..) == 0)`, the flag asked twice (r104).
- A matrix copied with four pairs `lq v0; sq v0`: `struct MTX_COPY { u128 row[4]; };`, `*(MTX_COPY*)dst = *(MTX_COPY*)src;` (r105). A `Mtx` that lies on 16 bytes in a
  struct: `Mtx mat __attribute__((aligned(16)));`. `Mtx& mat = piece[i].mat;` when its address is made once in an `s` register.
- A loop that keeps its form (test in the middle, `b top` at the end) with the numbers in front of it: `do { ...; if (x) { break; } SceSleep(1); } while (1);` (r105, twice).
- One local pointer for several places (`cObj* o`, at the top of the function): `lw a2` also where it is no argument (r105).
- r117 has the same puzzle of three lights as r503. `sh zero, 0(pWork)` = both steps at once: a `union` of `{ u8 no; u8 sub; }` and `u16 step_all`.
- An event function that tests ==2, `slti 3`, ==3: `case EVT_FUNC_MOVE: break; case EVT_FUNC_END: x; break; case 3: x; break;` with the same text twice (r117).
- One counter for all loops of a function (`u32 count`, also with a `while` between), declared once: else the address of `pPL` is not made anew for the loop (r117).
- The first turn of a loop stands once more in front of it, with a `b` to the test, and a constant is loaded anew in each turn: `for (;;) { ..; if (y < end) { y = end; break; } SceSleep(1); }`,
  the last value set **inside** the `if` in front of `break`, not behind the loop (r11c).
- `mtc1 s2, $f1; cvt` and then `mul.s $f21, $f1, $f0` where ours has `$f21` three times: the number as `float` in a variable of its own, `float fdir = dir; float speed = fdir * RAD(5.5f);` (r11c).
- `bltz no; slti no, 4` instead of one `sltiu`: `if (no < 0) { return; } if (no < 4) { .. }` (r11c).
- Slots of a big function: block variables whose address is taken (`cEmDoor* door;`) lie behind all arrays; an array can lie in the place of an earlier `Vec` of a closed block (r11c).
- `RSF_CK` asked and nothing done with it, `lui %hi(pG)` and `RoomData` anew each time: an `if` that sets a local `float` nobody reads. An empty `if`, or a counter, gives one `lui` for all (r10c).
- `lwc1 pos.x` in front of the constant in `x >= 93412.0f` where ours loads the constant first: the value in a local `float x` (r10c).
- `mul.s` once with each of two constants, the one of the `else` loaded in front of `bc1fl`: `float rate = c ? 0.8f : 0.935f; speed *= rate;`, not `speed *= c ? ..` (r10c).
- A `Vec` that lies in the place of a `Mtx`, while the colours of a `FadeOut` before it lie behind the `Mtx`: the block of the `Mtx` closes between the two (r10c).
- `reserve` of `vector<FILTER*>` as the last inline function, but "vector" in front of the colours of `fade_white.h`: `new.h`, `light.h`, `filter.h`, `fade_white.h`; as the first one: `filter.h` directly behind `new.h` (r10c, r101).

## Found with the big rooms of the castle (G28)

- `switch (no)` that tests ==1, ==0, ==2 (, ==3) without `slti`: the number is `u32`, and there is a `case 2: break;` for the numbers 0, 1, 2 (r221).
- After `SceMesGetSelection()` a copy `v1 = v0` or `slti 2; slti -1`, and a second `mesBottom()` that is worked out anew: a `switch` with
  `case 1: ...; break; case -1: case 0: case 2: break;`, not an `if` (r221).
- `sq; swc1; lq; sq` for a `Vec v = { 0.0f, y, 0.0f }` (made in one place, copied to another) = one of the values is read through memory or an address;
  without the copy although ours has it: `Vec v = { 0.0f, 0.0f, 0.0f }; v.y = LIMIT_ANGLE(y);` (r221).
- `lui; lwc1; cvt.s.w` of a number that nobody else reads = a `static int` of the room, not a constant (r226, behind the tables).
- An argument that is loaded between two others (`a1; f12; a2; a3`): that is the order of the parameters, the `float` stands second (r226).
- The block with the longer text stands first although the flag is on for it: `if (!RMF_CK(2)) { short } else { long }` (r226).
- `pPL` loaded once for the first and the last of four stores and anew for those between: `cPlayer* pl = pPL;` is used for those two (r226).
- `setSat(sat, on)` stands in `room_sub.h`; `pl->motion` through a second register = `cModel* model = pl;` (r226, r332).
- `addiu v0, pG, 0xA0; lw 0x7F70(v0)` = `ckEmDie(list, no)` of `room_sub.h`, with the number of the list as a parameter.
- `beq x, 1; beqz x; beq x, 2` (no `slti`) = a `switch` over an unsigned variable (`u32 step`); with an `int` there is `slti 2` between (r31c).
- `lui sN, %hi(pG)` far in front of its only use = an earlier use of `pG` that came to nothing (`if (RMF_CK(0)) { }`, marked FAKE in r31c).
- `lw flag; lui mask` with `pG` in `v1` and the mask in the same register, then `li 3; li 2` around a `beqz` = `p->x = pG->room_flag[0] & 0x10000000 ? 2 : 3;`
  with the bits written out; with `RMF_CK(3)` the `lui` comes first (r31c).
- `lui a1, func; li a0, 20` in front of `SceExec` (ours the other way round) = the block stands inside the loop and ends with `SceExit(); return;` (r31c).
- Code with `lw obj` inside a loop where ours loads it once: a member function without arguments, not an inline one that gets `obj` (r31c `moveCard`).
- `pWork` and `12 * no` worked out anew for every condition of an `&&` where ours keeps them, and `no == new_no` not used by the compiler: every condition
  leaves by itself, `if (!a) { return 0; } if (!b) { return 0; }` (r320 `resetEm`).
- `lw v1; sltiu v1, 8; daddu s1, v1` (ours loads `s1` at once) = the test reads the member, the local copy is made inside the `if` (r320).
- A list walk (`sceAtGetOtAddr`) that is not turned round = `do { at = next(at); if (at == NULL) { break; } ... } while (1);` (r320).
- A room flag that is read and not used (`getRoomSavePtr` alone, no `lw`) = an empty `if`, marked FAKE; which flag it was cannot be seen (r320).
- `em3d.h` is the helicopter of r320 (`ckSelectEnable`, `setTarget`, `setPatrolPos`, `ckMissileFire`, `setFreeFire`).


## Found with the island (r30f, r334, r311, r310, r317)

- **Empty draft or odd headers**: the `.rodata` start of the room in `config/module_sections.csv` is wrong (r310 to r312 and
  r334 were). The room starts at its header marks (`ffffffff 0`, eight zeros, "HALT"); correct the csv, draft again.
- Three functions too few at the end: `light.h` is missing. Three too many: it does not belong there.
- **One variable for several uses** shows by a register: `float dist` used for two distances turned `f0` into `f1` in the
  first test (r310 `ashleyPush1`); one `cObj* obj` first for a gate, then for a lever (r334); one `u32 i` for all loops (r311).
- `cond ? 4 : 3` and `!cond ? 3 : 4` differ (`movz` / `movn`), also from `int x = 3; if (cond) x = 4;` (place of the `li`).
- Global `speed += up ? a : b` computes the address first; `if (up) { speed += a; } else { speed += b; }` does not.
- `(cut == 9 && frame >= 0) || (cut == 10 && frame >= 0)` becomes a test of a range. The game has two tests (r317, FAKE `> -1`).
- A member read once and tested twice (`level == 1`, `level == 2`) wants a local; it also moves the `li` of the default.
- `Vec v = (Vec){ a, b, c };` = built at one place, copied to another; its first place is used again by a later variable that
  is declared without a start value (`Vec pos; pos = pl->pos;`), which also lets a `goto` pass over it.
- `x`, `z` cleared from one register, `z` first: `ang.x = ang.z = 0.0f;`.
- A `Vec` handed over by value from another stack place than the later copy: a named `Vec zero = {...}` at the top.
- A loop with the count in the delay slot and the sleep last: `while (time < 100) { time++; SceSleep(1); }`.
- Loop with a message behind it that is only reached when the count runs out: `for` with `goto near` out of it.
- `r_no == a && getFrame() == b` many times in a row in a Main: plain ifs. A call whose result is not used = an `if` with an
  empty body (r30f, r334: two each, the number in them is a GUESS).
- `li 4; beqz` before a loop that ends with `slti 4`: the number is a local variable, `int num = 4;` (r30b `craneTask`).
- `tbl[work->num - 1]` with the subtraction before the `lui` of another global: `int last = work->num - 1;` first (r30b).
- Eight zeros can stand before or behind the "HALT" part: `noname.h` before or after `flag_rsf.h`. Only `verify.sh` sees it.
- The virtual functions in a draft can be one slot off: the compare says the offset, count in the class.

## Found with r318 (the laser beams)

- Pointers from two calls that go through single words of the stack (`sw v0, 0(sp)`; `lw v0, 0(sp)`) = a local array `cParts* end[2]`, not two variables.
- `li 5` kept from the top to a table that is filled word by word (no copy, no `memset` for its zeros): `int num1 = 5;` variables in `{ num0, num1, .. }`.
- `lui <function>` moved out of a loop by ours, not by the game: the lines are a macro, not an inline function (`HIT_LASER`); that alone gave 78% -> 95%.
- A variable set in a `switch` has too high an `s` register: two cases with the same body stand written out twice (`case 2:` and `default:`); the
  compiler joins them only after the registers are given, so each one counts as a use.

## Found with r513 (G31, complete)

- `daddu $v1, $v0` behind `SmdGetObjPtr` in some places and not in others: where it stands, one `cObj* obj` is set several times
  (`obj = SmdGetObjPtr(a); obj->be_flag |= 2; obj = SmdGetObjPtr(b); ...`); without it `SmdGetObjPtr(a)->be_flag |= 2`.
- `li $s, N` in front of a loop over a table and `slt` at its end = `int num = N;` behind the table; `slti` = the number itself in the `for`.
  `beqz` on it in front of the loop = it is declared outside an outer loop (before or behind `int time = 0;`: the place of the `li`).
- `li $v0, 3; beqz $v0` and `slti 3` at the end in one loop = the same variable, but it got no register: too many others live there.
- `addiu -5` in a register for a hit model that is switched off = `SatFlagOff(sat, 4)` of `atari.h`; `andi 0xFB` = `flag &= ~4`.
- A call's two addresses mixed (`lui a0, object; lui v0, global; addiu a0`) behind a waiting loop = the block stands in the loop and ends with `SceExit(); break;`.
- A jump table whose entries are all the same but one: the cases have texts of their own that came to nothing (a value nobody reads); a bare
  `break` in each is joined to one range by the compiler.
- `abs.s f0, f20` with the value kept = `ABSF()` of `vu0math.h`, `fabsf()` works in the same register.
- m2c loses byte stores into a list line and the 0xFF of a fade, also with a function that looks complete: compare the lengths.
