#ifndef OBJ14_H
#define OBJ14_H

#include "types.h"
#include "em_cloth.h"
#include "obj.h"

class cEmHit;

struct tagVec;

struct OBJ_BELL_WORK {
    u8 field_0x00[0xA]; /* 0x00 */
    s16 ring_time;      /* 0x0A: how long it is heard */
    cEmHit* hit;        /* 0x0C: what the shots hit */
    CLOTH_INFO cloth;   /* 0x10 */
};

class cObjBell : public cObj {
public:
    OBJ_BELL_WORK wk; /* 0x3F0 */

    virtual void move();

    void setBreak();
    int ckBreakEnable();
    int ckBreak();
};

cObjBell* SetObjBell(u32, u32, tagVec*, tagVec*);

#endif
