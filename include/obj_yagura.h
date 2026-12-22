#ifndef OBJ_YAGURA_H
#define OBJ_YAGURA_H

#include "types.h"
#include "obj.h"

struct tagVec;

struct OBJ_YAGURA_WORK {
    u8 field_0x00[0x30]; /* 0x00 */
    u32 motion_vib;      /* 0x30: the motion that shakes it */
};

class cObjYagura : public cObj {
public:
    OBJ_YAGURA_WORK wk; /* 0x3F0 */

    virtual void move();

    void setMotionVib(u32);
    void setVib();
};

cObjYagura* SetYagura(u32, u32, tagVec*, tagVec*);

#endif
