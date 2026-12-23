#include "esp01.h"
#include "camera.h"
#include "coord.h"
#include "eff_sys.h"
#include "esp_sub.h"
#include "global.h"
#include "include_asm.h"
#include "light.h"
#include "math.h"
#include "new.h"
#include "ps2mtx.h"
#include "ps2otw.h"
#include "vu0math.h"
#include "vu0packet.h"

#define TRACE_MAX 48
#define POINT_MAX 16

static void Esp01_CalcMatrix(cEsp*);
static void Esp01_Draw(cEsp*);

extern Vec Esp01_trace[TRACE_MAX]; /* where it was in each frame */
extern int Esp01_time[POINT_MAX];  /* the frame of each point */

cEsp* Esp01_Create()
{
    return new cEsp01;
}

void cEsp01::move()
{
    ESP01_WORK* wk = &work;

    if (parent != pEffParentWorld && parent_time != 0xFF && time >= parent_time) {
        ApplyMatrix(&parent->field_0x10);
        wk->pos = pos;
        parent = pEffParentWorld;
    }
    if (scale_speed != 0.0f && scale_start <= time) {
        scale += scale_speed;
        scale_speed *= scale_rate;
        if (scale <= 0.0f) {
            PushEsp(this);
            return;
        }
    }
    if (ColorUpdate()) {
        if (life != 0 && time >= life) {
            PushEsp(this);
            return;
        }
        time++;
        if (!AnmMove()) {
            PushEsp(this);
            return;
        }
        field_0xd8 = 1.0e8f;
        flag2 |= 2;
    }
}

void Esp01_Trans(cEsp* esp)
{
    Esp01_CalcMatrix(esp);
    Esp01_Draw(esp);
}

static void Esp01_CalcMatrix(cEsp* esp)
{
    ESP01_WORK* wk = &((cEsp01*)esp)->work;

    CameraCurrentProjection();
    if (esp->parts_no >= 0xF8 && esp->parts_no <= 0xFD) {
        PushEsp(esp);
        return;
    }

    Mtx m;
    cAnm* anm;

    RotMatrix(esp->mat, esp->ang);
    TransMatrix(esp->mat, wk->pos);
    PSMTXConcat(pG->camera.view, esp->parent->field_0x10, m);
    PSMTXConcat(m, esp->mat, esp->mat);
    EspGetAnmAddr(esp->tex_id, &anm);
}

/* Follows the way again from its beginning and lays the strip along it. */
static void Esp01_Draw(cEsp* esp)
{
    ESP01_WORK* wk = &((cEsp01*)esp)->work;
    Vec speed, accel, start, line[POINT_MAX];
    _GXColor color;
    Vec v;
    int i;

    if (!esp->ColorSet(color)) {
        return;
    }
    PSMTXMultVecSR(esp->mat, &esp->speed, &speed);
    PSMTXMultVecSR(esp->mat, &esp->accel, &accel);
    start.x = 0.0f;
    start.y = 0.0f;
    start.z = 0.0f;
    PSMTXMultVec(esp->mat, &start, &start);

    int max = 0;
    int min = 999999;
    for (i = 0; i < wk->num + 1; i++) {
        int t = esp->time - (wk->step * i + i);
        if (t < 0) {
            t = 0;
        }
        Esp01_time[i] = t;
        if (t > max) {
            max = t;
        }
        if (t < min) {
            min = t;
        }
    }
    if (max - min < TRACE_MAX) {
        Vec p = start;
        Esp01_trace[0] = p;
        v = speed;
        for (int j = 1; j <= max; j++) {
            PSVECAdd(&p, &v, &p);
            if (j >= min) {
                Esp01_trace[j - min] = p;
            }
            PSVECAdd(&v, &accel, &v);
            PSVECScale(&v, &v, esp->speed_rate);
        }
        for (i = 0; i < wk->num + 1; i++) {
            line[i] = Esp01_trace[Esp01_time[i] - min];
        }
    } else {
        for (i = 0; i < wk->num + 1; i++) {
            int t = esp->time - (wk->step * i + i);
            Vec p;
            p = speed;
            line[i] = start;
            if (t < 0) {
                t = 0;
            }
            for (int j = 0; j < t; j++) {
                PSVECAdd(&line[i], &p, &line[i]);
                PSVECAdd(&p, &accel, &p);
                PSVECScale(&p, &p, esp->speed_rate);
            }
        }
    }

    int num = 0;
    Mtx mtx;
    Mtx* view = NULL;
    if (esp->flag2 & 0x40) {
        PSMTXIdentity(mtx);
        view = &mtx;
    }
    u16 tex = EspTexSet(esp->tex_id, esp->anm_no, esp);
    esp->otw.Open();
    for (i = 0; i < wk->num; i++) {
        Vec dir, to_cam, side, half0, half1, poly[4];

        PSVECSubtract(&line[i + 1], &line[i], &dir);
        to_cam = line[i];
        PSVECCrossProduct(&dir, &to_cam, &side);
        if (side.x == 0.0f && side.y == 0.0f && side.z == 0.0f) {
            continue;
        }
        VECNormalize(&side, &side);
        float rate = (float)i / (wk->num - 1);
        float size = (rate * esp->height + (1.0f - rate) * esp->width) * esp->scale;
        PSVECScale(&side, &half0, size);
        PSVECScale(&side, &half1, -size);
        if (i == 0) {
            PSVECAdd(&line[0], &half0, &poly[0]);
            PSVECAdd(&line[0], &half1, &poly[1]);
        } else {
            poly[0] = poly[2];
            poly[1] = poly[3];
        }
        PSVECAdd(&line[i + 1], &half0, &poly[2]);
        PSVECAdd(&line[i + 1], &half1, &poly[3]);
        if (EspStrip_draw_poly(esp, i, poly, wk->num, 0, view, color, tex) == 1) {
            num++;
        }
    }
    if (num > 0) {
        esp->otw.Close();
    }
}

