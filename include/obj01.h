#ifndef OBJ01_H
#define OBJ01_H

#include "types.h"
#include "vec.h"
#include "obj.h"

class cModel;
class cObj;
struct tagVec;

class cObj01 : public cObj {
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
    s32 field_0x464;                 /* 0x464 ? */
    s32 field_0x468;                 /* 0x468 */
    s32 field_0x46c;                 /* 0x46C ? */
    s32 field_0x470;                 /* 0x470 ? */
    s32 field_0x474;                 /* 0x474 ? */
    s32 field_0x478;                 /* 0x478 ? */
    s32 field_0x47c;                 /* 0x47C ? */
    s32 field_0x480;                 /* 0x480 */
    s32 field_0x484;                 /* 0x484 ? */
    u8 field_0x488;                  /* 0x488 ? */
    u8 field_0x489[0x3];             /* 0x489 */
    s32 field_0x48c;                 /* 0x48C ? */
    /* size 0x490 or more */

    virtual void move();

    void move00();
    void move01();
    void dmgSet(u32);
};

cObj* SetObj01(u32, u32, tagVec*, tagVec*, tagVec*, float, float, int, u32);
void Obj01SetEst(cObj*, u32, u32, u32, u32, u32, u32, u32, u32, u32);

#endif
