# Playbook of the main session

How the loop is run. `CLAUDE.md` has the user's rules, `STATE.md` where we are,
`process/queue.md` the work, `process/agent_brief.md` what every agent follows.
Change this file when the way of working changes, by replacing text, not by adding history.

## 1. Start or resume

1. Read `CLAUDE.md`, `STATE.md`, this file, `process/queue.md`. Nothing else in full.
2. `docker info` answers? If not, start Docker Desktop and wait. No image
   `re4-decomp-toolchain`: `tools/dk.sh --build`. No `disc/`: `python tools/extract.py`.
3. `tools/lane.sh status`. A lane with changed files or commits ahead was cut off (usage limit,
   crash): its files are usually good. Launch its part again with "Your lane holds unfinished
   work: look at it first and go on from there."
4. New PC or fresh clone: `git config --local user.name / user.email` (public identity, noreply
   address), `.git/personal_patterns` (one personal string per line),
   `tools/check_personal.sh --install-hooks`.
5. Launch. No question first, except a download that `STATE.md` lists as not allowed yet.

## 2. Launching and receiving

Launch with `subagent_type: "decomp-worker"`, `model: "opus"`, in the background, a few lines:

> Lane 4 (its folder: <full path of `.lanes/4`>). Part C12 of `process/queue.md`. Follow `process/agent_brief.md`.
> Other lanes work on: <units in one line>. Commit trailer: <the co-author line>.

- Before the launch: `tools/lane.sh new 4` (the first time) or `tools/lane.sh sync 4`.
- Every launch is a **fresh agent**. A finished agent is not continued: its context is what
  costs (section 6).
- On a report: read its `RESULT:` and `MAIN:` lines, tick the part, launch the next. That is
  all, and in the same turn: **a lane must never wait for the main session.** Keep two
  parts per lane written in advance.
- A fact another lane needs now goes to `process/leads.md` (agents write it there themselves)
  or to a running agent with `SendMessage`.
- Queue and state edits are committed with `tools/land.sh --main "<what>" process STATE.md`.

## 3. How many lanes

| stage | lanes |
| --- | --- |
| foundation (phase 0) | 1–3, only for steps that do not wait for each other |
| pilot | 3 |
| mass work | 8, then 10–12, then 14–16 while landings stay under a minute |
| the tail (few functions left, each hard) | as many as there are independent functions, up to 12 |

Go up by two when, over the last hour, landings did not queue (`waited` never appears in
reports), the PC is responsive and no usage limit was hit. Go down by a third when a limit
is hit or landings queue. Never two lanes in one unit, or in two near-copies of a module.

## 4. Choosing work

1. **Clusters first**: one agent solves one member and then stamps the siblings
   (`tools/similar.py --clusters`). A near-copy of a finished function is the cheapest work.
2. Otherwise by similarity to something finished × size (`tools/similar.py --order`), not
   smallest-first: small-first runs dry and leaves the units without types.
3. Whole units rather than scattered functions: types, inlines and names are shared inside.
4. Parts: about 10–25 small functions of one unit, or 1–4 larger ones, or 1 above 0x800
   bytes. Aim at 50–70 turns a session.
5. A function that stalls is parked with its lead and comes back **once the unit around it is
   finished**, to a fresh agent that reads the unit and writes it new. A second identical
   try is waste.
6. Very large functions and the vector-unit code are their own parts, given to a lane that
   already has the tools for it. Start them early, not at the end.
7. Shared headers used by many units (a base class, the math types) are changed by one lane
   at a time; announce it in `process/leads.md`.

## 5. Checkpoint (about every 25 landings or 2 hours)

1. `tools/verify.sh` in the main folder (every fourth time with `--clean`).
2. `git log` since the last one; read the notes only of parts that said `MAIN: yes`.
3. Read three landed functions at random, as a reviewer: is it code a person would write? Is
   a helper, a class member or a right type missing? `tools/check_rules.py --list` for the
   `FAKE` places. Send back what is not honest.
4. Measure: `python tools/agent_cost.py <folder with this chat's agent transcripts>`.
   Points per hour, cost per point, the longest sessions. Change one thing if it got worse.
5. Prune: `process/idioms.md` under 400 lines (merge duplicates, best first), `process/leads.md`
   (delete used ones), `STATE.md` under 150.
6. Refill the queue, write `STATE.md`, land both, report to the user.

## 6. What a session costs

Cost = turns × context, because every tool call reads the whole session again. A fresh
worker starts at about 12,000 tokens; a session of 50 turns costs a quarter of one of 100.
Hence: slim agent type, small parts, tools that answer everything in one call, short files,
and a stop at about 70 turns with a handoff in the notes.

The main session has the same problem: it reads no asm, no diffs and no long reports.

## 7. Stop = handoff

1. Launch nothing new; let running parts land, or have them save and stop.
2. `tools/lane.sh status`: nothing valuable unlanded, or it is named in `STATE.md`.
3. `STATE.md`: where we are, what is half-done and in which lane, the next steps in order.
   The user's decisions and approvals from this chat are written down (rules → `CLAUDE.md`).
4. This file and the brief say how we work now. The queue has the next parts written out.
5. `tools/verify.sh` passes; `git status` is clean. Final report.

When 100% is reached: `tools/verify.sh --clean`, tell the user, and propose the clean-up
(remove `process/`, `CLAUDE.md`, `STATE.md`, `.claude/`; a proper README).
