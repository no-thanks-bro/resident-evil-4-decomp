# Resident Evil 4 (PS2) decompilation

<p align="center">
  <img src="docs/images/title.jpg" alt="Resident Evil 4 title screen" width="100%">
</p>

A complete matching decompilation of *Resident Evil 4* for the PlayStation 2
(USA, `SLUS-211.34`). The C++ code in this repository compiles to a byte-identical copy of the
game's main executable and of its 135 code modules, which hold the enemies, weapons, rooms and
screens.

<p align="center">
  <img src="docs/images/numbers.webp" alt="100% matching C and C++ code, 10,194 functions, 4,816,676 bytes of machine code, 136 identical game files" width="100%">
</p>

<p align="center">
  <img src="docs/images/village.webp" alt="Leon fights the villagers with the laser sight of his handgun" width="100%">
</p>

## What you can do with it

With the game in C++, anything in it can be changed. For these pictures seven functions got a few
new lines, one new file was added, and the game was rebuilt: the village is flooded or snowed in, the
villagers line up behind Leon instead of fighting, they have names, levels and life bars, and
weapons fire live hens. In the white world time only moves when Leon does.

<p align="center">
  <img src="docs/images/mod-clip.webp" alt="Modified game: the villagers walk behind Leon in one long line, the village is flooded, and the world turns white with red enemies" width="100%">
</p>

<p align="center">
  <img src="docs/images/mod-flood.jpg" alt="The village under water, in the rain" width="32%">
  <img src="docs/images/mod-winter.jpg" alt="Snow on the ground and the roofs of the village" width="32%">
  <img src="docs/images/mod-conga.jpg" alt="The villagers follow Leon in one long line" width="32%">
  <img src="docs/images/mod-white.jpg" alt="A white world in which only the enemies are red" width="32%">
  <img src="docs/images/mod-rpg.jpg" alt="Villagers with names, levels and life bars" width="32%">
  <img src="docs/images/mod-noir.jpg" alt="The village in black and white, only red keeps its colour" width="32%">
  <img src="docs/images/mod-xray.jpg" alt="The hit areas, bones and lines of sight that the game works with" width="32%">
  <img src="docs/images/mod-hens.jpg" alt="A weapon that fires live hens" width="32%">
  <img src="docs/images/mod-toy.jpg" alt="The village from above, like a model" width="32%">
  <img src="docs/images/giant.jpg" alt="El Gigante, unmodified game" width="32%">
  <img src="docs/images/castle.jpg" alt="Leon and Ashley in the castle, unmodified game" width="32%">
  <img src="docs/images/ada.jpg" alt="Ada in the village, unmodified game" width="32%">
</p>

The last row and the first clip show the unmodified game, exactly as this repository builds it.
The modified versions are not part of the repository. Everything was captured in the PCSX2 emulator,
at a higher resolution than on the console, and in most scenes the enemies were moved into view.

## The code

When an enemy without an item of its own dies, the game first weighs the ammunition the player
carries. A shotgun shell counts four points, every two handgun bullets count one. The lower the sum,
the better the chance that the enemy leaves something.

```cpp
/* How much the player has to shoot with. */
int GetBulletPoint()
{
    u32 point = 0;
    u32 num;

    num = ItemMgr.bulletNumTotal(ITEM_HANDGUN_AMMO);
    if (num) {
        point = num / 2 + 1;
    }
    num = ItemMgr.bulletNumTotal(ITEM_SHOTGUN_SHELLS);
    if (num) {
        point += num * 4;
    }
    num = ItemMgr.bulletNumTotal(ITEM_TMP_AMMO);
    if (num) {
        point += num / 3 + 1;
    }
    num = ItemMgr.bulletNumTotal(ITEM_ARROWS);
    if (num) {
        point += 5;
    }
    return point;
}
```

It is in [src/em_atck.cpp](src/em_atck.cpp). The names of most functions and classes in the main
executable are the programmers' own, because the game still carries its symbol table. The modules keep
few names, so most of theirs were chosen here. [docs/files.md](docs/files.md) says what the numbered
files (`em2b`, `r101`, ...) are.

The 100% covers the game's own code. The Sony, CRI and C runtime libraries linked into it and the
vector unit programs are not decompiled; the build takes them from your copy of the game. Twelve
functions and some small helpers are assembly inside the C++ code, as they were in the original.

Two marks show what is not certain. `FAKE` (66 places): the code matches, but the programmers probably
wrote it differently. `GUESS` (70 places): the game keeps only a trace of this code or data, and
the rest is made up around it.

## Building

This repository contains no game data. You need your own disc image of the USA version, an x86-64 PC
with Docker, Git, Python 3 and a bash shell (Git Bash on Windows, where Python may be `python`).

```sh
tools/dk.sh --build                                         # once: the build tools, as a Docker image
tools/get_compilers.sh                                      # once: the compiler
python3 tools/extract.py "Resident Evil 4 (USA).iso"        # once: the 136 code files, to disc/
tools/verify.sh
```

`tools/verify.sh` builds everything, compares it with the original and ends with this line:

```
VERIFY PASS - files: 136 of 136 identical
```

The first run takes a few minutes, later ones only build what changed. The built files are inside the
container: `tools/dk.sh ls build/out`.

The compiler is SN Systems' GCC 2.95.3, build 1.36, the closest one publicly available. The game was
probably built with a slightly different version, so the build uses a copy with two optimisation rules
switched off (five bytes). [docs/compiler.md](docs/compiler.md) explains why, and
[docs/tools.md](docs/tools.md) lists all tools.

## Layout

| Path | Contents |
| --- | --- |
| `src/` | the decompiled code of the main executable, one file per translation unit |
| `src/modules/` | the code of the 135 modules |
| `include/` | classes, structs and declarations |
| `config/` | the map of the game: files, functions, symbols and expected hashes |
| `tools/` | build, compare and lookup scripts |
| `docker/` | the image with the build tools |
| `docs/` | notes on the files, the compiler and the tools, screenshots |

[CONTRIBUTING.md](CONTRIBUTING.md) says what is left to do.

## How it was made

The whole process is in the [commit history](../../commits/main), from the first commit to the last
matching function.

## Credits

Decompiled by Claude (Anthropic). Built with [splat](https://github.com/ethteck/splat),
[m2c](https://github.com/matt-kempster/m2c), [rabbitizer](https://github.com/Decompollaborate/rabbitizer),
[wibo](https://github.com/decompals/wibo), the
[PS2 binutils](https://github.com/decompals/binutils-mips-ps2-decompals) of decompals and the
compiler collection of [decomp.me](https://decomp.me).

## License

[CC0 1.0](LICENSE): anyone may use, change and share this work for any purpose, without asking
and without giving credit. It covers the work in this repository only, not the original game
or the screenshots of it, whose rights belong to their owners.

This is an unofficial project, not affiliated with or endorsed by Capcom or Sony.
