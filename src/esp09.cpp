#include "esp09.h"
#include "atari.h"
#include "camera.h"
#include "coord.h"
#include "eff_sys.h"
#include "esp_sub.h"
#include "global.h"
#include "include_asm.h"
#include "light.h"
#include "main_sub.h"
#include "math.h"
#include "new.h"
#include "ps2gx.h"
#include "ps2mtx.h"
#include "ps2otw.h"
#include "vu0math.h"
#include "vu0packet.h"

#define VIF_FLUSH 0x11000000

static void reset_trace(cEsp*);
static void draw_screen_line(cEsp*, u8, u8, u8, u8);
static void draw_line(cEsp*, u8, u8, u8, u8);
static void draw_strip(cEsp*, u8, u8, u8, u8);
static int draw_strip_poly(cEsp*, int, tagVec*, u8, u8, u8, u8*, Mtx*);

inline void AppendGifTag(OTW* otw, u32 num, u32 eop, u64 regs)
{
    AppendQuad(otw, SCE_GIF_SET_TAG(num, eop, 0, 0, 0, 1), regs);
}

cEsp* Esp09_Create()
{
    return new cEsp09;
}

/* All places of the trace = where it is now. */
static void reset_trace(cEsp* esp)
{
    ESP09_WORK* wk = &((cEsp09*)esp)->work;
    CAMERA* cam = &pG->camera;
    Vec p;

    if (esp->parent == pEffParentWorld) {
        p = esp->pos;
    } else {
        PSMTXMultVec(esp->parent->field_0x10, &esp->pos, &p);
    }
    if (wk->flag & 1) {
        PSMTXMultVec(cam->view, &p, &p);
        PSMTX44MultVec(cam->proj, &p, &p);
        PSVECScale(&p, &p, 1.0f / p.w);
        p.x = p.x - 2048.0f + Screen.w * 0.5f;
        p.y = -(p.y - 2048.0f) + Screen.h * 0.5f;
    }
    Vec* t = wk->trace;
    for (int i = 0; i < wk->num; i++, t++) {
        *t = p;
    }
}

void cEsp09::move()
{
    ESP09_WORK* wk = &work;
    CAMERA* cam = &pG->camera;

    if (!CommonMove()) {
        return;
    }
    switch (field_0x10) {
    case 0:
        wk->hide = 1;
        reset_trace(this);
        field_0x10++;
        break;
    case 1:
        if (wk->flag & 2) {
            field_0x11++;
            if (field_0x11 & 1) {
                wk->no++;
            }
        } else {
            wk->no++;
        }
        if (field_0x0f) {
            if (wk->no >= 3) {
                wk->no = 0;
            }
        } else {
            if (wk->no > wk->num - 1) {
                wk->no = 0;
            }
        }
        Vec* p = &wk->trace[wk->no];
        if (parts_no >= 0xFE) {
            *p = pos;
        } else {
            PSMTXMultVec(parent->field_0x10, &pos, p);
        }
        if (wk->flag & 1) {
            Vec world;
            world = *p;
            PSMTXMultVec(cam->view, p, p);
            PSMTX44MultVec(cam->proj, p, p);
            PSVECScale(p, p, 1.0f / p->w);
            p->x = p->x - 2048.0f + Screen.w * 0.5f;
            p->y = -(p->y - 2048.0f) + Screen.h * 0.5f;
            Esp09_HideCheck(this, &world, p);
        }
        break;
    }
}

void Esp09_Trans(cEsp* esp)
{
    ESP09_WORK* wk = &((cEsp09*)esp)->work;
    u8 r = (u8)esp->r >> 1;
    u8 g = (u8)esp->g >> 1;
    u8 b = (u8)esp->b >> 1;
    u8 a = (u8)esp->a >> 1;

    if (esp->flag & 0x80) {
        r = (u32)(r * 4) > 254 ? 255 : r * 4;
        g = (u32)(g * 4) > 254 ? 255 : g * 4;
        b = (u32)(b * 4) > 254 ? 255 : b * 4;
    }
    if (esp->tex_id != 0xFF) {
        draw_strip(esp, r, g, b, a);
    } else if (wk->flag & 1) {
        draw_screen_line(esp, r, g, b, a);
    } else {
        draw_line(esp, r, g, b, a);
    }
}

