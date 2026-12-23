# G11: small enemies with a file of their own

State: none of the 15 files is begun (`em30` 5520 bytes, `em2e` 5016 and `em34` 5968 are the smallest). What follows comes from
G12 (`em40_set` to `em4f_set`, `em_wrap`) and from looking at `em4e`, `em2d` and `em36`; it is not tried on a G11 file yet.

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
