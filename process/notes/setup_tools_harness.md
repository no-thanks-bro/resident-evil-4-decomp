# Compile-and-compare tools

Written before any game compiler was available; `tools/dk.sh python3 tools/selftest.py` (6 s, ends
`SELFTEST OK`) proves them on real functions turned back into assembly. Run it after every change
to one of these files. All of them run in the container: `tools/dk.sh python3 tools/<x>.py`; each
has its full manual in its docstring.

| tool | does |
|---|---|
| `cc.py SRC -o OBJ --dep D` | the only place that runs a compiler; build and harness share it and its cache (`build/cache`) |
| `try.py SRC -f FUNC` | compile, compare with the original: `MATCH`, or score, class, first differing rows; `--diff --short --all --data --variants --image --json` |
| `wall.py` | the class of a miss, in working order: referent, calls, flow, code, regs, order |
| `objcmp.py` | the library: object reader, alignment, relocation targets, data items |
| `variants.py T.cpp -o v.cpp` | template (parts with several spellings, permuted lines) to a `--variants` file; `--sweep` = random legal statement orders |
| `bakeoff.py DIR --profile a,b --grid "-O2\|-O1"` | compiler search: ranks profile + flags over a folder of samples (`//@ FUNC` lines), shows what separates two candidates |
| `progress.py` | the one `progress:` line; `--done`, `--units` |
| `selftest.py` | the test of all of the above, in `build/selftest/` |

## What MATCH means

Same length, all words equal outside relocated fields, and every relocation names what the original
has there. Known names must agree. A name that neither the image nor our tables know is accepted
if it always stands for the same address and no other name is known for it; it is printed as
`unnamed: x = main:0x...` and belongs into `config/symbols.csv` (columns image,addr,name; optional
file, also read by the comparison). Unnamed data of the object (strings, constants, jump tables) is
compared by content, even without `--data`; `--data` adds the named tables and virtual tables.
Main is a linked file, so its targets are recovered from the code (`tools/image.py`); where that
guess fails, the %hi/%lo pair is recomputed from the instructions our object pairs.
`func_XXXXXXXX` / `D_XXXXXXXX` names count as addresses, except for the second and later images of
a source (`units.<src>.images`), where they are names like any other.

## config/compiler.json

```
default   profile of C/C++ files (null until the compiler is found)
by_ext    {".s": "selftest"}
profiles  id: {path under tools/compilers/, cppflags, cflags, asflags, tested,
               steps: [{name, run: native|wibo|host, ext, cmd: [... {dir} {in} {out} {cflags} ...], stdout}]}
units     "src/x.cpp": {profile, cflags (replaces), add (appended), images: {"em10": "-DEM=10", ...}}
```

The first step preprocesses and must keep its line markers (no `-P`): the depfile is made from them.
`-D -U -I` words go to the preprocessor only. The two compiler profiles in the file
(`ee-gcc-2.9-native`, `sn-prodg-wibo`) are templates written from memory (`tested: false`).
The cache key is the preprocessed text without line markers, the contents of `.include`d files, the
later steps' commands and flags, and a digest of the compiler's programs.

## build/manifest.json (configure.py has to write it; progress.py reads it)

```
{"units": [{"src": "src/em10.cpp", "images": ["em10", "em11"],
            "functions": {"init_10": "em10:0x1f2b8"}}]}
```

Only units that are linked. `functions` is optional, for names no table has. progress.py compiles
each unit with `-DSKIP_ASM` and compares every function in the object, so `include/include_asm.h`
must expand `INCLUDE_ASM(dir, name)` to nothing when `SKIP_ASM` is defined (name = mangled name, last
argument). A function counts only for its own row of `config/functions.csv` (kind game, no dup_of).
A C function that does not match makes progress.py exit 1.

## What the first real compiler run has to confirm

Answered point by point in `process/notes/F2_compiler.md`.

1. The profile: does the driver split into preprocess / compile / assemble, and does the split give
   the same object as one `-c` call? Does `wibo` find the compiler's own files? The container's `cpp`
   has no C++ mode (no g++): the host step uses `-x c -std=gnu99 -D__cplusplus=1`; the compiler's own
   preprocessor is better if it runs.
2. The assembler: the modern `mips-linux-gnu-as` against the compiler's own (delay slots and `nop`s
   when the compiler leaves `.set reorder` on, macro expansion of `la` / `li.s`, the short-loop nops
   of the R5900, section alignment).
3. The object: function symbols with type and size (else the next label ends a function), REL or
   RELA, how a second %lo with another addend for one %hi is written, names of local labels
   (`.L`, `$L`, `$LC` are skipped), `.gnu.linkonce` sections, `.lit4` / `.sdata` use.
4. Mangled names: `_vt.5cEm10` or `__vt_5cEm10`, `_$_` or `_._` for destructors, against the names in the images.
5. Whether a static or inline function that the original does not have shows up as `no original known for`.
6. Time per compile, to set the number of parallel jobs (`-j`, default 8).
7. That the versions of `--variants` (one compile each, in parallel) are fast enough; renamed copies
   in one compile were left out because the class name in a member function cannot be renamed safely.
