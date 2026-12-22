/* MATCH with LIMIT_ANGLE of process/parked/math/fpu_5.cpp in vu0math.h; waits only for the rule about ordinary
   instructions in asm. Then this file is src/light07.cpp and the unit is complete. */
#include "light07.h"
#include "light.h"
#include "ps2mtx.h"
#include "vu0math.h"

struct LIGHT07_WORK {
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
    f32 field_0x0c;
    f32 add_x;
    f32 add_y;
    f32 add_z;
};

cLight07::cLight07()
{
}

/* A far light whose direction turns. */
void Light07_Move(cLight* light)
{
    LIGHT07_WORK* work = (LIGHT07_WORK*)light->work;
    Vec* normal = &light->normal;
    Vec rot = (Vec){ work->rot_x, work->rot_y, work->rot_z, 1.0f };
    Vec add = (Vec){ work->add_x, work->add_y, work->add_z, 1.0f };

    switch (light->r_no) {
    case 0:
        light->color = light->base_color;
        light->r_no = 1;
    case 1:
        PSVECAdd(&rot, &add, &rot);
        work->rot_x = LIMIT_ANGLE(rot.x);
        work->rot_y = LIMIT_ANGLE(rot.y);
        work->rot_z = LIMIT_ANGLE(rot.z);
        normal->x = Vu0Cosf(work->rot_x) * Vu0Sinf(work->rot_y) * 100000.0f;
        normal->y = Vu0Sinf(work->rot_x) * 100000.0f;
        normal->z = Vu0Cosf(work->rot_x) * Vu0Cosf(work->rot_y) * 100000.0f;
        break;
    }
}
