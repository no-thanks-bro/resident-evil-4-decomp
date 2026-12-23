/* The filters over the whole picture: what they have in common, and their list. */
#include "filter.h"
#include "filter00.h"
#include "filter01.h"
#include "filter03.h"
#include "filter06.h"
#include "filter07.h"
#include "filter09.h"
#include "filter0a.h"
#include "filter0c.h"
#include "filter0d.h"
#include "libdma.h"
#include "libgraph.h"
#include "main_sub.h"
#include "pad.h"
#include "ps2_dealtim2.h"
#include "ps2global.h"
#include "ps2otw.h"
#include "vu0packet.h"

#define FILTER_MAX 10

int filter_test = 0;
FILTER_LIST g_filter;
FILTER::FILENV FILTER::mEnv;
int FILTER::use_blur;
int FILTER::create_depth_map;
u32 FILTER::depth_clut[256];

void FILTER::FILENV::Setting()
{
    u32 size = width * height * PSM_size(0) / 256;

    y = 0;
    h = 448;
    tbp[0] = 0x2A00;
    tbp[1] = tbp[0] + size;
    tbp[2] = tbp[1] + size;
    tbp[3] = tbp[2] + size;
    fbp[0] = tbp[0] / 32;
    fbp[1] = tbp[1] / 32;
    fbp[2] = tbp[2] / 32;
    fbp[3] = tbp[3] / 32;
}

int FilterInit()
{
    FILTER::mEnv.Setting();
    g_filter.init(FILTER_MAX + 1);
    for (u32 i = 0; i < FILTER_MAX; i++) {
        FILTER* filter;
        switch (i) {
        case FILTER_NO_00:
            filter = new FILTER00;
            break;
        case FILTER_NO_03:
            filter = new FILTER03;
            break;
        case FILTER_NO_01:
            filter = new FILTER01;
            break;
        case FILTER_NO_0C:
            filter = new FILTER0C;
            break;
        case FILTER_NO_09:
            filter = new FILTER09;
            break;
        case FILTER_NO_06:
            filter = new FILTER06;
            break;
        case FILTER_NO_ADJUST:
            filter = new ADJUSTSCREEN;
            break;
        case FILTER_NO_07:
            filter = new FILTER07;
            break;
        case FILTER_NO_0A:
            filter = new FILTER0A;
            break;
        case FILTER_NO_0D:
            filter = new FILTER0D;
            break;
        }
        filter->Init();
        g_filter.add(filter);
    }
    return 1;
}

int FilterRoomInit()
{
    FILTER::use_blur = 1;
    for (u32 i = 0; i < FILTER_MAX; i++) {
        FILTER* filter = g_filter.get(i);
        if (filter) {
            filter->Init();
        }
    }
    return 1;
}

void FilterTrans()
{
    if (Joy[0].trg & 0x8000) {
        filter_test ^= 1;
    }
    if (!Render_checkBlurPermission()) {
        return;
    }
    if (Screen.w != 512.0f || Screen.h != 448.0f) {
        return;
    }
    if (Filter09GetbUse()) {
        return;
    }

    FILTER::ClearStcl(0, 0, 0, 0, FILTER::BUFF_1);
    FILTER::create_depth_map = 0;
    g_filter.get(FILTER_NO_00)->Trans();
    g_filter.get(FILTER_NO_06)->Trans();
    g_filter.get(FILTER_NO_01)->Trans();
    g_filter.get(FILTER_NO_07)->Trans();
    g_filter.get(FILTER_NO_0A)->Trans();
    g_filter.get(FILTER_NO_03)->Trans();
    g_filter.get(FILTER_NO_0D)->Trans();
}

