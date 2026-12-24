# Contributing

The game's code is fully decompiled, so the work left is making it easier to read and closer to what
the programmers wrote.

Good ways to help:

- give a class member that is still called after its offset (`field_0x144`) a real name
- name a numbered constant (`STATUS_FLAG_3F`, `LVADD_13`), or replace a bare number, such as that of a
  room's sound or cut, with a named constant
- find a natural form for one of the 66 places marked `FAKE`: the code matches, but the programmers
  probably wrote it differently
- find out more about one of the 70 places marked `GUESS`: the game keeps only a trace of this code or
  data, and the rest is made up around it
- find out what the things are that [docs/files.md](docs/files.md) calls "not clear"
- add or correct a comment that says what the code does
- fix a mistake in the build or the guides

You don't need to send code. If you only know what something does,
[open an issue](../../issues/new/choose).

## The two rules

**The build must still match.** After every change, `tools/verify.sh` has to end with this line:

```
VERIFY PASS - files: 136 of 136 identical
```

Fixes for bugs of the original game and new features change the game's files, so they belong in a fork.

**No game data.** Never commit or attach the disc image, files extracted from it (`disc/`), generated
assembly (`asm/`), the compiler or a BIOS. Work only from the game itself: no leaked source code or
confidential documents, and no code or names copied from another decompilation.

## Setup

Follow [Building](README.md#building) in the README and build once before changing anything. The first
build takes a few minutes, later ones only compile what changed.

## Finding something to do

```sh
tools/dk.sh python3 tools/check_rules.py --list         # every FAKE and GUESS with its place
tools/dk.sh python3 tools/members.py --top              # the classes with the most uses of unnamed members
tools/dk.sh python3 tools/members.py EM10_WORK          # the unnamed members of one class
tools/dk.sh python3 tools/card.py GetBulletPoint        # everything known about one function
```

`tools/dk.sh python3 tools/members.py EM10_WORK.field_0x3ca` shows every use of one member and what it
is compared with.

## Renaming something

Choose a name that says what the code does, and only when the code shows it. A plain offset is better
than a wrong name. If you are not sure, write your guess in a comment instead.

Many names are the game's own, because it carries a symbol table. They stay as they are, even when
they are misspelled; the check fails when one of them is changed.

| What | How |
| --- | --- |
| Class member | `tools/dk.sh python3 tools/members.py --rename EM10_WORK.field_0x3ca=new_name` changes the declaration and every use, of this class only |
| Constant, macro, local variable, type of our own | everywhere in `src/` and `include/` |
| Function of the main executable | only if its name is in `config/symbols.csv`: there, and everywhere in `src/` and `include/`. All others have the game's name |
| Function of a module (`src/modules/`) | a `static` one: everywhere in its file. Most others have the game's name |
| File in `src/` | only if `config/units.csv` says `guess`: the file, its name in `config/units.csv` and `config/sections.csv`, then `tools/dk.sh python3 tools/inventory.py` |
| File in `src/modules/` | only if `config/module_units.csv` says `guess`: the file, its name in `config/module_units.csv` and in the second column of `config/module_sections.csv`, then `tools/dk.sh python3 tools/inventory.py` |

`config/symbols.csv` holds the names with their parameter types in the compiler's form
(`isAda__FP9SAVE_INFO`): change only the part in front of the two underscores.

To rename several members at once, write one `CLASS OLD NEW   # what it is` to a line of a file and use
`--rename -f FILE`; the text goes into the comment of the declaration. Search for the old name when you
are done: comments and `docs/files.md` may mention it too.

## Changing code

Small changes that look harmless, such as another order of the declarations, can change the machine
code. [docs/compiler.md](docs/compiler.md) explains the usual reasons. To check one function and see
where it differs:

```sh
tools/dk.sh python3 tools/try.py src/em_atck.cpp -f GetBulletPoint
```

[docs/tools.md](docs/tools.md) lists the other tools. Remove a `FAKE` comment only when the new form is
one a programmer would have written.

## Sending a pull request

Keep each pull request to one topic, and say how you know what a name or comment claims. By
sending it you agree that your work is released under [CC0 1.0](LICENSE), like the rest of the
repository.
