/* Blurs the picture with the one before, spreads it from a point, or changes its contrast. */
#include "filter00.h"
#include "global.h"
#include "main_sub.h"
#include "ps2otw.h"
#include "libgraph.h"
#include "vu0packet.h"

struct FILTER00::FIL00FREE {
    u8 alpha;          /* 0x00: how much of the old picture stays */
    u8 type;           /* 0x01: 1 = it also moves outwards, 2 = it is subtracted */
    u8 power;          /* 0x02 */
    u8 spread_priority; /* 0x03: of the request for this frame */
    int spread;        /* 0x04: the picture is added onto itself, enlarged */
    u8 spread_r;       /* 0x08 */
    u8 spread_g;
    u8 spread_b;
    u8 spread_alpha;
    u8 spread_blend;   /* 0x0C */
    u8 contrast_type;  /* 0x0D */
    u8 contrast_level; /* 0x0E */
    u8 contrast_base;  /* 0x0F */
    float spread_x;      /* 0x10: the centre, 0 to 1 */
    float spread_y;      /* 0x14 */
    float spread_scale;  /* 0x18 */
    float spread_num;    /* 0x1C */
};

void FILTER00::Init()
{
    FIL00FREE* free = (FIL00FREE*)work;

    free->alpha = 0;
    free->type = 0;
    free->spread_priority = 0;
    free->spread = 0;
    free->spread_x = 0.0f;
    free->spread_y = 0.0f;
    free->spread_scale = 0.0f;
    free->spread_num = 1.0f;
    free->contrast_type = 0;
    free->contrast_level = 0;
    free->contrast_base = 0;
}

void FILTER00::Trans()
{
    if (use_blur && Render_checkBlurPermission()) {
        OTW otw;
        otw.Append((void*)0xCDCDCDCD, Render, OT_TYPE_0C, 0);
    }
}

void FILTER00::Draw()
{
    FIL00FREE* free = (FIL00FREE*)work;

    if (free->alpha == 0 && free->spread == 0 && free->contrast_type == 0) {
        STA_OFF(STATUS_FLAG_0C);
        return;
    }

    OTW otw;
    otw.Open();
    dma_str(&otw);
    gif_str(&otw, 1, 0xE);
    if (STA_CK(STATUS_FLAG_0C)) {
        filer_setting(&otw);
        if (free->alpha) {
            blur_render(&otw, free);
        }
        if (free->spread) {
            eff_spread(&otw, free);
        }
    }
    copy_frame(&otw, (u32)Screen.w / 2, (u32)Screen.h / 2, BUFF_0);
    if (free->contrast_type) {
        contrast(&otw, free);
    }
    gif_end(&otw);
    dma_end(&otw);
    end_fil(&otw);
    otw.Close();
    STA_ON(STATUS_FLAG_0C);
}

void FILTER00::blur_render(OTW* otw, FIL00FREE* free)
{
    if (free->type == 2) {
        paint_over(otw, 0x3F800000, free->power, free->power, free->power, 0x80, BUFF_2, 0, 0);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_TEST(1, 1, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_2);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_ALPHA(0, 1, 2, 2, 0x80), SCE_GS_ALPHA_2);
    } else {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_ALPHA(0, 1, 2, 1, 0x80), SCE_GS_ALPHA_2);
    }
    PutQuad(otw->vif1_ptr, SCE_GS_SET_CLAMP(2, 2, 0, (u32)Screen.w / 2 - 1, 1, (u32)Screen.h / 2 - 1), SCE_GS_CLAMP_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 1, 1, 0), SCE_GS_PRIM);
    PutQuad(otw->vif1_ptr, 1, SCE_GS_COLCLAMP);
    scan_frame(otw, BUFF_0, BUFF_2, 1, 1, 0);
    draw_scrn(otw, 0, 0, BUFF_0, BUFF_2, 0xFFFFFF, 1);

    int alpha = (free->alpha + 1) >> 1;
    if (free->type == 2) {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_ALPHA(0, 2, 2, 1, alpha), SCE_GS_ALPHA_2);
    } else {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_ALPHA(0, 1, 2, 1, alpha), SCE_GS_ALPHA_2);
    }
    scan_frame(otw, BUFF_2, BUFF_SCREEN, 1, 1, 0xFF000000);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
    if (free->type == 1) {
        float move = free->power / 1024.0f;
        PutQuad(otw->vif1_ptr, SCE_GS_SET_PRIM(4, 0, 1, 0, 1, 0, 0, 1, 0), SCE_GS_PRIM);
        draw_scrn(otw, move, move * 0.875f, 1.0f - move, 0.875f - move * 0.875f, BUFF_SCREEN);
    } else {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 1, 1, 0), SCE_GS_PRIM);
        draw_scrn(otw, 16, 16, BUFF_2, BUFF_SCREEN, 0xFFFFFF, 0);
    }
}

