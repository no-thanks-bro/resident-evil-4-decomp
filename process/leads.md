# Leads: things another lane can use right now

One line each: `unit or symptom | the fact | from which function`. Delete a line once it is
used up or has become an entry in `process/idioms.md`. This file merges by itself.

- Sound library `cselib` (C): all 12 units done, headers `CseApi.h` (what the game calls), `emlSe.h` (`SE_PARAM`, its flags), `emlTsb.h` (`TSB_REQUEST`). `eekernel.h`, `sif.h`, `libc.h` are read by C files too: declare there with `typedef struct X X;` and inside the `#ifdef __cplusplus` / `extern "C"`.
- Sections: every unit has one block in `.rodata`, in the order of the units (`tools/units.py --csv`); the pieces of removed inline functions stand at the end of its `.text`.
- Optimisation level: about 150 units of the boot ELF are `-O2`, about 90 `-O1`; list and test in `process/notes/F3_rebuild.md`. An "order" miss everywhere in a unit = the other level.
- em10 family, enemies: `em40` is the same source built with `-O0`; its inline functions stand there as named functions (0x7db50-0x81548: Flg_on, STA_CK, cUnit::isAlive, PSVECAdd, cManager<cLight>::create ...), also those of the shared headers.
- Compiler, flags, `-O` level by source file: `process/guide.md` "The game's build"; 58 matching samples with their source in `process/compiler_samples/`.
- Files of modules: `src/modules/`, INCLUDE_ASM works there as in main; start with `newunit.py modules/UNIT`. Guide, "Files of the modules".
- Headers: `include/<unit>.h` exist for all units of main with all classes and functions (`tools/headers.py`); see the guide, "Headers".
- `cManager<T>`: `include/manager.h` is written from the `-O0` copy in `em40`; create (3), createBack, arrayAlloc, arrayFree, dieCheck, roomInit, destroyNow, getPrevWork, beginEvent, endEvent give the game's code at both levels. `destroy` matches too (cMap): it is `inline` outside the class, the constructor is an ordinary template function, `log` stands in the class.
- "bad_alloc" is the first literal of a unit -> `#include "new.h"` (done: et). "vector": an inline function of the STL's `vector` (units with a leftover `27bd0080` too), no header for it yet.
- A literal in the game that no function of the unit uses = the text of a function the linker removed. `et`: 8 zero bytes before the first one = `""` of a removed function in front of the others (its form is a guess: `EtNone_init`).
- Leftovers `27bd0040 27bd0010` (`-O2`) or `27bd0010` (`-O1`) behind the last ordinary function -> `#include "light.h"` in the `.cpp`: `cLightMgr` has inline `create(id)`, `create()`, `create(id, no)` that pass on to its base, and they make the three functions of `cManager<cLight>`. `esp.h`, `em.h`, `model.h`, `obj.h` do not include it (esp00, route, ik, obj02 have no leftover). An exact match in em40 at 0x7eef8 too.
- Classes: `tools/classes.py NAME` (bases, size, members from the code of all images), `config/classes.csv` (sizes). The headers hold the members of most classes of main, each at its offset; `?` = type not sure, correct it when your function says otherwise. How, and what is proven: `process/notes/F10_classes.md`.
- A type `PA3_f` in a mangled name is `float (*)[4]` (the name holds the last index).
- Vectors: `Vec` (aligned) and `Mtx` are in `vec.h`; members, locals and by-value parameters are `Vec`, `tagVec` is only its struct name. Helpers `vu0math.h`, `vu0packet.h`; guide, "Vector unit and 128-bit code".
- Array dimensions in the names were read one too small (`A3_f` is `float[4]`): `demangle.py` and all headers corrected.
- ps2mtx, sub, math: `PSMTX...`, `RootSumSquare3`, `GetDistance3`, `ScaleMatrix` match as they stand in `process/compiler_samples/O2/vu0whole.cpp`; more functions of `vu0.cpp` beside it (O1, O2).
- Statics that a card shows as `func_XXXXXXXX`: name them in `config/symbols.csv` at once (`isHeapReady__Fi`), then headers, `INCLUDE_ASM` and `try.py` know them.
- Sony's and CRI's libraries: one header each, `eekernel.h` (threads, semaphores, cache, timer, heap), `sif.h`, `libcdvd.h`, `libsn.h`, `cri_adx.h`: add functions there (lane 6 writes the PS2 system units).
- `tools/ps2as.py`: a loop that begins with a call without arguments (`while (f() == 0) ;`) was one nop too long; corrected.
- Global state and flags: `include/global.h` has `pG`, `Global`, `Flg_on/off/ck(flags, no)`, `STA_ON/OFF/CK(STATUS_FLAG)`, `DBG_ON/OFF/CK(DEBUG_FLAG)`; the `-O0` copies in em40 match. A mask of one bit on `pG + 0x7F50..` or `pG + 0x68..` is one of these: no = 32 * word + (31 - bit). Add members there.
- Data file with a table of offsets: `u32* data = ...; u32 bin = data[4]; f(bin + (u32)data)`: with the offset in a variable of its own the `addu` has the original's operand order (cSubAda::modelSet).
- `em10` (31 modules, `-O1` and `-O0`): `src/modules/em10.cpp` is in the build, nearly all `INCLUDE_ASM`. Its table at 0x511A0 = pairs {check, action} by `rno1` (0x119).
- A constant 1 in a register before the first test of a function, used again much later = `STA_CK(...)` tested first (TaskSchedulerMain).
- ps2scheduler: all 23 functions done, `INCLUDE_DATA`: missing are the literals of a removed function before `TaskExit` ("Stack overflow in Thread %d !!" ...) and 4 bytes of `.bss` behind `Task`.
- `pCTask` is a small class (`CTASK`, `ps2scheduler.h`), not a plain pointer: therefore it is loaded again after each store through it.
- Members of `cCoord` (`world` 0x90, `pos` 0xC0, `ang` 0xD0, `sca` 0xE0), the frame of `cModel` (0x110-0x3DF: `parts`, `r_no`, `id` 0x11C, `otw` 0x3BC) and `cCtrl` (`id`, `work[0x200]`) are in the headers; `OTW` = `PS2VIF1`, then `PS2GIF`.
- The function that `_GLOBAL_$I$` and `$D$` call now has a name in every unit of main: `__static_initialization_and_destruction_0$<unit>` (`config/symbols.csv`, `tools/ps2as.py`); an `INCLUDE_ASM(func_...)` of it must use that name.
- `CAMERA` (`up`, `pos`, `target`, `roll`, `fovy`), `MOTION_INFO` (from 0x80 on) and `_HERMITE_SET` have named members now (cam_motion). `cam_motion` lacks one removed function behind `move()`: its frame is 0xF0, the same as that of `move()`.
- main_mem is complete with its data. Its `mem_realloc` is a removed function: the two texts, the frame of 0x70 and the odd length are the game's, the rest a guess. Removed functions without any text are left to `deadstrip` (it takes the leftovers from the disc): do not make them up.
- `VECNormalize(src, unit)` (`ps2mtx.h`) is a macro, not an inline function: compare x, y, z with 0, then `swc1` 0, 8, 4 or `jal PSVECNormalize`. The address of the result goes into `$a1` last only this way (SetOrientationZX, C_VECReflect, PSMTXRotAxisRad ...).
- `LIMIT_ANGLE(f32)` (0x3EA2F983 and 0x40490FDB stored to the stack, `lwc1 $f6`, `slt`, `addi $t2, $zero, -2`): one `asm volatile` helper of the game, about 125 places in main and many in the modules. It, `ABSF` (`abs.s $f1, $f0; mov.s $f0, $f1`) and a plain `sqrt.s` are ready and matching in `process/parked/math/fpu_5.cpp`; they wait for a rule that allows ordinary instructions there. Functions with them: write them now, park them, name this file.
- Vector blocks with floats in and out (`mfc1 $t0` ... `mtc1`) whose result is copied with a `mov.s` afterwards: `asm volatile` with `"=&f"` (Vu0Cosf, Vu0Tanf).
- System control instructions (`sync`, `ei`, `bc0f`, `cfc2 $vi29`): the inline functions of `include/eectrl.h`, nothing else (`main`'s interrupt handlers end with `ExitHandler()`). Hardware registers: `eeregs.h`; `libdma.h`, `libgraph.h` for Sony's.
- `sd, sd, addiu 16, sw 0(sp)` on a packet pointer is an inline with one `asm` (proof: `process/parked/ps2_dma/GSWait__6PS2DMA.cpp`, MATCH with it); 20 functions have it, `tools/check_rules.py` does not allow it so far.
- `unsigned long long` is the 128-bit type (`PUx` in a mangled name): `u128` in `types.h`; `x = 0` on it is `por; sq`.
- Static class members without a value are common variables: just define them in the unit, the link finds their place.
- `ps2gl` is 0x4C0 bytes: `PS2SET` first, then projection, 8 lights (0x290), 2 colour channels (0x490): `ps2global.h`. All GX functions have their parameters now: `ps2gx.h` (types that are enums there are `u32`).
- ps2vif1 (2), ps2_dma (1), ps2gx (4): parked with their leads in `process/parked/`; `ps2pad`, `ps2dvd` not begun.
- `sd, sd, addiu 16` with the pointer going to the stack after each (20 functions: GSWait, create_screen_tex, EspTransMesh, gif_end, 5 of light, otw_copy_buffer, build_model_trans_packet, Esp03_Trans, Esp04_Trans ...; list in `process/parked/ps2_dma/GSWait__6PS2DMA.cpp`): an asm helper of ordinary instructions is NOT allowed. Match what is around it, park the function with that form, go on with the unit. A plain C++ form that gives it is worth a line here.
- A store that is read back at once (`swc1 $f0, 4($s2)` ... `lwc1 $f0, 4($s2)`) with no label between: the statement before stood in every branch of an `if` and was joined afterwards: `if (x > 1) y = asinf(1); else if (x < -1) y = asinf(-1); else y = asinf(x);` (Matrix2AxisAngle).
- Registers a little off in a loop function: a counter of a later loop was used as the temporary of a swap (`j`, MtxNNLUDecomposition); a sum `cc + ss * sy` against `ss * sy + cc` (RotMatrix).
- `(f0 < f1) ? 1 : 0` with `bc1f` and `$v0 = 0` in its delay slot: `if (a < b) hit = 1; else hit = 0;` on the variable that already holds the result of the call (collision_point_cone_rev_play_face).
