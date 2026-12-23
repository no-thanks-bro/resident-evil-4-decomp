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
**98.85%** of the game's code is matching C: 10,152 of 10,194 functions, 4,761,192 of 4,816,676 bytes.

Not part of this number: 12 functions (1,044 bytes) that are PS2 vector assembly in the original game too, not C++. 12 of them (1,044 bytes) are done.
<!-- progress:end -->

100% means all of the game's own code. The Sony, middleware and C runtime libraries it is linked
with stay in assembly and are not counted. Where the original programmers used small assembly helpers
inside their C++ (vector instructions, and fourteen short helpers such as the one that limits an angle), the
source has them too.

## Building

This repository contains no game data. To build it you need your own copy of the game.
Build instructions follow once the first source files are in.

The compiler is SN Systems' GCC 2.95.3, build 1.36, the closest one publicly available, with two changes: for the
C++ code the build makes a copy of it in which two optimisation rules are switched off (five bytes together, see
`tools/late_loads.py`). The first lets the compiler read a global variable before a store through a pointer instead of
after it. The second lets it keep one number in a loop in a single register when the code uses it in two widths, for
example to compare an `int` and to fill a byte. No place found in the original code shows either of them, so the game was
probably built with a slightly different version.

## How it is made

The work is done by AI coding agents (Claude) under human direction. A function only counts as
matched when the build reproduces the original code byte for byte.
