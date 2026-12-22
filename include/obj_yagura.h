#ifndef OBJ_YAGURA_H
#define OBJ_YAGURA_H

#include "types.h"
#include "obj.h"

struct tagVec;

class cObjYagura : public cObj {
public:
    u8 field_0x3f0[0x30];            /* 0x3F0 */
    s32 field_0x420;                 /* 0x420 */
    u8 field_0x424[0xc];             /* 0x424 */
    /* size 0x430 or more */

    virtual void move();

    void setMotionVib(u32);
    void setVib();
};

cObjYagura* SetYagura(u32, u32, tagVec*, tagVec*);

#endif
