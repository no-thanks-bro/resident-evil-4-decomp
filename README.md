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
**0.05%** of the game's code is matching C: 33 of 10,206 functions, 2,168 of 4,817,720 bytes.
<!-- progress:end -->

## Building

This repository contains no game data. To build it you need your own copy of the game.
Build instructions follow once the first source files are in.

## How it is made

The work is done by AI coding agents (Claude) under human direction. A function only counts as
matched when the build reproduces the original code byte for byte.
