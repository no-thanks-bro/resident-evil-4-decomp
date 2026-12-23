/* create_screen_tex__FP3OTWP9TEXHeaderPA3_iP6tagVec, 0x2206d8. As it stands here 97.28%, [regs]: only a2 / a3 changed at 19 places
   (the 2 of the texture coordinates against the register number of XYZ).
   MATCH (try.py, 698 of 698) when `AppendST` takes the register number as a parameter: `AppendST(OTW* otw, f32 s, f32 t, u64 reg)`,
   `"r"(reg)` for `"r"(SCE_GS_ST)`, all else the same, and `AppendST(otw, y, x, SCE_GS_ST)` here. That change of the helper waits for
   the yes of the user (the same one as in process/parked/eff_sys/). Then: put this text in the place of the INCLUDE_ASM in src/id_tex.cpp.
   Tried with the allowed text, no difference: `AddST<f32>` / `const f32&` on the member or a variable, the 2 in a variable before the `if`
   or in each arm, XYZ as an inline function. */
/* Writes the GIF tag for everything behind it; gives the size with the tag. */
static inline u32 EndGif(OTW* otw, u64* gif_tag, u32 eop)
{
    u32 num = ((u32)otw->vif1_ptr - (u32)gif_tag) >> 4;
    num--;
    u32 pre = 0;
    u32 prim = 0;
    AddQuad(gif_tag, SCE_GIF_SET_TAG(num, eop, pre, prim, 0, 1), 0xE);
    return num + 1;
}

