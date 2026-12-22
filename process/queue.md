# Queue

Written by the main session. State: `open`, `lane N` (running), `done`. An agent finds its
part with `grep -n -A14 "Part F3:" process/queue.md`. Delete done parts at each checkpoint.

## Phase 0: the foundation (serial where it says "after")

| part | state | after | what |
| --- | --- | --- | --- |
| F1 | done | - | inventory settled |
| F2 | done | - | the compiler and its flags |
| F3 | done | - | split and byte-identical rebuild of the boot ELF |
| F4 | done | F3 | the modules: split and byte-identical rebuild |
| F5 | done | F1 | `card.py`: everything about a function in one call |
| F6 | done | F2, F3, F5 | C in the build; pilot of one plain unit |
| F7 | done | F6 | pilot of one C++ unit with virtual functions and static objects |
| F8 | done | F6, F11 | pilot of one module and its near-copies |
| F9 | done | F2 | how the vector-unit code was written |
| F10 | done | F2 | the class map |
| F11 | done | F4, F6 | modules partly in C++ |
| T1 | lane 4 | F11 | landing time |
| S1 | lane 3 | C1 | why globals are loaded late |
| W1 | lane 7 | F8 | `GLOBAL_WORK` once for all; the other weapon files |
| E1 | lane 12 | F11 | the common enemy file `em10`: classes and first functions |
| A1 | lane 11 | - | the six allowed asm helpers |
| M1 | done | F9 | the math units; the second progress number |
| M2 | done | F6 | the sound engine `cselib` (C) |
| M3 | done | F6 | the PS2 system units |

F1, F2 and F3 start together (three lanes). The checks themselves are still being finished in this
phase, so parts F2, F3, F4 and F6 may change protected files: they land with `ALLOW_PROTECTED=1`,
run `tools/selftest.py` (must end `SELFTEST OK`) and say in the report what they changed. Never
`config/checksums.sha1`.

### Part A1: the six allowed asm helpers
`CLAUDE.md` §4, `STATE.md` "Decisions". Text in `process/parked/math/fpu_5.cpp`, `process/parked/ps2mtx/all_24.cpp`,
`process/parked/ps2_dma/GSWait__6PS2DMA.cpp`. (1) `tools/check_rules.py`: these six by name, file and exact text, as
`CONTROL` does for `include/eectrl.h`; everything else stays as strict as it is; tests in `tools/selftest.py`: each of
the six passes, the same with one changed instruction fails, a seventh fails. (2) The helpers in their
headers, the parked functions of `math`, `sub`, `ps2mtx`, `ps2_dma` into `src/`. Land (1) and (2) together and
at once: other lanes wait for them. (3) `process/leads.md`: replace the two "NOT allowed" lines by how to use the
helpers; the other parked functions they solve (`process/parked/`), in units no lane works on.

### Part T1: landing time
With eleven lanes at work: `configure.py` 40 s, ninja with nothing to do 4 s, `progress.py` 15 s, rules 3 s, while the
processor is nearly idle. Every landing pays this one to three times. Suspect: thousands of file accesses on the
shared folder (`/work`), which are slow; `build/` and `asm/` are in a volume and fast. Measure (`strace -c`, a
profile), then fix: one listing instead of single `stat` calls, a cache in `build/` keyed by content, steps that do not depend
on each other at the same time, no rebuild of all modules when a tool changes that does not touch their bytes. Look
at the whole landing: what a second and third `verify.sh` after a rebase has to repeat. The checks themselves stay
complete: every hash, every C function, every rule, at every landing; a cache may only skip what is proven unchanged by
content. Goal: an incremental `verify.sh` under 15 s with ten lanes busy, `--clean` under 90 s.
Done: a table before / after, measured with the other lanes at work.

### Part E1: the common enemy file `em10`
One source file, linked into 31 modules, `-O1` in some and `-O0` in others: 805 distinct functions, 803 KB, 17% of the
game. The `-O0` build shows every inline and every member access. E1 prepares it for several lanes: the class
of the enemy (`cEm10` or as the symbols say) with its members and the inline functions in headers, names
for the functions without one where the `-O0` build or the code gives them, the order of the functions, and a table in
`process/notes/E1_em10.md` that cuts the file into 8 to 10 stretches of neighbouring functions with their size, one to a lane.
Then the first stretch. A function counts at both levels: match both. Lanes will edit different stretches of
the same file at the same time; keep the text in the order of the file so that git merges it.
Done: header and table landed early, first stretch as far as one session goes.

