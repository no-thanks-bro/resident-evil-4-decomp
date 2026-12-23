/* A reflection on the ground, long towards the camera. */
#include "esp14.h"
#include "global.h"
#include "math.h"
#include "new.h"
#include "ps2mtx.h"
#include "vu0math.h"

cEsp* Esp14_Create()
{
    return new cEsp14;
}

void cEsp14::move()
{
    ESP14_WORK* wk = &work;

    if (!AnmMove()) {
        PushEsp(this);
        return;
    }

    Vec dir, side;
    float len, rate;

    PSVECSubtract(&pos, &pG->camera.pos, &dir);
    PSVECCrossProduct(&dir, &pG->camera.up, &side);
    ang.x = PI_1_2;
    ang.y = Vu0Atan2f(-side.z, side.x);
    len = SQRTF(dir.x * dir.x + dir.z * dir.z);
    rate = dir.y / PSVECMag(&dir);
    if (rate < 0.0f) {
        rate = -rate;
    }
    rate = 1.0f - rate;
    rate *= rate;
    rate *= rate;
    rate *= rate;
    height = wk->height + len * wk->rate * rate;
    if (height < wk->height) {
        height = width;
    }
    if (wk->pos.x != 0.0f || wk->pos.z != 0.0f) {
        float x0 = -wk->size.x + wk->pos.x;
        float x1 = -wk->size.x - wk->pos.x;
        float z0 = -wk->size.z + wk->pos.z;
        float z1 = -wk->size.z - wk->pos.z;
        float t = 1.0f;
        float x = Vu0Sinf(ang.y) * height;
        float z = Vu0Cosf(ang.y) * height;

        if (x > x0 && x0 / x < t) {
            t = x0 / x;
        }
        if (x < x1 && x1 / x < t) {
            t = x1 / x;
        }
        if (z > z0 && z0 / z < t) {
            t = z0 / z;
        }
        if (z < z1 && z1 / z < t) {
            t = z1 / z;
        }
        if (t != 1.0f) {
            x *= t;
            z *= t;
            height = SQRTF(x * x + z * z);
        }
    }
    radius = 1.0e8f;
    flag2 |= 2;
}

int cEsp14::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    ESP14_WORK* wk = &work;

    wk->rate = tbl->prm[0] * 0.05f + 0.25f;
    wk->height = height;
    wk->pos.x = tbl->prm_vec[0].x;
    wk->pos.y = tbl->prm_vec[0].y;
    wk->pos.z = tbl->prm_vec[0].z;
    wk->size.x = tbl->prm_vec[1].x;
    wk->size.y = tbl->prm_vec[1].y;
    wk->size.z = tbl->prm_vec[1].z;
    if (ABSF(tbl->prm_vec[0].x) < ABSF(tbl->prm_vec[1].x) || ABSF(tbl->prm_vec[0].z) < ABSF(tbl->prm_vec[1].z) ||
        ABSF(tbl->prm_vec[0].y) != 0.0f || ABSF(tbl->prm_vec[1].y) != 0.0f) {
        return 0;
    }
    flag |= 1;
    return 1;
}
