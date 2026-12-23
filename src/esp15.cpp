/* Snow or dust everywhere around the camera. */
#include "esp15.h"
#include "eff_sys.h"
#include "esp_sub.h"
#include "global.h"
#include "light.h"
#include "math.h"
#include "new.h"
#include "ps2mtx.h"
#include "rnd.h"
#include "vu0math.h"

cEsp* Esp15_Create()
{
    return new cEsp15;
}

void cEsp15::move()
{
    ESP15_WORK* wk = &work;
    Vec to_cam, axis, add;
    float old_y, range, half, d;
    int above, still_above, n;
    cEspSystem* sys;

    a = wk->a;
    if (!CommonMove()) {
        return;
    }
    if (!AnmMove()) {
        PushEsp(this);
        return;
    }
    above = 1;
    still_above = 1;
    old_y = pos.y;
    if (wk->floor != 0.0f && old_y < wk->floor) {
        above = 0;
    }
    wk->a = a;
    if (wk->stop_time) {
        if (STA_CK(STATUS_FLAG_26)) {
            wk->stop_count++;
        } else if (wk->stop_count) {
            wk->stop_count--;
        }
        if (wk->stop_count) {
            if (wk->stop_count >= wk->stop_time) {
                wk->stop_count = wk->stop_time;
            }
            float rate = (float)wk->stop_count / wk->stop_time;
            a *= 1.0f - rate;
        }
    }

    sys = g_pEspSys;
    range = wk->range;
    half = range * 0.6f;
    axis = sys->camera_dir;
    PSVECCrossProduct(&axis, &pG->camera.up, &axis);
    VECNormalize(&axis, &axis);
    PSVECSubtract(&pos, &pG->camera.pos, &to_cam);
    d = PSVECDotProduct(&to_cam, &axis);
    if (d >= 0.0f) {
        n = (int)((d + half) / (half * 2.0f));
    } else {
        n = (int)((d - half) / (half * 2.0f));
    }
    if (n != 0) {
        PSVECScale(&axis, &add, -(half * 2.0f * n));
        PSVECAdd(&pos, &add, &pos);
    }
    VECNormalize(&pG->camera.up, &axis);
    PSVECSubtract(&pos, &pG->camera.pos, &to_cam);
    d = PSVECDotProduct(&to_cam, &axis);
    if (d >= 0.0f) {
        n = (int)((d + half) / (half * 2.0f));
    } else {
        n = (int)((d - half) / (half * 2.0f));
    }
    if (n != 0) {
        PSVECScale(&axis, &add, -(half * 2.0f * n));
        PSVECAdd(&pos, &add, &pos);
    }
    axis = sys->camera_dir;
    PSVECSubtract(&pos, &pG->camera.pos, &to_cam);
    d = PSVECDotProduct(&to_cam, &axis);
    if (d >= 0.0f) {
        n = (int)(d / range);
    } else {
        n = ~(int)(-d / range);
    }
    if (n != 0) {
        PSVECScale(&axis, &add, -(range * n));
        PSVECAdd(&pos, &add, &pos);
        PSVECSubtract(&pos, &pG->camera.pos, &to_cam);
        d = PSVECDotProduct(&to_cam, &axis);
    }
    if (d > range * wk->fade) {
        a *= 1.0f - (d - range * wk->fade) / (range * (1.0f - wk->fade));
    }
    if (wk->floor != 0.0f) {
        if (pos.y < wk->floor) {
            still_above = 0;
        }
        if (above == 1 && still_above == 0) {
            pos.y = old_y;
        }
    }
}

int cEsp15::SetFreeWork(cEspSeqTbl* tbl, u32* seed)
{
    ESP15_WORK* wk = &work;

    fade_start = tbl->prm[0] * 10;
    fade_end = tbl->prm[1] * 10;
    wk->fade = tbl->prm[2] / 100.0f;
    if (wk->fade > 1.0f) {
        wk->fade = 1.0f;
    }
    wk->fade = 1.0f - wk->fade;
    wk->stop_time = tbl->prm[3];
    wk->range = tbl->pos_rand.z;
    pos.x += wk->range * fRandSeed1_1(seed);
    pos.y += wk->range * fRandSeed1_1(seed);
    pos.z += wk->range * fRandSeed1_1(seed);
    wk->a = a;
    wk->floor = tbl->prm_vec[0].x;
    if (STA_CK(STATUS_FLAG_26)) {
        a = 0.0f;
        wk->stop_count = wk->stop_time;
    }
    return 1;
}
