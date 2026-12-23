/* Blurs the picture where a mask texture says so. */
#include "light.h"
#include "filter0a.h"
#include "global.h"
#include "id_tex.h"
#include "libgraph.h"
#include "main_sub.h"
#include "ps2_dealtim2.h"
#include "ps2otw.h"
#include "vu0packet.h"

u8 use_filter0a = 0;
u8 filter0a_mask_flag = 0;
u8 filter0a_mask_id = 0;

/* How far the picture is moved in each pass, as a part of its size */
static const float bokashi_tbl[8] = { 0.002f, 0.004f, 0.002f, 0.004f, 0.008f, 0.016f, 0.008f, 0.016f };

void FILTER0A::Init()
{
    use_filter0a = 0;
    filter0a_mask_flag = 0;
    filter0a_mask_id = 0;
}

void FILTER0A::Trans()
{
    if (use_filter0a && !STA_CK(STATUS_FLAG_25) && Render_checkBlurPermission()) {
        OTW otw;
        otw.Append((void*)0xCDCDCDCD, Render, OT_TYPE_0C, 7);
    }
}

/* Blurs a small copy of the screen and puts it back where the mask texture says so. */
void FILTER0A::Draw()
{
    OTW otw;

    otw.Open();
    dma_str(&otw);
    gif_str(&otw, 1, 0xE);
    filter0a_init(&otw);
    filter0a_copy_down_size(&otw, BUFF_SCREEN, (u32)Screen.w, (u32)Screen.h, BUFF_2, (u32)Screen.w / 2, (u32)Screen.h / 2);
    filter0a_copy_down_size(&otw, BUFF_2, (u32)Screen.w / 2, (u32)Screen.h / 2, BUFF_3, (u32)Screen.w / 4, (u32)Screen.h / 4);

    float x = 0.0f;
    float y = 0.0f;
    for (u32 j = 0; j < 2; j++) {
        for (u32 i = 0; i < 8; i++) {
            filter0a_copy_down_size(&otw, BUFF_3, (u32)Screen.w / 4, (u32)Screen.h / 4, BUFF_2, (u32)Screen.w / 8, (u32)Screen.h / 8);
            float move = bokashi_tbl[i];
            switch (i) {
            case 0:
            case 4:
                x = -move;
                y = 0.0f;
                break;
            case 1:
            case 5:
                x = move;
                y = 0.0f;
                break;
            case 2:
            case 6:
                x = 0.0f;
                y = -move;
                break;
            case 3:
            case 7:
                x = 0.0f;
                y = move;
                break;
            }
            filter0a_bokashi(&otw, x, y);
        }
    }
    filter0a_copy_down_size(&otw, BUFF_3, (u32)Screen.w / 4, (u32)Screen.h / 4, BUFF_2, (u32)Screen.w / 8, (u32)Screen.h / 8);
    filter0a_copy_up_size(&otw, BUFF_2, (u32)Screen.w / 8, (u32)Screen.h / 8, BUFF_3, (u32)Screen.w / 4, (u32)Screen.h / 4);
    filter0a_copy_up_size(&otw, BUFF_3, (u32)Screen.w / 4, (u32)Screen.h / 4, BUFF_2, (u32)Screen.w / 2, (u32)Screen.h / 2);
    gif_end(&otw);
    dma_end(&otw);

    TEX_WORK* tex = IdGetTexWk(filter0a_mask_id, 1);
    PS2TEX::TEXReset();
    PS2TEX::BuildTex(*tex->obj, &otw, 1);
    dma_str(&otw);
    gif_str(&otw, 1, 0xE);
    filter0a_mask_texture(&otw, (*tex->obj)->tex0);
    filter0a_mask_blend(&otw);
    gif_end(&otw);
    dma_end(&otw);
    end_fil(&otw);
    otw.Close();
}

void FILTER0A::Render(void*)
{
    g_filter.get(FILTER_NO_0A)->Draw();
    LightMgr.setFog();
}

