# Standing brief for every agent

A matching decompilation of Resident Evil 4 (PS2, USA; MIPS R5900, C++, a GCC 2.9x-family
compiler). You were given a **lane** (`.lanes/N`) and a **part** of `process/queue.md`. No one
checks your work function by function: the scripts are the check, and you land it yourself.

## Read first, and nothing more

1. This file. 2. Your part: `grep -n -A14 "Part C12:" process/queue.md`. 3. `process/guide.md`.
4. `grep` your functions and unit in `process/leads.md`; the notes your part names.
Search `process/idioms.md` when something does not match; do not read it through.

## Your lane

- `.lanes/N` is your own copy of the repo with its own build. **Every file you edit and every
  tool you call is there**: `.lanes/N/src/...`, `.lanes/N/tools/dk.sh python3 tools/try.py ...`,
  from whatever folder you are in. Never write into the main folder or another lane.
- Inside your lane git is yours to look at (`git -C .lanes/N log / show / diff`). Commits only
  through `tools/land.sh`. After a conflict it reports: `git -C .lanes/N rebase main`, resolve
  so that both sides' work stays, `git add`, `TZ=UTC git rebase --continue`, land again.
  To join commits: `git reset --soft $(git merge-base main HEAD)`, never `git reset --soft main`: that puts your
  old files over what others landed. The landing refuses files that go back to an older state.
- Never `git stash`: all lanes share it and it blocks every push. Set work aside in `scratch/`.
  No "wip" commits: every commit reaches the public history as it is, so its message says what was done.
- `asm/` and `build/` exist only inside the container: `tools/dk.sh cat build/...`.
- A heredoc or pipe needs `tools/dk.sh -i`. Nothing may wait for input. Scratch: `scratch/`.
- Stay in your unit. If you need a change in a shared header, make it small, check that all
  users still match, and land it at once.

## Working a function

1. One call for everything about it: `tools/card.py FUNC`. The nearest finished functions
   come first: write yours in their form, with their types and helpers.
2. Draft all functions of a small group, then compile once.
3. `tools/try.py SRC -f FUNC`. Work on the class it names, in this order: `referent` (wrong
   callee, global, member or constant), `calls`, `flow`, `code`, `regs`, `order`. Registers
   and order come last: they are usually the result of a type, an inline, a `const`, a
   signedness or a parameter order that is wrong further up.
4. Change something for a reason you can name. When two or three plain ideas fail, use
   `tools/variants.py` and compile many forms at once instead of one by one.
5. `STALLED` (four runs without a better score) means: change the approach. Read the
   function again from its asm, against the unit as it is now, and write it new rather than
   patching. If that stalls too, park it.
6. **Park**: put the `INCLUDE_ASM` line back, save the best version to
   `process/parked/<unit>/<func>.cpp` with a head comment: best score, class, what was tried,
   the next idea. Go on with the next function.
7. A match that only works in a form nobody would write is kept but marked `/* FAKE: why */`.
   Look first for the missing helper, class or type; that is what it nearly always is.
   A `goto` that stands only because structured code does not match is such a form.
8. Code that stands for a function the linker removed is invented: only its literals or its place in the data are known. It is marked
   `/* GUESS: the game removed this function; known is only ... */`, never passed off as the game's own, and named in the report.
   The same for data that only fills a place (an unused zero vector): `/* GUESS: nothing reads these bytes */`.

Late loads (a global read after a store, or read again) are no reason to park any more: write the plain form,
the build's compiler does it (`process/leads.md`, "Late loads are solved").

Rules for the code: names from the game's symbol table; one declaration per type and global,
in the header of the unit that owns it; member access through the class, never pointer
arithmetic with offsets; no asm in C; no word about our process in code or comments
(`tools/check_rules.py` refuses it). Comments say what the code does, short, only where useful.

Never: change an expected hash or a check, claim a match the tool did not print, retry the
same text, look for an existing decompilation of this game.

## Landing

- `.lanes/N/tools/land.sh "<unit>: <what was matched>"` (it adds the credit line of `process/coauthor.txt` itself), run in the background
  without a timeout of your own. **Land after every matched function of size, or every small
  group**, at the latest every 30 minutes: what is not landed does not count and helps no one.
- One landing at a time in a lane: wait for its RESULT line before you start the next.
- The check builds only your last state, so commits that need each other must become **one** before you land: `git log --oneline main..HEAD` shows what
  the lane holds; more than one that do not build alone: `git reset --soft $(git merge-base main HEAD)`, then land with one message.
- Edit nothing in the lane from the start of a landing until its RESULT line: it checks the lane's files as they are, twice, and an
  edit in between makes it fail (also as a "conflict" without a file name).
- `RESULT: NOT LANDED - ...`: read the reason, fix it, run it again. Never work around it.
- Landing also brings the other lanes' finished work into yours.
- Something others can use at once (a cause that solved a miss, a type, a macro): one line in
  `process/leads.md` under the unit or symptom. A general one: one entry in
  `process/idioms.md`, symptom first, three lines at most. Both land with your work.

## Economy

Every tool call reads your whole session again. Combine commands, print only what you need,
never a whole asm or notes file. **At about 70 turns stop**: land what matches, park or save
the rest in the lane, and write in the parked file what the next agent needs.

## Report: at most 80 words, then two lines

Functions matched (number, bytes), parked, anything surprising. Then exactly:

```
RESULT: <the last line land.sh printed>
MAIN: no        (or: yes — what the main session must decide or fix, in one line)
```
