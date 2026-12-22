/* MATCH with LIMIT_ANGLE of process/parked/math/fpu_5.cpp in vu0math.h; waits only for the rule about ordinary
   instructions in asm. Then this file is src/light02.cpp and the unit is complete. */
#include "light02.h"
#include "light.h"
#include "ps2mtx.h"
#include "vu0math.h"

struct LIGHT02_WORK {
    f32 base;
    f32 range;
    f32 speed;
    f32 ang;
};

/* A light that swells and fades like a wave; speed = turns per second. */
void Light02_Move(cLight* light)
{
    LIGHT02_WORK* work = (LIGHT02_WORK*)light->work;
    f32 rate;
    f32 c;

    work->ang += work->speed * 6.283185307f / 30.0f;
    work->ang = LIMIT_ANGLE(work->ang);
    rate = work->base + work->range * Vu0Sinf(work->ang);

    c = rate * light->base_color.r;
    if (c < 0.0f) {
        c = 0.0f;
    } else if (c > 255.0f) {
        c = 255.0f;
    }
    light->color.r = c;

    c = rate * light->base_color.g;
    if (c < 0.0f) {
        c = 0.0f;
    } else if (c > 255.0f) {
        c = 255.0f;
    }
    light->color.g = c;

    c = rate * light->base_color.b;
    if (c < 0.0f) {
        c = 0.0f;
    } else if (c > 255.0f) {
        c = 255.0f;
    }
    light->color.b = c;

    light->color.a = light->base_color.a;
}
