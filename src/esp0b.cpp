#include "esp0b.h"
#include "camera.h"
#include "coord.h"
#include "eff_sys.h"
#include "esp_sub.h"
#include "global.h"
#include "new.h"
#include "ps2mtx.h"
#include "rnd.h"
#include "vu0math.h"

cEsp* Esp0b_Create()
{
    return new cEsp0b;
}

void cEsp0b::move()
{
    ESP0B_WORK* wk = &work;

    if (!(core.field_0x00 & 0x8000)) {
        if ((wk->flag & 1) || (flag2 & 2)) {
            pos = wk->base;
        } else {
            PSVECSubtract(&pos, &wk->shake, &pos);
        }
    }
    if (CommonMove()) {
        if (!AnmMove()) {
            PushEsp(this);
            return;
        }
        if (core.field_0x00 & 0x8000) {
            return;
        }
        if (!(wk->flag & 1) && !(flag2 & 2) && parent == pEffParentWorld && (flag2 & 0x1000)) {
            wk->base = pos;
            flag2 |= 2;
        }

        CAMERA* cam = &pG->camera;
        Vec dir, up, side, add, world;

        if (parent != pEffParentWorld) {
            PSMTXMultVec(parent->field_0x10, &pos, &world);
        } else {
            world = pos;
        }
        PSVECSubtract(&world, &cam->pos, &dir);
        if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
            dir.x = dir.y = dir.z = 0.0f;
        } else {
            VECNormalize(&dir, &dir);
        }
        CameraGetUpVec(cam, &up);
        PSVECCrossProduct(&dir, &up, &side);
        PSVECScale(&dir, &wk->shake, -wk->near_ofs);
        PSVECScale(&side, &add, wk->width * fRand1_1());
        PSVECAdd(&wk->shake, &add, &wk->shake);
        PSVECScale(&up, &add, wk->height * fRand1_1());
        PSVECAdd(&wk->shake, &add, &wk->shake);
        if (parent != pEffParentWorld) {
            Mtx inv;
            EspMTXInverse(&parent->field_0x10, &inv);
            PSMTXMultVecSR(inv, &wk->shake, &wk->shake);
        }
        PSVECAdd(&pos, &wk->shake, &pos);
    }
}

void Esp0b_Trans(cEsp* esp)
{
    if (esp->core.field_0x00 & 0x8000) {
        CAMERA* cam = &pG->camera;
        ESP0B_WORK* wk = &((cEsp0b*)esp)->work;
        Vec dir, up, side, add, world;

        if (esp->parent != pEffParentWorld) {
            PSMTXMultVec(esp->parent->field_0x10, &esp->pos, &world);
        } else {
            world = esp->pos;
        }
        PSVECSubtract(&world, &cam->pos, &dir);
        if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
            dir.x = dir.y = dir.z = 0.0f;
        } else {
            VECNormalize(&dir, &dir);
        }
        CameraGetUpVec(cam, &up);
        PSVECCrossProduct(&dir, &up, &side);
        PSVECScale(&dir, &wk->shake, -wk->near_ofs);
        PSVECScale(&side, &add, wk->width * fRand1_1());
        PSVECAdd(&wk->shake, &add, &wk->shake);
        PSVECScale(&up, &add, wk->height * fRand1_1());
        PSVECAdd(&wk->shake, &add, &wk->shake);
        if (esp->parent != pEffParentWorld) {
            Mtx inv;
            PSMTXInverse(esp->parent->field_0x10, inv);
            PSMTXMultVecSR(inv, &wk->shake, &wk->shake);
        }
        PSVECAdd(&esp->pos, &wk->shake, &esp->pos);
        EspCommonTrans(esp);
        if (wk->flag & 1) {
            esp->pos = wk->base;
        } else {
            PSVECSubtract(&esp->pos, &wk->shake, &esp->pos);
        }
    } else {
        EspCommonTrans(esp);
    }
}

int cEsp0b::SetFreeWork(cEspSeqTbl* tbl, u32*)
{
    ESP0B_WORK* wk = &work;

    wk->width = tbl->prm_vec[0].x;
    wk->height = tbl->prm_vec[0].y;
    wk->near_ofs = tbl->prm_vec[0].z;
    wk->base = pos;
    if (parent == pEffParentWorld && speed.x == 0.0f && speed.y == 0.0f && speed.z == 0.0f && accel.x == 0.0f
        && accel.y == 0.0f && accel.z == 0.0f) {
        wk->flag |= 1;
    }
    return 1;
}