void FILTER0A::filter0a_init(OTW* otw)
{
    PutQuad(otw->vif1_ptr, SCE_GS_SET_ZBUF(0xE0, 0x31, 1), SCE_GS_ZBUF_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_2);
}

void FILTER0A::filter0a_copy_down_size(OTW* otw, BUFFTYPE src, u32 src_w, u32 src_h, BUFFTYPE dst, u32 dst_w, u32 dst_h)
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

void FILTER0A::filter0a_copy_up_size(OTW* otw, BUFFTYPE src, u32 src_w, u32 src_h, BUFFTYPE dst, u32 dst_w, u32 dst_h)
{
    u16 tw = Calc_twh(src_w);
    u16 th = Calc_twh(src_h);
    u16 tbw = src_w / 64;
    u16 tbp = mEnv.tbp[src];
    u16 fbw = dst_w / 64;
    u16 fbp;
    switch (dst) {
    case BUFF_2:
    case BUFF_3:
        fbp = mEnv.fbp[dst];
        break;
    case BUFF_SCREEN:
        fbp = 0x70;
        break;
    default:
        fbp = mEnv.fbp[2];
        break;
    }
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
    u32 num = dst_w / 64;
    for (u32 i = 0; i < num; i++) {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, dst_h - 1), SCE_GS_SCISSOR_2);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_UV(0, 0), SCE_GS_UV);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ(x << 4, y << 4, 0xFFFFFF), SCE_GS_XYZ3);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_UV(src_w << 4, src_h << 4), SCE_GS_UV);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x + dst_w) << 4, (y + dst_h) << 4, 0xFFFFFF), SCE_GS_XYZ2);
    }
}

/* Adds the small picture to the larger one, moved by dx, dy. */
void FILTER0A::filter0a_bokashi(OTW* otw, float dx, float dy)
{
    u16 tw = Calc_twh((u32)Screen.w / 8);
    u16 th = Calc_twh((u32)Screen.h / 8);
    u16 tbw = (u32)Screen.w / 8 / 64;
    u16 tbp = mEnv.tbp[2];
    u32 num = (u32)Screen.w / 4;
    u16 fbw = num / 64;
    u16 fbp = mEnv.fbp[3];
    u16 x = 0x800 - (u32)Screen.w / 4;
    u16 y = 0x800 - (u32)Screen.h / 4;

    PutQuad(otw->vif1_ptr, SCE_GS_SET_FRAME(fbp, fbw, 0, 0), SCE_GS_FRAME_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_XYOFFSET(x << 4, y << 4), SCE_GS_XYOFFSET_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 0, 1, 0), SCE_GS_PRIM);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_CLAMP(2, 2, 0, (u32)Screen.w / 8 - 1, 0, (u32)Screen.h / 8 - 1), SCE_GS_CLAMP_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
    PutQuad(otw->vif1_ptr, 0, SCE_GS_TEXFLUSH);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX0(tbp, tbw, 0, tw, th, 1, 1, 0, 0, 0, 0, 1), SCE_GS_TEX0_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_ALPHA(0, 1, 2, 1, 0x30), SCE_GS_ALPHA_2);

    float left = dx + 0.0f;
    float right = dx + 1.0f;
    float top = dy + 0.0f;
    float bottom = 1.0f;
    for (int i = 0; i < th; i++) {
        bottom *= 2.0f;
    }
    bottom = ((u32)Screen.h / 8) / bottom + dy;
    num = (u32)Screen.w / 4 / 64;
    for (u32 i = 0; i < num; i++) {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, (u32)Screen.h / 4 - 1), SCE_GS_SCISSOR_2);
        PutQuad(otw->vif1_ptr, *(u32*)&left, *(u32*)&top, SCE_GS_ST, 0);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ(x << 4, y << 4, 0xFFFFFF), SCE_GS_XYZ3);
        PutQuad(otw->vif1_ptr, *(u32*)&right, *(u32*)&bottom, SCE_GS_ST, 0);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x + (u32)Screen.w / 4) << 4, (y + (u32)Screen.h / 4) << 4, 0xFFFFFF), SCE_GS_XYZ2);
    }
}

