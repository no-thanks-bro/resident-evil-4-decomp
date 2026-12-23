# One constant, two widths: a test with a changed copy of the compiler

**State since 2026-12-23: in the build's copy** (allowed by the user, disclosed in `README.md`, made by `tools/late_loads.py`, which checks the
sha1 below). What follows is the test that led to it, as it was written; "the present compiler" there is the copy with the first change only.

## The question

In a loop the game often has the same number in two registers: `li 3` for a compare (32 bit) and `li 3` for a store into a byte or
a 16-bit member. Build 1.36 has it in one. The rule is in GCC's loop.c, `combine_movables`: two constants of a loop become one
register if they have the same mode, **or if both are integers and the first is at least as wide**. The test switches off the second half.

## The change

On top of the copy that the build uses (`build/compilers/late_loads/cc1plus.exe`, sha1 `f9b789b5…`), 2 bytes:

| file offset | address | before | after |
| --- | --- | --- | --- |
| 0x13B276 | 0x53B276 | `0F 85 98 00 00 00` (`jne`: the first is no integer -> not joined) | `90 E9 98 00 00 00` (`nop; jmp`: always not joined) |

The place is only reached when the two modes differ; constants of the same mode are joined as before. sha1 of the result:
`850921e25a937f4fb32969f6366b12e3c43a6a24`. Against SN's original that is 3 + 2 bytes.

## Results

**1. Functions that wait for it: all match, 14 of 14, 11,388 bytes, from plain source** (literals where a programmer writes them, no helper
variables). Score with the present compiler in brackets:

- `em2b`: `Em2bBreakCk` (96.75%), `Em2bHouseBreak` (87.01%), `Em2bHouseRush` (82.58%), `Em2bPlHouseBreak` (89.70%), `Em2bTreeHitHouse` (97.17%)
- `em10`: `Em10AimAngSet` (96.50%), `Em10TurnSet` (95.42%), `Em10DoorCk` (82.92%); the same text also matches in `em40`, without optimisation.
  Those three copies (6,716 bytes) wait only because the file is one: 17 distinct functions, 18,104 bytes, 0.38% of the game.
- `Em39WarpCk` (98.46%), `Em3fSeMove` (67.09%)
- four that nobody had connected with it, found by compiling all parked files with both: `Em2cDoorShockCk` (83.18%), `Em32JumpPosCk` (89.61%), and in
  the main file `openWay` of `em_rock` (63.28%) and `cItemMgr::load` (97.27%; here the store is 16 bit wide, and the file is `-O2`).

For `cItemMgr::load` the parked text got worse at first (88.18%). The game's code then said that the 1 of the store must be used twice:
the two cases written out one by one match. So the rule also led to the right source.

**2. What matches today: nothing is lost.** All 345 objects of the C++ sources (each source with each set of flags) compiled with the changed
copy: 21,082 matching functions, copies included, all still match (5,305 distinct ones, 52.858%, the same number as before). More than that: `.text` and data
of all 345 objects are byte-identical with both compilers. So in all matching code there is no place where the game has such a join.
A function whose game code had one could not match with the copy; none turned up, among the parked ones neither (24 of the 96
parked texts do not compile alone and were not tested).

The same check again an hour later, after 65 landings of all lanes: 6,717 distinct functions, 22,864 with copies, 65.104%, all match with
the changed copy too. The 1,412 new ones were matched with the present compiler by lanes that did not know of this test.

**3. Ordinary explanations do not work.** `Em3fSeMove`, the smallest case, with the present compiler: 19 more source forms (types of the compare and
of the store, enum, switch, inline setters, pointer, order; the older 50 are in `process/leads.md`) and 17 compiler flags: none matches.

**4. No public compiler does it.** The other compilers of the collection that can compile the file (2.9-990721, 2.9-991111, -01, 991111a, 2.95.2-273a,
2.95.3-114) make one register like build 1.36; 2.96 does not compile it. As with the late loads, the game's compiler is probably a later SN build that is not public.

## What the test cannot say

- It shows what the game's compiler does in these places, not how its source looks. "Joined only when the first is narrower" would
  fit the 14 functions as well; it was not tried, because no place needs it.
- The hash check of the whole build was not run with the copy. The compared sections (`.text`, `.rodata`, `.rdata`, `.data`, `.sdata`, `.ctors`,
  `.dtors`) are the same in every object, so no other result is expected; run `verify.sh` when it goes in.

## For the question to the user

"In a second place the compiler we have differs from the one of the game: 2 more bytes changed in our copy, disclosed in the README like
the first change. 14 finished functions (17 with their unoptimised copies, 0.38% of the game) then match from plain source, more are likely to come in the
files that are still open; everything that matches today stays byte for byte the same."

After a yes: the two edits into `tools/late_loads.py` with the sha1 above, README, then the 14 texts from `process/parked/` as they stand.
