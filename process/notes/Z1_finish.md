# The finish: how the repository gets rid of everything about the way of working

Rehearsed on 2026-12-23 in a fresh clone. `src/` and `include/` had nothing left to correct (`check_rules.py` had kept it out). What
remains is taken out in one step by `process/notes/Z1_finish.py`, because the lanes use it until then.

## Tools that only serve the process: they go

| tool | who uses it |
| --- | --- |
| `land.sh`, `lane.sh`, `push.sh` | nobody else; `land.sh` calls `progress_svg.py`, which stays |
| `check_personal.sh` | the local git hooks (they live in `.git/`, not in the repository) |
| `agent_cost.py` | nobody |
| `newunit.py`, `headers.py`, `draft0.py`, `draft_room.py`, `motion_table.py` | first drafts for functions that are still assembly: without use at 100%. Only `draft_room.py` imports `draft0.py` and `newunit.py`. If an `INCLUDE_ASM` is left at the end, they stay: take them out of `GONE` and leave the last section of `docs/tools.md` |

All others stay; `docs/tools.md` lists them. What the script changes in them:

- `card.py`: the part `parked` (saved versions, leads). `members.py`: the saved versions as further places of use.
- `check_rules.py`: the rule against words of the process. `try.py`, `selftest.py`: "or park". `image.py`: a pointer to a note
  (not changed earlier because every lane would then build everything anew).
- `dk.sh`: names and paths of lanes. `.gitignore`, `.gitattributes`: their lines. `README.md`: "Work in progress". `docs/tools.md`: the drafting tools.

## Checklist (main folder, Git Bash)

1. Every lane has landed: `tools/lane.sh status`. `tools/verify.sh --clean` passes, 100%, no `INCLUDE_ASM`: `git grep -l INCLUDE_ASM src`
   (`include/include_asm.h` may stay: the build tools know it).
2. Tell the user and wait for the yes: the step deletes `CLAUDE.md`, `STATE.md` and `process/` for good (they stay in the history).
3. Drop the lanes: `tools/lane.sh drop N` for each. `git status` is clean.
4. Copies of the scripts that this step deletes, so that the commit still goes through them (`scratch/` is ignored):

       mkdir -p scratch && cp process/coauthor.txt process/notes/Z1_finish.py scratch/
       for f in land push check_personal; do
         sed 's#tools/\(push\|check_personal\)\.sh#scratch/\1.sh#g; s#process/coauthor\.txt#scratch/coauthor.txt#g' tools/$f.sh > scratch/$f.sh
       done; chmod +x scratch/*.sh
       sed -i 's#tools/check_personal#scratch/check_personal#g' .git/hooks/{pre-commit,commit-msg,post-commit,pre-push}

5. `python scratch/Z1_finish.py`, then read `git diff HEAD -- . ':!process'`.
6. `tools/verify.sh --clean` (136 of 136), `tools/dk.sh python3 tools/selftest.py` (SELFTEST OK), `tools/dk.sh python3 tools/card.py --selftest`.
7. Nothing left? Only the line about how the project was made in `README.md` may come:

       git grep -nIiE 'process/|\blanes?\b|\bpark(ed)?\b|\bagents?\b|the user\b|playbook|CLAUDE|STATE\.md|\bsessions?\b|land\.sh' -- . ':!src' ':!include' ':!config/*.csv'

8. `scratch/land.sh --main "The repository stands on its own: the working files are taken out" $(git diff --name-only HEAD)`. It pushes too.
9. Look at the page on GitHub as a stranger: progress bar, links to `docs/`, build steps.
10. On this PC, when nobody works on it any more: containers and volumes `re4-*` of this project, the branches `lane/*`.

## The way of a stranger (what was tried)

A clone of `main`, `README.md` only, own names through `DK_PREFIX=re4-z1`: image, compiler, `extract.py` with the path of the image, `verify.sh`:
136 of 136 (6 minutes with 15 lanes at work). Found and corrected on the way: no build steps in the README; `extract.py` wrote the expected hashes anew
from whatever disc it got; `get_compilers.sh` was not executable; without the compiler the check spoke of broken rules; two clones shared one container.
Then steps 4 to 8 in the same clone, without a remote: `verify.sh --clean` 136 of 136, selftest OK, the commit went through the copied scripts.
Not tried: building the image without Docker's cache (that downloads everything again), Linux and macOS as the host, the push in step 8.
