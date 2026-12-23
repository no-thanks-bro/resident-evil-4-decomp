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
| "bad_alloc" | `new.h`, `light.h` |
| "vector" | `vector.h` |
| `ff ff ff ff 0 0 0 0` | `fade_white.h`, not `fade.h` (units that fade have it or not) |
| "HALT %s(%d)\n", "D:/ps2/Bio4/Prog/flag_rsf.h" | `flag_rsf.h`, once per room; nearly every room has it |

- Put these first and in the game's order; all other headers are free. `draft_room.py` reads the order from the file's start.
- **The borders between two rooms in `.rodata` are often wrong** in `config/module_sections.csv`: a room without a name in its first literal was
  given the end of the one before. Every room begins with the marks of the table: a second "HALT ... flag_rsf.h" at the end of a room is the
  start of the next (r10d and r10e were parts of r10c). Correct the column `.rodata`.
- `light.h` also brings the three `cManager<cLight>::create` at the end of the code: include it exactly when they are there.

## Forms that come again and again

- Flags: `RSF_CK / RSF_ON / RSF_OFF(pG->room_no, n)` (kept in the saved game), `RMF_..(n)` (until the next room), `STA_`, `SCF_`, `SYS_`, `SPF_`,
  `DPF_` with their enums; `Flg_ck(pG->field_0x1d0, n)` = a place of the type "flag" is touched.
- A task: `SceExec(20, (void*)task, NULL, 0, (SCE_PRIORITY)2, NULL);`, in it `for (;;) { ...; SceSleep(1); }` or `while (!x) { SceSleep(1); }`, at the end
  `SceExit();`. `SceAtDataSet_exec(no, (SCE_LEVEL)20, 0, (void*)task, NULL, 1)` = when the player touches place `no`.
- Boxes and shelves: `SceSetItemEvent(at, item, cut, se, (void*)opened, (void*)open, (void*)arg, false)`.
- A file of the room: `DataAdr(pG->room_data, n)`.
- `(u8)(Rnd() % 30) * 5 + 90` for a waiting time.
- Fades: `FadeOut(no, time)`, `FadeIn(no, time)` of `fade.h` (`memset` twice, one 0xFF).
