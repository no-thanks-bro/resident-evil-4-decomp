#include "esp1a.h"
#include "camera.h"
#include "coord.h"
#include "eff_sys.h"
#include "esp_sub.h"
#include "global.h"
#include "include_asm.h"
#include "light.h"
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
            PSMTXMultVec(parent->field_0x10, &pos, &world);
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
            PSMTXInverse(parent->field_0x10, inv);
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

INCLUDE_ASM(SetFreeWork__6cEsp1aP10cEspSeqTblPUi);
