#include "filter09.h"
#include "main_sub.h"
#include "ps2otw.h"
#include "libgraph.h"
#include "vu0packet.h"
#include "include_asm.h"

struct FILTER09::FIL09FREE {
    int use;        /* 0x00 */
    int afterimage; /* 0x04: the result is the picture of the next frame */
    int capture;    /* 0x08: take a new picture */
};

void FILTER09::Init()
{
    FIL09FREE* free = (FIL09FREE*)work;

    free->use = 0;
    free->capture = 0;
}

void FILTER09::Trans()
{
    if (Render_checkBlurPermission()) {
        OTW otw;
        otw.Append((void*)0xCDCDCDCD, Render, (OT_TYPE)12, 7);
    }
}

void FILTER09::Draw()
{
    FIL09FREE* free = (FIL09FREE*)work;

    if (free->use) {
        OTW otw;
        otw.Open();
        dma_str(&otw);
        gif_str(&otw, 1, 0xE);
        fade_render(free, &otw);
        gif_end(&otw);
        dma_end(&otw);
        end_fil(&otw);
        otw.Close();
    }
}

void FILTER09::fade_render(FIL09FREE* free, OTW* otw)
{
    f32 z = 65530.0f;

    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_2);
    if (free->capture == 1) {
        copy_frame(otw, (u32)Screen.w / 2, (u32)Screen.h / 2, BUFF_0);
        free->capture = 0;
    }
    draw_scrn(otw, z, 0x80, 1.0f);
    if (free->afterimage == 1) {
        draw_scrn(otw, z, 0x40, 20.0f);
        copy_frame(otw, (u32)Screen.w / 2, (u32)Screen.h / 2, BUFF_0);
    }
}

INCLUDE_ASM(draw_scrn__8FILTER09P3OTWfUcf);

void FILTER09::Render(void*)
{
    g_filter.get(FILTER_NO_09)->Draw();
}

void Filter09GetEFB()
{
    FILTER09::FIL09FREE* free = (FILTER09::FIL09FREE*)g_filter.get(FILTER_NO_09)->work;

    free->capture = 1;
}

void Filter09SetbUse(int use, int afterimage)
{
    FILTER09::FIL09FREE* free = (FILTER09::FIL09FREE*)g_filter.get(FILTER_NO_09)->work;

    free->use = use != 0;
    free->afterimage = afterimage != 0;
}

int Filter09GetbUse()
{
    FILTER* filter = g_filter.get(FILTER_NO_09);

    if (filter == NULL) {
        return 0;
    }
    return ((FILTER09::FIL09FREE*)filter->work)->use;
}
