#ifndef OBJ_PILLAR_H
#define OBJ_PILLAR_H

#include "types.h"
#include "vec.h"
#include "obj.h"

class cSat;
struct tagVec;

class cObjPillar : public cObj {
public:
    s32 field_0x3f0;                 /* 0x3F0 */
    s32 field_0x3f4;                 /* 0x3F4 */
    s32 field_0x3f8;                 /* 0x3F8 */
    void* field_0x3fc;               /* 0x3FC ? */
    s32 field_0x400;                 /* 0x400 */
    s32 field_0x404;                 /* 0x404 */
    s32 field_0x408;                 /* 0x408 */
    s32 field_0x40c;                 /* 0x40C */
    s32 field_0x410;                 /* 0x410 */
    s32 field_0x414;                 /* 0x414 ? */
    s32 field_0x418;                 /* 0x418 ? */
    u8 field_0x41c[0x4];             /* 0x41C */
    Vec field_0x420;                 /* 0x420 */
    Vec field_0x430;                 /* 0x430 */
    s32 field_0x440;                 /* 0x440 ? */
    float field_0x444;               /* 0x444 */
    float field_0x448;               /* 0x448 */
    u8 field_0x44c[0x4];             /* 0x44C */
    s32 field_0x450;                 /* 0x450 */
    cSat* field_0x454;               /* 0x454 */
    u8 field_0x458;                  /* 0x458 */
    /* size 0x460 or more */

    virtual void move();

    void setMotion(u32);
    int ckSet();
    void setBreak(tagVec*, u32, u32);
    void setThrow(u32, u32, u32, u32, u32);
    void setFall(u32, u32);
};

cObjPillar* SetPillar(u32, u32, tagVec*, tagVec*);

#endif
