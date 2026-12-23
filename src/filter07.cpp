/* The heat sight: the brightness of the picture turned into colours. */
#include "filter07.h"
#include "est.h"
#include "global.h"
#include "libdma.h"
#include "libgraph.h"
#include "main.h"
#include "main_sub.h"
#include "ps2_dealtim2.h"
#include "ps2gx.h"
#include "ps2otw.h"
#include "vu0packet.h"

struct FILTER07::FIL07FREE {
    int noise; /* 0x00: the effect over the picture is there */
};

void FILTER07::Init()
{
    FIL07FREE* free = (FIL07FREE*)work;

    free->noise = 0;
}

void FILTER07::Trans()
{
    FIL07FREE* free = (FIL07FREE*)work;

    if (!STA_CK(STATUS_FLAG_25)) {
        if (free->noise == 1) {
            free->noise = 0;
            EffectEspDelete(0, 11, NULL, NULL);
            EffectEspgenDelete(0, 11, NULL);
            EffectEfmDelete(0, 11, NULL);
        }
        return;
    }

    if (free->noise == 0) {
        free->noise = 1;
        EstSet(NULL, -1, NULL, NULL, 0, 30, 0, 11, NULL, NULL);
    }
    if (Render_checkBlurPermission()) {
        OTW otw;
        otw.Append((void*)0xCDCDCDCD, Render, OT_TYPE_0C, 7);
    }
}

/* The picture of the heat sight: blurred, its brightness turned into a colour of a table. */
void FILTER07::Draw()
{
    float move = !STA_CK(STATUS_FLAG_55) ? 0.02f : 1.0f / 256.0f;

    OTW otw;
    otw.Open();
    dma_str(&otw);
    gif_str(&otw, 1, 0xE);
    filter07_init(&otw);
    filter07_copy_down_size(&otw, BUFF_SCREEN, (u32)Screen.w, (u32)Screen.h, BUFF_2, (u32)Screen.w / 2, (u32)Screen.h / 2);
    filter07_copy_down_size(&otw, BUFF_2, (u32)Screen.w / 2, (u32)Screen.h / 2, BUFF_3, (u32)Screen.w / 4, (u32)Screen.h / 4);
    filter07_blend(&otw, -move);
    filter07_copy_down_size(&otw, BUFF_2, (u32)Screen.w / 2, (u32)Screen.h / 2, BUFF_3, (u32)Screen.w / 4, (u32)Screen.h / 4);
    filter07_blend(&otw, move);
    filter07_ga_convert(&otw);
    gif_end(&otw);
    dma_end(&otw);
    filter07_trans_clut(&otw);
    dma_str(&otw);
    gif_str(&otw, 1, 0xE);
    filter07_8H(&otw);
    gif_end(&otw);
    dma_end(&otw);
    end_fil(&otw);
    otw.Close();
}

void FILTER07::Render(void*)
{
    _GXColor color = { 0, 0, 0, 0 };

    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, ZNEAR, ZFAR, color);
    g_filter.get(FILTER_NO_07)->Draw();
}

void FILTER07::filter07_init(OTW* otw)
{
    PutQuad(otw->vif1_ptr, SCE_GS_SET_ZBUF(0xE0, 0x31, 1), SCE_GS_ZBUF_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_2);
}

