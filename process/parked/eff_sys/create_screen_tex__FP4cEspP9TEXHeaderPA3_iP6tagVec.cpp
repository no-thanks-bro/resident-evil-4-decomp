/* 100% with the helper as written here (try.py prints MATCH); not in the source, because the helper is not the allowed one.
   The five instructions and the step are those of `AddST`; only the operand for the register number is a parameter
   (`"r"(reg)`) and not `"r"(SCE_GS_ST)`, so that the 2 is loaded in front of the addresses of s and t. tools/check_rules.py fixes
   the text of `AddST`, and a change of it needs the yes of the user. Once it is there: put the helper into include/vu0packet.h,
   the functions into src/eff_sys.cpp (includes filter.h, ps2global.h, TexRender.h).
   With the allowed text: `AppendST` 93.04% (8 `addiu` more), `AddST(p, s, t)` with p in a variable 98.88% (only places on the stack). */
template <class T>
inline void AddSTReg(u128*& p, u64 reg, T s, T t)
{
    asm("lw $8, 0(%3)\n"
        "lw $9, 0(%4)\n"
        "sw $8, 0(%0)\n"
        "sw $9, 4(%0)\n"
        "sd %2, 8(%0)\n"
        "addiu %0, %0, 16"
        : "=&r"(p) : "0"(p), "r"(reg), "r"(&s), "r"(&t) : "$8", "$9", "memory");
}

inline void AppendSTReg(OTW* otw, f32 s, f32 t)
{
    u128* p = otw->vif1_ptr;
    AddSTReg<const f32&>(p, SCE_GS_ST, s, t);
    otw->vif1_ptr = p;
}

/* Writes the DMA tag and the GIF tag for everything behind them. */
static inline void EndTags(OTW* otw, u64* dma_tag, u64* gif_tag, u32 eop, u64 adr)
{
    u32 num = ((u32)otw->vif1_ptr - (u32)gif_tag) >> 4;
    AddQuad(gif_tag, SCE_GIF_SET_TAG(num - 1, eop, 0, 0, 0, 1), 0xE);
    AddTag(dma_tag, DMA_TAG(num, 1) | adr, VIF_FLUSHE, VIF_DIRECT(num));
}