/* Copies the screen into a buffer, and with tex its alpha over it, to be drawn as a texture; gives its TEX0. */
static u64 create_screen_tex(OTW* otw, TEXHeader* tex, int (*vtx)[4], tagVec* st)
{
    u16 x = 0x700;
    u16 y = 0x720;
    u16 tbp = 0xE00;
    u16 tbw = 8;
    u16 fbw = FILTER::mEnv.fbw;
    u16 tw = 9;
    u16 th = 9;
    u16 env_tw = FILTER::mEnv.tw;
    u16 env_th = FILTER::mEnv.th;
    u16 w = 512;
    u16 h = 448;
    u32 zbp = 0xE0;
    u32 zpsm = SCE_GS_PSMZ24;
    u16 psm = 0;
    u16 env_w = FILTER::mEnv.width;
    u16 env_h = FILTER::mEnv.height;
    u64* dma_tag;
    u64* gif_tag;
    BeginTag(otw, dma_tag);
    BeginTag(otw, gif_tag);

    AppendQuad(otw, SCE_GS_SET_FRAME(FILTER::mEnv.fbp[2], fbw, psm, 0), SCE_GS_FRAME_1);
    AppendQuad(otw, SCE_GS_SET_ZBUF(zbp, zpsm, 1), SCE_GS_ZBUF_1);
    AppendQuad(otw, SCE_GS_SET_XYOFFSET(x << 4, y << 4), SCE_GS_XYOFFSET_1);
    AppendQuad(otw, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_1);
    AppendQuad(otw, SCE_GS_SET_PRIM(6, 0, 1, 0, 0, 0, 1, 0, 0), SCE_GS_PRIM);
    AppendQuad(otw, SCE_GS_SET_CLAMP(2, 2, 0, w - 1, 1, h - 1), SCE_GS_CLAMP_1);
    AppendQuad(otw, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_1);
    AppendQuad(otw, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
    AppendQuad(otw, 0, SCE_GS_TEXFLUSH);
    AppendQuad(otw, SCE_GS_SET_TEX0(tbp, tbw, psm, tw, th, 0, 1, 0, 0, 0, 0, 1), SCE_GS_TEX0_1);
    AppendQuad(otw, SCE_GS_SET_TEXA(0, 0, 0x80), SCE_GS_TEXA);
    for (u32 i = 0; i < fbw; i++) {
        AppendQuad(otw, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, env_h - 1), SCE_GS_SCISSOR_1);
        AppendQuad(otw, SCE_GS_SET_UV(8, 8), SCE_GS_UV);
        AppendQuad(otw, SCE_GS_SET_XYZ(x << 4, y << 4, 0xFFFFFF), SCE_GS_XYZ3);
        AppendQuad(otw, SCE_GS_SET_UV((w << 4) + 9, (h << 4) + 9), SCE_GS_UV);
        AppendQuad(otw, SCE_GS_SET_XYZ((x + env_w) << 4, (y + env_h) << 4, 0xFFFFFF), SCE_GS_XYZ2);
    }

    if (tex) {
        AppendQuad(otw, SCE_GS_SET_FRAME(FILTER::mEnv.fbp[2], fbw, psm, 0xFFFFFF), SCE_GS_FRAME_1);
        AppendQuad(otw, 0, SCE_GS_TEXFLUSH);
        AppendQuad(otw, SCE_GS_SET_CLAMP(2, 2, 0, env_w - 1, 1, env_h - 1), SCE_GS_CLAMP_1);
        AppendQuad(otw, SCE_GS_SET_PRIM(6, 0, 0, 0, 0, 0, 0, 0, 0), SCE_GS_PRIM);
        AppendQuad(otw, SCE_GS_SET_RGBAQ(0, 0, 0, 0, 0x3F800000), SCE_GS_RGBAQ);
        AppendQuad(otw, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_1);
        for (u32 i = 0; i < fbw; i++) {
            AppendQuad(otw, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, env_h - 1), SCE_GS_SCISSOR_1);
            AppendQuad(otw, SCE_GS_SET_XYZ(x << 4, y << 4, 0xFFFFFF), SCE_GS_XYZ3);
            AppendQuad(otw, SCE_GS_SET_XYZ((x + env_w) << 4, (y + env_h) << 4, 0xFFFFFF), SCE_GS_XYZ2);
        }
        /* the alpha of the texture is written as it is, not multiplied */
        tex->tex0 = (tex->tex0 & ~((u64)3 << 35)) | ((u64)1 << 35);
        AppendQuad(otw, tex->tex0, SCE_GS_TEX0_1);
        AppendQuad(otw, SCE_GS_SET_SCISSOR(0, env_w - 1, 0, env_h - 1), SCE_GS_SCISSOR_1);
        AppendQuad(otw, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
        AppendQuad(otw, SCE_GS_SET_PRIM(4, 0, 1, 0, 0, 0, 0, 0, 0), SCE_GS_PRIM);
        if (tex->field_0x06 & 1) {
            AppendST(otw, st[0].y, st[0].x);
            AppendQuad(otw, SCE_GS_SET_XYZ((u16)vtx[0][0], (u16)vtx[0][1], 0xFFFFFF), SCE_GS_XYZ3);
            AppendST(otw, st[1].y, st[1].x);
            AppendQuad(otw, SCE_GS_SET_XYZ((u16)vtx[1][0], (u16)vtx[1][1], 0xFFFFFF), SCE_GS_XYZ3);
            AppendST(otw, st[3].y, st[3].x);
            AppendQuad(otw, SCE_GS_SET_XYZ((u16)vtx[3][0], (u16)vtx[3][1], 0xFFFFFF), SCE_GS_XYZ2);
            AppendST(otw, st[2].y, st[2].x);
            AppendQuad(otw, SCE_GS_SET_XYZ((u16)vtx[2][0], (u16)vtx[2][1], 0xFFFFFF), SCE_GS_XYZ2);
        } else {
            AppendST(otw, st[0].x, st[0].y);
            AppendQuad(otw, SCE_GS_SET_XYZ((u16)vtx[0][0], (u16)vtx[0][1], 0xFFFFFF), SCE_GS_XYZ3);
            AppendST(otw, st[1].x, st[1].y);
            AppendQuad(otw, SCE_GS_SET_XYZ((u16)vtx[1][0], (u16)vtx[1][1], 0xFFFFFF), SCE_GS_XYZ3);
            AppendST(otw, st[3].x, st[3].y);
            AppendQuad(otw, SCE_GS_SET_XYZ((u16)vtx[3][0], (u16)vtx[3][1], 0xFFFFFF), SCE_GS_XYZ2);
            AppendST(otw, st[2].x, st[2].y);
            AppendQuad(otw, SCE_GS_SET_XYZ((u16)vtx[2][0], (u16)vtx[2][1], 0xFFFFFF), SCE_GS_XYZ2);
        }
        tex->tex0 = tex->tex0 & ~((u64)3 << 35);
    }

    u32 num = EndGif(otw, gif_tag, 1);
    AddTag(dma_tag, DMA_TAG(num, 1), VIF_FLUSHE, VIF_DIRECT(num));

    u64 tex0 = SCE_GS_SET_TEX0(FILTER::mEnv.tbp[2], fbw, 0, env_tw, env_th, 1, 0, 0, 0, 0, 0, 1);
    PS2TEX::tex_current += 0x20;
    u64 offset = ps2gl.xyoffset;
    u32 nop = 0;
    AppendQuad(otw, DMA_CNT(5), nop, VIF_DIRECT(5));
    AppendQuad(otw, SCE_GIF_SET_TAG(4, 1, 0, 0, 0, 1), 0xE);
    AppendQuad(otw, 0, SCE_GS_TEXFLUSH);
    AppendQuad(otw, offset, SCE_GS_XYOFFSET_1);
    AppendQuad(otw, SCE_GS_SET_SCISSOR(0, 511, 0, 447), SCE_GS_SCISSOR_1);
    AppendQuad(otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
    return tex0;
}