/* Places on the screen: a line that is weaker with every point. */
static void draw_screen_line(cEsp* esp, u8 r, u8 g, u8 b, u8 a)
{
    ESP09_WORK* wk = &((cEsp09*)esp)->work;
    Vec v;

    if (wk->hide) {
        return;
    }

    s8 last = wk->num - 1;
    int num = wk->num * 2;
    u8 step = (u8)(esp->a / last) >> 1;
    int no = wk->no;
    int i;
    u64 adr = 0;

    esp->otw.Open();
    u32 nop = 0;
    AppendQuad(&esp->otw, DMA_CNT(0), nop, VIF_FLUSH);
    AppendQuad(&esp->otw, DMA_TAG(num + 5, 1) | adr, nop, VIF_DIRECT(num + 5));
    AppendGifTag(&esp->otw, num + 4, 1, 0xE);
    AppendQuad(&esp->otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
    AppendQuad(&esp->otw, GetBlendMode(esp->blend), SCE_GS_ALPHA_1);
    AppendQuad(&esp->otw, SCE_GS_SET_PRIM(2, 1, 0, 0, 1, 0, 0, 0, 0), SCE_GS_PRIM);
    AppendQuad(&esp->otw, SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000), SCE_GS_FRAME_1);
    for (i = 0; i < wk->num; i++) {
        float ofs_x = 1792.0f;
        float ofs_y = 1824.0f;
        v.x = wk->trace[no].x + ofs_x;
        v.y = wk->trace[no].y + ofs_y;
        v.z = -wk->trace[no].z;
        if (v.x < 0.0f) {
            v.x = 0.0f;
        } else if (v.x > 4095.0f) {
            v.x = 4095.0f;
        }
        if (v.y < 0.0f) {
            v.y = 0.0f;
        } else if (v.y > 4095.0f) {
            v.y = 4095.0f;
        }
        AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(r, g, b, a, 0x3F800000), SCE_GS_RGBAQ);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)((u32)v.x << 4), (u16)((u32)v.y << 4), (int)((0xFFFFFF - (u32)v.z) << 4)), SCE_GS_XYZ2);
        a -= step;
        no--;
        if (no < 0) {
            no = last;
        }
    }
    esp->otw.Close();
}

/* Places in the world: the same. */
static void draw_line(cEsp* esp, u8 r, u8 g, u8 b, u8 a)
{
    ESP09_WORK* wk = &((cEsp09*)esp)->work;
    Vec v;
    int scr[1][4];
    s8 last = wk->num - 1;
    int num = wk->num * 2;
    u8 step = (u8)(esp->a / last) >> 1;
    int no = wk->no;
    int i;
    u64 adr = 0;

    CameraCurrentProjection();
    esp->otw.Open();
    u32 nop = 0;
    AppendQuad(&esp->otw, DMA_CNT(0), nop, VIF_FLUSH);
    AppendQuad(&esp->otw, DMA_TAG(num + 5, 1) | adr, nop, VIF_DIRECT(num + 5));
    AppendGifTag(&esp->otw, num + 4, 1, 0xE);
    AppendQuad(&esp->otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
    AppendQuad(&esp->otw, GetBlendMode(esp->blend), SCE_GS_ALPHA_1);
    AppendQuad(&esp->otw, SCE_GS_SET_PRIM(2, 1, 0, 0, 1, 0, 0, 0, 0), SCE_GS_PRIM);
    AppendQuad(&esp->otw, SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000), SCE_GS_FRAME_1);
    for (i = 0; i < wk->num; i++) {
        v = wk->trace[no];
        v.w = 1.0f;
        if (!EspCalcVertex2D(scr, &v, &pG->camera.view, 1)) {
            return;
        }
        AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(r, g, b, a, 0x3F800000), SCE_GS_RGBAQ);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[0][0], (u16)scr[0][1], scr[0][2]), SCE_GS_XYZ2);
        a -= step;
        no--;
        if (no < 0) {
            no = last;
        }
    }
    esp->otw.Close();
}

