/* Blurs what is far from the camera. */
#include "light.h"
#include "filter01.h"
#include "libgraph.h"
#include "main.h"
#include "main_sub.h"
#include "ps2_dealtim2.h"
#include "ps2otw.h"
#include "vu0packet.h"

struct FILTER01::FIL01FREE {
    int use;   /* 0x00: asked for in this frame */
    int z;     /* 0x04: from here on it is blurred, as a value of the depth buffer */
    float power; /* 0x08 */
    u8 level;  /* 0x0C */
    u8 type;   /* 0x0D: 0 = normal, 1 = beautiful */
};

/* To try out other distances */
static float z_scale = 1.0f;
static float z_offset = 1.0f;

/* How far the pictures lie apart */
static const float bokashi_tbl[11] = { 0.0f, 0.6f, 1.5f, 2.6f, 1.5f, 1.6f, 1.6f, 2.5f, 2.6f, 4.5f, 6.6f };

void FILTER01::Init()
{
    FIL01FREE* free = (FIL01FREE*)work;

    free->use = 0;
    free->z = 0;
    free->power = 0.0f;
    free->level = 0;
    free->type = 0;
    LightMgr.getEnvPtr()->focus_power = 0;
}

void FILTER01::Trans()
{
    if (!Render_checkBlurPermission()) {
        return;
    }

    cLightEnv* env = LightMgr.getEnvPtr();
    FIL01FREE* free = (FIL01FREE*)work;

    if (!free->use) {
        if (env->focus_power == 0) {
            free->use = 0;
            return;
        }
        free->z = env->focus_z;
        free->power = env->focus_power;
        free->level = env->focus_level;
        free->type = 0;
    }
    if (env->focus_level >= 2) {
        free->use = 0;
        return;
    }
    if (free->type == 0 && (u8)free->power == 0) {
        free->use = 0;
        return;
    }
    if (free->type == 1 && free->power * 0.33f < 0.0625f) {
        free->use = 0;
        return;
    }
    if (free->type >= 2) {
        free->use = 0;
        return;
    }
    free->use = 0;

    OTW otw;
    otw.Append((void*)0xCDCDCDCD, Render, OT_TYPE_0C, 7);
}

void FILTER01::Draw()
{
    OTW otw;

    otw.Open();
    dma_str(&otw);
    gif_str(&otw, 1, 0xE);
    filter01_copy_frame(&otw);

    FIL01FREE* free = (FIL01FREE*)work;
    if (free->type == 0) {
        int num = 4;
        u8 level = (u8)free->power;
        switch (level) {
        case 1:
        case 2:
        case 3:
            num = 1;
            break;
        case 4:
            num = 2;
            break;
        case 5:
            num = 3;
            break;
        }
        filter01_bokashi_normal(&otw, level, num);
    } else if (free->type == 1) {
        filter01_bokashi_beautiful(&otw, free->power * 0.33f);
    }
    gif_end(&otw);
    dma_end(&otw);
    end_fil(&otw);
    otw.Close();
}

void FILTER01::Render(void*)
{
    g_filter.get(FILTER_NO_01)->Draw();
    LightMgr.setFog();
}

/* Copies the screen into a buffer, half as large. */
void FILTER01::filter01_copy_frame(OTW* otw)
{
    u32 fbp = mEnv.fbp[2];
    u16 fbw = (u32)Screen.w / 2 / 64;
    u16 x = 0x700;
    u16 y = 0x720;
    u16 src_w = 512;
    u16 src_h = 448;
    u32 w = (u32)Screen.w / 2;
    u32 h = (u32)Screen.h / 2;

    PutQuad(otw->vif1_ptr, SCE_GS_SET_FRAME(fbp, fbw, 0, 0), SCE_GS_FRAME_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_ZBUF(0xE0, 0x31, 1), SCE_GS_ZBUF_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_XYOFFSET(x << 4, y << 4), SCE_GS_XYOFFSET_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_PRIM(6, 0, 1, 0, 0, 0, 1, 1, 0), SCE_GS_PRIM);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_CLAMP(2, 2, 0, 511, 0, 447), SCE_GS_CLAMP_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
    PutQuad(otw->vif1_ptr, 0, SCE_GS_TEXFLUSH);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX0(0xE00, 8, 0, 9, 9, 1, 1, 0, 0, 0, 0, 1), SCE_GS_TEX0_2);
    u32 num = (u32)Screen.w / 2 / 16;
    for (u32 i = 0; i < num; i++) {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_SCISSOR(i * 16, i * 16 + 15, 0, h - 1), SCE_GS_SCISSOR_2);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_UV(0, 0), SCE_GS_UV);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ(x << 4, y << 4, 0xFFFFFF), SCE_GS_XYZ3);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_UV(src_w << 4, src_h << 4), SCE_GS_UV);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x + w) << 4, (y + h) << 4, 0xFFFFFF), SCE_GS_XYZ2);
    }
}