void FILTER00::eff_spread(OTW* otw, FIL00FREE* free)
{
    u64 blend[6] = {
        SCE_GS_SET_ALPHA(0, 1, 2, 1, free->spread_alpha),
        SCE_GS_SET_ALPHA(0, 2, 2, 1, free->spread_alpha),
        SCE_GS_SET_ALPHA(0, 2, 2, 1, 0x80),
        SCE_GS_SET_ALPHA(0, 2, 2, 1, 0x80),
        SCE_GS_SET_ALPHA(0, 2, 1, 2, 0x80),
        SCE_GS_SET_ALPHA(0, 1, 2, 1, 0x80),
    };

    for (u32 i = 0; i < free->spread_num; i++) {
        scan_frame(otw, BUFF_0, BUFF_SCREEN, 1, 0, 0xFF000000);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_RGBAQ(free->spread_r, free->spread_g, free->spread_b, 0x80, 0x3F800000), SCE_GS_RGBAQ);
        PutQuad(otw->vif1_ptr, blend[free->spread_blend], SCE_GS_ALPHA_2);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_PRIM(4, 0, 1, 0, 1, 0, 0, 1, 0), SCE_GS_PRIM);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_CLAMP(2, 2, 0, (u32)Screen.w / 2 - 1, 1, (u32)Screen.h / 2 - 1), SCE_GS_CLAMP_2);

        float scale = free->spread_scale;
        float x = free->spread_x;
        float y = -free->spread_y;
        if (x < 0.0f) {
            x = 0.0f;
        }
        if (y < 0.0f) {
            y = 0.0f;
        }
        if (x > 1.0f) {
            x = 1.0f;
        }
        if (y > 0.875f) {
            y = 0.875f;
        }
        float right = 1.0f - x;
        float below = 0.875f - y;
        draw_scrn(otw, scale * x, scale * 0.875f * y, 1.0f - scale * right, 0.875f - scale * below * 0.875f, BUFF_SCREEN);
        if (free->spread_num != 1.0f && i != free->spread_num - 1.0f) {
            copy_frame(otw, (u32)Screen.w / 2, (u32)Screen.h / 2, BUFF_0);
        }
    }
    free->spread = 0;
    free->spread_priority = 0;
}

