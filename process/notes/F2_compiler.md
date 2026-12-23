# F2: the compiler and its flags

Result: `process/guide.md` "The game's build". Candidates and profiles: `process/notes/compiler_candidates.json`
(use it with `CC_CONFIG=`), samples by `-O` level: `process/compiler_samples/`. Repeat:

    tools/get_compilers.sh --candidates
    tools/dk.sh env CC_CONFIG=/work/process/notes/compiler_candidates.json python3 tools/bakeoff.py \
      process/compiler_samples/O1 --profile all --flags "-O1 -G0 -g -fno-exceptions"

## Matches

| compiler | O1 samples | O2 samples | O0 samples |
| --- | --- | --- | --- |
| sn-136 | 33 of 36 (96%) | 19 of 22 (96%) | 6 of 6 (100%) |
| sn-114 | 11 of 36 (86%) | 6 of 22 (82%) | 4 of 6 (94%) |
| sn-273a | 12 of 36 (86%) | 7 of 22 (82%) | 4 of 6 (94%) |
| sony-990721 | 12 of 36 (78%) | 8 of 22 (78%) | 0 of 6 (88%) |
| sony-991111 | 11 of 36 (78%) | 8 of 22 (78%) | 0 of 6 (88%) |
| sony-991111a | 11 of 36 (78%) | 7 of 22 (77%) | 0 of 6 (88%) |
| sony-991111-01 | 11 of 36 (78%) | 7 of 22 (77%) | 0 of 6 (88%) |
| sony-296 | 8 of 36 (69%) | 3 of 22 (57%) | 0 of 6 (40%) |

Every function that 1.14 matches, 1.36 matches too. The rest of the misses are source forms, not flags.

## What decides

- **Build 1.36 against 1.14 and 2.73a**: almost every function with a delay slot, a call or a saved
  register (`endPushObject`, `workDestroy`, `setEm`, `func_00009E78` ...). Also the names: only 1.36 puts the source path
  into `_GLOBAL_$I$D__ps2_Bio4_Prog_light.cpp……`; the older ones take the first function's name.
- **A later SN build cannot be excluded.** The collection ends at 1.36. The game's assembler is certainly another
  one than the 1.9.25 that comes with it: it fills short loops to 6 instructions (128 loops, none
  shorter), 1.9.25 to 7. `tools/ps2as.py` makes up for that. One difference of the compiler itself: "A rule that is too much" below.
- **It is the plain `-O` level that differs, by source file.** On the O1 samples `-O1` has 33 of 36, `-O2` 4, `-O2` without
  both scheduling passes 21; on the O2 samples `-O2` has 19 of 22, `-O1` 4, `-O1` with both scheduling passes 14, and `-O1` with
  every pass of `-O2` the same 19. So no single level with an extra flag explains both groups.
  Units with matching samples: `-O1` cam_ctrl card ctrl12 em_bar eye_of_ada item mes, between `-O2` units cockpit em_shield event
  id_sys and light08 (the whole unit), modules em27 em31 em32 sscrn st1_0 st1_3 st2_1 st2_2 st3_2 st5_0 wep09 wep50; `-O2` datactrl
  eff_sys em_set esp4b fade flr_at light main_sub motion quake rnd trans.
- **Column `opt` of `config/units.csv`**: from the form of `__tf…` (one per level, never both in a unit); without one, from the
  register saves at the start of three or more functions. In units with a known `__tf`, an `-O2` start is seen in 5 of 514 `-O1`
  functions (stores of parameters or locals), an `-O1` start in 21 of 429 `-O2` functions. `?` = weaker: less than three such functions and no
  `__tf`, or nothing but the neighbours (46 units, all small).
- **Modules**: `-O1`, but `em40`-`em4f` (all sixteen) `-O0`, key `opt` of `config/compiler.json`. Settled in F11: in these sixteen
  every game function sets up `$fp`, in the other 119 modules none does; all 260 `__tf…` of the others have the `-O1` form.
- **`cselib`**: C, `-O1 -G8 -g`, settled by its 12 units, 117 functions, all in the build. `-O2 -G8` matches 28 of them, `-O1 -G0`
  97 (without small data the 51 gp-relative places are missing); with or without `-g` is the same. Profile `ee-gcc2.95.3-136-c`.
- **`-O3` is out**: it would put static functions into their callers (`EffGetAreaState`, `isUseOk`).
- **`-g`**: labels at source lines, seen by the assembler's padding in front of divisions (`cPenWind::set`). 261 of
  737 `div.s` / `sqrt.s` of the game are padded, 196 of them without a branch or a branch target near.