/* Lays the small picture over the screen up to four times, each time moved to another corner. */
void FILTER01::filter01_bokashi_normal(OTW* otw, u8 level, int count)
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
    PutQuad(otw->vif1_ptr, SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 1, 1, 0), SCE_GS_PRIM);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_CLAMP(2, 2, 0, (u32)Screen.w / 2 - 1, 0, (u32)Screen.h / 2 - 1), SCE_GS_CLAMP_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
    PutQuad(otw->vif1_ptr, 0, SCE_GS_TEXFLUSH);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX0(tbp, tbw, 0, tw, th, 1, 1, 0, 0, 0, 0, 1), SCE_GS_TEX0_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_ALPHA(0, 1, 2, 1, 0x10), SCE_GS_ALPHA_2);

    u32 num = (u32)Screen.w / 64;
    float power = bokashi_tbl[level];
    float dx = 0.0f;
    float dy = 0.0f;
    for (int i = 0; i < count; i++) {
        switch (i) {
        case 0:
            dx = dy = -power;
            break;
        case 1:
            dx = dy = power;
            break;
        case 2:
            dx = power;
            dy = -power;
            break;
        case 3:
            dx = -power;
            dy = power;
            break;
        }
        dx *= 16.0f;
        dy *= 16.0f;
        for (u32 j = 0; j < num; j++) {
            PutQuad(otw->vif1_ptr, SCE_GS_SET_SCISSOR(j * 64, j * 64 + 63, 0, (u32)Screen.h - 1), SCE_GS_SCISSOR_2);
            PutQuad(otw->vif1_ptr, SCE_GS_SET_UV(0, 0), SCE_GS_UV);
            PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x << 4) + (int)dx, (y << 4) + (int)dy, 0xFFFFFF), SCE_GS_XYZ3);
            PutQuad(otw->vif1_ptr, SCE_GS_SET_UV(((u32)Screen.w / 2) << 4, ((u32)Screen.h / 2) << 4), SCE_GS_UV);
            PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((int)((x + (u32)Screen.w) << 4) + (int)dx, (int)((y + (u32)Screen.h) << 4) + (int)dy, 0xFFFFFF), SCE_GS_XYZ2);
        }
    }
}