void FILTER00::contrast(OTW* otw, FIL00FREE* free)
{
    u16 x = 0x700;
    u16 y = 0x720;
    u16 bright = 0x80;
    u16 level = free->contrast_level;

    switch (free->contrast_type) {
    case 1:
        bright = 0x80;
        level = free->contrast_level > 0x80 ? 0x80 : free->contrast_level;
        break;
    case 2:
        bright = 0xFF;
        level = free->contrast_level > 0x80 ? 0x80 : free->contrast_level;
        break;
    case 3:
        bright = 0xFF;
        level += 0x80;
        if (level > 0xFF) {
            level = 0xFF;
        }
        if (level < 0x80) {
            level = 0x80;
        }
        break;
    }
    bright >>= 1;
    level >>= 1;

    paint_over(otw, 0x3F800000, free->contrast_base, free->contrast_base, free->contrast_base, 0x80, BUFF_2, 0, 0);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_CLAMP(2, 2, 0, (u32)Screen.w / 2 - 1, 1, (u32)Screen.h / 2 - 1), SCE_GS_CLAMP_2);
    PutQuad(otw->vif1_ptr, 1, SCE_GS_COLCLAMP);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEST(1, 1, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_ALPHA(0, 1, 2, 2, 0x80), SCE_GS_ALPHA_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 1, 1, 0), SCE_GS_PRIM);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
    scan_frame(otw, BUFF_0, BUFF_2, 1, 1, 0);
    draw_scrn(otw, 0, 0, BUFF_0, BUFF_2, 0xFFFFFF, 1);

    PutQuad(otw->vif1_ptr, SCE_GS_SET_PRIM(6, 0, 0, 0, 1, 0, 1, 1, 0), SCE_GS_PRIM);
    PutQuad(otw->vif1_ptr, 0, SCE_GS_TEX1_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, bright, 0x3F800000), SCE_GS_RGBAQ);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_ALPHA(1, 2, 0, 2, 0), SCE_GS_ALPHA_2);
    for (u32 i = 0; i < mEnv.fbw * 2; i++) {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, mEnv.height - 1), SCE_GS_SCISSOR_2);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ(x << 4, y << 4, 0xFFFFFF), SCE_GS_XYZ3);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x + mEnv.width) << 4, (y + mEnv.height) << 4, 0xFFFFFF), SCE_GS_XYZ2);
    }

    scan_frame(otw, BUFF_2, BUFF_SCREEN, 1, 1, 0xFF000000);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 1, 1, 0), SCE_GS_PRIM);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_ALPHA(0, 2, 2, 1, level), SCE_GS_ALPHA_2);
    draw_scrn(otw, 16, 16, BUFF_2, BUFF_SCREEN, 0xFFFFFF, 0);
}

void FILTER00::Render(void*)
{
    g_filter.get(FILTER_NO_00)->Draw();
}

void Filter00SetContrast(u8 type, u8 level, u8 base)
{
    FILTER00::FIL00FREE* free = (FILTER00::FIL00FREE*)g_filter.get(FILTER_NO_00)->work;

    free->contrast_type = type;
    free->contrast_level = level;
    free->contrast_base = base;
}

void Filter00SetAlpha(u8 alpha)
{
    FILTER00::FIL00FREE* free = (FILTER00::FIL00FREE*)g_filter.get(FILTER_NO_00)->work;

    free->alpha = alpha;
}

void Filter00SetPower(s8 power)
{
    FILTER00::FIL00FREE* free = (FILTER00::FIL00FREE*)g_filter.get(FILTER_NO_00)->work;

    free->power = power;
}

void Filter00SetType(u8 type)
{
    if (type > 2) {
        return;
    }

    FILTER00::FIL00FREE* free = (FILTER00::FIL00FREE*)g_filter.get(FILTER_NO_00)->work;

    free->type = type;
}

void Filter00SetAddSpread(u8 priority, int on, u8 r, u8 g, u8 b, u8 alpha, u8 blend, float x, float y, float scale, u32 num)
{
    FILTER00::FIL00FREE* free = (FILTER00::FIL00FREE*)g_filter.get(FILTER_NO_00)->work;

    if (free->spread_priority >= priority) {
        free->spread_priority = priority;
        free->spread = on != 0;
        free->spread_r = r;
        free->spread_g = g;
        free->spread_b = b;
        free->spread_alpha = alpha;
        free->spread_blend = blend;
        free->spread_x = x;
        free->spread_y = y;
        free->spread_scale = scale;
        free->spread_num = num;
    }
}
