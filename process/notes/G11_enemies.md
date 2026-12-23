# G11: small enemies with a file of their own

State: all of the list are finished: `em2e` `em30` `em34` `em18` `em26` `em09` `emmark` `em24` `em28` `em3b` `em27` `em2a` `em23` `em3d`
`em29` (all functions and data). Start from a
finished one as a template (`em26` is the shortest full set).

- The file of an enemy's module begins with `_prolog` (`EmInitFunc = EmXXInit;`), `_epilog`, `_unresolved` (both empty) and
  `EmXXInit(cEm* em)`: `em = EmMgr.cknew<cEmXX>(em);`. The template is in `em.h`; `cknew`, `cUnit::operator new` and the constructor
  of the class then come by themselves at the end of the file. Checked in the 15 set files; `em4e` has the same functions.
- The class is `cEmXX : public cEm`; its own members begin at 0x4D0. Virtual table: 1 destructor, 2 `beginEvent`, 3 `endEvent`,
  4 `matUpdate`, 5 `move`, 6 `setNoSuspend`, 7 `setItem`, 8 `setNoItem`, 9 `checkThrow`, from 10 on the methods of the class itself.
- `include/em36.h` holds only what `em_wrap` calls; names and order are from the symbol table, the return types are guesses. The same
  goes for the return types of `ckFindPL` and `ckReset` in `em2d.h`.
- A call of a method of a derived class: `cEm10* p = (cEm10*)em; p->setGoto(..);` gives `addu a0, v1, a0`, the cast inside the call
  `addu a0, a0, v1` (em_wrap has the first).
- `if (f() == true)` is written out everywhere in these files (`li v1, 1; beq v0, v1`), also for functions that return `bool`.

Learned on the finished files:

- Every function without a name in the symbol table is `static` (prototype and definition), else the module does not link; `EmXXInit(cEm*)`
  is not. Own names: `EmXXDamageCk`, `EmXX_R0_Init/Move/Damage/Die`, `EmXX_R1_NN`, `EmXX_R1_Dm_NN`, `EmXX_R1_Die_NN`, `EmXXRouteCk`, `EmXXAtkHitCk`.
- `#include "new.h"` only where `.rodata` begins with "bad_alloc" (all of the 15 but `em09`); otherwise everything there is wrong by 0x10. No destructor in the class.
- Members begin at 0x4D0: one struct `EMXX_WORK wk`, and `EMXX_WORK* wk = &em->wk;` as first line of nearly every function.
- `sltu; dsll32; dsra32` on 0x438 = `em->dmg_info.isDamage()`; `atari_info.off()` where `addiu 0x320` is there, `atari_info.flag &= ~0x300` where not.
- `Init` may set members behind `cknew` (em26: `motion.state`, `field_0x3b4`).
- The four `r_no` are written out in every branch; the compiler merges equal ends itself. A single `sw` = `*(u32*)r_no = ..` (macro, em09).
- The order of the cases in the source = the order of the blocks. `default:` often stands with `case 0:` or first. A case that seems useless
  (`case 0x2D: default:`) is there when the jump table goes further than the others. A `case` with only `break` gives another compare tree: try without.
- A constant that is loaded again although it was just there = a `case` label lies between.
- `a ? x : y` for a flag that goes into a call: put it in a local before the call, or the loads of the other arguments change place.
- `LIMIT_ANGLE(a + b)`: with `ang = a + b; ang = LIMIT_ANGLE(ang);` the sum gets the register of `ang`.
- One extra `mov.s` after `abs.s`: one variable outside the `switch`, used by all its cases (`height = ABSF(pos.y); if (height > ..)`, em18).
- The same constant in both branches (`width = 10000.0f; light = 2;`, emmark): the order of the two statements decides if they are joined.
- An enemy that was hit and has several ways out: `else if` chain with one `return` at the end, or the equal ends are merged too early (emmark).
- `cond != 2 ? 150 : 33` gives `movn`, `cond == 2 ? 33 : 150` gives `movz`.

From em28, em3b, em27:

- Several guards that each return false: every one an `if` of its own and the last test `if (!x) return false; ...; return true;`
  (not `if (x) { ...; return true; } return false;`): decides which `return false` block survives.
