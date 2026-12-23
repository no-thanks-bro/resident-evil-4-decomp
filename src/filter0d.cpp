/* Lays a picture of the screen, taken once and blurred, over the new ones. */
#include "filter0d.h"
#include "main_sub.h"
#include "ps2otw.h"
#include "libgraph.h"
#include "vu0packet.h"

struct FILTER0D::FIL0DFREE {
    u8 alpha;       /* 0x00: how much of the old picture stays */
    u8 field_0x01;
    u8 field_0x02;
    u8 field_0x03;
    u8 field_0x04;
    u8 field_0x05;
    int capture;    /* 0x08: take a new picture */
};

void FILTER0D::Init()
{
    FIL0DFREE* free = (FIL0DFREE*)work;

    free->alpha = 0x80;
    free->field_0x01 = 0;
    free->field_0x03 = 0;
    free->field_0x04 = 0;
    free->field_0x05 = 0;
    free->capture = 0;
}

void FILTER0D::Trans()
{
    if (use_blur != 1 && Render_checkBlurPermission()) {
        OTW otw;
        otw.Append((void*)0xCDCDCDCD, Render, (OT_TYPE)12, 0);
    }
}

void FILTER0D::Draw()
{
    FIL0DFREE* free = (FIL0DFREE*)work;
    OTW otw;

    otw.Open();
    dma_str(&otw);
    gif_str(&otw, 1, 0xE);
    filer_setting(&otw);
    if (free->capture == 1) {
        copy_frame(&otw, (u32)Screen.w / 2, (u32)Screen.h / 2, BUFF_0);
        free->capture = 0;
    }
    if (free->alpha) {
        blur_render(&otw, free);
    }
    gif_end(&otw);
    dma_end(&otw);
    end_fil(&otw);
    otw.Close();
}

void FILTER0D::blur_render(OTW* otw, FIL0DFREE* free)
{
    PutQuad(otw->vif1_ptr, SCE_GS_SET_ALPHA(0, 1, 2, 1, 0x80), SCE_GS_ALPHA_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 1, 1, 0), SCE_GS_PRIM);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_CLAMP(2, 2, 0, (u32)Screen.w / 2 - 1, 1, (u32)Screen.h / 2 - 1), SCE_GS_CLAMP_2);
    PutQuad(otw->vif1_ptr, 1, SCE_GS_COLCLAMP);
    scan_frame(otw, BUFF_0, BUFF_2, 1, 1, 0);
    draw_scrn(otw, 0, 0, BUFF_0, BUFF_2, 0xFFFFFF, 0);

    PutQuad(otw->vif1_ptr, SCE_GS_SET_ALPHA(0, 1, 2, 1, free->alpha), SCE_GS_ALPHA_2);
    scan_frame(otw, BUFF_2, BUFF_SCREEN, 1, 1, 0xFF000000);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 1, 1, 0), SCE_GS_PRIM);
    draw_scrn(otw, 16, 16, BUFF_2, BUFF_SCREEN, 0xFFFFFF, 0);
}

void FILTER0D::Render(void*)
{
    g_filter.get(FILTER_NO_0D)->Draw();
}

void Filter0dCapture()
{
    FILTER0D* filter = (FILTER0D*)g_filter.get(FILTER_NO_0D);
    FILTER0D::FIL0DFREE* free = (FILTER0D::FIL0DFREE*)filter->work;

    free->capture = 1;
}
