/* A light that dies away after some time. */
#include "light10.h"
#include "light.h"

struct LIGHT10_WORK {
    u8 timer;
};

/* A light that dies away after some time. */
void Light10_Move(cLight* light)
{
    LIGHT10_WORK* work = (LIGHT10_WORK*)light->work;

    if (work->timer) {
        work->timer--;
        return;
    }
    light->bright *= 0.3f;
    if (light->bright < 0.1f) {
        light->bright = 0.0f;
        delete light;
    }
}
