/* What the screens of the menu share. */
#include "new.h"
#include "light.h"
#include "angle.h"
#include "camera.h"
#include "global.h"
#include "libgraph.h"
#include "libvu0.h"
#include "main_sub.h"
#include "ps2global.h"
#include "ps2gx.h"
#include "ps2mtx.h"
#include "ps2otw.h"
#include "ps2_dealtim2.h"
#include "ss_lib.h"
#include "ssprim.h"
#include "vu0math.h"
#include "vu0packet.h"

/* What the functions that draw later get */
struct SS_TPL {
    u32 tpl;                         /* 0x00 */
    int no;                          /* 0x04 */
    int x;                           /* 0x08 */
    int y;                           /* 0x0C */
    int w;                           /* 0x10 */
    int h;                           /* 0x14 */
    u16 ot;                          /* 0x18 */
    u16 prio;                        /* 0x1A */
};

struct SS_LINE3D {
    tagVec p0 __attribute__((aligned(16))); /* 0x00 */
    tagVec p1 __attribute__((aligned(16))); /* 0x10 */
    u32 color;                       /* 0x20 */
    int width;                       /* 0x24 */
    u32 blend;                       /* 0x28 */
    u32 front;                       /* 0x2C */
    u16 ot;                          /* 0x30 */
    u16 prio;                        /* 0x32 */
};

struct SS_TILE3D {
    tagVec p0 __attribute__((aligned(16))); /* 0x00 */
    tagVec p1 __attribute__((aligned(16))); /* 0x10 */
    tagVec p2 __attribute__((aligned(16))); /* 0x20 */
    tagVec p3 __attribute__((aligned(16))); /* 0x30 */
    u32 color;                       /* 0x40 */
    int width;                       /* 0x44 */
    u32 blend;                       /* 0x48 */
    u16 ot;                          /* 0x4C */
    u16 prio;                        /* 0x4E */
};

static void drawTplFunc(void*);
static void drawTpl(u32, int, int, int, int, int);
static void drawLine3dFunc(void*);
static void drawLine3d(const Vec*, const Vec*, Mtx, u32, u32, u32);
static void drawTile3dFunc(void*);
static void drawTile3d(const Vec*, const Vec*, const Vec*, const Vec*, Mtx, u32, u32, u32);

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

static float clear_z = -10000.0f; /* how far away the face of clearZbuffer is */

/* A corner that is not on the screen: nothing is drawn with it. */
#define IS_OUT(pos)                                                                                     \
    ((pos)[2] < 0 || ((u16)(pos)[0] >> 4) > x1 || ((u16)(pos)[1] >> 4) > y1 || ((u16)(pos)[0] >> 4) < x0 || \
     ((u16)(pos)[1] >> 4) < y0)

/* Draws a picture of a texture file. */
void ss_Draw_tpl(u32 tpl, int no, int x, int y, int w, int h, u16 ot, u16 prio)
{
    OTW otw;
    SS_TPL* wk = (SS_TPL*)ssPrim.getBuff(sizeof(SS_TPL));

    if (wk == NULL) {
        return;
    }
    wk->tpl = tpl;
    wk->no = no;
    wk->x = x;
    wk->y = y;
    wk->w = w;
    wk->h = h;
    wk->ot = ot;
    wk->prio = prio;
    otw.Append(wk, drawTplFunc, (OT_TYPE)ot, prio);
}

static void drawTplFunc(void* arg)
{
    SS_TPL* wk = (SS_TPL*)arg;

    drawTpl(wk->tpl, wk->no, wk->x, wk->y, wk->w, wk->h);
}

static void drawTpl(u32 tpl, int no, int x, int y, int w, int h)
{
    TEXHeader* tex;

    if (tpl < 0x100000 || tpl > 0x7FFFFFF) {
        return;
    }
    PS2TEX::Assign((TEXPalette*)tpl);
    if (tpl) {
        tex = (TEXHeader*)PS2TEXGet((PS2TEXFILE*)tpl, no);
        DrawTexture(&tex, x, y, 1, w, h);
    }
}

/* Draws a line in the world. */
void ss_Draw_line3d(const tagVec& p0, const tagVec& p1, u32 color, int width, u32 blend, u32 front, u16 ot, u16 prio)
{
    OTW otw;
    SS_LINE3D* wk = (SS_LINE3D*)ssPrim.getBuff(sizeof(SS_LINE3D));

    if (wk == NULL) {
        return;
    }
    wk->p0 = p0;
    wk->p1 = p1;
    wk->color = color;
    wk->width = width;
    wk->blend = blend;
    wk->front = front;
    wk->ot = ot;
    wk->prio = prio;
    otw.Append(wk, drawLine3dFunc, (OT_TYPE)ot, prio);
}

