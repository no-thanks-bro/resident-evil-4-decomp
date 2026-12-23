/* A part of the scenery that turns or swings. */
#include "obj02.h"
#include "motion.h"
#include "ps2mtx.h"
#include "vu0math.h"

cObjScr::cObjScr()
{
    flag = 0;
    callback = NULL;
}

void cObjScr::move()
{
    switch (type) {
    case 1:
        moveRotate();
        break;
    case 2:
        moveSwingRot();
        break;
    }
    if (motion.data) {
        MotionMove(this, NULL);
        light_info.updateMatrix(this);
    } else {
        matUpdate();
    }
    if (callback) {
        callback(this);
    }
}

void cObjScr::moveRotate()
{
    if (rotate.flag & 1) {
        PSVECAdd(&parts->ang, &rotate.speed, &parts->ang);
    } else {
        PSVECAdd(&ang, &rotate.speed, &ang);
    }
}

void cObjScr::moveSwingRot()
{
    OBJ_SWING* wk = &swing;

    if (r_no[0] == 0) {
        wk->base_x = ang.x;
        wk->base_y = ang.y;
        wk->base_z = ang.z;
        r_no[0] = 1;
    }
    wk->time += 1.0f;
    ang.x = wk->base_x + wk->width_x * Vu0Sinf(wk->phase_x + wk->speed_x * wk->time);
    ang.y = wk->base_y + wk->width_y * Vu0Sinf(wk->phase_y + wk->speed_y * wk->time);
    ang.z = wk->base_z + wk->width_z * Vu0Sinf(wk->phase_z + wk->speed_z * wk->time);
}

void cObjScr::SetCallBack(void (*func)(cObjScr*))
{
    callback = func;
}
