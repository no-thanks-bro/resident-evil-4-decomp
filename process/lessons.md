# Lessons this project starts with

From an earlier matching decompilation of a PS2 game of about 5,000 functions (100% reached;
measured there) and from what other projects published. They are the reason for the rules in the playbook and the
brief; reference, not required reading.

| what happened there | what we do here |
| --- | --- |
| One agent put everything into the build; finished work waited for it, for hours at the end | Every lane builds and lands its own work (`tools/land.sh`) |
| All agents shared one folder and one git index: overwritten work, foreign files in commits | One worktree, index, build and container per lane |
| Thousands of small files on Docker's shared folder: 100 times slower than its own disk (measured here: 18 s against 0.2 s) | `asm/` and `build/` are volumes |
| A new container per command, 200 times a session | One container per lane that stays up |
| A command waiting for input blocked the build lane for 15 minutes | stdin closed, time limit on every command |
| Long sessions: 200 turns cost four times what the same work cost in short ones | Small parts, about 70 turns, always a fresh agent |
| 2–3 agents for weeks; the last 10% went in hours once eight ran on well-cut parts | Ramp up as soon as the foundation and the pilot stand |
| Smallest functions first: ran dry, large ones waited until the end | Clusters and similarity × size; large ones in the mix from the start |
| Parked functions were patched again and again; an old score said nothing | Come back when the unit is finished, write new from the asm |
| Misses that looked like register problems were nearly always a wrong type, a missing inline or `const`, or a wrong parameter order | Fixed order of classes; registers last |
| Sweeps over spellings and declaration orders, and random permuters, brought little for their cost | Only on nearly finished functions, capped |
| The guide grew to 9,000 lines and the state file to 3,800; no one could read them | Size limits, pruned at every checkpoint |
| `func_…` names everywhere; process notes in code, comments and docs | Real names at once; process only in `process/` |
| Matches that only worked in an odd form were not counted anywhere | `FAKE` marks, counted in every check |
| Elsewhere: an agent changed the expected hash to make the check pass | Hashes and checks are protected files |
| Elsewhere: agents resubmitted identical code and reported matches that were none | The attempt log refuses repeats; only the tool's word counts |
| Elsewhere: nearly half of all matches came at the first try; after the third the chance fell to a quarter | Good first context (`card.py`) matters more than many tries; `STALLED` after four |
| Elsewhere: "most similar to something finished" beat every other order | `tools/similar.py` orders by it; every landing makes a lane's functions usable for all others |