static void drawLine3dFunc(void* arg)
{
    SS_LINE3D* wk = (SS_LINE3D*)arg;

    GXSetLineWidth(wk->width, 0);
    drawLine3d((Vec*)&wk->p0, (Vec*)&wk->p1, pG->camera.view, wk->color, wk->blend, wk->front);
    GXSetLineWidth(6, 0);
}

static void drawLine3d(const Vec* p0, const Vec* p1, Mtx mtx, u32 color, u32 blend, u32 front)
{
    OTW otw;

    otw.Open();
    PutQuad(&otw, DMA_CNT(10), VIF_FLUSHE, VIF_DIRECT(10));
    PutQuad(&otw, GifTag(9, 1, 0, 0, 0, 1), 0xE);
    switch (blend) {
    case 0:
        PutQuad(&otw, SCE_GS_SET_ALPHA(0, 1, 2, 1, 0x80), SCE_GS_ALPHA_1);
        break;
    case 1:
        PutQuad(&otw, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), SCE_GS_ALPHA_1);
        break;
    case 2:
        PutQuad(&otw, SCE_GS_SET_ALPHA(0, 2, 0, 1, 0x80), SCE_GS_ALPHA_1);
        break;
    case 3:
        PutQuad(&otw, SCE_GS_SET_ALPHA(0, 2, 2, 1, 0x80), SCE_GS_ALPHA_1);
        break;
    }
    CameraCurrentProjection();
    if (front) {
        PutQuad(&otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
    } else {
        PutQuad(&otw, SCE_GS_SET_TEST(0, 1, 1, 0, 0, 0, 1, 1), SCE_GS_TEST_1);
    }
    PutQuad(&otw, SCE_GS_SET_ZBUF(0xE0, SCE_GS_PSMZ24, 1), SCE_GS_ZBUF_1);
    PutQuad(&otw, SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000), SCE_GS_FRAME_1);
    PutQuad(&otw, SCE_GS_SET_PRIM(1, 0, 0, 0, 1, 0, 0, 0, 0), SCE_GS_PRIM);

    u8 r = (color >> 24) / 2;
    u8 g = ((color >> 16) & 0xFF) / 2;
    u8 b = ((color >> 8) & 0xFF) / 2;
    u8 a = color;
    if (a == 0xFF) {
        a = 0x80;
    } else {
        a /= 2;
    }
    Mtx m;
    Vec v[2];
    sceVu0IVECTOR iv[2];

    PSMTXConcat(ps2gl.proj, mtx, m);
    PSMTXMultVec(m, p0, &v[0]);
    PSMTXMultVec(m, p1, &v[1]);
    float q0 = 1.0f / v[0].w;
    float q1 = 1.0f / v[1].w;
    PSVECScale(&v[0], &v[0], q0);
    PSVECScale(&v[1], &v[1], q1);
    sceVu0FTOI4Vector(iv[0], (float*)&v[0]);
    sceVu0FTOI4Vector(iv[1], (float*)&v[1]);
    PutQuad(&otw, SCE_GS_SET_RGBAQ(r, g, b, a, *(u32*)&q0), SCE_GS_RGBAQ);
    PutQuad(&otw, SCE_GS_SET_XYZ((u16)iv[0][0], (u16)iv[0][1], iv[0][2]), SCE_GS_XYZ3);
    PutQuad(&otw, SCE_GS_SET_RGBAQ(r, g, b, a, *(u32*)&q1), SCE_GS_RGBAQ);
    int x1 = 0xB00;
    int y1 = 0xB20;
    int x0 = 0x300;
    int y0 = 0x320;
    if (IS_OUT(iv[1]) || IS_OUT(iv[0])) {
        PutQuad(&otw, SCE_GS_SET_XYZ((u16)iv[1][0], (u16)iv[1][1], iv[1][2]), SCE_GS_XYZ3);
    } else {
        PutQuad(&otw, SCE_GS_SET_XYZ((u16)iv[1][0], (u16)iv[1][1], iv[1][2]), SCE_GS_XYZ2);
    }
    otw.Close();
}

/* Draws a face with four corners in the world. */
void ss_Draw_tile3d(const tagVec& p0, const tagVec& p1, const tagVec& p2, const tagVec& p3, u32 color, int width, u32 blend,
                    u16 ot, u16 prio)
{
    OTW otw;
    SS_TILE3D* wk = (SS_TILE3D*)ssPrim.getBuff(sizeof(SS_TILE3D));

    if (wk == NULL) {
        return;
    }
    wk->p0 = p0;
    wk->p1 = p1;
    wk->p2 = p2;
    wk->p3 = p3;
    wk->color = color;
    wk->width = width;
    wk->blend = blend;
    wk->ot = ot;
    wk->prio = prio;
    otw.Append(wk, drawTile3dFunc, (OT_TYPE)ot, prio);
}

static void drawTile3dFunc(void* arg)
{
    SS_TILE3D* wk = (SS_TILE3D*)arg;

    drawTile3d((Vec*)&wk->p0, (Vec*)&wk->p1, (Vec*)&wk->p2, (Vec*)&wk->p3, pG->camera.view, wk->color, wk->blend, 0);
}