void FILTER07::filter07_copy_down_size(OTW* otw, BUFFTYPE src, u32 src_w, u32 src_h, BUFFTYPE dst, u32 dst_w, u32 dst_h)
{
    u16 tw = Calc_twh(src_w);
    u16 th = Calc_twh(src_h);
    u16 tbw = src_w / 64;
    u16 tbp;
    switch (src) {
    case BUFF_2:
    case BUFF_3:
        tbp = mEnv.tbp[src];
        break;
    case BUFF_SCREEN:
        tbp = 0xE00;
        break;
    default:
        tbp = mEnv.tbp[2];
        break;
    }
    u16 fbw = dst_w / 64;
    u16 fbp = mEnv.fbp[dst];
    u16 x = 0x800 - dst_w / 2;
    u16 y = 0x800 - dst_h / 2;

    PutQuad(otw->vif1_ptr, SCE_GS_SET_FRAME(fbp, fbw, 0, 0), SCE_GS_FRAME_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_XYOFFSET(x << 4, y << 4), SCE_GS_XYOFFSET_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_PRIM(6, 0, 1, 0, 0, 0, 1, 1, 0), SCE_GS_PRIM);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_CLAMP(2, 2, 0, src_w - 1, 0, src_h - 1), SCE_GS_CLAMP_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
    PutQuad(otw->vif1_ptr, 0, SCE_GS_TEXFLUSH);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX0(tbp, tbw, 0, tw, th, 1, 1, 0, 0, 0, 0, 1), SCE_GS_TEX0_2);
    u32 num = dst_w / 16;
    for (u32 i = 0; i < num; i++) {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_SCISSOR(i * 16, i * 16 + 15, 0, dst_h - 1), SCE_GS_SCISSOR_2);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_UV(0, 0), SCE_GS_UV);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ(x << 4, y << 4, 0xFFFFFF), SCE_GS_XYZ3);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_UV(src_w << 4, src_h << 4), SCE_GS_UV);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x + dst_w) << 4, (y + dst_h) << 4, 0xFFFFFF), SCE_GS_XYZ2);
    }
}

/* Puts the small picture over the larger one, moved by dx. */
void FILTER07::filter07_blend(OTW* otw, float dx)
{
    u16 tw = Calc_twh((u32)Screen.w / 4);
    u16 th = Calc_twh((u32)Screen.h / 4);
    u16 tbw = (u32)Screen.w / 4 / 64;
    u16 tbp = mEnv.tbp[3];
    u16 fbw = (u32)Screen.w / 2 / 64;
    u16 fbp = mEnv.fbp[2];
    u16 x = 0x800 - (u32)Screen.w / 4;
    u16 y = 0x800 - (u32)Screen.h / 4;

    PutQuad(otw->vif1_ptr, SCE_GS_SET_FRAME(fbp, fbw, 0, 0), SCE_GS_FRAME_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_XYOFFSET(x << 4, y << 4), SCE_GS_XYOFFSET_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 0, 1, 0), SCE_GS_PRIM);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_CLAMP(2, 2, 0, (u32)Screen.w / 4 - 1, 0, (u32)Screen.h / 4 - 1), SCE_GS_CLAMP_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
    PutQuad(otw->vif1_ptr, 0, SCE_GS_TEXFLUSH);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX0(tbp, tbw, 0, tw, th, 1, 1, 0, 0, 0, 0, 1), SCE_GS_TEX0_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_ALPHA(0, 1, 2, 1, 0x30), SCE_GS_ALPHA_2);

    float left = dx + 0.0f;
    float right = dx + 1.0f;
    float top = 0.0f;
    float bottom = 1.0f;
    for (int i = 0; i < th; i++) {
        bottom *= 2.0f;
    }
    bottom = ((u32)Screen.h / 4) / bottom;
    u32 num = (u32)Screen.w / 2 / 64;
    for (u32 i = 0; i < num; i++) {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, (u32)Screen.h / 2 - 1), SCE_GS_SCISSOR_2);
        PutQuad(otw->vif1_ptr, *(u32*)&left, *(u32*)&top, SCE_GS_ST, 0);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ(x << 4, y << 4, 0xFFFFFF), SCE_GS_XYZ3);
        PutQuad(otw->vif1_ptr, *(u32*)&right, *(u32*)&bottom, SCE_GS_ST, 0);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x + (u32)Screen.w / 2) << 4, (y + (u32)Screen.h / 2) << 4, 0xFFFFFF), SCE_GS_XYZ2);
    }
}

