# T3: why the assembler hung (2026-12-23)

**Cause: a fault in `wibo` 1.2.0, not in the assembler and not the load.** `Ps2EeAs.exe` is the only program of the compiler that opens
its source with `FILE_FLAG_OVERLAPPED` (`cpp` and `cc1plus` do not): one `ReadFile`, then `GetOverlappedResult(wait)`. For such a file
wibo starts five threads and lets them read. `signalOverlappedEvent` then stores the status and wakes the waiting side **without the
lock** which `GetOverlappedResult` holds between its test of the status and its sleep. Two things can go wrong:

- the end falls between test and sleep: the wake-up is lost, the program sleeps forever (6 threads, no processor time);
- the end is seen after the status is stored, before the size: `Could not read file ... Expected 12 bytes but read 0`, exit 3.

Seen in a hanging process: main thread in `GetOverlappedResult` > `condition_variable::wait`, while the read is stored as finished
(status 0, all bytes). Load only makes the gap longer.

**Why the second start did not help:** the step `as` is `"run": "host"` in `config/compiler.json` (it runs `ps2as.py`), and `cc.py` started only
`"wibo"` steps again. The assembler had one try of 300 s; one hang failed a landing. "Several times in a row" was never retried.

**Cure (`tools/ps2as.py`, `few_files`):** the assembler gets a limit of 4 open files. wibo then cannot make its epoll object, takes its
"no-op backend" and reads the file directly: no thread, no gap. No program is changed. `cc.py` now starts every step again after 60 and 120 s.
`selftest.py` checks that no thread backend starts.

**Measured** (one-line source, 24 at a time on 4 cores, load 28 to 65):

| | starts | hung | "read 0" |
| --- | --- | --- | --- |
| before | 34,212 | 1 | 2 |
| with the limit | 35,735 | 0 | 0 |

Three against none is weak evidence by itself (chance: about 1 in 20); the proof is that the threads are gone. An ordinary source: 9,183 starts before, none failed.
All 362 objects of the build (each source with each of its settings) are the same with the old and the new step, but for the one byte of `.mdebug` that is
random anyway (same two values, equally often, both ways).

**Left over:** hung assemblers of the time before fecd707 are still in the containers of lanes 1, 5, 11, 12 and 13 (13 has two).
`dk.sh` renews a container only when nothing runs in it, so these five still have the old one: **no `/cache`, no shared results**.

If wibo is ever updated: look whether `signalOverlappedEvent` takes the file's lock; then the limit can go.