/* mode: 0 = over everything, 1 = behind what is nearer, 2 = into the depth buffer too */
static void drawTile3d(const Vec* p0, const Vec* p1, const Vec* p2, const Vec* p3, Mtx mtx, u32 color, u32 blend, u32 mode)
{
    OTW otw;

    otw.Open();
    PutQuad(&otw, DMA_CNT(14), VIF_FLUSHE, VIF_DIRECT(14));
    PutQuad(&otw, GifTag(13, 1, 0, 0, 0, 1), 0xE);
    switch (blend) {
    case 0:
        PutQuad(&otw, SCE_GS_SET_ALPHA(0, 1, 2, 1, 0x80), SCE_GS_ALPHA_1);
        break;
    case 1:
        PutQuad(&otw, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), SCE_GS_ALPHA_1);
        break;
    case 2:
        PutQuad(&otw, SCE_GS_SET_ALPHA(0, 2, 0, 1, 0x80), SCE_GS_ALPHA_1);
        break;
    case 3:
        PutQuad(&otw, SCE_GS_SET_ALPHA(0, 2, 2, 1, 0x80), SCE_GS_ALPHA_1);
        break;
    }
    CameraCurrentProjection();
    switch (mode) {
    case 0:
        PutQuad(&otw, SCE_GS_SET_TEST(0, 1, 1, 0, 0, 0, 1, 1), SCE_GS_TEST_1);
        break;
    case 1:
        PutQuad(&otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
        break;
    case 2:
        PutQuad(&otw, SCE_GS_SET_TEST(1, 0, 1, 2, 0, 0, 1, 1), SCE_GS_TEST_1);
        break;
    }
    if (mode == 2) {
        PutQuad(&otw, SCE_GS_SET_ZBUF(0xE0, SCE_GS_PSMZ24, 0), SCE_GS_ZBUF_1);
    } else {
        PutQuad(&otw, SCE_GS_SET_ZBUF(0xE0, SCE_GS_PSMZ24, 1), SCE_GS_ZBUF_1);
    }
    PutQuad(&otw, SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000), SCE_GS_FRAME_1);
    PutQuad(&otw, SCE_GS_SET_PRIM(4, 0, 0, 0, 1, 0, 0, 0, 0), SCE_GS_PRIM);

    u8 r = (color >> 24) / 2;
    u8 g = ((color >> 16) & 0xFF) / 2;
    u8 b = ((color >> 8) & 0xFF) / 2;
    u8 a = color;
    if (a == 0xFF) {
        a = 0x80;
    } else {
        a /= 2;
    }
    Mtx m;
    tagVec pos[4] __attribute__((aligned(16)));
    Vec v;
    sceVu0IVECTOR iv;

    PSMTXConcat(ps2gl.proj, mtx, m);
    pos[0] = *p0;
    pos[1] = *p1;
    pos[2] = *p2;
    pos[3] = *p3;
    int x1 = 0xB00;
    int y1 = 0xB20;
    int x0 = 0x300;
    int y0 = 0x320;
    for (int i = 0; i < 4; i++) {
        PSMTXMultVec(m, (Vec*)&pos[i], &v);
        float q = 1.0f / v.w;
        PSVECScale(&v, &v, q);
        sceVu0FTOI4Vector(iv, (float*)&v);
        PutQuad(&otw, SCE_GS_SET_RGBAQ(r, g, b, a, *(u32*)&q), SCE_GS_RGBAQ);
        if (IS_OUT(iv)) {
            PutQuad(&otw, SCE_GS_SET_XYZ((u16)iv[0], (u16)iv[1], iv[2]), SCE_GS_XYZ3);
        } else {
            PutQuad(&otw, SCE_GS_SET_XYZ((u16)iv[0], (u16)iv[1], iv[2]), SCE_GS_XYZ2);
        }
    }
    otw.Close();
}

/* Sets the depth of the whole picture to that of a face far away. */
void clearZbuffer(int*)
{
    Mtx m;
    Vec p0;
    Vec p1;
    Vec p2;
    Vec p3;
    float r = ABS(Vu0Tanf(pG->camera.fovy * DEG_TO_RAD * 0.5f) * clear_z);
    float h = r * (23.0f / 30.0f);
    float w = r * (4.0f / 3.0f);

    p0.x = w;
    p0.y = h;
    p0.z = clear_z;
    p1.x = -w;
    p1.y = h;
    p1.z = clear_z;
    p2.x = w;
    p2.y = -h;
    p2.z = clear_z;
    p3.x = -w;
    p3.y = -h;
    p3.z = clear_z;
    PSMTXIdentity(m);
    drawTile3d(&p0, &p1, &p2, &p3, m, 0xFFFFFFFF, 0, 2);
}
