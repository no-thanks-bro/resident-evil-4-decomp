/* An effect that moves along a path. */
#include "esp06.h"
#include "coord.h"
#include "eff_sys.h"
#include "esp_sub.h"
#include "light.h"
#include "math.h"
#include "new.h"
#include "path.h"
#include "ps2mtx.h"
#include "rnd.h"
#include "vu0math.h"

static int get_path_pos(cEsp*);
static void path_move(cEsp*);

cEsp* Esp06_Create()
{
    return new cEsp06;
}

static int get_path_pos(cEsp* esp)
{
    ESP06_WORK* wk = &((cEsp06*)esp)->work;
    int ret;

    if (PathHasWeight(wk->path)) {
        if (esp->model) {
            ret = PathGetPosEm(wk->path, esp->model, wk->len, &wk->key, &esp->pos);
        } else {
            ret = PathGetPos(wk->path, wk->len, &wk->key, &esp->pos);
        }
    } else {
        ret = PathGetPos(wk->path, wk->len, &wk->key, &esp->pos);
    }
    return ret;
}

/* cEsp::CommonMove with the path in place of the position */
static void path_move(cEsp* esp)
{
    ESP06_WORK* wk = &((cEsp06*)esp)->work;

    if (esp->parent != pEffParentWorld && esp->parent_time != 0xFF && esp->time >= esp->parent_time) {
        PSMTXMultVecSR(esp->parent->mat, &wk->ofs, &wk->ofs);
        PSMTXMultVecSR(esp->parent->mat, &esp->speed, &esp->speed);
        PSMTXMultVecSR(esp->parent->mat, &esp->accel, &esp->accel);
        if (esp->flag & 1) {
            Mtx m;
            RotMatrix(m, esp->ang);
            PSMTXConcat(esp->parent->mat, m, m);
            Matrix2AxisAngle(m, esp->ang);
        }
        PSMTXConcat(esp->parent->mat, wk->mat, wk->mat);
        wk->flag |= 0x80;
        esp->parent = pEffParentWorld;
    }
    if (esp->move_start <= esp->time) {
        PSVECAdd(&wk->ofs, &esp->speed, &wk->ofs);
        wk->speed += wk->accel;
        PSVECAdd(&esp->speed, &esp->accel, &esp->speed);
        PSVECScale(&esp->speed, &esp->speed, esp->speed_rate);
    }
    if (esp->scale_speed != 0.0f && esp->scale_start <= esp->time) {
        esp->scale += esp->scale_speed;
        esp->scale_speed *= esp->scale_rate;
        if (esp->scale <= 0.0f) {
            PushEsp(esp);
            return;
        }
    }
    PSVECAdd(&esp->ang, &esp->ang_speed, &esp->ang);
    if (!esp->ColorUpdate()) {
        return;
    }
    if (esp->life != 0 && esp->time >= esp->life) {
        PushEsp(esp);
        return;
    }
    esp->time++;
    if (!esp->AnmMove()) {
        PushEsp(esp);
        return;
    }
    if (wk->wait_count == 0) {
        wk->len += wk->speed;
    } else {
        wk->wait_count--;
    }
    if (!get_path_pos(esp)) {
        if (wk->flag & 1) {
            if (wk->speed > 0.0f) {
                wk->len -= PathGetLength(wk->path);
            } else {
                wk->len += PathGetLength(wk->path);
            }
            get_path_pos(esp);
            wk->wait_count = wk->wait;
            if (wk->wait_rand) {
                wk->wait += Rnd() % wk->wait_rand;
            }
        } else if (wk->flag & 2) {
            if (wk->speed > 0.0f) {
                wk->len = PathGetLength(wk->path) - 0.1f;
            } else {
                wk->len = 0.0f;
            }
            get_path_pos(esp);
            wk->flag |= 4;
        } else {
            PushEsp(esp);
            return;
        }
    }
    if (wk->flag & 0x80) {
        PSMTXMultVec(wk->mat, &esp->pos, &esp->pos);
    }
    PSVECAdd(&esp->pos, &wk->ofs, &esp->pos);
}

void cEsp06::move()
{
    path_move(this);
}

int cEsp06::SetFreeWork(cEspSeqTbl* tbl, u32* seed)
{
    ESP06_WORK* wk = &work;
    float speed;

    wk->eff_no = (u8)tbl->prm[0];
    wk->path_no = tbl->prm[1];
    wk->flag = tbl->prm[2];
    wk->speed = tbl->prm_int[0];
    wk->accel = tbl->prm_int[1] * 0.1f;
    wk->speed += tbl->prm_int[2] * fRandSeed1_1(seed);
    wk->wait = tbl->prm_sub[0];
    wk->wait_rand = tbl->prm_sub[1];
    speed = tbl->prm_int[0];
    if (speed != 0.0f) {
        if (speed > 0.0f) {
            if (wk->speed < 0.0f) {
                wk->speed = -wk->speed;
            }
        } else {
            if (wk->speed > 0.0f) {
                wk->speed = -wk->speed;
            }
        }
    }
    wk->path = EspGetPathAddr(wk->eff_no, wk->path_no);
    if (wk->path == NULL) {
        return 0;
    }
    wk->ofs = pos;
    if (tbl->prm_vec[1].x != 0.0f || tbl->prm_vec[1].y != 0.0f || tbl->prm_vec[1].z != 0.0f) {
        Vec v;
        v.x = tbl->prm_vec[1].x;
        v.y = tbl->prm_vec[1].y;
        v.z = tbl->prm_vec[1].z;
        wk->flag |= 0x80;
        PSVECScale(&v, &v, DEG_TO_RAD);
        RotMatrix(wk->mat, v);
    } else {
        PSMTXIdentity(wk->mat);
    }
    if (tbl->prm_vec[0].x != 0.0f || tbl->prm_vec[0].y != 0.0f || tbl->prm_vec[0].z != 0.0f) {
        Vec v;
        Mtx m;
        v.x = tbl->prm_vec[0].x;
        v.y = tbl->prm_vec[0].y;
        v.z = tbl->prm_vec[0].z;
        PSVECScale(&v, &v, 0.1f);
        v.x += 1.0f;
        v.y += 1.0f;
        v.z += 1.0f;
        wk->flag |= 0x80;
        PSMTXScale(m, v.x, v.y, v.z);
        PSMTXConcat(wk->mat, m, wk->mat);
    }
    if (tbl->prm_vec[2].x != 0.0f || tbl->prm_vec[2].y != 0.0f) {
        float rate = tbl->prm_vec[2].x * 0.01f;
        rate += tbl->prm_vec[2].y * 0.01f * fRandSeed0_1(seed);
        if (rate > 1.0f) {
            rate -= (u32)rate;
        }
        if (rate < 0.0f) {
            rate += (u32)-rate + 1.0f;
        }
        wk->len = rate * PathGetLength(wk->path);
    } else if (wk->speed < 0.0f) {
        wk->len = PathGetLength(wk->path);
    }
    return 1;
}
