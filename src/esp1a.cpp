/* An effect that comes out of the line between two parts of a model. */
#include "esp1a.h"
#include "camera.h"
#include "coord.h"
#include "eff_sys.h"
#include "esp_sub.h"
#include "global.h"
#include "math.h"
#include "model.h"
#include "new.h"
#include "ps2mtx.h"
#include "rnd.h"
#include "vu0math.h"

cEsp* Esp1a_Create()
{
    return new cEsp1a;
}

void cEsp1a::move()
{
    ESP1A_WORK* wk = &work;

    PSVECSubtract(&pos, &wk->shake, &pos);
    if (CommonMove()) {
        if (!AnmMove()) {
            PushEsp(this);
            return;
        }

        CAMERA* cam = &pG->camera;
        Vec dir, up, side, add, world;

        if (parent != pEffParentWorld) {
            PSMTXMultVec(parent->mat, &pos, &world);
        } else {
            world = pos;
        }
        PSVECSubtract(&world, &cam->pos, &dir);
        VECNormalize(&dir, &dir);
        CameraGetUpVec(cam, &up);
        PSVECCrossProduct(&dir, &up, &side);
        PSVECScale(&dir, &wk->shake, -wk->near_ofs);
        PSVECScale(&side, &add, wk->width * fRand1_1());
        PSVECAdd(&wk->shake, &add, &wk->shake);
        PSVECScale(&up, &add, wk->height * fRand1_1());
        PSVECAdd(&wk->shake, &add, &wk->shake);
        if (parent != pEffParentWorld) {
            Mtx inv;
            PSMTXInverse(parent->mat, inv);
            PSMTXMultVecSR(inv, &wk->shake, &wk->shake);
        }
        PSVECAdd(&pos, &wk->shake, &pos);
    }
}

/* The turn around x and around y that brings the z axis into the direction. */
void get_angle(const tagVec& dir, float& ang_x, float& ang_y)
{
    Vec v;
    float s, c;

    if (dir.x == 0.0f && dir.z == 0.0f) {
        ang_y = 0.0f;
    } else {
        ang_y = Vu0Atan2f(dir.x, dir.z);
    }
    s = Vu0Sinf(-ang_y);
    c = Vu0Cosf(-ang_y);
    v.x = c * dir.x + s * dir.z;
    v.y = dir.y;
    v.z = -s * dir.x + c * dir.z;
    if (v.y == 0.0f && v.z == 0.0f) {
        ang_x = 0.0f;
    } else {
        ang_x = -Vu0Atan2f(v.y, v.z);
    }
}

int cEsp1a::SetFreeWork(cEspSeqTbl* tbl, u32* seed)
{
    ESP1A_WORK* wk = &work;

    if (parent == pEffParentWorld || (parent_time != 0xFF && time < parent_time) || tbl->prm[0] >= model->parts_num) {
        return 0;
    }

    cParts* parts = model->getPartsPtr(tbl->prm[0]);
    float range = 1.0f;
    Vec line = { 0.0f, 0.01f, 0.0f };
    Vec add;
    Mtx inv;
    Vec line_ang;
    Mtx line_mat;
    Vec ofs;
    Mtx rot;
    float ang, len, min;

    pos.x = tbl->pos.x;
    pos.y = tbl->pos.y;
    pos.z = tbl->pos.z;
    PSMTXMultVec(parts->mat, &line, &line);
    PSMTXInverse(parent->mat, inv);
    PSMTXMultVec(inv, &line, &line);
    get_angle(line, line_ang.x, line_ang.y);
    line_ang.z = 0.0f;
    RotMatrix(line_mat, line_ang);
    ang = fRandSeed0_1(seed) * 2.0f * 3.1415927f;
    ofs.x = SINF(ang) * tbl->pos_rand.z * fRandSeed0_1(seed);
    ofs.y = COSF(ang) * tbl->pos_rand.z * fRandSeed0_1(seed);
    ofs.z = 0.0f;
    PSMTXMultVec(line_mat, &ofs, &ofs);
    PSVECAdd(&pos, &ofs, &pos);
    len = PSVECMag(&line);
    min = tbl->pos_rand.x / len;
    range -= min;
    range += tbl->pos_rand.y / len;
    PSVECScale(&line, &add, min + fRandSeed0_1(seed) * range);
    PSVECAdd(&pos, &add, &pos);
    PSMTXMultVec(parent->mat, &pos, &pos);
    model->getPartsPtr(parts_no);
    low_RotMatrix(rot, model->ang);
    PSMTXMultVecSR(rot, &speed, &speed);
    PSMTXMultVecSR(rot, &accel, &accel);
    parent = pEffParentWorld;
    model = NULL;
    /* FAKE: the same four lines in both cases. The compiled code shows that they stood there twice and were joined;
       what the two cases were is not known, only that the test needs no value from memory. */
    if (parent) {
        wk->width = tbl->prm_vec[0].x;
        wk->height = tbl->prm_vec[0].y;
        wk->near_ofs = tbl->prm_vec[0].z;
        return 1;
    }
    wk->width = tbl->prm_vec[0].x;
    wk->height = tbl->prm_vec[0].y;
    wk->near_ofs = tbl->prm_vec[0].z;
    return 1;
}
