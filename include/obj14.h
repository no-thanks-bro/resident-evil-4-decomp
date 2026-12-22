#ifndef OBJ14_H
#define OBJ14_H

#include "types.h"
#include "em_cloth.h"
#include "obj.h"

class cEmHit;
struct tagVec;

class cObjBell : public cObj {
public:
    u8 field_0x3f0[0xa];             /* 0x3F0 */
    s16 field_0x3fa;                 /* 0x3FA ? */
    cEmHit* field_0x3fc;             /* 0x3FC */
    CLOTH_INFO field_0x400;          /* 0x400 */
    /* size 0x460 or more */

    virtual void move();

    void setBreak();
    int ckBreakEnable();
    int ckBreak();
};

int SetObjBell(u32, u32, tagVec*, tagVec*);

#endif
