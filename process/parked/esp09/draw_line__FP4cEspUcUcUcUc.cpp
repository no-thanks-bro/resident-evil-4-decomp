/* draw_line__FP4cEspUcUcUcUc, main:0x28aff0, 824 bytes. 99.51%, class [referent]: every byte is the same, only the compare
   tool does not know the target of one field. The loop ends in `bnez` back to 0x28b210 with `lui $a3, %hi(pG)` in its delay slot
   (+0x2F8); the `lw` that uses it is the first of the body, where tools/image.py takes the `lui` in front of the loop, so the
   second one stays a plain number for it. Nothing to change in the source.
   tools/image.py knows this case since then (main:0x28B2E8 -> pG). Next: put the function into src/esp09.cpp as
   `static` in place of its INCLUDE_ASM and run try.py; not compared again so far. */
/* Places in the world: the same. */
static void draw_line(cEsp* esp, u8 r, u8 g, u8 b, u8 a)
{
    ESP09_WORK* wk = &((cEsp09*)esp)->work;
    Vec v;
    int scr[1][4];
    s8 last = wk->num - 1;
    int num = wk->num * 2;
    u8 step = (u8)(esp->a / last) >> 1;
    int no = wk->no;
    int i;
    u64 adr = 0;

    CameraCurrentProjection();
    esp->otw.Open();
    u32 nop = 0;
    AppendQuad(&esp->otw, DMA_CNT(0), nop, VIF_FLUSH);
    AppendQuad(&esp->otw, DMA_TAG(num + 5, 1) | adr, nop, VIF_DIRECT(num + 5));
    AppendGifTag(&esp->otw, num + 4, 1, 0xE);
    AppendQuad(&esp->otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
    AppendQuad(&esp->otw, GetBlendMode(esp->blend), SCE_GS_ALPHA_1);
    AppendQuad(&esp->otw, SCE_GS_SET_PRIM(2, 1, 0, 0, 1, 0, 0, 0, 0), SCE_GS_PRIM);
    AppendQuad(&esp->otw, SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000), SCE_GS_FRAME_1);
    for (i = 0; i < wk->num; i++) {
        v = wk->trace[no];
        v.w = 1.0f;
        if (!EspCalcVertex2D(scr, &v, &pG->camera.view, 1)) {
            return;
        }
        AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(r, g, b, a, 0x3F800000), SCE_GS_RGBAQ);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[0][0], (u16)scr[0][1], scr[0][2]), SCE_GS_XYZ2);
        a -= step;
        no--;
        if (no < 0) {
            no = last;
        }
    }
    esp->otw.Close();
}