/* Draws one buffer into another, in 1 << shift stripes for each 64 pixels. */
void FILTER::draw_scrn(OTW* otw, int u, int v, BUFFTYPE src, BUFFTYPE dst, u32 z, u32 shift)
{
    u16 src_w;
    u16 src_h;
    u16 dst_w;
    u16 dst_h;
    u16 top;
    u16 bottom;
    u16 fbw;

    if (src < BUFF_SCREEN) {
        src_w = mEnv.width;
        src_h = mEnv.height;
    } else {
        src_w = 512;
        src_h = 448;
    }
    if (dst < BUFF_SCREEN) {
        dst_w = mEnv.width;
        dst_h = mEnv.height;
        top = 0;
        bottom = dst_h;
        fbw = mEnv.fbw;
    } else {
        dst_w = 512;
        dst_h = 448;
        top = mEnv.y;
        bottom = mEnv.h;
        fbw = 8;
    }

    u16 x = 0x700;
    u16 y = 0x720;
    u32 step = 64 >> shift;
    for (int i = 0; i < fbw << shift; i++) {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_SCISSOR(i * step, i * step + step - 1, top, bottom - 1), SCE_GS_SCISSOR_2);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_UV(u, v), SCE_GS_UV);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ(x << 4, y << 4, z), SCE_GS_XYZ3);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_UV((src_w << 4) + u + 1, (src_h << 4) + v + 1), SCE_GS_UV);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x + dst_w) << 4, (y + dst_h) << 4, z), SCE_GS_XYZ2);
    }
}

/* The same with the part of the picture given by its corners, from 0 to 1. */
void FILTER::draw_scrn(OTW* otw, float s0, float t0, float s1, float t1, BUFFTYPE dst)
{
    u16 w, h, top, bottom, fbw;
    if (dst < BUFF_SCREEN) {
        w = mEnv.width;
        h = mEnv.height;
        top = 0;
        bottom = h;
        fbw = mEnv.fbw;
    } else {
        w = 512;
        h = 448;
        top = mEnv.y;
        bottom = mEnv.h;
        fbw = 8;
    }
    u16 x = 0x700;
    u16 y = 0x720;
    for (u32 i = 0; i < fbw; i++) {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, top, bottom - 1), SCE_GS_SCISSOR_2);
        AddST(otw->vif1_ptr, s0, t0);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ(x << 4, y << 4, 0), SCE_GS_XYZ3);
        AddST(otw->vif1_ptr, s1, t0);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x + w) << 4, y << 4, 0), SCE_GS_XYZ3);
        AddST(otw->vif1_ptr, s0, t1);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ(x << 4, (y + h) << 4, 0), SCE_GS_XYZ2);
        AddST(otw->vif1_ptr, s1, t1);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x + w) << 4, (y + h) << 4, 0), SCE_GS_XYZ2);
    }
}

void FILTER::filer_setting(OTW* otw)
{
    float zbp = 336.0f;
    u32 zpsm = 0x31;

    /* FAKE: the game converts zbp while it runs; without a border here the compiler does it beforehand */
    do {
    } while (0);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_ZBUF(zbp, zpsm, 1), SCE_GS_ZBUF_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_2);
}

/* Sets which buffer is read and which one is drawn to. */
void FILTER::scan_frame(OTW* otw, BUFFTYPE src, BUFFTYPE dst, u32 smooth, u16 tfx, u32 mask)
{
    u32 tbp;
    u16 tbw;
    u16 tw;
    u16 th;
    u32 fbp;
    u16 fbw;

    if (src < BUFF_SCREEN) {
        tbp = mEnv.tbp[src];
        tbw = mEnv.fbw;
        tw = mEnv.tw;
        th = mEnv.th;
    } else {
        tbp = 0xE00;
        tbw = 8;
        tw = 9;
        th = 9;
    }
    if (dst < BUFF_SCREEN) {
        fbp = mEnv.fbp[dst];
        fbw = mEnv.fbw;
    } else {
        fbp = 0x70;
        fbw = 8;
    }

    PutQuad(otw->vif1_ptr, SCE_GS_SET_FRAME(fbp, fbw, 0, mask), SCE_GS_FRAME_2);
    if (smooth) {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_2);
    } else {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX1(0, 0, 0, 0, 0, 0, 0), SCE_GS_TEX1_2);
    }
    PutQuad(otw->vif1_ptr, 0, SCE_GS_TEXFLUSH);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX0(tbp, tbw, 0, tw, th, 1, tfx, 0, 0, 0, 0, 1), SCE_GS_TEX0_2);
}

