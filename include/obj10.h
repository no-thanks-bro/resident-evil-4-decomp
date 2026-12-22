#ifndef OBJ10_H
#define OBJ10_H

#include "types.h"
#include "vec.h"
#include "obj.h"

class cModel;
class cObj;
struct tagVec;

class cWepItem : public cObj {
public:
    s32 field_0x3f0;                 /* 0x3F0 */
    s32 field_0x3f4;                 /* 0x3F4 ? */
    u16 field_0x3f8;                 /* 0x3F8 ? */
    u8 field_0x3fa[0x6];             /* 0x3FA */
    Vec field_0x400;                 /* 0x400 */
    Vec field_0x410;                 /* 0x410 */
    float field_0x420;               /* 0x420 ? */
    float field_0x424;               /* 0x424 */
    s32 field_0x428;                 /* 0x428 */
    cModel* field_0x42c;             /* 0x42C ? */
    s32 field_0x430;                 /* 0x430 ? */
    u8 field_0x434[0xc];             /* 0x434 */
    Vec field_0x440;                 /* 0x440 ? */
    Vec field_0x450;                 /* 0x450 */
    s32 field_0x460;                 /* 0x460 */
    u8 field_0x464;                  /* 0x464 ? */
    u8 field_0x465[0x3];             /* 0x465 */
    s32 field_0x468;                 /* 0x468 */
    u8 field_0x46c;                  /* 0x46C */
    u8 field_0x46d[0xb];             /* 0x46D */
    s32 field_0x478;                 /* 0x478 ? */
    u8 field_0x47c;                  /* 0x47C ? */
    u8 field_0x47d[0x3];             /* 0x47D */
    s32 field_0x480;                 /* 0x480 */
    s32 field_0x484;                 /* 0x484 ? */
    u8 field_0x488;                  /* 0x488 ? */
    u8 field_0x489;                  /* 0x489 ? */
    u8 field_0x48a[0x2];             /* 0x48A */
    s32 field_0x48c;                 /* 0x48C ? */
    /* size 0x490 or more */

    virtual void beginEvent(u32);
    virtual void move();

    void move00();
    void move01();
    void dmgSet(u32);
    void hitCkPl();
};

cObj* SetObj10(u32, u32, tagVec*, tagVec*, tagVec*, float, float, int, u32);
void Obj10SetEst(cObj*, u32, u32, u32, u32, u32, u32, u32, u32, u32);

#endif