/* Copies the screen into a buffer, and with tex its alpha over it, to be drawn as a texture; gives its TEX0. */
u64 create_screen_tex(cEsp* esp, TEXHeader* tex, int (*vtx)[4], tagVec* st)
{
    u16 tbp = 0xE00;
    u16 tbw = 8;
    u16 fbw = FILTER::mEnv.fbw;
    u16 tw = 9;
    u16 th = 9;
    u16 env_tw = FILTER::mEnv.tw;
    u16 env_th = FILTER::mEnv.th;
    u16 w = 512;
    u16 h = 448;
    u16 x = 0x700;
    u16 y = 0x720;
    u32 zbp = 0xE0;
    u32 zpsm = SCE_GS_PSMZ24;
    u16 psm = 0;
    u16 env_w = FILTER::mEnv.width;
    u16 env_h = FILTER::mEnv.height;
    u64* dma_tag = BeginTag(&esp->otw);
    u64* gif_tag = BeginTag(&esp->otw);

    if (esp->flag & 0x10000) {
        int no = -1;
        if (esp->core.field_0x00 & 8) {
            no = 0;
        } else if (esp->core.field_0x00 & 0x10) {
            no = 1;
        } else if (esp->core.field_0x00 & 0x20) {
            no = 2;
        } else if (esp->core.field_0x00 & 0x40) {
            no = 3;
        } else if (esp->core.field_0x00 & 0x80) {
            no = 4;
        }
        if (no >= 0) {
            TexRenderMng* rnd = GetTexRenderMgrAddr(no);
            if (rnd && rnd->tbp) {
                w = rnd->width;
                tbp = rnd->addr;
                h = rnd->height;
                tbw = w / 64;
                tw = Calc_twh(w);
                th = Calc_twh(h);
            }
        }
    }

    AppendQuad(&esp->otw, SCE_GS_SET_FRAME(FILTER::mEnv.fbp[2], fbw, 0, 0), SCE_GS_FRAME_1);
    AppendQuad(&esp->otw, SCE_GS_SET_ZBUF(zbp, zpsm, 1), SCE_GS_ZBUF_1);
    AppendQuad(&esp->otw, SCE_GS_SET_XYOFFSET(x << 4, y << 4), SCE_GS_XYOFFSET_1);
    AppendQuad(&esp->otw, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_1);
    AppendQuad(&esp->otw, SCE_GS_SET_PRIM(6, 0, 1, 0, 0, 0, 1, 0, 0), SCE_GS_PRIM);
    AppendQuad(&esp->otw, SCE_GS_SET_CLAMP(2, 2, 0, w - 1, 1, h - 1), SCE_GS_CLAMP_1);
    AppendQuad(&esp->otw, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_1);
    AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
    AppendQuad(&esp->otw, 0, SCE_GS_TEXFLUSH);
    AppendQuad(&esp->otw, SCE_GS_SET_TEX0(tbp, tbw, psm, tw, th, 0, 1, 0, 0, 0, 0, 1), SCE_GS_TEX0_1);
    AppendQuad(&esp->otw, SCE_GS_SET_TEXA(0, 0, 0x80), SCE_GS_TEXA);
    for (u32 i = 0; i < fbw; i++) {
        AppendQuad(&esp->otw, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, env_h - 1), SCE_GS_SCISSOR_1);
        AppendQuad(&esp->otw, SCE_GS_SET_UV(8, 8), SCE_GS_UV);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ(x << 4, y << 4, 0xFFFFFF), SCE_GS_XYZ3);
        AppendQuad(&esp->otw, SCE_GS_SET_UV((w << 4) + 9, (h << 4) + 9), SCE_GS_UV);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((x + env_w) << 4, (y + env_h) << 4, 0xFFFFFF), SCE_GS_XYZ2);
    }

    if (tex) {
        AppendQuad(&esp->otw, SCE_GS_SET_FRAME(FILTER::mEnv.fbp[2], fbw, psm, 0xFFFFFF), SCE_GS_FRAME_1);
        AppendQuad(&esp->otw, 0, SCE_GS_TEXFLUSH);
        AppendQuad(&esp->otw, SCE_GS_SET_CLAMP(2, 2, 0, env_w - 1, 1, env_h - 1), SCE_GS_CLAMP_1);
        AppendQuad(&esp->otw, SCE_GS_SET_PRIM(6, 0, 0, 0, 0, 0, 0, 0, 0), SCE_GS_PRIM);
        AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(0, 0, 0, 0, 0x3F800000), SCE_GS_RGBAQ);
        AppendQuad(&esp->otw, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_1);
        for (u32 i = 0; i < fbw; i++) {
            AppendQuad(&esp->otw, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, env_h - 1), SCE_GS_SCISSOR_1);
            AppendQuad(&esp->otw, SCE_GS_SET_XYZ(x << 4, y << 4, 0xFFFFFF), SCE_GS_XYZ3);
            AppendQuad(&esp->otw, SCE_GS_SET_XYZ((x + env_w) << 4, (y + env_h) << 4, 0xFFFFFF), SCE_GS_XYZ2);
        }
        /* the alpha of the texture is written as it is, not multiplied */
        tex->tex0 = (tex->tex0 & ~((u64)3 << 35)) | ((u64)1 << 35);
        AppendQuad(&esp->otw, tex->tex0, SCE_GS_TEX0_1);
        AppendQuad(&esp->otw, SCE_GS_SET_SCISSOR(0, env_w - 1, 0, env_h - 1), SCE_GS_SCISSOR_1);
        AppendQuad(&esp->otw, SCE_GS_SET_PRIM(4, 0, 1, 0, 0, 0, 0, 0, 0), SCE_GS_PRIM);
        if (esp->field_0x13 == 1) {
            AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, *(u32*)&st[0].w), SCE_GS_RGBAQ);
            if (tex->field_0x06 & 1) {
                AppendSTReg(&esp->otw, st[0].y, st[0].x);
            } else {
                AppendSTReg(&esp->otw, st[0].x, st[0].y);
            }
            AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)vtx[0][0], (u16)vtx[0][1], 0xFFFFFF), SCE_GS_XYZ3);
            AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, *(u32*)&st[1].w), SCE_GS_RGBAQ);
            if (tex->field_0x06 & 1) {
                AppendSTReg(&esp->otw, st[1].y, st[1].x);
            } else {
                AppendSTReg(&esp->otw, st[1].x, st[1].y);
            }
            AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)vtx[1][0], (u16)vtx[1][1], 0xFFFFFF), SCE_GS_XYZ3);
            AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, *(u32*)&st[3].w), SCE_GS_RGBAQ);
            if (tex->field_0x06 & 1) {
                AppendSTReg(&esp->otw, st[3].y, st[3].x);
            } else {
                AppendSTReg(&esp->otw, st[3].x, st[3].y);
            }
            AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)vtx[3][0], (u16)vtx[3][1], 0xFFFFFF), SCE_GS_XYZ2);
            AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, *(u32*)&st[2].w), SCE_GS_RGBAQ);
            if (tex->field_0x06 & 1) {
                AppendSTReg(&esp->otw, st[2].y, st[2].x);
            } else {
                AppendSTReg(&esp->otw, st[2].x, st[2].y);
            }
            AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)vtx[2][0], (u16)vtx[2][1], 0xFFFFFF), SCE_GS_XYZ2);
        } else {
            AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
            if (tex->field_0x06 & 1) {
                AppendSTReg(&esp->otw, st[0].y, st[0].x);
            } else {
                AppendSTReg(&esp->otw, st[0].x, st[0].y);
            }
            AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)vtx[0][0], (u16)vtx[0][1], 0xFFFFFF), SCE_GS_XYZ3);
            if (tex->field_0x06 & 1) {
                AppendSTReg(&esp->otw, st[1].y, st[1].x);
            } else {
                AppendSTReg(&esp->otw, st[1].x, st[1].y);
            }
            AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)vtx[1][0], (u16)vtx[1][1], 0xFFFFFF), SCE_GS_XYZ3);
            if (tex->field_0x06 & 1) {
                AppendSTReg(&esp->otw, st[3].y, st[3].x);
            } else {
                AppendSTReg(&esp->otw, st[3].x, st[3].y);
            }
            AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)vtx[3][0], (u16)vtx[3][1], 0xFFFFFF), SCE_GS_XYZ2);
            if (tex->field_0x06 & 1) {
                AppendSTReg(&esp->otw, st[2].y, st[2].x);
            } else {
                AppendSTReg(&esp->otw, st[2].x, st[2].y);
            }
            AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)vtx[2][0], (u16)vtx[2][1], 0xFFFFFF), SCE_GS_XYZ2);
        }
        tex->tex0 = tex->tex0 & ~((u64)3 << 35);
    }

    u64 adr = 0;
    EndTags(&esp->otw, dma_tag, gif_tag, 1, adr);

    u64 tex0 = SCE_GS_SET_TEX0(FILTER::mEnv.tbp[2], fbw, 0, env_tw, env_th, 1, 0, 0, 0, 0, 0, 1);
    PS2TEX::tex_current += 0x20;
    u64 offset = ps2gl.xyoffset;
    u32 nop = 0;
    AppendQuad(&esp->otw, DMA_CNT(6), nop, VIF_DIRECT(6));
    AppendQuad(&esp->otw, SCE_GIF_SET_TAG(5, 1, 0, 0, 0, 1), 0xE);
    AppendQuad(&esp->otw, 0, SCE_GS_TEXFLUSH);
    AppendQuad(&esp->otw, offset, SCE_GS_XYOFFSET_1);
    AppendQuad(&esp->otw, SCE_GS_SET_SCISSOR(0, 511, 0, 447), SCE_GS_SCISSOR_1);
    AppendQuad(&esp->otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
    AppendQuad(&esp->otw, SCE_GS_SET_CLAMP(0, 0, 0x3F0, 0, 0x3F0, 0), SCE_GS_CLAMP_1);
    return tex0;
}
