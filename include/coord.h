#ifndef COORD_H
#define COORD_H

#include "types.h"
#include "math.h"
#include "ps2mtx.h"
#include "unit.h"
#include "vec.h"
#include "vu0math.h"

class cCoord : public cUnit {
public:
    int field_0x0c;     /* 0x0C */
    Mtx mat;            /* 0x10: its pose in the world */
    Mtx local_mat;      /* 0x50: the same, as the parent sees it */
    Vec world;          /* 0x90 */
    Vec old_world;      /* 0xA0: world, one frame before */
    Vec older_world;    /* 0xB0: two frames before */
    Vec pos;            /* 0xC0 */
    Vec ang;            /* 0xD0 */
    Vec sca;            /* 0xE0 */
    Vec world_sca;      /* 0xF0: the scale with that of the parents */
    cCoord* parent;     /* 0x100 */
    int field_0x104;    /* 0x104 */
    int field_0x108;    /* 0x108 */
    u8 field_0x10c[4];  /* 0x10C */

    cCoord()
    {
        PSMTXIdentity(mat);
        PSMTXIdentity(local_mat);
        parent = NULL;
        sca.x = 1.0f;
        sca.y = 1.0f;
        sca.z = 1.0f;
        world_sca.x = 1.0f;
        world_sca.y = 1.0f;
        world_sca.z = 1.0f;
    }
    virtual void matUpdate()
    {
        RotMatrix(local_mat, ang);
        TransMatrix(local_mat, pos);
        ScaleMatrix(local_mat, sca);
        PSMTXCopy(local_mat, mat);
    }
};

#endif
