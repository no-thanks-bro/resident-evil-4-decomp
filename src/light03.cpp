/* A light whose direction turns by a fixed angle every frame. */
#include "light03.h"
#include "light.h"
#include "math.h"
#include "ps2mtx.h"
#include "vu0math.h"

struct LIGHT03_WORK {
    Vec rot;
};

/* A light whose direction turns by a fixed angle every frame. */
void Light03_Move(cLight* light)
{
    LIGHT03_WORK* work = (LIGHT03_WORK*)light->work;
    Vec* normal = &light->normal;
    Mtx m;

    if (PSVECMag(normal) < 0.9f) {
        normal->x = 0.0f;
        normal->y = 0.0f;
        normal->z = 1.0f;
    }
    RotMatrix(m, work->rot);
    PSMTXMultVec(m, normal, normal);
    VECNormalize(normal, normal);
    light->color = light->base_color;
}
