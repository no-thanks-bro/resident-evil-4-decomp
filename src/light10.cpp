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
    light->field_0x18 *= 0.3f;
    if (light->field_0x18 < 0.1f) {
        light->field_0x18 = 0.0f;
        delete light;
    }
}
