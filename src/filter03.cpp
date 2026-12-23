/* The glare: spreads the bright parts of the picture. */
#include "filter03.h"
#include "global.h"
#include "gx.h"
#include "libgraph.h"
#include "main_sub.h"
#include "ps2_dealtim2.h"
#include "ps2otw.h"
#include "vu0packet.h"

struct FILTER03::FIL03FREE {
    int use;           /* 0x00: asked for in this frame */
    int field_0x04;    /* 0x04 */
    int power;         /* 0x08 */
    u8 r;              /* 0x0C: colour of the glare */
    u8 g;              /* 0x0D */
    u8 b;              /* 0x0E */
    u8 priority;       /* 0x0F: of the request for this frame, 0xFF = the highest */
    int flag;          /* 0x10: STATUS_FLAG_38 is on for it, Draw() takes it back */
};

/* How far the pictures lie apart */
static const float glare_tbl[32] = { 8.0f, 8.0f, 8.0f, 8.0f, 8.0f, 8.0f, 8.0f, 8.0f };

/* A table of colours in the order of the graphics memory */
static u32 glare_clut[256];

void FILTER03::Init()
{
    FIL03FREE* free = (FIL03FREE*)work;

    free->use = 0;
    free->field_0x04 = 1;
    free->power = 2;
    free->r = 0xFF;
    free->g = 0x80;
    free->b = 0x40;
    free->priority = 0;
    free->flag = 0;
}

void FILTER03::Trans()
{
    FIL03FREE* free = (FIL03FREE*)work;

    if (free->use) {
        free->use = 0;
        if (Render_checkBlurPermission()) {
            OTW otw;
            otw.Append((void*)0xCDCDCDCD, Render, OT_TYPE_0C, 7);
        }
    }
}

void FILTER03::Draw()
{
    SetNoScissor();

    OTW otw;
    otw.Open();

    FIL03FREE* free = (FIL03FREE*)work;
    glare_render(free, &otw);
    end_fil(&otw);
    otw.Close();
    SetScissorState();
    if (free->flag) {
        STA_OFF(STATUS_FLAG_38);
    }
}

/* Draws the picture of buffer 2 into buffer 3, each as a part of its size (512 x 448 by dst_div). */
void FILTER03::paste_frame(OTW* otw, float x, float y, float z, float u, float v, u32 src_div, u32 dst_div, u32 mask)
{
    u32 fbp = mEnv.fbp[3];
    u16 dst_w = 512 / dst_div;
    u16 dst_h = 448 / dst_div;
    u16 fbw = dst_w / 64;
    u16 src_w = (u32)Screen.w / 2 / src_div;
    u16 src_h = (u32)Screen.h / 2 / src_div;
    u16 tw = Calc_twh(src_w);
    u16 th = Calc_twh(src_h);
    u32 left = (0x800 - dst_w / 2) << 4;
    u32 top = (0x800 - dst_h / 2) << 4;

    PutQuad(otw->vif1_ptr, SCE_GS_SET_CLAMP(2, 2, 0, src_w - 1, 1, src_h - 1), SCE_GS_CLAMP_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_FRAME(fbp, fbw, 0, mask), SCE_GS_FRAME_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_XYOFFSET(left << 4, top << 4), SCE_GS_XYOFFSET_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_2);
    PutQuad(otw->vif1_ptr, 0, SCE_GS_TEXFLUSH);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX0(mEnv.tbp[2], src_w / 64, 0, tw, th, 1, 1, 0, 0, 0, 0, 1), SCE_GS_TEX0_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 1, 1, 0), SCE_GS_PRIM);
    u32 num = dst_w / 32;
    for (u32 i = 0; i < num; i++) {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, dst_h - 1), SCE_GS_SCISSOR_2);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_UV((s16)u, (s16)v), SCE_GS_UV);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((left + (int)x) << 4, (top + (int)y) << 4, (u32)z), SCE_GS_XYZ3);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_UV((src_w << 4) + (s16)u + 1, (src_h << 4) + (s16)v + 1), SCE_GS_UV);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((left + dst_w + (int)x) << 4, (top + dst_h + (int)y) << 4, (u32)z), SCE_GS_XYZ2);
    }
}