- `if (sound_kind)` left as a dead `lbu` + `li 1`: `switch { case 0: default: r = 10000; case 1: r = 15000; }` without a `break`.
- A dead `lbu` of the kind of hit in front of a compare: two branches gave the same value, `if (kind < 2) y = pos.y; else y = pos.y;`.
- `(field_0x4ac & A) || (field_0x4ac & B)` gives the 64-bit `ld; dsll32; and` by itself.
- `beqz` to a block although a `case 0` is the only one with code, with `mv a0, s0` set again: there is a `case 1: break;` too.
- `attr = r_no[3] ? 0x41 : 1;` in a local before the call. `x ? 0 : 0x40` as `movn`: `if (x) { attr = 0; } else { attr = 0x40; }`.
- A loop over the enemies that reads `size` before `array`: `EmMgr.at(i)`; with both after `lui %lo`: `EmMgr.fastAt(i)`.
- One `float dist;` and one `u32 i;` for all loops of a function: registers `f2` and `s2` in all of them.

## From em2a

- `EM_LIST* list = &pG->em_list[em->list_no];` as a local variable adds the index before it loads `pG`; the
  member written directly loads `pG` first.
- `r_no[2]` written last with a constant of its own (`li 1` a second time): four values, then `em->r_no[2]++`.
- Text at the bottom: `336 - getLineSpace() - getHeight() - 9` loads `getHeight` first.
- What the player has at 0x4D0 through a pointer of its own (`addiu s2, s0, 0x4D0`): a small struct in the header
  of the enemy and `(EM2A_PL_WORK*)&pl->field_0x4d0`.
- Pairs of functions by `r_no[1]` (what it looks for, what it does): `tbl[r * 2](em); tbl[r * 2 + 1](em);`.

## From em23

- One call after a switch over motions: `mot = ..; seq = NULL;` in every case, then a single `MotionSetCore(em, &em->motion, mot, seq, ..)`.
- `if (x) { a = 1; } else { a = 2; }` with constants loads `x` first; `a = 2; if (x) { a = 1; }` sets `a` first.
- Two addresses from the file for one call: write both into locals in each branch (`model = ..; tex = ..;`), the compiler joins them.
- `if (v.y >= 0.0f) { return false; }` first, then the rest with `return true` / `return false`.
- While `land.sh` runs, no tracked file may be edited: its rebase stops on it and it says "conflict" without a file name.

## From em3d

- The same call at the end of two branches is joined only if everything after it is in both branches too
  (`wk->voice_timer = 90;` written twice).
- `!(flag & 1)` with `continue` / `return` gives `xori; andi; bnel`; the positive form gives `andi; beql`.
- `sltu v0, zero, v0` for one bit: `if (flag & 2) { return true; } return false;`; `!= 0` and `? :` give a shift.
- A member read again after a compare (`lw` twice): the case that ends early has a `return` of its own
  (`if (hp <= 0) { target = NULL; return; }`), the compiler joins the two ends afterwards.
- `d = SINF(a) * 20.0f; pos.x += d;` against `pos.x += SINF(a) * 20.0f;`: other registers.
- One variable used twice (`no = pos_no; .. = tbl[no]; no = 0; missile[no]`) keeps one register (v1) for both.
- `be_flag &= ~A; be_flag &= ~B;` one after the other gives two masks and one store.

## From em29

- A dead `lbu` of the hit kind in a delay slot: a `switch` over two ranges of cases, without `default`, that sets a variable nobody
  reads (`case 0: case 1: type = 1; break; case 2: case 3: type = 2; break;`). Single cases put the byte into another register, one
  range or an `if` lets it vanish. Marked FAKE in `Em29DamageCk`.
- `attr = r_no[3] ? 0x41 : 1;` needs a 32 bit local (`u32`); with `u16` the registers are swapped.
- `se = Rnd() % 6 + 21;` into a `u8` local before the call of `Ctrl11SetSe`, the time inside the call.
- `beq 1; beqz; beq 2` for three cases: the variable of the switch is unsigned.
- `x = SQRTF(x) * 0.9f; x += 20.0f;` keeps one register, a second variable `len` takes another one (compare em27).
- `wk` declared after the first statement when `addiu s1, s0, 0x4D0` stands behind that store.
