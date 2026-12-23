# Names for the flags of the rooms (R4a lane 10: r1, r2; R4b lane 11: r3 to r5)

Two kinds: `RSF_xx(pG->room_no, n)` is remembered by the game (saved), `RMF_xx(n)` lasts until the player leaves the room.

At the head of the file, behind the `#include` lines and before the `RNNN_WORK` structure:

    /* What the game remembers of this room. */
    enum R102_SAVE_FLAG {
        RSF_LID_OPEN = 0,
        RSF_EVENT_S00_DONE = 1           /* a comment only where the name does not say it */
    };

    /* What holds until the player leaves. */
    enum R102_ROOM_FLAG {
        RMF_BGM_ON = 0
    };

- Every line has its number, in ascending order. A flag without a clear meaning is not in the enum and stays a number in the code.
- Name = thing + state, for the flag being ON: `RSF_DOOR_OPEN`, `RSF_EM_SET_1` (the enemies of a function `setEm1` were set),
  `RSF_BRIDGE_DOWN`, `RSF_LEON_CAUGHT`. Use the words of the functions of the file (`openLidTask` -> `LID_OPEN`).
  - the event `r102s00.evd` was played: `RSF_EVENT_S00_DONE`, or what happens in it when the code shows it.
  - `_ON`, `_OPEN`, `_DONE`, `_DEAD`, `_BROKEN`, `_GOT`, `_SET` for the usual states; a task that runs once: `RMF_BGM_TASK_ON`.
- Tested but set nowhere in the source: the areas of the room's data set flags too (`sce_at.cpp`, `flg->no`). Name it only by what it does.
- Set and never tested: name it when the place that sets it is clear.
- Flags given as an argument (`SceEventStart`'s cancel flag, tables `flag_no[i]`, `event->flag_no`) get the name too.
- Same flag in two files: the enum goes to the header of the unit that owns the thing (`obj_robo.h`), both files include it.
  Done so: `giant_room.h` (r119, r11e, r50a: what em2b and em_rock break), `em2b.h` (r224), `em2c.h` (r221), `pl_luis.h` (r11c).
  A single test from a second file: a header `include/rNNN.h` with the enum only.
- First line of the file, before the `#include` lines: `/* Room 102: what it is, from what the code does there. */`. One or two lines, no guess.
- The bytes cannot change (constants), so a landing is quick; still never an edit that is not a constant or a comment.
- What is left: `python3 process/notes/R4_flags.py r3` lists the numbers room by room, `R4_flags.py r317 -c` with the lines around each use.
- The flag that `SceSetEventCancel` sets when the player cancels a scene: `RMF_CANCEL_GATE`; one for all scenes of the room: `RMF_CANCEL`.
- Done so: `include/r320.h` (`obj_missile`), `include/r50b.h` (r508), `BULL_ROOM_FLAG` in `obj_bull.h` (r30f, r334). In r50a the giant (`em2b`) sets `RMF_` 0 to 3, the same case as r11e: still numbers there.
