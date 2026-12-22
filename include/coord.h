#ifndef COORD_H
#define COORD_H

#include "types.h"
#include "unit.h"
#include "vec.h"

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

    virtual void matUpdate();    // inline
};

#endif