inline void AppendGifTag(OTW* otw, u32 num, u32 eop, u64 regs)
{
    AppendQuad(otw, SCE_GIF_SET_TAG(num, eop, 0, 0, 0, 1), regs);
}

/* Draws what is left of a square that lies partly beside the screen. */
inline int TransScissor(cEsp* esp, tagVec* poly, tagVec* uv, Mtx* view, _GXColor& color, u16 tex)
{
    int num = EspCalcVertexScissor(poly, uv, view, 4);

    if (num >= 3) {
        EspTransFan(esp, num, color, tex);
        return 1;
    }
    return 0;
}

/* One of the num pieces of a strip; the picture lies along the strip, with turn across it. */
int EspStrip_draw_poly(cEsp* esp, int no, tagVec* poly, u8 num, u32 turn, Mtx* view, _GXColor color, u16 tex)
{
    Vec uv[4];
    int scr[4][4];
    float s, t, w, h;

    if (turn) {
        if (esp->flag & 4) {
            w = 1.0f / num;
            h = 1.0f;
            s = 1.0f - w * no;
            t = 0.0f;
        } else {
            w = 1.0f / num;
            h = 1.0f;
            s = w * no;
            t = 0.0f;
        }
    } else {
        if (esp->flag & 4) {
            w = 1.0f;
            h = 1.0f / num;
            s = 0.0f;
            t = 1.0f - h * no;
        } else {
            w = 1.0f;
            h = 1.0f / num;
            s = 0.0f;
            t = h * no;
        }
    }
    if (turn) {
        if (esp->flag & 2) {
            if (esp->flag & 4) {
                uv[0].x = s + w;
                uv[0].y = t;
                uv[1].x = s + w;
                uv[1].y = t + h;
                uv[2].x = s;
                uv[2].y = t + h;
                uv[3].x = s;
                uv[3].y = t;
            } else {
                uv[0].x = s + w;
                uv[0].y = t + h;
                uv[1].x = s + w;
                uv[1].y = t;
                uv[2].x = s;
                uv[2].y = t;
                uv[3].x = s;
                uv[3].y = t + h;
            }
        } else {
            if (esp->flag & 4) {
                uv[0].x = s;
                uv[0].y = t + h;
                uv[1].x = s;
                uv[1].y = t;
                uv[2].x = (s16)(s + w);
                uv[2].y = t;
                uv[3].x = s + w;
                uv[3].y = t + h;
            } else {
                uv[0].x = s;
                uv[0].y = t;
                uv[1].x = s;
                uv[1].y = t + h;
                uv[2].x = s + w;
                uv[2].y = t + h;
                uv[3].x = s + w;
                uv[3].y = t;
            }
        }
    } else {
        if (esp->flag & 2) {
            if (esp->flag & 4) {
                uv[0].x = s + w;
                uv[0].y = t + h;
                uv[1].x = s;
                uv[1].y = t + h;
                uv[2].x = s;
                uv[2].y = t;
                uv[3].x = s + w;
                uv[3].y = t;
            } else {
                uv[0].x = s + w;
                uv[0].y = t;
                uv[1].x = s;
                uv[1].y = t;
                uv[2].x = s;
                uv[2].y = t + h;
                uv[3].x = s + w;
                uv[3].y = t + h;
            }
        } else {
            if (esp->flag & 4) {
                uv[0].x = s;
                uv[0].y = t + h;
                uv[1].x = s + w;
                uv[1].y = t + h;
                uv[2].x = s + w;
                uv[2].y = t;
                uv[3].x = s;
                uv[3].y = t;
            } else {
                uv[0].x = s;
                uv[0].y = t;
                uv[1].x = s + w;
                uv[1].y = t;
                uv[2].x = s + w;
                uv[2].y = t + h;
                uv[3].x = s;
                uv[3].y = t + h;
            }
        }
    }

    if (!EspCalcVertex2D(scr, poly, view, 4)) {
        if (esp->id == 1 && (esp->flag2 & 0x40) && view) {
            uv[0].z = uv[1].z = uv[2].z = uv[3].z = 0.0f;
            uv[0].w = uv[1].w = uv[2].w = uv[3].w = 1.0f;
            return TransScissor(esp, poly, uv, view, color, tex);
        }
        return 0;
    }

    u32 nop = 0;
    AppendQuad(&esp->otw, DMA_CNT(14), nop, VIF_DIRECT(14));
    AppendGifTag(&esp->otw, 13, 1, 0xE);
    AppendQuad(&esp->otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
    u64 prim = SCE_GS_PRIM;
    u64 rgbaq = SCE_GS_RGBAQ;
    u64 xyz3 = SCE_GS_XYZ3;
    AppendQuad(&esp->otw, GetBlendMode(esp->blend), SCE_GS_ALPHA_1);
    AppendQuad(&esp->otw, SCE_GS_SET_PRIM(4, 1, 1, 0, 1, 0, 0, 0, 0), prim);
    AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(color.r, color.g, color.b, color.a, 0x3F800000), rgbaq);
    AppendQuad(&esp->otw, SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000), SCE_GS_FRAME_1);
    if (tex & 1) {
        AppendST(&esp->otw, uv[0].y, uv[0].x);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[0][0], (u16)scr[0][1], scr[0][2]), xyz3);
        AppendST(&esp->otw, uv[1].y, uv[1].x);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[1][0], (u16)scr[1][1], scr[1][2]), xyz3);
        AppendST(&esp->otw, uv[3].y, uv[3].x);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[2][0], (u16)scr[2][1], scr[2][2]), SCE_GS_XYZ2);
        AppendST(&esp->otw, uv[2].y, uv[2].x);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[3][0], (u16)scr[3][1], scr[3][2]), SCE_GS_XYZ2);
    } else {
        AppendST(&esp->otw, uv[0].x, uv[0].y);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[0][0], (u16)scr[0][1], scr[0][2]), xyz3);
        AppendST(&esp->otw, uv[1].x, uv[1].y);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[1][0], (u16)scr[1][1], scr[1][2]), xyz3);
        AppendST(&esp->otw, uv[3].x, uv[3].y);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[2][0], (u16)scr[2][1], scr[2][2]), SCE_GS_XYZ2);
        AppendST(&esp->otw, uv[2].x, uv[2].y);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)scr[3][0], (u16)scr[3][1], scr[3][2]), SCE_GS_XYZ2);
    }
    return 1;
}

int cEsp01::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    ESP01_WORK* wk = &work;

    wk->pos = pos;
    wk->num = tbl->prm[0];
    wk->step = tbl->prm[1];
    if (wk->num >= 13) {
        wk->num = 2;
    } else {
        wk->num = POINT_MAX - 1 - wk->num;
    }
    if (wk->num > POINT_MAX - 1) {
        wk->num = POINT_MAX - 1;
    }
    return 1;
}