/* Takes the bright parts of the screen, spreads them and adds them to it. */
void FILTER03::glare_render(FIL03FREE* free, OTW* otw)
{
    u32 clut[256];
    _GXColor color;
    float x;
    float y;
    float z;
    float u;
    float v;
    u32 left = 0x700;
    u32 top = 0x720;
    u32 w = 512;
    u32 h = 448;
    u32 zbp = 0xE0;
    u32 zpsm = 0x31;
    u32 tbp = 0xE00;
    u16 tbw = 8;
    u32 tw = 9;
    u32 th = 9;

    u = v = 0.0f;
    x = y = 0.0f;
    z = 65530.0f;
    color.r = free->r;
    color.g = free->g;
    color.b = free->b;
    for (u32 i = 0; i < 256; i++) {
        u8 alpha = i * 4;
        clut[i] = alpha << 24 | color.b << 16 | color.g << 8 | color.r;
    }
    convert_clut_csm(clut, glare_clut);
    trans_clut(otw, 0x3A00, glare_clut);
    dma_str(otw);
    gif_str(otw, 1, 0xE);

    PutQuad(otw->vif1_ptr, SCE_GS_SET_FRAME(mEnv.fbp[2], mEnv.fbw, 0, 0), SCE_GS_FRAME_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_ZBUF(zbp, zpsm, 1), SCE_GS_ZBUF_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 1, 1, 0), SCE_GS_PRIM);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_ALPHA(2, 2, 2, 0, 0), SCE_GS_ALPHA_2);
    PutQuad(otw->vif1_ptr, 0, SCE_GS_TEXFLUSH);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX0(tbp, tbw, SCE_GS_PSMT8H, tw, th, 1, 1, 0x3A00, 0, 0, 0, 1), SCE_GS_TEX0_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_CLAMP(2, 2, 0, w - 1, 1, h - 1), SCE_GS_CLAMP_2);
    for (int i = 0; i < mEnv.fbw * 2; i++) {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, (u32)Screen.h / 2 - 1), SCE_GS_SCISSOR_2);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_UV(8, 8), SCE_GS_UV);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ(left << 4, top << 4, 0xFFFFFF), SCE_GS_XYZ3);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_UV((w << 4) + 9, (h << 4) + 9), SCE_GS_UV);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((left + (u32)Screen.w / 2) << 4, (top + (u32)Screen.h / 2) << 4, 0xFFFFFF), SCE_GS_XYZ2);
    }
    paste_frame(otw, x, y, z, 8.0f, 16.0f, 1, 2, 0);

    copy_screen(otw, BUFF_3, (u32)Screen.w / 2, (u32)Screen.h / 2, BUFF_2, (u32)Screen.w / 4, (u32)Screen.h / 4, 0);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_ZBUF(zbp, zpsm, 1), SCE_GS_ZBUF_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_ALPHA(2, 2, 2, 0, 0), SCE_GS_ALPHA_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEST(1, 1, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
    paste_frame(otw, x, y, z, 8.0f, 16.0f, 2, 4, 0);

    for (int i = 0; i < 4; i++) {
        copy_screen(otw, BUFF_3, (u32)Screen.w / 4, (u32)Screen.h / 4, BUFF_2, (u32)Screen.w / 4, (u32)Screen.h / 4, 0);
        float move = glare_tbl[i];
        switch (i) {
        case 0:
            u = 8.0f - move;
            v = 16.0f - move;
            break;
        case 1:
            u = move + 8.0f;
            v = 16.0f - move;
            break;
        case 2:
            u = move + 8.0f;
            v = move + 16.0f;
            break;
        case 3:
            u = 8.0f - move;
            v = move + 16.0f;
            break;
        }
        PutQuad(otw->vif1_ptr, SCE_GS_SET_ZBUF(zbp, zpsm, 1), SCE_GS_ZBUF_2);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_ALPHA(0, 1, 2, 1, 0x40), SCE_GS_ALPHA_2);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_TEST(1, 1, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_2);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
        paste_frame(otw, x, y, z, u, v, 2, 4, 0);
    }

    PutQuad(otw->vif1_ptr, SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000), SCE_GS_FRAME_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_ALPHA(0, 2, 0, 1, 0x80), SCE_GS_ALPHA_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEST(1, 1, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_CLAMP(2, 2, 0, (u16)((u32)Screen.w / 2) / 2 - 1, 1, (u16)((u32)Screen.h / 2) / 2 - 1), SCE_GS_CLAMP_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_XYOFFSET(left << 4, top << 4), SCE_GS_XYOFFSET_2);
    PutQuad(otw->vif1_ptr, 0, SCE_GS_TEXFLUSH);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX0(mEnv.tbp[3], 2, 0, 7, 7, 1, 0, 0, 0, 0, 0, 1), SCE_GS_TEX0_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 1, 1, 0), SCE_GS_PRIM);
    u32 num = w / 32;
    for (u32 i = 0; i < num; i++) {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, mEnv.y, mEnv.h - 1), SCE_GS_SCISSOR_2);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_UV(16, 16), SCE_GS_UV);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((left + (u32)x) << 4, (top + (u32)y) << 4, (u32)z), SCE_GS_XYZ3);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_UV(((u16)((u32)Screen.w / 2) / 2 << 4) + 17, ((u16)((u32)Screen.h / 2) / 2 << 4) + 17), SCE_GS_UV);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((left + w + (u32)x) << 4, (top + h + (u32)y) << 4, (u32)z), SCE_GS_XYZ2);
    }
    gif_end(otw);
    dma_end(otw);
}

void FILTER03::Render(void*)
{
    g_filter.get(FILTER_NO_03)->Draw();
}

/* Asks for the glare in this frame. Of two requests the one with the lower number stands, but 0xFF beats all. */
void Filter03SetParam(int power, u8 r, u8 g, u8 b, u8 priority, int flag)
{
    FILTER03::FIL03FREE* free = (FILTER03::FIL03FREE*)g_filter.get(FILTER_NO_03)->work;

    if (free->use == 1) {
        if (free->priority == 0xFF) {
            return;
        }
        if (priority != 0xFF && free->priority < priority) {
            return;
        }
    }
    free->priority = priority;
    free->use = 1;
    if (power < -2) {
        power = -2;
    }
    free->power = power + 4;
    free->r = r;
    free->g = g;
    free->b = b;
    free->flag = flag != 0;
    if (free->flag) {
        STA_ON(STATUS_FLAG_38);
    }
}