/* Copies the screen into a buffer, w x h pixels large; 0 = as large as it is. */
void FILTER::copy_frame(OTW* otw, u32 w, u32 h, BUFFTYPE dst)
{
    u16 x = 0x700;
    u16 y = 0x720;
    u16 src_w = 512;
    u16 src_h = 448;
    u32 zbp = 0xE0;
    u32 zpsm = 0x31;
    u16 fbw;
    u16 fbh;

    if (w == 0) {
        w = 512;
        fbw = 8;
    } else {
        fbw = w / 64;
    }
    /* FAKE: nothing uses fbh, but without it the compiler makes a conditional move here */
    fbh = h / 64;
    if (h == 0) {
        h = 448;
        fbh = 7;
    }

    PutQuad(otw->vif1_ptr, SCE_GS_SET_FRAME(mEnv.fbp[dst], fbw, 0, 0), SCE_GS_FRAME_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_ZBUF(zbp, zpsm, 1), SCE_GS_ZBUF_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_XYOFFSET(x << 4, y << 4), SCE_GS_XYOFFSET_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_PRIM(6, 0, 1, 0, 0, 0, 1, 1, 0), SCE_GS_PRIM);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_CLAMP(2, 2, 0, src_w - 1, 0, src_h - 1), SCE_GS_CLAMP_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX1(0, 0, 0, 0, 0, 0, 0), SCE_GS_TEX1_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
    PutQuad(otw->vif1_ptr, 0, SCE_GS_TEXFLUSH);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX0(0xE00, 8, 0, 9, 9, 1, 1, 0, 0, 0, 0, 1), SCE_GS_TEX0_2);
    for (int i = 0; i < fbw * 2; i++) {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, h - 1), SCE_GS_SCISSOR_2);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_UV(8, 8), SCE_GS_UV);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ(x << 4, y << 4, 0xFFFFFF), SCE_GS_XYZ3);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_UV((src_w << 4) + 9, (src_h << 4) + 9), SCE_GS_UV);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x + w) << 4, (y + h) << 4, 0xFFFFFF), SCE_GS_XYZ2);
    }
}

/* Copies a part of one buffer into another one, in another size. */
void FILTER::copy_screen(OTW* otw, BUFFTYPE src, u32 src_w, u32 src_h, BUFFTYPE dst, u32 dst_w, u32 dst_h, u32 mask)
{
    u32 zbp = 0xE0;
    u32 zpsm = 0x31;
    u16 tw = Calc_twh(src_w);
    u16 th = Calc_twh(src_h);
    u16 tbw = src_w / 64;
    u16 tbp;
    switch (src) {
    case BUFF_0:
    case BUFF_1:
    case BUFF_2:
    case BUFF_3:
        tbp = mEnv.tbp[src];
        break;
    case BUFF_SCREEN:
        tbp = 0xE00;
        break;
    default:
        tbp = mEnv.tbp[0];
        break;
    }
    u16 fbw = dst_w / 64;
    u16 fbp;
    switch (dst) {
    case BUFF_0:
    case BUFF_1:
    case BUFF_2:
    case BUFF_3:
        fbp = mEnv.fbp[dst];
        break;
    case BUFF_SCREEN:
        fbp = 0x70;
        break;
    default:
        fbp = mEnv.fbp[0];
        break;
    }
    u16 x = 0x800 - dst_w / 2;
    u16 y = 0x800 - dst_h / 2;

    PutQuad(otw->vif1_ptr, SCE_GS_SET_FRAME(fbp, fbw, 0, mask), SCE_GS_FRAME_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_ZBUF(zbp, zpsm, 1), SCE_GS_ZBUF_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_XYOFFSET(x << 4, y << 4), SCE_GS_XYOFFSET_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_PRIM(6, 0, 1, 0, 0, 0, 1, 1, 0), SCE_GS_PRIM);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_CLAMP(2, 2, 0, src_w - 1, 1, src_h - 1), SCE_GS_CLAMP_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX1(0, 0, 0, 0, 0, 0, 0), SCE_GS_TEX1_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
    PutQuad(otw->vif1_ptr, 0, SCE_GS_TEXFLUSH);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX0(tbp, tbw, 0, tw, th, 1, 1, 0, 0, 0, 0, 1), SCE_GS_TEX0_2);
    u32 num = dst_w / 32;
    for (u32 i = 0; i < num; i++) {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, dst_h - 1), SCE_GS_SCISSOR_2);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_UV(8, 8), SCE_GS_UV);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ(x << 4, y << 4, 0xFFFFFF), SCE_GS_XYZ3);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_UV((src_w << 4) + 9, (src_h << 4) + 9), SCE_GS_UV);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x + dst_w) << 4, (y + dst_h) << 4, 0xFFFFFF), SCE_GS_XYZ2);
    }
}

