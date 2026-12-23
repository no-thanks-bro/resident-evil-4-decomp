# Resident Evil 4 (PS2) decompilation

A matching decompilation of *Resident Evil 4* (PlayStation 2, USA, `SLUS-211.34`): the main
executable and the loadable code modules for enemies, weapons and stages. The goal is C and
C++ source that compiles to a byte-identical copy of the original code. Work in progress.

## Progress

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/progress-dark.svg">
  <img src="docs/progress-light.svg" alt="Progress bar" width="100%">
</picture>

<!-- progress:begin -->
**100.00%** of the game's code is matching C: 10,194 of 10,194 functions, 4,816,676 of 4,816,676 bytes.

Not part of this number: 12 functions (1,044 bytes) that are PS2 vector assembly in the original game too, not C++. 12 of them (1,044 bytes) are done.
<!-- progress:end -->

100% means all of the game's own code. The Sony, middleware and C runtime libraries it is linked
with stay in assembly and are not counted. Where the original programmers used small assembly helpers
inside their C++ (vector instructions, and sixteen short helpers such as the one that limits an angle), the
source has them too.

## Building

This repository contains no game data: you need an image of your own disc (USA, `SLUS-211.34`). Also needed: an x86-64 PC
with Docker, Git and Python 3 (no packages). On Windows run the commands in Git Bash; there Python is `python`.

```
git clone <this repository> && cd <its folder>
tools/dk.sh --build                          # once: the container with all tools (about 800 MB)
tools/get_compilers.sh                       # once: the compiler, from the public collection decompme/compilers
python3 tools/extract.py path/to/game.iso    # once: takes the 136 code files out of the image, into disc/
tools/verify.sh                              # builds everything and compares it with the game
```

`tools/verify.sh` ends with `VERIFY PASS - files: 136 of 136 identical` when the main executable and the 135 modules have
the hashes of the original (`config/checksums.sha1`) and every function that is C++ matches. The files lie inside the container:
`tools/dk.sh ls build/out`. After a change run it again; only what changed is built.
The first run takes some minutes, and so does the first call of `tools/card.py`.

To work on one function: `tools/dk.sh python3 tools/card.py FUNC` shows all that is known about it,
`tools/dk.sh python3 tools/try.py src/x.cpp -f FUNC` compiles it and shows what differs. All tools: [docs/tools.md](docs/tools.md). What the numbered files (`emNN`, `rNNN`, ...) are: [docs/files.md](docs/files.md).

The compiler is SN Systems' GCC 2.95.3, build 1.36, the closest one publicly available, with two changes: for the
C++ code the build makes a copy of it in which two optimisation rules are switched off (five bytes together, see
`tools/late_loads.py`). The first lets the compiler read a global variable before a store through a pointer instead of
after it. The second lets it keep one number in a loop in a single register when the code uses it in two widths, for
example to compare an `int` and to fill a byte. No place found in the original code shows either of them, so the game was
probably built with a slightly different version. More about the original build: [docs/compiler.md](docs/compiler.md).

Two marks in the source show what is not certain. `FAKE`, about 70 places: the code gives the right bytes, but the programmers
probably wrote it in another way. `GUESS`, about 70 places: the game keeps only a trace of this code or data, and the rest is made up
around it. `python3 tools/check_rules.py --list` names them all.

## How it is made

The work is done by AI coding agents (Claude) under human direction. A function only counts as
matched when the build reproduces the original code byte for byte.
