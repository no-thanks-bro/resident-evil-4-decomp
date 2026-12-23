/* A light whose brightness follows a path. */
#include "light05.h"
#include "light.h"
#include "light_area.h"

struct LIGHT05_WORK {
    cLightPath path;
    u8 path_no;
    u8 path_type;
};

/* A light whose brightness follows a path, a list of levels from 0 to 200. */
void Light05_Move(cLight* light)
{
    LIGHT05_WORK* work = (LIGHT05_WORK*)light->work;

    switch (light->r_no) {
    case 0:
        work->path.setPath((u8*)LightMgr.getPathPtr(work->path_no), work->path_type);
        light->r_no = 1;
    case 1:
        int level = work->path.movePath();
        if (level == 255) {
            LightMgr.destroy(light);
        } else {
            float rate = level * 0.005f;
            light->color.r = rate * light->base_color.r;
            light->color.g = rate * light->base_color.g;
            light->color.b = rate * light->base_color.b;
            light->color.a = rate * light->base_color.a;
        }
        break;
    }
}
