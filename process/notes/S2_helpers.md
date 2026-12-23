# Three asm helpers: does another text fit the game better?

Measured on 2026-12-23 by changing the one macro in a lane, compiling everything that uses it, and comparing with
`progress.py --done` (7,305 functions, copies counted, before) and `check_files.py`. All three are in the headers
and in `tools/check_rules.py` since the user allowed them the same day; the third is `AddST` in `vu0packet.h`.

| helper | today | text tried | lost | files the same | parked drafts that become MATCH |
| --- | --- | --- | --- | --- | --- |
| `LIMIT_ANGLE` | `: "$8", "$9", "$10", "$f6", "$f7", "$f8"` | also `"$f4"` | 0 | 136 of 136 | 6: `Em10_R1_01`, `15`, `1B`, `33` (`-O1`; `-O0` matched before and still does), `rotate` (em_item), `cEsp0e::SetFreeWork` |
| `ABSF` | `asm volatile(... : "=&f"(x) : "f"(x))` | without `volatile` | 0 | 136 of 136 | 2 of 5: `r1_beetle` (em_hit), `cObj05::move` (written with `ABSF` for `fabsf`); `checkAction` 78%, `cEsp14::SetFreeWork` falls from 94% to 87% |
| `ABSF` | the same | without `volatile`, with `"memory"` | 0 | 136 of 136 | 6 of 6: the two above, `checkAction` (em_switch), `cEsp14::SetFreeWork`, `Em10ActBtnCk` (function 301, both levels), `Em10JumpCk` (`-O1`; a member is loaded again behind the helper) |
| packet, texture coordinates | not allowed | `lw $8, 0(s); lw $9, 0(t); sw; sw; sd; addiu 16` | - | - | not tried in functions; see below |

- One text for each explains everything that was tried: no difference by file, level or macro against function.
- `LIMIT_ANGLE`, a second proof that needs no compiler: the helper stands 626 times in 392 functions of the game. Its input and result
  are never in `$f4`, but 20 results are in `$f5` and 29 in `$f3`. The compiler takes `$f4` before `$f5`, so something kept it out.
- `ABSF`: loads do not pass it (so `"memory"`), constants do (so no `volatile`). The original may have had other words with the same effect.
- Still without a match under any of the texts: `RouteCkToEm`, `RouteCkToPos` (flow, another cause).

## The packet helper

Exactly this sequence stands 90 times in 21 functions, all in the main program, none in a module. The two loaded registers are `$8` and
`$9` and the offsets 0, 0 / 0, 4, 8 every time, whatever else the function holds: a fixed asm text, not the compiler's choice.

`create_screen_tex` (7), `create_screen_tex_sci` (4); `EspTrans3D` (7), `EspTrans2D` (7), `EspTransMesh` (2), `EspTransFan` (2), 0x1F4CD0 (1);
`FILTER::draw_scrn` (4), `FILTER09::draw_scrn` (4); `IdCommonTrans` (7), `IdNegativeTrans` (8), `IdShimmerTrans` (1), 0x2206D8 of `id_tex` (7);
`DrawTexture` (6); 0x282C78 of `cloth` (2); `EspStrip_draw_poly` (7); `Esp04_Trans` (2), 0x28B778 of `esp09` (4), `Esp12_Trans` (2),
`Esp16_Trans` (2); 0x296868 of `foot_shadow` (4).

Ten plain C++ forms at `-O1` and `-O2` (members as float, as u32 through a pointer or a reference, a union, a struct of two floats, a
quadword built on the stack, `volatile` parameters, `memcpy`, a struct of one word): none gives it. The values stay in registers
(`swc1` or `mfc1; sw`), the pointer is loaded again before each store, and `$8` / `$9` never come up.

## The four texts of `ABSF` against all its users

Repeated the same day on a newer main (2,025 finished functions instead of 1,532), every user compiled again for each text. None of the
four loses a finished function and all 136 files stay the same, so only the parked ones tell the texts apart:

| parked function | `volatile` (today) | plain | `volatile` + `"memory"` | `"memory"` |
| --- | --- | --- | --- | --- |
| `Em10ActBtnCk` (301) | 94.28% | 94.28% | MATCH | MATCH |
| `r1_beetle` (em_hit) | 96.15% | MATCH | 96.15% | MATCH |
| `checkAction` (em_switch) | 75.83% | 78.15% | 93.39% | MATCH |
| `SetFreeWork` (esp14) | 93.65% | 87.10% | 93.65% | MATCH |
| `move` (obj05, with `ABSF`) | 99.88% | MATCH | 99.88% | MATCH |

So one text explains today's matches and all five: `asm("abs.s %0, %1" : "=&f"(x) : "f"(x) : "memory")`. 301 at `-O0` matches with each.
`Em10JumpCk` (`-O1`) came up later in another place: a match with this text, not tried with the two in the middle.
`LIMIT_ANGLE` with `"$f4"` alone, repeated on the same main: again nothing lost, 136 of 136 files the same.
