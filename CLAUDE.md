# Resident Evil 4 (PS2) decomp — ground rules

Set by the user; they govern the whole project. **When the user says "let's start", "start"
or "continue": read this file, `STATE.md`, `process/playbook.md` and `process/queue.md`, say
in two lines what you begin with, and run the loop. Do not ask for permission to start.** A
new chat has no other context, and needs none.

Goal: a matching decompilation, from 0% to 100%: C/C++ source that compiles to exactly the
game's own bytes. The game is the disc image in `iso/`; the files taken from it are in
`disc/`. Both, and everything generated from them, stay out of git (`.gitignore`).

## 1. Who does what

- **Only Opus 5.6**, for the main session and for every agent (`model: "opus"`). No other
  model for any part, however small. If the main session runs on another model, say so once
  and carry on.
- The **main session** plans, hands out work, reviews and decides. It does no bulk work
  itself: anything beyond a few tool calls goes to an agent. This keeps its context small,
  which is what lets it run for a long time.
- **Agents** (`subagent_type: "decomp-worker"`) do the work, each in its own lane, and land
  it themselves through `tools/land.sh`.
- The main session decides everything technical (scope, tools, order, number of agents). It
  tells the user the decision in a line and notes it in `STATE.md`; it does not stop to ask.

## 2. Speed

- The user wants this **as fast as possible** and has much usage **until 3 January 2027**:
  use it. The main session sets the number of lanes by the rule in `process/playbook.md` §3
  (few while the foundation is built, then about 10, more when the PC and the limits allow).
- After that date: go down to 3 lanes unless the user says otherwise.
- Speed never comes from a weaker check. A function counts only when it is compiled from
  C/C++ in the build, compares as MATCH, and the whole build has the game's hashes.

## 3. The loop

Work until the user says stop or the goal is reached. Never end a turn to ask "should I
continue?". Hand out work → agents land it → keep every lane supplied → at a checkpoint
review, apply what was learned, refill the queue, update `STATE.md`, report → go on.
Stop only for a real blocker: something only the user can install, allow or decide.

At every checkpoint ask: Is the result right, and is it really C? What did this stretch
teach that changes the next one? Is there a better tool, order or instruction?

## 4. Clean from the first day

- **Everything about the process lives in `process/`, `CLAUDE.md`, `STATE.md` and
  `.claude/`** — nowhere else. Code, comments, `docs/`, tools and `README.md` speak only about
  the game and its source. At the end those four are deleted and the repo is presentable.
- **Real names from the start.** The game's files carry a symbol table: functions, classes
  and members get those names in the code at once, not `func_…` with renaming later.
- **Honest source.** Code is written the way a programmer would have written it. If only an
  unnatural form matches, it is marked `/* FAKE: why */`; the number of such places is
  reported with the progress. Asm is never pasted into C to count as done
  (`tools/check_rules.py`). Exception, allowed by the user on 2026-12-22: six small helpers that the
  original programmers wrote in assembly themselves (angle limit, absolute value as function and as macro,
  square root, matrix clear, packet quadword), each with its exact text fixed in the checker, with
  real C++ around them. On 2026-12-23 the user allowed two more, sisters of the packet quadword: `sd, sw, sw, addiu 16`
  and `sw, sw, sw, sw, addiu 16`; later that day a ninth, the texture coordinates `lw, lw, sw, sw, sd, addiu 16`, and corrected
  notes to the compiler for two (angle limit: `$f4` named as destroyed; absolute value: `"memory"`, no `volatile`);
  then a second form of the ninth, the same six instructions with the drawing position `otw->vif1_ptr` itself as the operand.
  Later on 2026-12-23 (third session) the user allowed three more: the ninth with its register number as a parameter; the matrix copy into a packet
  (`lq` x4, `sq` x4, `addiu 64`); saving and clearing the pose of a part (`lq` x3, `sq` x3; `sq $0` x3), for `MotionMove`.
  In the fourth session (2026-12-23) the user allowed three vector helpers of the effects: `SetLength2` (one `sw $8`) and `ScreenPoints` in two forms, with and without
  texture coordinates (the loop: `addiu`, `add`, `and`, `addi`, `bnez`), exact texts in `process/parked/esp_sub/`. Then (2026-12-23) `PutClt`, a new operand order for `AddST` / `AppendST`,
  and a standing yes: **the main session decides on further small assembly helpers itself and does not ask.** Its bar: the compiler cannot make the code from any C++ form that was
  honestly tried, the evidence that the original was assembly is written down, the exact text is fixed in the checker, and `README.md` counts it. It tells the user in a line. A change to a compiler still needs a yes.
- **Compiler:** SN GCC 2.95.3 build 1.36 in a copy with one alias rule switched off (3 bytes), allowed by the user on
  2026-12-23 on the condition that `README.md` says so openly. In the fourth session (2026-12-23) the user allowed a second rule to be switched off
  in the build's copy too (2 more bytes): the one that joins one constant of two widths in a loop; `README.md` must say so as well. No other change to a compiler without a new yes.

## 5. From scratch

Do not look for, open or use an existing decompilation, source, leaked material or symbol
file of this game, not on the web and not in neighbouring folders. Allowed: what is on the
disc, public documentation, general tools and compilers, and knowledge about the compiler
from other games' projects.

## 6. Always resumable

- Work lands in small pieces: after every matched function or small group. Nothing valuable
  stays only in a lane for long, nothing at all only in the chat.
- `STATE.md` (main session only, under 150 lines) always says where the project is.
- **When the user says stop:** let the running pieces land or save them in their lanes, then
  do the handoff of `process/playbook.md` §7. The next step is a brand-new chat, possibly on
  another Claude account, where the user only says "continue".

## 7. Reports to the user

Print one roughly every 1–2 hours of work and at milestones; never pause for it. A few
lines, simple words, no jargon: the progress number and what it means, what was done, what
changed or went wrong, what is next. When something is slower than expected, say why without
being asked.

## 8. Git and privacy

- Commits only through `tools/land.sh`, pushes only through `tools/push.sh`. Published
  history is never rewritten and never force-pushed.
- The repo is public on GitHub, working files included. **Every landing pushes at once** and
  updates the progress in `README.md` (`tools/land.sh` does both).
- **No personal details anywhere**: no real name, e-mail address, user name, machine name or
  user-profile path in a file or commit message; paths relative to the repo root. The local
  hooks enforce it (`tools/check_personal.sh`); on a new PC set them up first (playbook §1).
- Downloads need the user's yes. What they have allowed is listed in `STATE.md`.
- Stop or remove only containers named `re4-…`; the PC runs other things in Docker.
- `README.md` stays short until the end; its progress part is written by a script.

## 9. Temporary rules from the user

(none — write them here with the date and how long they hold, remove them when they end)