/* Fills a buffer, or with full the size of the screen in it, with one colour. */
void FILTER::paint_over(OTW* otw, u32 q, u8 r, u8 g, u8 b, u8 a, BUFFTYPE dst, u32 full, u32 mask)
{
    u16 x = 0x700;
    u16 y = 0x720;
    float zbp = 224.0f;
    u32 zpsm = 0x31;
    u32 fbp;
    u16 fbw;
    u16 w;
    u16 h;

    if (dst < BUFF_SCREEN) {
        fbp = mEnv.fbp[dst];
    } else {
        fbp = 0x70;
    }
    if (full) {
        fbw = 8;
        w = 512;
        h = 448;
    } else {
        fbw = mEnv.fbw;
        w = mEnv.width;
        h = mEnv.height;
    }

    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX1(0, 0, 0, 0, 0, 0, 0), SCE_GS_TEX1_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_ZBUF(zbp, zpsm, 1), SCE_GS_ZBUF_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_FRAME(fbp, fbw, 0, mask), SCE_GS_FRAME_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_PRIM(6, 0, 0, 0, 0, 0, 1, 1, 0), SCE_GS_PRIM);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_RGBAQ(r, g, b, a, q), SCE_GS_RGBAQ);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_2);
    for (int i = 0; i < fbw * 2; i++) {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, h - 1), SCE_GS_SCISSOR_2);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ(x << 4, y << 4, 0xFFFFFF), SCE_GS_XYZ3);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x + w) << 4, (y + h) << 4, 0xFFFFFF), SCE_GS_XYZ2);
    }
}

/* Moves the green of buffer 2 to where the alpha is read from. */
void FILTER::ga_convert(OTW* otw)
{
    u16 x = 0x700;
    u16 y = 0x720;
    u16 w = 512;
    u16 h = 448;
    u16 tw = 9;
    u16 th = 10;
    u32 num = w / 32;

    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX1(0, 0, 0, 0, 0, 0, 0), SCE_GS_TEX1_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEXA(0, 0, 0xFF), SCE_GS_TEXA);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX0(mEnv.tbp[2], w / 64, SCE_GS_PSMCT16, tw, th, 1, 1, 0, 0, 0, 0, 1), SCE_GS_TEX0_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_FRAME(mEnv.fbp[2], w / 64, SCE_GS_PSMCT16, 0x3FFF), SCE_GS_FRAME_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_CLAMP(2, 2, 0, w - 1, 0, h * 2 - 1), SCE_GS_CLAMP_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_PRIM(6, 0, 1, 0, 0, 0, 1, 1, 0), SCE_GS_PRIM);
    for (u32 i = 0; i < num; i++) {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, h * 2 - 1), SCE_GS_SCISSOR_2);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_UV(8, 8), SCE_GS_UV);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x + 8) << 4, y << 4, 0xFFFFFF), SCE_GS_XYZ3);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_UV((w << 4) + 9, ((h * 2) << 4) + 9), SCE_GS_UV);
        PutQuad(otw->vif1_ptr, SCE_GS_SET_XYZ((x + w + 8) << 4, (y + h * 2) << 4, 0xFFFFFF), SCE_GS_XYZ2);
    }
    PutQuad(otw->vif1_ptr, 0, SCE_GS_TEXFLUSH);
}

