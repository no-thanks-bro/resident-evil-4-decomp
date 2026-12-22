# F9: the vector-unit code

969 distinct functions (860,700 bytes, 18% of the game) hold vector-unit instructions. **929 of them (832,048 bytes, 96.7%) hold nothing but
the 11 functions below**; of 15,954 vector instructions these explain 94%. 10 functions are as a whole vector code (list, 12 with
`PSMTXCopy` and `PSMTXTranspose`, which use 128-bit instructions only; `PSMTX44MultVec` is a copy of `PSMTXMultVec`). 30 functions
(27,720 bytes, all in main) have blocks of their own besides ordinary code.

| function | places | functions | units of main | modules | operands |
| --- | --- | --- | --- | --- | --- |
| `PSVECAdd(const Vec*, const Vec*, Vec*)` | 948 | 462 | 97 | 66 | m, m, =m |
| `PSVECScale(const Vec*, Vec*, float)` | 745 | 342 | 87 | 48 | m, =m, r |
| `PSVECSubtract(const Vec*, const Vec*, Vec*)` | 680 | 346 | 83 | 61 | m, m, =m |
| `TransMatrix(Mtx, const Vec&)` | 442 | 346 | 65 | 40 | r, r, memory |
| `PSVECCrossProduct(const Vec*, const Vec*, Vec*)` | 123 | 71 | 34 | 4 | m, m, =m |
| `PSVECDotProduct(const Vec*, const Vec*)` | 111 | 59 | 26 | 6 | m, m, =r |
| `PSVECMag(const Vec*)` | 98 | 66 | 35 | 9 | m, =r |
| `PSMTXIdentity(Mtx)` | 84 | 67 | 25 | 14 | r, memory |
| `PSVECDistance(const Vec*, const Vec*)` | 27 | 17 | 7 | 5 | m, m, =r |
| `PSVECSquareDistance(const Vec*, const Vec*)` | 24 | 16 | 5 | 7 | m, m, =r |
| `PSVECSquareMag(const Vec*)` | 7 | 3 | 2 | 0 | m, =r |

Names: `PSVECAdd`, `Subtract`, `Scale`, `Mag`, `PSMTXIdentity`, `TransMatrix` are functions of their own in the modules built with -O0 (all six
match there). The other five are named after the public GameCube library, whose set of vector functions this completes: a guess, but the plain one.

`PutQuad` (`vu0packet.h`, name ours): about 1,260 quadwords in 98 functions, 124 KB, all in main (ps2trans, filter*, esp*, id_*, light, mes ...).

Proof: `process/compiler_samples/O{0,1,2}/vu0*.cpp`, 41 functions, 40 match (6 at -O0, 10 of 11 at -O1, 24 at -O2) in 13 units of main and 5 modules, 23 of them
ordinary C++ functions, the others the helpers themselves and whole blocks. `InsEND` has every block right and one constant in another place. `asm volatile` does not match (6 of 10 at -O2 break).

## Left: blocks of their own

| unit | functions | what |
| --- | --- | --- |
| esp_sub | EspCalcVertex2D / 3D / Scissor, EspCalcViewPos, EspGetScissorPos, EspTransFan, 0x1F36E0, 0x1F4CD0, 0x1F45D8, cEsp::CommonMove | matrix kept in vf21-vf24 (second one vf25-vf28) over a loop: one function loads it, one transforms, divides by w, `vftoi4`. `EspCalcViewPos` matches in this form (O2/vu0whole.cpp) |
| id_sys | IdShimmerTrans | the same with vf26-vf29 |
| ps2trans | InsertPacket, InsertPacketSS, 0x25CD28 (same block); InsertPacketSCR, 0x25D770 (`vcallms`); MakeWeightPalette | matrix products, clipping microprogram |
| model | partsWorldCalc, matBlend, updateOldPos | bone matrices in vf1-vf21, with the sine and cosine blocks of ps2mtx; the copy of two vectors |
| ps2mtx | Vu0Sinf, Vu0Cosf, Vu0Tanf, Vu0Atan2f, C_MTXLookAt | series; the block of Vu0Cosf is right with `"f"` operands and `$8` |
| math | RotMatrix, low_RotMatrix | one `sqc2 vf0`: last row 0 0 0 1 |
| path, motion, ps2_dma | 0x240098, MotionMove, PS2DMA::SyncPath | weighted sum of two matrices, sum of three vectors, `cfc2 vi29` |
