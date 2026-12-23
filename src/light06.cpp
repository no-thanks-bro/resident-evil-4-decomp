/* A light that fades in or out. */
#include "light06.h"
#include "light.h"

struct LIGHT06_WORK {
    float start;
    float speed;
    float rate;
};

/* A light that fades in or out. */
void Light06_Move(cLight* light)
{
    LIGHT06_WORK* work = (LIGHT06_WORK*)light->work;

    switch (light->r_no) {
    case 0:
        work->rate = work->start;
        light->r_no = 1;
    case 1:
        work->rate += work->speed;
        if (work->speed > 0.0f) {
            if (work->rate > 1.0f) {
                work->rate = 1.0f;
            }
        } else {
            if (work->rate < 0.0f) {
                work->rate = 0.0f;
            }
        }
        light->color.r = work->rate * light->base_color.r;
        light->color.g = work->rate * light->base_color.g;
        light->color.b = work->rate * light->base_color.b;
        break;
    }
}