/* Makes a picture of the depth of the screen in buffer 2, in eight steps, and puts it to the alpha of the screen. */
void FILTER::depth_map()
{
    int fbw = 8;
    u16 x = 0x700;
    u16 y = 0x720;
    u16 w = 512;
    u16 h = 448;
    u16 tw = 9;
    u16 th = 9;
    OTW otw;

    otw.Open();
    dma_str(&otw);
    gif_str(&otw, 1, 0xE);
    paint_over(&otw, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, BUFF_2, 1, 0);
    PutQuad(&otw, SCE_GS_SET_TEX0(0x1C00, 8, SCE_GS_PSMZ24, tw, th, 1, 0, 0, 0, 0, 0, 1), SCE_GS_TEX0_2);
    PutQuad(&otw, SCE_GS_SET_FRAME(mEnv.fbp[2], (u16)fbw, 0, 0), SCE_GS_FRAME_2);
    PutQuad(&otw, SCE_GS_SET_CLAMP(2, 2, 0, 511, 0, 447), SCE_GS_CLAMP_2);
    PutQuad(&otw, SCE_GS_SET_ZBUF(0xE0, 0x31, 1), SCE_GS_ZBUF_2);
    PutQuad(&otw, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 2), SCE_GS_TEST_2);
    PutQuad(&otw, SCE_GS_SET_RGBAQ(0x10, 0x10, 0x10, 0x10, 0x10), SCE_GS_RGBAQ);
    PutQuad(&otw, SCE_GS_SET_PRIM(6, 0, 1, 0, 0, 0, 1, 1, 0), SCE_GS_PRIM);
    draw_scrn(&otw, 8, 8, BUFF_SCREEN, BUFF_SCREEN, 0x7FFFF, 1);
    PutQuad(&otw, 0, SCE_GS_TEXFLUSH);
    PutQuad(&otw, SCE_GS_SET_PRIM(6, 0, 0, 0, 1, 0, 1, 1, 0), SCE_GS_PRIM);
    PutQuad(&otw, SCE_GS_SET_RGBAQ(0, 0x20, 0, 0, 0), SCE_GS_RGBAQ);
    PutQuad(&otw, SCE_GS_SET_ALPHA(0, 2, 2, 1, 0x80), SCE_GS_ALPHA_2);
    for (u32 j = 1; j < 8; j++) {
        for (int i = 0; i < fbw * 2; i++) {
            PutQuad(&otw, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, h - 1), SCE_GS_SCISSOR_2);
            PutQuad(&otw, SCE_GS_SET_XYZ(x << 4, y << 4, (j << 16) - 1), SCE_GS_XYZ3);
            PutQuad(&otw, SCE_GS_SET_XYZ((x + w) << 4, (y + h) << 4, (j << 16) - 1), SCE_GS_XYZ2);
        }
    }
    ga_convert(&otw);
    gif_end(&otw);
    dma_end(&otw);

    u32 clut[256];
    for (u32 i = 0; i < 256; i++) {
        clut[i] = (i ^ 0x1F) << 24;
    }
    convert_clut_csm(clut, depth_clut);
    trans_clut(&otw, 0x3FE0, depth_clut);
    dma_str(&otw);
    gif_str(&otw, 1, 0xE);
    u32 fbp = 0x70;
    PutQuad(&otw, SCE_GS_SET_TEX0(mEnv.tbp[2], (u16)fbw, SCE_GS_PSMT8H, tw, th, 1, 1, 0x3FE0, 0, 0, 0, 1), SCE_GS_TEX0_2);
    PutQuad(&otw, SCE_GS_SET_FRAME(fbp, (u16)fbw, 0, 0xFFFFFF), SCE_GS_FRAME_2);
    PutQuad(&otw, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_2);
    PutQuad(&otw, SCE_GS_SET_PRIM(6, 0, 1, 0, 0, 0, 1, 1, 0), SCE_GS_PRIM);
    draw_scrn(&otw, 8, 8, BUFF_SCREEN, BUFF_SCREEN, 0xFFFFFF, 1);
    gif_end(&otw);
    dma_end(&otw);
    otw.Close();
    create_depth_map = 1;
}

