#ifndef OBJ1C_H
#define OBJ1C_H

#include "types.h"
#include "vec.h"
#include "obj.h"

struct tagVec;

class cObj1c : public cObj {
public:
    u8 field_0x3f0[0xc];             /* 0x3F0 */
    s32 field_0x3fc;                 /* 0x3FC */
    u8 field_0x400[0x4];             /* 0x400 */
    s32 field_0x404;                 /* 0x404 */
    u8 field_0x408[0x8];             /* 0x408 */
    Vec field_0x410;                 /* 0x410 ? */
    u8 field_0x420[0x10];            /* 0x420 */
    u8 field_0x430;                  /* 0x430 */
    u8 field_0x431[0x3];             /* 0x431 */
    s32 field_0x434;                 /* 0x434 ? */
    s32 field_0x438;                 /* 0x438 */
    s32 field_0x43c;                 /* 0x43C ? */
    s32 field_0x440;                 /* 0x440 */
    /* size 0x450 or more */

    virtual void move();

    void setMotion(u32, u32, u32, u32);
    void setCrash();
    void setCrashBig(tagVec*);
    int ckCrash();
};

cObj1c* SetFloatIsland(u32, u32, tagVec*, tagVec*);

#endif
