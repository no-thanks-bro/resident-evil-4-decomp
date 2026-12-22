#ifndef EM_ROCK_H
#define EM_ROCK_H

#include "types.h"
#include "vec.h"
#include "em.h"

class cSat;
struct ATK_INFO;
class cEm;
struct tagVec;

class cEmRock : public cEm {
public:
    s32 field_0x4d0;                 /* 0x4D0 */
    u8 field_0x4d4[0xc];             /* 0x4D4 */
    float field_0x4e0;               /* 0x4E0 */
    u8 field_0x4e4[0x18];            /* 0x4E4 */
    cEm* field_0x4fc;                /* 0x4FC ? */
    s32 field_0x500;                 /* 0x500 ? */
    s32 field_0x504;                 /* 0x504 ? */
    u8 field_0x508[0x8];             /* 0x508 */
    s32 field_0x510;                 /* 0x510 ? */
    s32 field_0x514;                 /* 0x514 ? */
    s32 field_0x518;                 /* 0x518 ? */
    s32 field_0x51c;                 /* 0x51C ? */
    s32 field_0x520;                 /* 0x520 ? */
    s32 field_0x524;                 /* 0x524 ? */
    u8 field_0x528[0x38];            /* 0x528 */
    Vec field_0x560;                 /* 0x560 ? */
    u8 field_0x570;                  /* 0x570 ? */
    u8 field_0x571;                  /* 0x571 ? */
    u8 field_0x572;                  /* 0x572 ? */
    u8 field_0x573;                  /* 0x573 ? */
    u8 field_0x574[0xe];             /* 0x574 */
    u8 field_0x582;                  /* 0x582 ? */
    u8 field_0x583;                  /* 0x583 ? */
    u8 field_0x584[0x4];             /* 0x584 */
    u8 field_0x588;                  /* 0x588 */
    u8 field_0x589[0x13];            /* 0x589 */
    s32 field_0x59c;                 /* 0x59C ? */
    s32 field_0x5a0;                 /* 0x5A0 ? */
    s32 field_0x5a4;                 /* 0x5A4 ? */
    s32 field_0x5a8;                 /* 0x5A8 ? */
    s32 field_0x5ac;                 /* 0x5AC ? */
    s32 field_0x5b0;                 /* 0x5B0 ? */
    s32 field_0x5b4;                 /* 0x5B4 ? */
    s32 field_0x5b8;                 /* 0x5B8 ? */
    s32 field_0x5bc;                 /* 0x5BC ? */
    s32 field_0x5c0;                 /* 0x5C0 ? */
    s32 field_0x5c4;                 /* 0x5C4 ? */
    s32 field_0x5c8;                 /* 0x5C8 ? */
    s32 field_0x5cc;                 /* 0x5CC ? */
    s32 field_0x5d0;                 /* 0x5D0 ? */
    s32 field_0x5d4;                 /* 0x5D4 ? */
    s32 field_0x5d8;                 /* 0x5D8 ? */
    ATK_INFO* field_0x5dc;           /* 0x5DC */
    u8 field_0x5e0[0x140];           /* 0x5E0 */
    cSat* field_0x720;               /* 0x720 */
    cSat* field_0x724;               /* 0x724 */
    /* size 0x730 or more */

    virtual void beginEvent(u32);
    virtual void move();

    void setParent(cEm*, u32, u32);
    void setFall(ATK_INFO*);
    void setThrow(tagVec*, ATK_INFO*);
    void setThrow2(tagVec*, ATK_INFO*);
    void setSeFall(u8, u8, u8);
    void setEffFall(u8, u8);
    void setEffAlways(u8, u8);
    void setYarareCube(float, float, float, tagVec*);
    void setTransMode(u32);
    void setPlMotion(u32*);
    void setScale(float);
    void setDropMot(u32, u32, u32, u32);
    void setDropMot2(u32, u32, u32, u32, u32, u32, u32);
    void setBreakR11E();
};

cEmRock* SetRock(u32, u32, tagVec*, tagVec*, u8);

#endif