/* Moves the green of the picture to where the alpha is read from. */
void FILTER07::filter07_ga_convert(OTW* otw)
{
    u16 w = (u32)Screen.w / 2;
    u16 h = (u32)Screen.h / 2;
    u16 tw = Calc_twh(w);
    u16 th = Calc_twh(h);
    u16 x = 0x800 - w / 2;
    u16 y = 0x800 - h / 2;
    u32 num = w / 32;

    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX1(0, 0, 0, 0, 0, 0, 0), SCE_GS_TEX1_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEXA(0, 0, 0x80), SCE_GS_TEXA);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX0(mEnv.tbp[2], w / 64, SCE_GS_PSMCT16S, tw, th + 1, 1, 1, 0, 0, 0, 0, 1), SCE_GS_TEX0_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_FRAME(mEnv.fbp[3], w / 64, SCE_GS_PSMCT16S, 0x3FFF), SCE_GS_FRAME_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_CLAMP(2, 2, 0, w - 1, 0, h * 2 - 1), SCE_GS_CLAMP_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_PRIM(6, 0, 1, 0, 0, 0, 1, 1, 0), SCE_GS_PRIM);
    for (u32 i = 0; i < num; i++) {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, h * 2 - 1), SCE_GS_SCISSOR_2);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_UV(8, 8), SCE_GS_UV);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x + 8) << 4, y << 4, 0xFFFFFF), SCE_GS_XYZ3);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_UV((w << 4) + 8, ((h * 2) << 4) + 8), SCE_GS_UV);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x + w + 8) << 4, (y + h * 2) << 4, 0xFFFFFF), SCE_GS_XYZ2);
    }
}

/* Sends the table of colours to the graphics memory. */
void FILTER07::filter07_trans_clut(OTW* otw)
{
    u32 cbp = mEnv.tbp[2];
    u64 pos = 0; /* from the start of the table to the start of the place */

    PutQuad(otw->vif1_ptr, DMA_CNT(6), VIF_FLUSHE, VIF_DIRECT(6));
    PutQuad(otw->vif1_ptr, SCE_GIF_SET_TAG(4, 0, 0, 0, 0, 1), 0xE);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_BITBLTBUF(0, 0, 0, cbp, 1, 0), SCE_GS_BITBLTBUF);
    PutQuad(otw->vif1_ptr, pos, SCE_GS_TRXPOS);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TRXREG(16, 16), SCE_GS_TRXREG);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TRXDIR(0), SCE_GS_TRXDIR);
    PutQuad(otw->vif1_ptr, SCE_GIF_SET_TAG(64, 0, 0, 0, 2, 0), 0);
    if (!STA_CK(STATUS_FLAG_55)) {
        PutQuad(otw->vif1_ptr, DMA_REF(64, DataAdr(pG->core_data, 19)), VIF_FLUSHE, VIF_DIRECT(64));
    } else {
        PutQuad(otw->vif1_ptr, DMA_REF(64, DataAdr(pG->core_data, 19) + 0x400), VIF_FLUSHE, VIF_DIRECT(64));
    }
}