/* A strip with a picture on it. */
static void draw_strip(cEsp* esp, u8 r, u8 g, u8 b, u8 a)
{
    ESP09_WORK* wk = &((cEsp09*)esp)->work;
    Vec* p[2];
    Vec dir, side, half0, half1, poly[4];
    Mtx proj;
    Mtx* view;
    int no = wk->no;
    int last = (s8)(wk->num - 1);
    int drawn = 0;
    float scale_speed = esp->scale_speed;

    p[1] = &wk->trace[no];
    esp->scale = 1.0f;
    if (wk->flag & 1) {
        C_MTXOrtho(proj, 0.0f, 448.0f, 0.0f, 512.0f, 0.0f, -100.0f);
        GXSetProjection(proj, 1);
        view = NULL;
    } else {
        CameraCurrentProjection();
        view = &pG->camera.view;
    }
    int num = 0;
    EspTexSet(esp->tex_id, esp->anm_no, esp);
    esp->otw.Open();
    for (int i = 0; i < last; i++) {
        p[0] = p[1];
        no--;
        if (no < 0) {
            no = last;
        }
        p[1] = &wk->trace[no];
        PSVECSubtract(p[1], p[0], &dir);
        float rate = (float)i / last;
        float size = (rate * esp->height + (1.0f - rate) * esp->width) * 0.1f;
        if (wk->flag & 1) {
            side.x = 0.0f;
            side.y = 0.0f;
            side.z = 1.0f;
            size *= 500.0f / p[0]->z;
        } else {
            PSVECSubtract(&pG->camera.pos, p[0], &side);
        }
        PSVECCrossProduct(&dir, &side, &side);
        if (side.x == 0.0f && side.y == 0.0f && side.z == 0.0f) {
            continue;
        }
        VECNormalize(&side, &side);
        size *= esp->scale;
        esp->scale += scale_speed;
        scale_speed *= esp->scale_rate;
        if (esp->scale < 0.0f) {
            i = last;
        }
        PSVECScale(&side, &half0, size);
        PSVECScale(&side, &half1, -size);
        if (drawn == 0) {
            drawn = 1;
            PSVECAdd(p[0], &half0, &poly[0]);
            PSVECAdd(p[0], &half1, &poly[1]);
        } else {
            poly[0] = poly[3];
            poly[1] = poly[2];
        }
        PSVECAdd(p[1], &half0, &poly[3]);
        PSVECAdd(p[1], &half1, &poly[2]);
        if (draw_strip_poly(esp, i, poly, r, g, b, &a, view) == 1) {
            num++;
        }
    }
    if (num > 0) {
        esp->otw.Close();
    }
}

/* One piece of the strip; the second half has the next alpha value. */
static int draw_strip_poly(cEsp* esp, int no, tagVec* poly, u8 r, u8 g, u8 b, u8* a, Mtx* view)
{
    ESP09_WORK* wk = &((cEsp09*)esp)->work;
    int scr[4][4];
    u8 step = (u8)(esp->a / (wk->num - 1)) >> 1;

    if (!EspCalcVertex2D(scr, poly, view, 4)) {
        return 0;
    }

    float size = 1.0f / wk->num;
    float t0 = size * no + 0.0f;
    u32 nop = 0;

    AppendQuad(&esp->otw, DMA_CNT(17), nop, VIF_DIRECT(17));
    AppendQuad(&esp->otw, SCE_GIF_SET_TAG(16, 1, 0, 0, 0, 1), 0xE);
    AppendQuad(&esp->otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
    u64 prim = SCE_GS_PRIM;
    u64 rgbaq = SCE_GS_RGBAQ;
    AppendQuad(&esp->otw, GetBlendMode(esp->blend), SCE_GS_ALPHA_1);
    AppendQuad(&esp->otw, SCE_GS_SET_PRIM(4, 1, 1, 0, 1, 0, 0, 0, 0), prim);
    AppendQuad(&esp->otw, SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000), SCE_GS_FRAME_1);
    AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(r, g, b, *a, 0x3F800000), rgbaq);
    AppendST(&esp->otw, 0.0f, t0);
    AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[0][0], (u16)scr[0][1], scr[0][2]), SCE_GS_XYZ3);
    AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(r, g, b, *a, 0x3F800000), rgbaq);
    AppendST(&esp->otw, 1.0f, t0);
    AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[1][0], (u16)scr[1][1], scr[1][2]), SCE_GS_XYZ3);
    *a -= step;
    AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(r, g, b, *a, 0x3F800000), rgbaq);
    AppendST(&esp->otw, 0.0f, t0 + size);
    AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[3][0], (u16)scr[3][1], scr[3][2]), SCE_GS_XYZ2);
    AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(r, g, b, *a, 0x3F800000), rgbaq);
    AppendST(&esp->otw, 1.0f, t0 + size);
    AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[2][0], (u16)scr[2][1], scr[2][2]), SCE_GS_XYZ2);
    return 1;
}

/* Finds out if something of the room stands between the camera and the place. */
void Esp09_HideCheck(cEsp* esp, tagVec* world, tagVec* scr)
{
    ESP09_WORK* wk = &((cEsp09*)esp)->work;
    CAMERA* cam = &pG->camera;
    u8 old = wk->hide;

    if (scr->x >= 0.0f && scr->x <= 639.0f && scr->y >= 0.0f && scr->y <= 527.0f
        && !SatMgr.hitCheck2(cam->pos, *world, NULL, NULL, 0x80, 0xFFFFFF)) {
        wk->hide = 0;
    } else {
        wk->hide = 1;
    }
    if (wk->hide == 0 && old == 1) {
        reset_trace(esp);
    }
}

int cEsp09::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    ESP09_WORK* wk = &work;

    wk->num = 4 - tbl->prm[0];
    wk->flag = tbl->prm[1];
    if (wk->num < 2) {
        wk->num = 2;
    } else if (wk->num > 6) {
        wk->num = 6;
    }
    return 1;
}
