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
    Mtx field_0x10;     /* 0x10 */
    Mtx field_0x50;     /* 0x50 */
    Vec world;          /* 0x90 */
    Vec field_0xa0;     /* 0xA0 */
    Vec field_0xb0;     /* 0xB0 */
    Vec pos;            /* 0xC0 */
    Vec ang;            /* 0xD0 */
    Vec sca;            /* 0xE0 */
    Vec field_0xf0;     /* 0xF0 */
    cCoord* parent;     /* 0x100 */
    int field_0x104;    /* 0x104 */
    int field_0x108;    /* 0x108 */
    u8 field_0x10c[4];  /* 0x10C */

    cCoord()
    {
        PSMTXIdentity(field_0x10);
        PSMTXIdentity(field_0x50);
        parent = NULL;
        sca.x = 1.0f;
        sca.y = 1.0f;
        sca.z = 1.0f;
        field_0xf0.x = 1.0f;
        field_0xf0.y = 1.0f;
        field_0xf0.z = 1.0f;
    }
    virtual void matUpdate()
    {
        RotMatrix(field_0x50, ang);
        TransMatrix(field_0x50, pos);
        ScaleMatrix(field_0x50, sca);
        PSMTXCopy(field_0x50, field_0x10);
    }
};

#endif
