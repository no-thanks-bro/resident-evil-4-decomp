/* Esp16_Trans__FP4cEsp, main:0x28ff08, 1736 bytes. 98.85% [regs] with the right helper: only two stack places are exchanged (&esp->otw 0xD4,
   esp->mat 0xD8); 86.56% with the helpers of today: they keep the addresses of all four numbers in front of the loop, the game only those of s.
   Tried for the two places: 29 forms of the statements (none changes them); they are made by the compiler (gcse), so the count of instructions decides.
   The packet helpers it needs are the ones that work on the member itself. AppendST has to be
       inline void AppendST(OTW* otw, f32 s, f32 t) { asm(<the text of AddST, with otw->vif1_ptr in place of p>); }
   tools/check_rules.py allows the statement of AddST only with the operand name `p`; a reference `u128*& p = otw->vif1_ptr`, a nested call
   or a copy in a variable give other code (60 to 87%). */
/* more includes: "camera.h" "global.h" "vu0packet.h" */
/* Draws the string as a strip that is turned to the camera; it grows by a point in each frame. */
void Esp16_Trans(cEsp* esp)
{
    ESP16_WORK* wk = &((cEsp16*)esp)->work;
    _GXColor color;
    int scr[2][4];
    Vec cam, poly[2], dir, to_cam;
    cAnm* anm;
    u32 num = esp->time < wk->num ? esp->time + 1 : wk->num;

    if (!EspGetAnmAddr(esp->tex_id, &anm)) {
        return;
    }
    if (!esp->ColorSet(color)) {
        return;
    }
    CameraCurrentProjection();
    if (esp->parts_no >= 0xF8 && esp->parts_no <= 0xFD) {
        return;
    }

    Vec* next = NULL;
    RotMatrix(esp->mat, esp->ang);
    PSMTXConcat(pG->camera.view, esp->mat, esp->mat);
    cam = pG->camera.pos;
    Vec side = { 0.0f, 0.0f, 0.0f };
    Vec cross;

    float t, step;
    if (esp->flag & 4) {
        t = 1.0f;
        step = -1.0f / wk->num;
    } else {
        t = 0.0f;
        step = 1.0f / wk->num;
    }
    float s0, s1;
    if (esp->flag & 2) {
        s0 = 1.0f;
        s1 = 0.0f;
    } else {
        s0 = 0.0f;
        s1 = 1.0f;
    }

    EspTexSet(esp->tex_id, esp->anm_no, esp);
    u64 adr = 0;
    esp->otw.Open();
    u32 nop = 0;
    AppendQuad(&esp->otw, DMA_TAG(num * 4 + 6, 1) | adr, nop, VIF_DIRECT(num * 4 + 6));
    AppendGifTag(&esp->otw, num * 4 + 5, 1, 0xE);
    AppendQuad(&esp->otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
    u64 rgbaq = SCE_GS_RGBAQ;
    AppendQuad(&esp->otw, GetBlendMode(esp->blend), SCE_GS_ALPHA_1);
    AppendQuad(&esp->otw, SCE_GS_SET_PRIM(4, 1, 1, 0, 1, 0, 0, 0, 0), SCE_GS_PRIM);
    AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(color.r, color.g, color.b, color.a, 0x3F800000), rgbaq);
    AppendQuad(&esp->otw, SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000), SCE_GS_FRAME_1);

    Vec* p = Esp3f_GetVecPtr(wk->pos_buf, 0);
    for (u32 i = 0; i < num; i++) {
        if (i != num - 1) {
            next = Esp3f_GetVecPtr(wk->pos_buf, i + 1);
            PSVECSubtract(next, p, &dir);
        }
        PSVECSubtract(p, &cam, &to_cam);
        PSVECCrossProduct(&dir, &to_cam, &cross);
        if (cross.x != 0.0f || cross.y != 0.0f || cross.z != 0.0f) {
            VECNormalize(&cross, &side);
        }
        float rate = (float)i / (num - 1);
        float size = (rate * esp->height + (1.0f - rate) * esp->width) * esp->scale;
        PSVECScale(&side, &poly[0], size);
        PSVECScale(&side, &poly[1], -size);
        PSVECAdd(&poly[0], p, &poly[0]);
        PSVECAdd(&poly[1], p, &poly[1]);
        poly[0].w = poly[1].w = 1.0f;
        if (!EspCalcVertex2D(scr, poly, &esp->mat, 2)) {
            return;
        }
        AppendST(&esp->otw, s0, t);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[0][0], (u16)scr[0][1], scr[0][2]), SCE_GS_XYZ2);
        t += step;
        AppendST(&esp->otw, s1, t);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[1][0], (u16)scr[1][1], scr[1][2]), SCE_GS_XYZ2);
        p = next;
    }
    esp->otw.Close();
}
