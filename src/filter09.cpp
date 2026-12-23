/* Lays an older picture of the screen over the new one. */
#include "filter09.h"
#include "main_sub.h"
#include "ps2otw.h"
#include "libgraph.h"
#include "vu0packet.h"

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
        otw.Append((void*)0xCDCDCDCD, Render, OT_TYPE_0C, 7);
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
    float z = 65530.0f;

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

/* Draws the picture over the screen, larger by grow at each side. */
void FILTER09::draw_scrn(OTW* otw, float z, u8 alpha, float grow)
{
    u16 x = 0x700;
    u16 y = 0x720;
    u16 w = 512;
    u16 h = 448;
    float fbp = 112.0f;
    u32 fbw = 8;
    float zbp = 224.0f;
    u32 zpsm = 0x31;

    /* FAKE: the game converts fbp and zbp while it runs; without a border here the compiler does it beforehand */
    do {
    } while (0);
    PutQuad(otw->vif1_ptr, 0, SCE_GS_TEXFLUSH);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_FRAME(fbp, fbw, 0, 0xFF000000), SCE_GS_FRAME_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_ZBUF(zbp, zpsm, 1), SCE_GS_ZBUF_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEST(1, 1, 0, 3, 0, 0, 1, 1), SCE_GS_TEST_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), SCE_GS_ALPHA_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_CLAMP(2, 2, 0, 511, 0, 447), SCE_GS_CLAMP_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX0(mEnv.tbp[0], mEnv.fbw, 0, mEnv.tw, mEnv.th, 0, 0, 0, 0, 0, 0, 0), SCE_GS_TEX0_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000), SCE_GS_RGBAQ);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_PRIM(4, 1, 1, 0, 1, 0, 0, 1, 0), SCE_GS_PRIM);
    float bottom = 0.875f;
    float dx = grow * 0.8f;
    float dy = grow * (448.0f / 480.0f);
    for (u32 i = 0; i < 8; i++) {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, mEnv.y, mEnv.h - 1), SCE_GS_SCISSOR_2);
        AddST(otw->vif1_ptr, 0.0f, 0.0f);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x - (u32)dx) << 4, (y - (u32)dy) << 4, z), SCE_GS_XYZ3);
        AddST(otw->vif1_ptr, 1.0f, 0.0f);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x + w + (u32)dx) << 4, (y - (u32)dy) << 4, z), SCE_GS_XYZ3);
        AddST(otw->vif1_ptr, 0.0f, bottom);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x - (u32)dx) << 4, (y + h + (u32)dy) << 4, z), SCE_GS_XYZ2);
        AddST(otw->vif1_ptr, 1.0f, bottom);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x + w + (u32)dx) << 4, (y + h + (u32)dy) << 4, z), SCE_GS_XYZ2);
    }
}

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
