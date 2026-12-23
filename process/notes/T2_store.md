# T2: less computing (the shared store of results)

Nothing to do in a lane: `verify.sh`, `ninja`, `try.py`, `land.sh` use it by themselves. The line `store: N results taken
from it, M made anew` stands above `VERIFY PASS`; `store: not used` = `--clean`, or a container that is still the old one.
`tools/store.py` shows what is in it, `--check` reads every entry, `RESULT_STORE=off` switches it off.

- The store is the volume `re4-cache` (`/cache`, at most 10 GB). `tools/dk.sh` makes a container of the old kind anew at the first
  call that finds it idle; its `/tmp` is taken along, `asm/` and `build/` are volumes and stay.
- Kept: objects (`cc`), comparisons (`compare`), the assembly of modules (`modsplit`), parsed images (`image`). `try.py` takes from it
  but leaves nothing there.
- A source is compiled once per setting and not once per module: `em10.cpp` 2 times and not 31. `try.py` and `progress.py` compare the
  object of the build and do not compile a second one.
- Do not compare objects by their hash: SN's assembler leaves some uninitialised bits in `.mdebug`, other ones in every run.

Measured in lane 17 with about 80 jobs on the PC, CPU seconds of `verify.sh` for one new member in `em10.h`:

| | CPU s | wall s |
| --- | --- | --- |
| old tools, without the comparison (it broke off there) | 74 | not kept |
| new tools, first lane | 51 | 22 |
| new tools, a lane that finds the results in the store, its own cache emptied before | 27 | 13 |

`try.py src/modules/em10.cpp --all` with the object there: 6.6 before, 0.6 after. From an empty `build/` but with the old `split`: 238 with
only objects and images in the store, 167 with everything.

Left, in the order of what it should bring:
1. `deadstrip`, `ld`, `mkrel` run 31 times for each change of `em10.cpp`, each a Python start (0.1 to 0.25 s). Not in the store. First
   measure them; one process for all modules of a source may bring more than the store.
2. The comparison of `em10.cpp` runs for 31 modules when its text changes. A key per function would keep the unchanged ones.
3. Any new name for main in `config/symbols.csv` compares all units of main again (once per PC now).
4. `splat` (`tools/split.py`) is not in the store: half a minute per lane when `tools/image.py` or `split.py` changes.
5. `build/cache` of a lane has no limit of its own (190 to 250 MB in two lanes looked at).
