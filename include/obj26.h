#ifndef OBJ26_H
#define OBJ26_H

#include "types.h"
#include "obj.h"

class cObj26 : public cObj {
public:
    u8 field_0x3f0[0x8];             /* 0x3F0 */
    s32 field_0x3f8;                 /* 0x3F8 ? */
    u8 field_0x3fc[0x4];             /* 0x3FC */
    /* size 0x400 or more */

    virtual void move();
};

#endif
