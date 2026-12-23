/* The fog, by the depth of each point. */
#include "filter0c.h"
#include "libc.h"
#include "main.h"
#include "ps2global.h"
#include "ps2otw.h"
#include "libgraph.h"
#include "vu0packet.h"

struct FILTER0C::FIL0CFREE {
    _GXFogType type;      /* 0x00 */
    float start;            /* 0x04 */
    float end;              /* 0x08 */
    float near;             /* 0x0C */
    float far;              /* 0x10 */
    float field_0x14;       /* 0x14: copy of start */
    float field_0x18;       /* 0x18: copy of end */
    _GXColor color;       /* 0x1C */
    _GXFogType sky_type;  /* 0x20 */
    _GXColor sky_color;   /* 0x24 */
};

void FILTER0C::Init()
{
    FIL0CFREE* free = (FIL0CFREE*)work;

    free->type = GX_FOG_NONE;
    free->start = 0.0f;
    free->end = 0.0f;
    free->near = 0.0f;
    free->far = 0.0f;
    free->color.r = 0;
    free->color.g = 0;
    free->color.b = 0;
    free->color.a = 0;
    free->field_0x14 = 458752.0f;
    free->field_0x18 = 458752.0f;
}

void FILTER0C::Trans()
{
    FIL0CFREE* free = (FIL0CFREE*)work;

    if (free->type) {
        OTW otw;
        otw.Append((void*)0xCDCDCDCD, Render, OT_TYPE_0C, 0);
    }
}

/* Lays the fog over the picture: the depth of each point is the index into a table of 256 colours. */
void FILTER0C::Draw()
{
    FIL0CFREE* free = (FIL0CFREE*)work;
    u32 fbw = 8;
    u16 w = 512;
    u16 h = 448;
    u16 x = 0x700;
    u16 y = 0x720;
    u32 zbp = 0xE0;
    u32 zpsm = 0x31;
    u32 fbp = 0x70;
    u16 tbp = 0xE00;
    u32 tw = 9;
    u32 th = 9;

    if (create_depth_map == 0) {
        depth_map();
    }
    set_parameter(free->type, free->start, free->end, ZNEAR, ZFAR, free->color, free->sky_type, free->sky_color);

    OTW otw;
    otw.Open();
    trans_clut(&otw, 0x3FE0, clut);
    dma_str(&otw);
    gif_str(&otw, 1, 0xE);
    PutQuad(otw.vif1_ptr, 0, SCE_GS_TEXFLUSH);
    PutQuad(otw.vif1_ptr, SCE_GS_SET_CLAMP(2, 2, 0, w - 1, 1, h - 1), SCE_GS_CLAMP_2);
    PutQuad(otw.vif1_ptr, SCE_GS_SET_ZBUF(zbp, zpsm, 1), SCE_GS_ZBUF_2);
    PutQuad(otw.vif1_ptr, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_2);
    PutQuad(otw.vif1_ptr, SCE_GS_SET_FRAME(fbp, fbw, 0, 0xFF000000), SCE_GS_FRAME_2);
    PutQuad(otw.vif1_ptr, SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 1, 1, 0), SCE_GS_PRIM);
    PutQuad(otw.vif1_ptr, 0, SCE_GS_TEX1_2);
    PutQuad(otw.vif1_ptr, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), SCE_GS_ALPHA_2);
    PutQuad(otw.vif1_ptr, 1, SCE_GS_COLCLAMP);
    PutQuad(otw.vif1_ptr, SCE_GS_SET_TEX0(tbp, fbw, 0x1B, tw, th, 1, 1, 0x3FE0, 0, 0, 0, 1), SCE_GS_TEX0_2);
    for (u32 i = 0; i < fbw * 2; i++) {
        PutQuad(otw.vif1_ptr, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, mEnv.y, mEnv.y + mEnv.h - 1), SCE_GS_SCISSOR_2);
        PutQuad(otw.vif1_ptr, SCE_GS_SET_UV(8, 8), SCE_GS_UV);
        PutQuad(otw.vif1_ptr, SCE_GS_SET_XYZ(x << 4, y << 4, 0xFFFFFF), SCE_GS_XYZ3);
        PutQuad(otw.vif1_ptr, SCE_GS_SET_UV((w << 4) + 9, (h << 4) + 9), SCE_GS_UV);
        PutQuad(otw.vif1_ptr, SCE_GS_SET_XYZ((x + w) << 4, (y + h) << 4, 0xFFFFFF), SCE_GS_XYZ2);
    }
    paint_over(&otw, 0x3F800000, 0, 0, 0, 0, BUFF_SCREEN, 1, 0xFFFFFF);
    gif_end(&otw);
    dma_end(&otw);
    end_fil(&otw);
    otw.Close();
}

void FILTER0C::Render(void*)
{
    g_filter.get(FILTER_NO_0C)->Draw();
}

/* Fills the table: for each of 256 depths the colour of the fog, its alpha says how thick it is. */
void FILTER0C::set_parameter(_GXFogType type, float start, float end, float near, float far, _GXColor color,
                             _GXFogType sky_type, _GXColor sky_color)
{
    static float zscale = 16.0f;
    static int hyperbola = 1;
    static float alpha;
    static float rate;
    static float dist;
    static u32 depth;
    u32 buff[256];

    for (u32 i = 0; i < 256; i++) {
        depth = (u32)(g_zmax / zscale * (255.0f - i) / 255.0f);
        dist = (far * g_zmax * near - far * g_zmin * near) / ((far - near) * depth + near * g_zmax - far * g_zmin);
        if (type != GX_FOG_EXP) {
            alpha = (dist - start) * 128.0f / (end - start);
        } else {
            rate = (dist - start) / (end - start);
            if (hyperbola == 0) {
                if (rate < 0.0f) {
                    rate = 0.0f;
                }
                alpha = (1.0 - pow(2.0, rate * -8.0f)) * 128.0;
            } else if (rate < 0.0f) {
                alpha = 0.0f;
            } else {
                alpha = (1.1f * (1.0f - 1.1f) / (rate - (1.0f - 1.1f)) + 1.1f) * 128.0f;
            }
        }
        if (alpha < 0.0f) {
            alpha = 0.0f;
        }
        if (alpha > 128.0f) {
            alpha = 128.0f;
        }
        buff[i] = ((int)(color.a * alpha / 128.0f) << 24) | (color.b << 16) | (color.g << 8) | color.r;
    }
    if (sky_type) {
        buff[255] = (sky_color.a << 24) | (sky_color.b << 16) | (sky_color.g << 8) | sky_color.r;
    }
    convert_clut_csm(buff, clut);
}

void PS2FogSet(_GXFogType type, float start, float end, float near, float far, _GXColor color)
{
    FILTER0C::FIL0CFREE* free = (FILTER0C::FIL0CFREE*)g_filter.get(FILTER_NO_0C)->work;

    free->type = type;
    if (type) {
        free->near = near;
        free->far = far;
        free->start = start;
        free->end = end;
        free->color = color;
        free->field_0x14 = start;
        free->field_0x18 = end;
    }
}

void PS2SkyFogSet(_GXFogType type, _GXColor color)
{
    FILTER0C::FIL0CFREE* free = (FILTER0C::FIL0CFREE*)g_filter.get(FILTER_NO_0C)->work;

    free->sky_type = type;
    free->sky_color = color;
}

int FogStatus()
{
    FILTER0C::FIL0CFREE* free = (FILTER0C::FIL0CFREE*)g_filter.get(FILTER_NO_0C)->work;

    return free->type != GX_FOG_NONE;
}
