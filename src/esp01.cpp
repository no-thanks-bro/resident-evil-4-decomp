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

INCLUDE_ASM(EspStrip_draw_poly__FP4cEspiP6tagVecUcUiPA3_A3_fG8_GXColorUs);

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
