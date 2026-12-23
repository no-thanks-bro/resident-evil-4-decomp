/* A light that flickers. */
#include "light01.h"
#include "rnd.h"

struct LIGHT01_WORK {
    u8 field_0x00[4];
    s8 range;
};

cLight01::cLight01()
{
}

/* A light that flickers. */
void Light01_Move(cLight* light)
{
    LIGHT01_WORK* work = (LIGHT01_WORK*)light->work;
    int add;
    int c;

    if (work->range) {
        add = Rnd() % (work->range * 2) - work->range;
    } else {
        add = 0;
    }

    c = light->base_color.r + add;
    if (c < 0) {
        c = 0;
    } else if (c > 255) {
        c = 255;
    }
    light->color.r = c;

    c = light->base_color.g + add;
    if (c < 0) {
        c = 0;
    } else if (c > 255) {
        c = 255;
    }
    light->color.g = c;

    c = light->base_color.b + add;
    if (c < 0) {
        c = 0;
    } else if (c > 255) {
        c = 255;
    }
    light->color.b = c;

    light->color.a = light->base_color.a;
}
