/* A flat sprite with a direction of its own. */
#include "esp02.h"
#include "camera.h"
#include "coord.h"
#include "eff_sys.h"
#include "esp01.h"
#include "esp_sub.h"
#include "global.h"
#include "light.h"
#include "math.h"
#include "new.h"
#include "ps2mtx.h"
#include "vu0math.h"

static void calc_matrix(cEsp*);
static void draw(cEsp*);

cEsp* Esp02_Create()
{
    return new cEsp02;
}

void cEsp02::move()
{
    ESP02_WORK* wk = &work;

    if (parent != pEffParentWorld && parent_time != 0xFF && time >= parent_time) {
        PSMTXCopy(parent->mat, wk->mat);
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
        RotMatrix(mat, ang);
        TransMatrix(mat, wk->pos);
        PSMTXConcat(wk->mat, mat, mat);
        PSMTXMultVec(mat, &wk->pos, &pos);
    }
}

void Esp02_Trans(cEsp* esp)
{
    calc_matrix(esp);
    draw(esp);
}

static void calc_matrix(cEsp* esp)
{
    ESP02_WORK* wk = &((cEsp02*)esp)->work;

    CameraCurrentProjection();
    if (esp->parts_no >= 0xF8 && esp->parts_no <= 0xFD) {
        PushEsp(esp);
        return;
    }

    Mtx m;
    cAnm* anm;

    RotMatrix(esp->mat, esp->ang);
    TransMatrix(esp->mat, wk->pos);
    PSMTXConcat(wk->mat, esp->mat, esp->mat);
    PSMTXConcat(pG->camera.view, esp->parent->mat, m);
    PSMTXConcat(m, esp->mat, esp->mat);
    EspGetAnmAddr(esp->tex_id, &anm);
}

static void draw(cEsp* esp)
{
    Vec v0, v1, end, start, dir, view, side, half0, half1, poly[4];
    _GXColor color;
    u16 tex;
    float rate;

    v0.x = -esp->width;
    v0.y = 0.0f;
    v0.z = 0.0f;
    PSMTXMultVecSR(esp->mat, &v0, &v0);
    v1.x = 0.0f;
    v1.y = 0.0f;
    v1.z = 0.0f;
    PSMTXMultVec(esp->mat, &v1, &v1);
    PSVECAdd(&v1, &v0, &end);
    start = v1;
    tex = EspTexSet(esp->tex_id, esp->anm_no, esp);
    esp->otw.Open();
    PSVECSubtract(&start, &end, &dir);
    view = end;
    PSVECCrossProduct(&dir, &view, &side);
    if (side.x == 0.0f && side.y == 0.0f && side.z == 0.0f) {
        return;
    }
    VECNormalize(&side, &side);
    PSVECScale(&side, &half0, esp->height * 0.5f);
    PSVECScale(&side, &half1, -(esp->height * 0.5f));
    PSVECAdd(&end, &half0, &poly[0]);
    PSVECAdd(&end, &half1, &poly[1]);
    PSVECAdd(&start, &half0, &poly[2]);
    PSVECAdd(&start, &half1, &poly[3]);
    {
        Vec n;
        VECNormalize(&dir, &n);
        rate = n.z;
    }
    if (rate < 0.0f) {
        rate = -rate;
    }
    rate *= rate;
    rate *= rate;
    rate *= rate;
    rate = 1.0f - rate;
    color.r = (u8)esp->r >> 1;
    color.g = (u8)esp->g >> 1;
    color.b = (u8)esp->b >> 1;
    color.a = (u8)(esp->a * rate) >> 1;
    if (EspStrip_draw_poly(esp, 0, poly, 1, 1, NULL, color, tex)) {
        esp->otw.Close();
    }
}

int cEsp02::SetFreeWork(cEspSeqTbl*, u32*)
{
    work.pos = pos;
    PSMTXIdentity(work.mat);
    return !(parts_no >= 0xF8 && parts_no <= 0xFD);
}