/* Sends a table of 256 colours to the graphics memory. */
void FILTER::trans_clut(OTW* otw, u32 cbp, u32* clut)
{
    u64 pos = 0; /* from the start of the table to the start of the place */

    PutQuad(otw->vif1_ptr, DMA_CNT(6), VIF_FLUSHE, VIF_DIRECT(6));
    PutQuad(otw->vif1_ptr, SCE_GIF_SET_TAG(4, 0, 0, 0, 0, 1), 0xE);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_BITBLTBUF(0, 0, 0, cbp, 1, 0), SCE_GS_BITBLTBUF);
    PutQuad(otw->vif1_ptr, pos, SCE_GS_TRXPOS);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TRXREG(16, 16), SCE_GS_TRXREG);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TRXDIR(0), SCE_GS_TRXDIR);
    PutQuad(otw->vif1_ptr, SCE_GIF_SET_TAG(64, 0, 0, 0, 2, 0), 0);
    PutQuad(otw->vif1_ptr, DMA_REF(64, (u32)clut), VIF_FLUSHE, VIF_DIRECT(64));
    PutQuad(otw->vif1_ptr, DMA_CNT(2), VIF_FLUSHE, VIF_DIRECT(2));
    PutQuad(otw->vif1_ptr, SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 1), 0xE);
    PutQuad(otw->vif1_ptr, 0, SCE_GS_TEXFLUSH);
}

/* 32 colours of a table, by rows of 8: the graphics synthesizer has the second and the third row the other way round */
#define CLUT_ROW(n) (n), (n) + 1, (n) + 2, (n) + 3, (n) + 4, (n) + 5, (n) + 6, (n) + 7
#define CLUT_BLOCK(n) CLUT_ROW(n), CLUT_ROW((n) + 16), CLUT_ROW((n) + 8), CLUT_ROW((n) + 24)

/* Brings a table of colours into the order of the graphics synthesizer. */
void FILTER::convert_clut_csm(u32* src, u32* dst)
{
    static const u8 order[256] = {
        CLUT_BLOCK(0), CLUT_BLOCK(32), CLUT_BLOCK(64), CLUT_BLOCK(96),
        CLUT_BLOCK(128), CLUT_BLOCK(160), CLUT_BLOCK(192), CLUT_BLOCK(224)
    };

    int num = 256;
    int i = 0;
    do {
        dst[i] = src[order[i]];
        i++;
    } while (--num);
}

void FILTER::gif_str(OTW* otw, u8 eop, u64 regs)
{
    gif_tag = (u64*)otw->vif1_ptr;
    otw->vif1_ptr++;
    gif_eop = eop;
    gif_regs = regs;
}

void FILTER::gif_end(OTW* otw)
{
    u32 num = ((u32)otw->vif1_ptr - (u32)gif_tag) / 16;

    AddQuad(gif_tag, SCE_GIF_SET_TAG(num - 1, gif_eop, 0, 0, 0, 1), gif_regs);
}

void FILTER::dma_str(OTW* otw)
{
    dma_tag = (u64*)otw->vif1_ptr;
    otw->vif1_ptr++;
}

void FILTER::dma_end(OTW* otw)
{
    u32 num = ((u32)otw->vif1_ptr - (u32)dma_tag) >> 4;
    num -= 1;

    if (num) {
        AddTag(dma_tag, DMA_TAG(num, 1), VIF_FLUSHE, VIF_DIRECT(num));
    }
}

/* Gives the graphics synthesizer back as the drawing of the game wants it. */
void FILTER::end_fil(OTW* otw)
{
    u64 offset = ps2gl.xyoffset;

    u32 nop = 0;
    PutQuad(otw->vif1_ptr, DMA_CNT(5), nop, VIF_DIRECT(5));
    PutQuad(otw->vif1_ptr, SCE_GIF_SET_TAG(4, 1, 0, 0, 0, 1), 0xE);
    PutQuad(otw->vif1_ptr, offset, SCE_GS_XYOFFSET_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_SCISSOR(0, 511, 0, 447), SCE_GS_SCISSOR_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_FRAME(0x70, 8, 0, 0), SCE_GS_FRAME_2);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_CLAMP(0, 0, 0x3F0, 0, 0x3F0, 0), SCE_GS_CLAMP_2);
    PS2TEX::VRAMDirect(0x3F00);
}

