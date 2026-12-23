/* Shakes the camera. */
#include "quake.h"
#include "camera.h"
#include "global.h"
#include "ps2mtx.h"
#include "vu0math.h"

QUAKE Quake;

static s8 rnd_tbl[16] = { 0, -1, 1, 2, -1, 0, 1, -1, 1, -1, 0, 1, -1, -2, 0, 1 };

static void quakeCalc();
static void quakeCamera();

void QuakeMove()
{
    quakeCalc();
    if (Quake.active) {
        quakeCamera();
    }
}

void QuakeInit()
{
    QUAKE_WORK* w = Quake.work;

    for (int i = 0; i < 16; i++, w++) {
        w->clear();
        w->axis = 0;
    }
    Quake.rnd_no = 0;
}

void QuakeExec(u32 id, u32 delay, int time, float power, u32 axis)
{
    QUAKE_WORK* w = Quake.work;

    for (int i = 0; i < 16; i++, w++) {
        if (!(w->flag & 1)) {
            w->flag = 1;
            w->id = id;
            w->delay = delay;
            w->time = time;
            w->power = power;
            w->axis = axis;
            break;
        }
    }
}

void QuakeKill(u32 id)
{
    QUAKE_WORK* w = Quake.work;

    for (u32 i = 0; i < 16; i++, w++) {
        if (w->flag & 1 && w->id == id) {
            w->clear();
        }
    }
}

static void quakeCalc()
{
    QUAKE_WORK* w;
    int i;

    Quake.active = 0;
    Quake.power = 0.0f;
    Quake.axis = 0;
    for (i = 0, w = Quake.work; i < 16; i++, w++) {
        if (w->flag & 1) {
            if (w->delay) {
                w->delay--;
            } else if (w->time == 0) {
                w->clear();
                w->axis = 0;
            } else {
                Quake.active = 1;
                if (Quake.power < w->power) {
                    Quake.power = w->power;
                    Quake.axis |= w->axis;
                }
                w->time--;
            }
        }
    }
}

/* Moves the camera and what it looks at. */
static void quakeCamera()
{
    CAMERA* cam = &pG->camera;
    Vec move = { 0.0f, 0.0f, 0.0f };

    if (Quake.axis & QUAKE_X) {
        Quake.rnd_no = (Quake.rnd_no + 1) & 0xF;
        move.x = rnd_tbl[Quake.rnd_no] * Quake.power;
    }
    if (Quake.axis & QUAKE_Y) {
        Quake.rnd_no = (Quake.rnd_no + 1) & 0xF;
        move.y = rnd_tbl[Quake.rnd_no] * Quake.power;
    }
    if (Quake.axis & QUAKE_Z) {
        Quake.rnd_no = (Quake.rnd_no + 1) & 0xF;
        move.z = rnd_tbl[Quake.rnd_no] * Quake.power;
    }
    PSMTXMultVecSR(cam->mtx, &move, &move);
    PSVECAdd(&cam->pos, &move, &cam->pos);
    PSVECAdd(&cam->target, &move, &cam->target);
    CameraSetOrientationUp(cam);
}