/* The same with a strength without steps; a strong one adds a second, already blurred picture. */
void FILTER01::filter01_bokashi_beautiful(OTW* otw, float power)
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
    PutQuad(otw->vif1_ptr, SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 1, 1, 0), SCE_GS_PRIM);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_CLAMP(2, 2, 0, (u32)Screen.w / 2 - 1, 0, (u32)Screen.h / 2 - 1), SCE_GS_CLAMP_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
    PutQuad(otw->vif1_ptr, 0, SCE_GS_TEXFLUSH);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX0(tbp, tbw, 0, tw, th, 1, 1, 0, 0, 0, 0, 1), SCE_GS_TEX0_2);

    u32 fix = 32;
    if (power < 1.0f) {
        fix = (u32)(power * 16.0f * power);
    }
    PutQuad(otw->vif1_ptr, SCE_GS_SET_ALPHA(0, 1, 2, 1, fix), SCE_GS_ALPHA_2);

    u32 num = (u32)Screen.w / 64;
    float dx = 0.0f;
    float dy = 0.0f;
    for (u8 i = 0; i < 4; i++) {
        switch (i) {
        case 0:
            dx = dy = -power;
            break;
        case 1:
            dx = dy = power;
            break;
        case 2:
            dx = power;
            dy = -power;
            break;
        case 3:
            dx = -power;
            dy = power;
            break;
        }
        dx *= 16.0f;
        dy *= 16.0f;
        for (u32 j = 0; j < num; j++) {
            PutQuad(otw->vif1_ptr, SCE_GS_SET_SCISSOR(j * 64, j * 64 + 63, 0, (u32)Screen.h - 1), SCE_GS_SCISSOR_2);
            PutQuad(otw->vif1_ptr, SCE_GS_SET_UV(0, 0), SCE_GS_UV);
            PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x << 4) + (int)dx, (y << 4) + (int)dy, 0xFFFFFF), SCE_GS_XYZ3);
            PutQuad(otw->vif1_ptr, SCE_GS_SET_UV(((u32)Screen.w / 2) << 4, ((u32)Screen.h / 2) << 4), SCE_GS_UV);
            PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((int)((x + (u32)Screen.w) << 4) + (int)dx, (int)((y + (u32)Screen.h) << 4) + (int)dy, 0xFFFFFF), SCE_GS_XYZ2);
        }
    }

    if (power > 1.0f) {
        float rate = (power - 1.0f) * 25.0f;
        if (rate > 255.0f) {
            rate = 255.0f;
        }
        rate *= 0.25f;
        u8 alpha = (u8)rate;
        if (rate > 0.0f) {
            filter01_copy_frame(otw);
            PutQuad(otw->vif1_ptr, SCE_GS_SET_FRAME(fbp, fbw, 0, 0), SCE_GS_FRAME_2);
            PutQuad(otw->vif1_ptr, SCE_GS_SET_XYOFFSET(x << 4, y << 4), SCE_GS_XYOFFSET_2);
            PutQuad(otw->vif1_ptr, SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 1, 1, 0), SCE_GS_PRIM);
            PutQuad(otw->vif1_ptr, SCE_GS_SET_CLAMP(2, 2, 0, (u32)Screen.w / 2 - 1, 0, (u32)Screen.h / 2 - 1), SCE_GS_CLAMP_2);
            PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_2);
            PutQuad(otw->vif1_ptr, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
            PutQuad(otw->vif1_ptr, 0, SCE_GS_TEXFLUSH);
            PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX0(tbp, tbw, 0, tw, th, 1, 1, 0, 0, 0, 0, 1), SCE_GS_TEX0_2);
            PutQuad(otw->vif1_ptr, SCE_GS_SET_ALPHA(0, 1, 2, 1, alpha), SCE_GS_ALPHA_2);
            dx = dy = 4.0f;
        for (u32 i = 0; i < num; i++) {
            PutQuad(otw->vif1_ptr, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, (u32)Screen.h - 1), SCE_GS_SCISSOR_2);
            PutQuad(otw->vif1_ptr, SCE_GS_SET_UV(0, 0), SCE_GS_UV);
            PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x << 4) + (int)dx, (y << 4) + (int)dy, 0xFFFFFF), SCE_GS_XYZ3);
            PutQuad(otw->vif1_ptr, SCE_GS_SET_UV(((u32)Screen.w / 2) << 4, ((u32)Screen.h / 2) << 4), SCE_GS_UV);
            PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((int)((x + (u32)Screen.w) << 4) + (int)dx, (int)((y + (u32)Screen.h) << 4) + (int)dy, 0xFFFFFF), SCE_GS_XYZ2);
        }
        }
    }
}

/* Asks for the blur in this frame, from the distance z of the camera on. */
void Filter01SetParam_CamZ(u8 level, float power, float z, u8 type)
{
    if (z == 0.0f) {
        z = 0.01f;
    }
    z = -z;

    float near = ZNEAR;
    float far = ZFAR;
    float rate = 1.0f / (far - near);
    float a = -near * rate;
    float b = -(far * near) * rate;
    float depth = a * z + b;
    float w = -z;
    float inv = 1.0f / w;
    depth = depth * z_scale;
    float value = inv * depth + z_offset;
    Filter01SetParam(level, power, (u32)(value * 65535.0f), type);
}

void Filter01SetParam(u8 level, float power, int z, u8 type)
{
    FILTER01::FIL01FREE* free = (FILTER01::FIL01FREE*)g_filter.get(FILTER_NO_01)->work;

    free->use = 1;
    free->level = level;
    free->power = power;
    free->z = z;
    free->type = type;
}
