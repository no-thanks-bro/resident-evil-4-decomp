/* drawFrame__FPv, 0x2564a8 (static, no name in the game; the name is ours). About 75% of the rows, [code].
   It cannot match before a second kind of AddQuad() is allowed: `sd lo, 0(p); sw z, 8(p); sw w, 12(p); addiu p, p, 16`, the DMA tag
   with its two VIF codes at the end of the function (here written with PutQuad()). 17 functions of main have it, nearly all together with
   AddQuad(): func_00282C78 (cloth), create_screen_tex, create_screen_tex_sci (eff_sys), Esp03_Trans, Esp04_Trans, EspTransMesh,
   0x20a000 (fade), dma_end__6FILTERP3OTW, 0x2206d8 (id_tex), 0x221808 0x221bc8 0x222230 0x222598 0x222958 (light), otw_copy_buffer,
   otw_draw_env (ps2_dealtim2), this one.
   What the asm still tells: the first two quadwords are one local pointer moved on twice, stored once; in TEX0 the numbers 9 (width, height)
   are variables, not constants (they are not folded, and the 9 is used again as the number of CLAMP_2); CLAMP is Sony's macro; the loop
   and the end are inline functions with an OTW* (sp+0x10 is copied to t1 and s0) and u16 / int parameters: half = u16, 672 = int. */
/* Draws the picture of a movie: loads it as a texture and draws it in stripes of 32 pixels. */
void drawFrame(void* p)
{
    MwsfdFrmObj* frame = &((cSofdec*)p)->wk.frame;

    if (frame->bufadr != NULL) {
        u16 w = frame->width;
        u16 h = frame->height;
        u32 image = (u32)frame->bufadr;
        OTW otw;
        u128* dma;
        u128* tag;
        u16 half;
        int x;
        u32 num;
        int i;

        otw.Open();
        for (i = 0; i < w >> 4; i++) {
            otw.InsIMG(image + i * 16 * h * 4, 0x1C00, w >> 6, 0, i * 16, 0, 16, h);
        }
        OTW* o = &otw;
        dma = o->vif1_ptr;
        o->vif1_ptr++;
        tag = o->vif1_ptr;
        o->vif1_ptr++;
        PutQuad(o->vif1_ptr, 0, 0x3F);
        PutQuad(o->vif1_ptr, 0x60, 0x15);
        PutQuad(o->vif1_ptr, 0x1C00 | (u64)(w >> 6) << 14 | 0x24000000 | (u64)9 << 30 | ((u64)1 << 61 | (u64)3 << 34), 7);
        PutQuad(o->vif1_ptr, (u64)(w - 1) << 14 | ((u64)(h - 1) << 34 | 0xA), 9);
        PutQuad(o->vif1_ptr, 0x31001, 0x48);
        PutQuad(o->vif1_ptr, 0x316, 0);
        PutQuad(o->vif1_ptr, 0x3F80000080808080, 1);
        half = w >> 1;
        for (x = (0x100 - half) & ~0x1F; x < ((half + 0x11F) & ~0x1F); x += 32) {
            int total = 672;

            PutQuad(o->vif1_ptr, x | (u64)(x + 31) << 16 | (u64)447 << 48, 0x41);
            PutQuad(o->vif1_ptr, 0x80008, 3);
            PutQuad(o->vif1_ptr, (u64)(0x800 - half) << 4 | (u64)(0x800 - h * 448 / total) << 20 | (u64)0xFFFFFF << 32, 4);
            PutQuad(o->vif1_ptr, (w * 16 + 8) | (u64)(h * 16 + 8) << 16, 3);
            PutQuad(o->vif1_ptr, (u64)(half + 0x800) << 4 | (u64)(h * 448 / total + 0x800) << 20 | (u64)0xFFFFFF << 32, 4);
        }
        PutQuad(o->vif1_ptr, (u64)511 << 16 | (u64)447 << 48, 0x41);
        num = ((u32)o->vif1_ptr - (u32)tag) / 16 - 1;
        PutQuad(dma, (u64)(num + 1) | 0x10000000, 0, (num + 1) | 0x50000000);
        u64* t = (u64*)tag;
        AddQuad(t, num | 0x1000000000008000, 0xE);
        otw.Close();
    }
}