void FILTER::ClearStcl(u8 r, u8 g, u8 b, u8 a, BUFFTYPE dst)
{
    FILTER* filter = g_filter.get(FILTER_NO_ADJUST);
    OTW otw;

    otw.Open();
    filter->dma_str(&otw);
    filter->gif_str(&otw, 1, 0xE);
    filter->paint_over(&otw, 0x3F800000, r, g, b, a, dst, 0, 0);
    filter->gif_end(&otw);
    filter->dma_end(&otw);
    filter->end_fil(&otw);
    otw.Close();
}

void ADJUSTSCREEN::Trans()
{
    OTW otw;
    otw.Append((void*)0xCDCDCDCD, Render, OT_TYPE_0C, 0);
}

/* Makes the picture a little greener and darker. */
void ADJUSTSCREEN::Draw()
{
    u32 x = 0x700;
    u16 y = 0x720;
    u32 num = 8;
    u16 w = 512;
    u16 h = 448;
    OTW otw;

    otw.Open();
    dma_str(&otw);
    gif_str(&otw, 1, 0xE);
    u64 tex1 = 0; /* no filter */
    PutQuad(otw.vif1_ptr, SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000), SCE_GS_FRAME_2);
    PutQuad(otw.vif1_ptr, SCE_GS_SET_ZBUF(0xE0, 0x31, 1), SCE_GS_ZBUF_2);
    PutQuad(otw.vif1_ptr, tex1, SCE_GS_TEX1_2);
    PutQuad(otw.vif1_ptr, 1, SCE_GS_COLCLAMP);
    PutQuad(otw.vif1_ptr, SCE_GS_SET_ALPHA(0, 2, 2, 1, 0x80), SCE_GS_ALPHA_2);
    PutQuad(otw.vif1_ptr, SCE_GS_SET_PRIM(6, 0, 0, 0, 1, 0, 1, 1, 0), SCE_GS_PRIM);
    PutQuad(otw.vif1_ptr, SCE_GS_SET_RGBAQ(0, 3, 0, 0, 0x3F800000), SCE_GS_RGBAQ);
    for (u32 i = 0; i < num; i++) {
        PutQuad(otw.vif1_ptr, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, h - 1), SCE_GS_SCISSOR_2);
        PutQuad(otw.vif1_ptr, SCE_GS_SET_XYZ(x << 4, y << 4, 0xFFFFFF), SCE_GS_XYZ3);
        PutQuad(otw.vif1_ptr, SCE_GS_SET_XYZ((x + w) << 4, (y + h) << 4, 0xFFFFFF), SCE_GS_XYZ2);
    }
    PutQuad(otw.vif1_ptr, SCE_GS_SET_ALPHA(1, 2, 0, 2, 0x80), SCE_GS_ALPHA_2);
    PutQuad(otw.vif1_ptr, SCE_GS_SET_PRIM(6, 0, 0, 0, 1, 0, 1, 1, 0), SCE_GS_PRIM);
    PutQuad(otw.vif1_ptr, SCE_GS_SET_RGBAQ(0, 0, 0, 0x40, 0x3F800000), SCE_GS_RGBAQ);
    for (u32 i = 0; i < num; i++) {
        PutQuad(otw.vif1_ptr, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, h - 1), SCE_GS_SCISSOR_2);
        PutQuad(otw.vif1_ptr, SCE_GS_SET_XYZ(x << 4, y << 4, 0xFFFFFF), SCE_GS_XYZ3);
        PutQuad(otw.vif1_ptr, SCE_GS_SET_XYZ((x + w) << 4, (y + h) << 4, 0xFFFFFF), SCE_GS_XYZ2);
    }
    gif_end(&otw);
    dma_end(&otw);
    end_fil(&otw);
    otw.Close();
}

void ADJUSTSCREEN::Render(void*)
{
    g_filter.get(FILTER_NO_ADJUST)->Draw();
}