### Part W1: the global structure, then the other weapon files
(1) `include/global.h`: every lane adds members to `GLOBAL_WORK` and they conflict at every rebase. Fill it once: all
offsets that the boot ELF and the modules use through `pG` (and the other global work structures of the same kind), with
width, sign and type from the code, one member to a line in the order of the offsets, neutral names with the
offset where the meaning is not plain, names already used by matched code kept. Land it within about 15 turns and put a line in
`process/leads.md`: from then on a lane only renames or retypes single lines.
(2) The weapon modules' other files, in families: `pl_knife`, `pl_machine`, `pl_rifle`, `pl_shotgun`, `pl_rocket`,
`pl_handgun`, `pl_klauser`, `pl_adabow`, `pl_grenade`, `pl_laser`, `pl_blade`, `pl_bow`, then `obj_machinegun`, `obj_tompson`, `obj_mine`,
`obj_laser`, then the `pl_wepNN` left. First member of a family, then its near-copies.
A miss to know: `tools/try.py` does not notice a wrong order in `.rodata`; only the full build does. Make it notice.

### Part S1: why globals are loaded late
In the original `pG`, `pEffParentWorld`, `pCTask` and some statics are loaded after a store to a member, in ours before
(`process/idioms.md`, "a plain global or static"; `FAKE` in `src/esp17.cpp`, `src/esp49.cpp`). First idea: the
scheduler of this compiler takes a store into a structure and a load of a plain scalar at a fixed address as
independent, but not when the global itself is a structure or a member of one. So `pG` would be a small class with
`operator->`, a member of a structure, or an element of an array, as `pCTask` already is. Decide it with all matched and
several unmatched users of each global, at `-O1`, `-O2` and `-O0` (the em40 family shows whether an `operator->` or a
conversion function is called or inlined), not with one function. Other causes to exclude: `-fstrict-aliasing`, the
declaration (`extern "C"`, `volatile`, reference). Then change the declaration in the shared header once, see that all
units still match, remove the two FAKE places, and write the rule for recognising such a global in `process/idioms.md`.
At most about 35 turns; if it stays open, write down what is excluded.

## Gate before the mass work

All of F1–F11 done, `tools/verify.sh --clean` passes, one landing under 90 seconds, three lanes
landed at the same time without trouble. Then `process/playbook.md` §3: go up to 8 lanes.

## Phase 1: the units of the boot ELF

Every part: whole units, with their own data, in the order given; when the session ends (about 70 turns), say which
units are left. Members of a list are often near-copies: solve one, then the siblings
(`tools/similar.py`). The unit is finished when no `INCLUDE_ASM` / `INCLUDE_DATA` is left; a function that stalls is
parked and the unit goes on.

| part | state | units |
| --- | --- | --- |
| C1 | done | effects, small: `esp00` `esp11` `esp4b` `esp4f` `esp1b` `esp46` `esp17` `esp` `esp44` `esp4a` `esp48` `esp10` `esp05` `esp49` `esp41` `esp4d` `esp3f` `esp40` `esp4c` `esp0c` |
| C2 | lane 3 (after S1) | effects, middle: `esp14` `esp47` `esp45` `esp02` `esp1a` `esp15` `esp0b` `esp19` `esp07` `esp0a` `esp06` `esp0e` `esp12` `esp18` |
| C3 | open | effect generators: `espgen44` `espgen10` `espgen43` `espgen45` `espgen00` `espgen01` `espgen42` `espgen02` `espgen` |
| C4 | lane 9 | lights and filters: `light01` `light02` `light03` `light05` `light06` `light07` `light10` `filter0d` `filter09` `filter0c` `filter06` `filter00` |
| C5 | done (left: `obj04` `obj_gon`, with C6) | objects, small: `obj06` `obj03` `obj19` `obj02` `obj_yagura` `obj20` `obj26` `obj` `obj04` `obj14` `obj1c` `obj_gon` |
| C6 | lane 5 | objects, middle: `obj1d` `obj18` `obj08` `obj05` `obj00` `obj10` `obj_missile` `obj_wep` |
| C7 | lane 8 | game system, small: `item_model` `data_swap` `eprintf` `cons` `ssprim` `hermite` `quake` `ctrl` `ctrl12` `cdataswap` `se_at` `flr_at` `fade` `cinesco` `atari_info` `dmg` `area` `TexRender` `TexSys` `shape` |
| C8 | lane 10 | enemy parts, small: `em_obj` `em_bar` `em_hit` `em_set` `em_switch` `em` `em_torch` `em_item` |
| C9 | open | player: `pl_leon` `pl_ashley` `pl_push` `pl_damage` `pl_event` |
| C10 | lane 1 | game system, middle: `act_btn` `stage` `roomdata` `scr_smd` `main_sub` `sce_cable` `sce_sys` `est` |
| C11 | open | view and input: `camera` `view` `pad` `light_area` `movie_browser` `foot_shadow` `tv_mode` `ctrl14` |
| C12 | lane 2 | the base classes: `model` (51 functions), then `atari_info` if C7 has left it |
| C13 | lane 6 | `ps2pad` `ps2dvd`, the data of `ps2scheduler`, then `ps2sofdec` `ps2card` |

Later: the 60 larger units, one or two to a part, and the module files after F8 (`wep…`, `pl…`, then the
`em10` family, stages, `sscrn`).
