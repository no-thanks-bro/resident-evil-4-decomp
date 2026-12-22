# Leads: things another lane can use right now

One line each: `unit or symptom | the fact | from which function`. Delete a line once it is
used up or has become an entry in `process/idioms.md`. This file merges by itself.

- Compiler flags: the game never uses gp-relative access (`-G 0`), `cselib` (0x298790-0x29c800) does, 51 places: other flags.
- Sections: every unit has one block in `.rodata`, in the order of the units (`tools/units.py --csv`); the pieces of removed inline functions stand at the end of its `.text`.
- Optimisation level: about 150 units of the boot ELF are `-O2`, about 90 `-O1`; list and test in `process/notes/F3_rebuild.md`. An "order" miss everywhere in a unit = the other level.
- em10 family, enemies: `em40` is the same source built with `-O0`; its inline functions stand there as named functions (0x7db50-0x81548: Flg_on, STA_CK, cUnit::isAlive, PSVECAdd, cManager<cLight>::create ...), also those of the shared headers.
- Compiler, flags, `-O` level by source file: `process/guide.md` "The game's build"; 58 matching samples with their source in `process/compiler_samples/`.
- Sources of modules stand in `src/modules/` (`sscrn` is also a file of main). `INCLUDE_ASM` works for main only so far: it leaves a function of two words (`include/include_asm.h`), the step after the compiler puts the code in (`tools/deadstrip.py --partial`); a module needs the same with relocations.
- Headers: `include/<unit>.h` exist for all units of main with all classes and functions (`tools/headers.py`); see the guide, "Headers".
- `cManager<T>`: `include/manager.h` is written from the `-O0` copy in `em40`; create (3), createBack, arrayAlloc, arrayFree, dieCheck, roomInit, destroyNow, getPrevWork, beginEvent, endEvent give the game's code at both levels. `destroy` is one `nop` off (0x1bbbb8 +0x64: our short loop is filled to 7 instructions, the game's stays at 6): a case for `tools/ps2as.py`.
- Unit does not start with its own first literal: the string "bad_alloc" comes from `class bad_alloc { virtual const char* what() const { return "bad_alloc"; } }` in a header (the literal is written although the function is not; shown by a compile); "vector" the same way from the STL's `vector`.
- Leftovers `27bd0040 27bd0010` at the end of a unit (`-O2`), `27bd0010` (`-O1`) = `cManager<cLight>::create(u32)`, `create()`, `create(u32, u32)`: a header has an inline function that calls `LightMgr.create(...)`, so every file that includes it gets the three (in the modules they stand there whole: wep01 0x2158, 0x2248, 0x2268). The same header has a literal of 8 zero bytes (after "bad_alloc"). Units with it: et, espgen45, esp_efm, pl_sub, em_bar, em_wep, most obj.. and em_.. ; without: EtcModel, esp_call, esp_sub. Which header, and what function, is open; `et` waits for it (all 30 functions are done, `INCLUDE_DATA`).
- Classes: `tools/classes.py NAME` (bases, size, members from the code of all images), `config/classes.csv` (sizes). Data members of `coord.h`, `model.h`, `em.h`, `atari_info.h`, `light.h`, `motion.h`, `obj.h`, `player.h` and the other shared classes are being written into the headers in lane 2 (F10): members you need before that, take from `--fields`, in the same names (`field_0x1c`).
- A type `PA3_f` in a mangled name is `float (*)[4]` (the name holds the last index).
- Vectors: `Vec` (aligned) and `Mtx` are in `vec.h`; members, locals and by-value parameters are `Vec`, `tagVec` is only its struct name. Helpers `vu0math.h`, `vu0packet.h`; guide, "Vector unit and 128-bit code".
- Array dimensions in the names were read one too small (`A3_f` is `float[4]`): `demangle.py` and all headers corrected.
- ps2mtx, sub, math: `PSMTX...`, `RootSumSquare3`, `GetDistance3`, `ScaleMatrix` match as they stand in `process/compiler_samples/O2/vu0whole.cpp`; more functions of `vu0.cpp` beside it (O1, O2).
- `ABSF(f32)` is an inline of a shared header; `Vu0Cosf`, `Vu0Atan2f` use it on a copy of the parameter (`mov.s; abs.s` on the same register): form not found yet.
- main_mem: all 28 functions done, `INCLUDE_DATA`: missing are the literals of a removed function behind mem_calloc ("Memory Realloc Failed.", "Memory Realloc Failed. %s %d"; its last word is `addiu sp,sp,0x70`), and .data / .bss definitions.
- Statics that a card shows as `func_XXXXXXXX`: name them in `config/symbols.csv` at once (`isHeapReady__Fi`), then headers, `INCLUDE_ASM` and `try.py` know them.
- Sony's and CRI's libraries: one header each, `eekernel.h` (threads, semaphores, cache, timer, heap), `sif.h`, `libcdvd.h`, `libsn.h`, `cri_adx.h`: add functions there (lane 6 writes the PS2 system units).
- `tools/ps2as.py`: a loop that begins with a call without arguments (`while (f() == 0) ;`) was one nop too long; corrected.