- **`-G0`**: `-G8` loses matches. **`-fno-exceptions`**: no game file has a `_GLOBAL_$F$` frame table.
- **`bool` 4 bytes, `long` 8**: `PS2TEX::BuildTex(…, unsigned long &, bool &)` stores with `sd` and `sw`; so no
  `-fbyte-bool`, no `-mlong32`.

Cannot be told apart by these samples (no effect on any of them): `-f(no-)strict-aliasing`, `-fcaller-saves`, `-fregmove`,
`-fshort-enums`, `-funsigned-char`, `-fdefault-single-float`, `-frelax-128`, `-fno-common`, `-ffunction-sections`, `-fconserve-space`,
`-fno-implement-inlines`. They are left at their defaults. If a whole class of functions never matches, look here first.

## A rule that is too much

(A second one, about one constant of two widths, is switched off in the same copy: `S3_widths.md`.)

**State since 2026-12-23: the build uses the changed copy** (allowed by the user, disclosed in `README.md`). `tools/late_loads.py` makes
`build/compilers/late_loads/cc1plus.exe` from the untouched original, checks both by sha1, and is called by `configure.py` and `cc.py`;
profile `ee-gcc2.95.3-136-late-loads`, the default. The unchanged compiler stays as `ee-gcc2.95.3-136` for comparisons (`--profile`).
All 1,178 functions that matched before still match (the lists with all copies, 3,335 places, are equal). The stand-ins for this
rule are gone: the FAKE places in esp17, esp49 and the head of `em.cpp`, the classes `cPtr`, `CTASK`, `FLR_SYS_PTR`. `cc1` (plain C) has the
same function (file offset 0xF000) and is not changed: all 117 functions of `cselib` match with and without it, so they say nothing about it.
How it was found:

`fixed_scalar_and_varying_struct_p` (GCC, alias.c; in build 1.36 at 0x478A20 of cc1plus.exe) says: a store to a member through a
pointer cannot change a plain variable at a fixed address. Our compiler therefore loads such a variable before the store, or keeps its
value. The game does neither, in every place found where it matters. Test with a copy of cc1plus in which this function
always answers "no" (first bytes 31 C0 C3), in `scratch/` only, plain source without helpers:

| place | build 1.36 | without the rule |
| --- | --- | --- |
| `pG`, cEsp17::move | 94.12% | match |
| `pEffParentWorld`, cEsp49::move | 97.12% | match |
| static float, cEsp1b::SetFreeWork | 90.74% | match |
| `pCTask` as `TASK*`: TaskSleep, TaskChain, TaskExit | 67.74%, 62.07%, 97.14% | match, unit 21 of 21 |
| `pFlrSys` as `FLR_SYS*`: FlrAtInit | 90.70% | match, unit 5 of 5 |
| all of `src/` at fa9deef | 652 match | the same 652 |

- Not the declaration: a class with `operator->` matches at `-O2`, but at `-O0` its operator is a call, and the em40 family reads `pG`
  with a plain `lui; lw`. `struct { T* p; }` gives the right code at every level, but every use would have to say `.p`.
- Not a flag: both forms of strict-aliasing, all volatile, argument-alias, force-addr / force-mem, gcse and both scheduling flags at `-O1` and `-O2`.
  The function reads no flag. SN's builds 1.14 and 2.73a hold the same function.
- So probably a later SN build than 1.36 without this rule. Inferred, not seen: no such compiler is at hand, and the 652 show no
  contradiction but were not counted for how many of them could have shown one.

## The harness against the real compiler

1. The driver splits into cpp / cc1plus / assembler; the split gives the same `.text` as one `-c` call of the driver. `wibo` runs
   all of them. The compiler's own `cpp.exe` is used and gives good line markers. The driver's default
   assembler is GNU `as.exe`; the game used `ps2eeas` (option `-snas`): `nop` between `mtc1` and `cvt.s.w`.
2. The modern `mips-linux-gnu-as` is not used for compiled code. ps2eeas does not fill delay slots; it adds the
   hazard nops, the loop nops and the division padding.
3. Objects are REL; functions have type and size; labels are `$L…`. Inline functions, `__tf…` and virtual tables lie in
   `.gnu.linkonce.t/d.NAME` sections of their own (weak). With `-g` the object has a `.mdebug` section, which the link must drop.
4. Names: `_vt$5cEm10`, `_$_5cEm10`, as in the images.
5. Static functions carry their name in our object and none in the original; try.py prints `unnamed`.
6. One compile takes 0.4 s, 32 samples x 60 flag sets on 20 threads about a minute.
7. The random letters at the end of `_GLOBAL_$I$…` made objects differ from run to run; `tools/ps2as.py` gives them the
   game's name (one byte of `.mdebug` still changes at random; the link drops that section). Because of `-g` a changed line number compiles again (cc.py's key holds the line markers).
