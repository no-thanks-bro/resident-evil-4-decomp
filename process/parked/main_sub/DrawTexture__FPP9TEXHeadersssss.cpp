/* Third attempt (2026-12-23), no gain, but the numbers of the allocation (-O2, lreg: uses / length; priority = floor(log2(uses)) * uses / length):
   ours: y0 3/55 (54.5), 0xE 4/164 (48.8), x0 3/89 (33.7), 0 4/238 (33.6), 2 7/426 (32.9), y1 27.3, x1 24.0, nop 22.4, z 22.2, 1 3/256 (11.7).
   The game's registers follow when 0 comes before y0 and 1 comes between y0 and x0, all others as they are: that is at least 7 uses for the 0
   and 5 or 6 for the 1, with the same instructions. A shorter life does not do it. So look for uses that are counted and joined later (combine).
   The numbers 2 and 1 come from the arguments of the first AppendGifTag(&otw, 2, 1, 0xE), as u32: with u64 or int arguments, or the macro
   itself, they are loaded in the two branches (80%), but then y0 x0 y1 x1 z have the game's registers.
   Tried: 81 pairs of 9 forms of the tag (first one, those of the branches), 14 ways to put the tag together, 9 of the quadword helper
   (references, u32, u8, a struct), AppendST with its operands in another order. */
/* Tried without effect: 240 random combinations (AppendQuad, WriteQuad or PutQuad for each quadword, prim and rgbaq at four
 * places, a variable for the depth, for s0 and s1, nop for 0): 423 instructions, the game has 421. */
/* DrawTexture, src/main_sub.cpp. Not a match yet: 91.49%, 423 instructions, the original 421. Needs libgraph.h, vu0packet.h.
   Left: only registers. The original has 0 in $t3, y0 in $t7, 2 in $t8, 1 in $t9, x0 in $s0; ours has y0 in $t3, x0 in $t7,
   0 in $t8, 2 in $t9 and 1 in $s6, which costs the one register more and the larger frame. All instructions and their order are right.
   Global allocation of ours (-O2, -dg and -dl): order 212 (y0: 3 uses, life 55), 14 (4, 164), x0 (3, 89), 0 (4, 238), 2 (7, 426),
   y1 (3, 110), x1 (3, 125), nop (3, 134), z, 1 (3, 256). The original must take 0 before y0, and 1 before x0:
   more uses of the constants 0 and 1, or a shorter life. That is the thing to look for.
   Tried without effect: order of x0, y0, x1, y1; variables for the registers PRIM, RGBAQ, FRAME; `nop` in place of 0; the two
   branches as inline functions; an inline function for one corner (ST and XYZ together). Worse: u16, u32, u64, s16 corners; corners earlier. */
void DrawTexture(TEXHeader** header, short x, short y, short z, short w, short h)
{
    OTW otw;

    otw.Open();
    PS2TEX::BuildTex(*header, &otw, 1);
    u32 nop = 0;
    AppendQuad(&otw, ((u64)(PS2VIF1::gs_setting & 0x0FFFFFFF) << 32) | 0x50000000, 0);
    AppendQuad(&otw, DMA_CNT(3), nop, VIF_DIRECT(3));
    AppendGifTag(&otw, 2, 1, 0xE);
    AppendQuad(&otw, SCE_GS_SET_ZBUF(0xE0, 0x31, 0), 0x4E);
    AppendQuad(&otw, (*header)->tex0, 6);
    int sx = x + 0x700;
    int x0 = sx << 4;
    int y0 = (int)((y - 0xE0) * 16.0f * (4.0f / 3.0f)) + 0x8000;
    int x1 = (sx + w) << 4;
    int y1 = (int)((y - 0xE0 + h) * 16.0f * (4.0f / 3.0f)) + 0x8000;
    if ((*header)->field_0x06 & 1) {
        AppendQuad(&otw, DMA_CNT(14), nop, VIF_DIRECT(14));
        AppendGifTag(&otw, 13, 1, 0xE);
        AppendQuad(&otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
        AppendQuad(&otw, SCE_GS_SET_ALPHA(0, 1, 2, 1, 0x80), SCE_GS_ALPHA_1);
        AppendQuad(&otw, SCE_GS_SET_PRIM(5, 0, 1, 0, 1, 0, 0, 0, 0), SCE_GS_PRIM);
        AppendQuad(&otw, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
        AppendQuad(&otw, SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000), SCE_GS_FRAME_1);
        AppendST(&otw, 0.0f, 0.0f);
        AppendQuad(&otw, SCE_GS_SET_XYZ(x0, y0, 0xFFFFFF - z), SCE_GS_XYZ3);
        AppendST(&otw, 0.0f, 1.0f);
        AppendQuad(&otw, SCE_GS_SET_XYZ(x1, y0, 0xFFFFFF - z), SCE_GS_XYZ3);
        AppendST(&otw, 1.0f, 1.0f);
        AppendQuad(&otw, SCE_GS_SET_XYZ(x1, y1, 0xFFFFFF - z), SCE_GS_XYZ2);
        AppendST(&otw, 1.0f, 0.0f);
        AppendQuad(&otw, SCE_GS_SET_XYZ(x0, y1, 0xFFFFFF - z), SCE_GS_XYZ2);
    } else {
        AppendQuad(&otw, DMA_CNT(10), nop, VIF_DIRECT(10));
        AppendGifTag(&otw, 9, 1, 0xE);
        AppendQuad(&otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
        AppendQuad(&otw, SCE_GS_SET_ALPHA(0, 1, 2, 1, 0x80), SCE_GS_ALPHA_1);
        AppendQuad(&otw, SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 0, 0, 0), SCE_GS_PRIM);
        AppendQuad(&otw, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
        AppendQuad(&otw, SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000), SCE_GS_FRAME_1);
        AppendST(&otw, 0.0f, 0.0f);
        AppendQuad(&otw, SCE_GS_SET_XYZ(x0, y0, 0xFFFFFF - z), SCE_GS_XYZ3);
        AppendST(&otw, 1.0f, 1.0f);
        AppendQuad(&otw, SCE_GS_SET_XYZ(x1, y1, 0xFFFFFF - z), SCE_GS_XYZ2);
    }
    otw.Close();
}