/* Puts the picture back to the screen, its alpha as a number of the table of colours, and softens it by four moved ones. */
void FILTER07::filter07_8H(OTW* otw)
{
    u8 bright = !STA_CK(STATUS_FLAG_55) ? 0x80 : 0x6E;
    u16 tw = Calc_twh((u32)Screen.w / 2);
    u16 th = Calc_twh((u32)Screen.h / 2);
    u16 tbw = (u32)Screen.w / 2 / 64;
    u16 tbp = mEnv.tbp[3];
    u16 fbw = (u32)Screen.w / 64;
    u16 fbp = 0x70;
    u16 x = 0x800 - (u32)Screen.w / 2;
    u16 y = 0x800 - (u32)Screen.h / 2;

    PutQuad(otw->vif1_ptr, SCE_GS_SET_FRAME(fbp, fbw, 0, 0), SCE_GS_FRAME_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_XYOFFSET(x << 4, y << 4), SCE_GS_XYOFFSET_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_PRIM(6, 0, 1, 0, 0, 0, 1, 1, 0), SCE_GS_PRIM);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_CLAMP(2, 2, 0, (u32)Screen.w / 2 - 1, 0, (u32)Screen.h / 2 - 1), SCE_GS_CLAMP_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_RGBAQ(bright, bright, bright, bright, 0x3F800000), SCE_GS_RGBAQ);
    PutQuad(otw->vif1_ptr, 0, SCE_GS_TEXFLUSH);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX0(tbp, tbw, SCE_GS_PSMT8H, tw, th, 1, 0, mEnv.tbp[2], 0, 0, 0, 1), SCE_GS_TEX0_2);
    u32 num = (u32)Screen.w / 64;
    for (u32 i = 0; i < num; i++) {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, (u32)Screen.h - 1), SCE_GS_SCISSOR_2);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_UV(0, 0), SCE_GS_UV);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ(x << 4, y << 4, 0xFFFFFF), SCE_GS_XYZ3);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_UV(((u32)Screen.w / 2) << 4, ((u32)Screen.h / 2) << 4), SCE_GS_UV);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x + (u32)Screen.w) << 4, (y + (u32)Screen.h) << 4, 0xFFFFFF), SCE_GS_XYZ2);
    }

    float size = 1.0f;
    for (int i = 0; i < th; i++) {
        size *= 2.0f;
    }
    size = ((u32)Screen.h / 2) / size;
    PutQuad(otw->vif1_ptr, SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 0, 1, 0), SCE_GS_PRIM);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_ALPHA(0, 1, 2, 1, 0x40), SCE_GS_ALPHA_2);

    float left = -0.005f;
    float top = -0.005f;
    float right = 1.0f;
    float bottom = size;
    for (u32 i = 0; i < num; i++) {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, (u32)Screen.h - 1), SCE_GS_SCISSOR_2);
        PutQuad(otw->vif1_ptr, *(u32*)&left, *(u32*)&top, SCE_GS_ST, 0);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ(x << 4, y << 4, 0xFFFFFF), SCE_GS_XYZ3);
        PutQuad(otw->vif1_ptr, *(u32*)&right, *(u32*)&bottom, SCE_GS_ST, 0);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x + (u32)Screen.w) << 4, (y + (u32)Screen.h) << 4, 0xFFFFFF), SCE_GS_XYZ2);
    }

    left = 0.0f;
    top = -0.005f;
    right = 1.005f;
    bottom = size;
    for (u32 i = 0; i < num; i++) {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, (u32)Screen.h - 1), SCE_GS_SCISSOR_2);
        PutQuad(otw->vif1_ptr, *(u32*)&left, *(u32*)&top, SCE_GS_ST, 0);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ(x << 4, y << 4, 0xFFFFFF), SCE_GS_XYZ3);
        PutQuad(otw->vif1_ptr, *(u32*)&right, *(u32*)&bottom, SCE_GS_ST, 0);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x + (u32)Screen.w) << 4, (y + (u32)Screen.h) << 4, 0xFFFFFF), SCE_GS_XYZ2);
    }

    left = -0.005f;
    top = 0.0f;
    right = 1.0f;
    bottom = size + 0.005f;
    for (u32 i = 0; i < num; i++) {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, (u32)Screen.h - 1), SCE_GS_SCISSOR_2);
        PutQuad(otw->vif1_ptr, *(u32*)&left, *(u32*)&top, SCE_GS_ST, 0);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ(x << 4, y << 4, 0xFFFFFF), SCE_GS_XYZ3);
        PutQuad(otw->vif1_ptr, *(u32*)&right, *(u32*)&bottom, SCE_GS_ST, 0);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x + (u32)Screen.w) << 4, (y + (u32)Screen.h) << 4, 0xFFFFFF), SCE_GS_XYZ2);
    }

    left = 0.0f;
    top = 0.0f;
    right = 1.005f;
    bottom = size + 0.005f;
    for (u32 i = 0; i < num; i++) {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, (u32)Screen.h - 1), SCE_GS_SCISSOR_2);
        PutQuad(otw->vif1_ptr, *(u32*)&left, *(u32*)&top, SCE_GS_ST, 0);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ(x << 4, y << 4, 0xFFFFFF), SCE_GS_XYZ3);
        PutQuad(otw->vif1_ptr, *(u32*)&right, *(u32*)&bottom, SCE_GS_ST, 0);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x + (u32)Screen.w) << 4, (y + (u32)Screen.h) << 4, 0xFFFFFF), SCE_GS_XYZ2);
    }
}