/* Writes the mask texture into the alpha of the blurred picture. */
void FILTER0A::filter0a_mask_texture(OTW* otw, u64 tex0)
{
    u16 fbw = (u32)Screen.w / 2 / 64;
    u16 fbp = mEnv.fbp[2];
    u16 x = 0x800 - (u32)Screen.w / 4;
    u16 y = 0x800 - (u32)Screen.h / 4;

    PutQuad(otw->vif1_ptr, SCE_GS_SET_FRAME(fbp, fbw, 0, 0xFFFFFF), SCE_GS_FRAME_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_XYOFFSET(x << 4, y << 4), SCE_GS_XYOFFSET_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 0, 1, 0), SCE_GS_PRIM);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0), SCE_GS_CLAMP_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX1(0, 0, 0, 0, 0, 0, 0), SCE_GS_TEX1_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
    PutQuad(otw->vif1_ptr, 0, SCE_GS_TEXFLUSH);
    PutQuad(otw->vif1_ptr, tex0, SCE_GS_TEX0_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0), SCE_GS_ALPHA_2);

    float st0 = 0.0f;
    float st1 = 1.0f;
    u32 num = (u32)Screen.w / 2 / 64;
    for (u32 i = 0; i < num; i++) {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, (u32)Screen.h / 2 - 1), SCE_GS_SCISSOR_2);
        PutQuad(otw->vif1_ptr, *(u32*)&st0, *(u32*)&st0, SCE_GS_ST, 0);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ(x << 4, y << 4, 0xFFFFFF), SCE_GS_XYZ3);
        PutQuad(otw->vif1_ptr, *(u32*)&st1, *(u32*)&st1, SCE_GS_ST, 0);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x + (u32)Screen.w / 2) << 4, (y + (u32)Screen.h / 2) << 4, 0xFFFFFF), SCE_GS_XYZ2);
    }
}

/* Puts the blurred picture over the screen, as strong as its alpha says. */
void FILTER0A::filter0a_mask_blend(OTW* otw)
{
    u16 tw = Calc_twh((u32)Screen.w / 2);
    u16 th = Calc_twh((u32)Screen.h / 2);
    u16 tbw = (u32)Screen.w / 2 / 64;
    u16 tbp = mEnv.tbp[2];
    u16 fbw = (u32)Screen.w / 64;
    u16 fbp = 0x70;
    u16 x = 0x800 - (u32)Screen.w / 2;
    u16 y = 0x800 - (u32)Screen.h / 2;

    PutQuad(otw->vif1_ptr, SCE_GS_SET_FRAME(fbp, fbw, 0, 0), SCE_GS_FRAME_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_XYOFFSET(x << 4, y << 4), SCE_GS_XYOFFSET_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 1, 1, 0), SCE_GS_PRIM);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_CLAMP(2, 2, 0, (u32)Screen.w / 2 - 1, 0, (u32)Screen.h / 2 - 1), SCE_GS_CLAMP_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
    PutQuad(otw->vif1_ptr, 0, SCE_GS_TEXFLUSH);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX0(tbp, tbw, 0, tw, th, 1, 1, 0, 0, 0, 0, 1), SCE_GS_TEX0_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0), SCE_GS_ALPHA_2);
    u32 num = (u32)Screen.w / 64;
    for (u32 i = 0; i < num; i++) {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, (u32)Screen.h - 1), SCE_GS_SCISSOR_2);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_UV(0, 0), SCE_GS_UV);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ(x << 4, y << 4, 0xFFFFFF), SCE_GS_XYZ3);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_UV(((u32)Screen.w / 2) << 4, ((u32)Screen.h / 2) << 4), SCE_GS_UV);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x + (u32)Screen.w) << 4, (y + (u32)Screen.h) << 4, 0xFFFFFF), SCE_GS_XYZ2);
    }
}
