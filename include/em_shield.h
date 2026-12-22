#ifndef EM_SHIELD_H
#define EM_SHIELD_H

#include "types.h"
#include "vec.h"
#include "em.h"

class cModel;
class cEm;
struct tagVec;

class cEmShield : public cEm {
public:
    s32 field_0x4d0;                 /* 0x4D0 */
    u8 field_0x4d4[0x18];            /* 0x4D4 */
    s32 field_0x4ec;                 /* 0x4EC ? */
    s32 field_0x4f0;                 /* 0x4F0 ? */
    s32 field_0x4f4;                 /* 0x4F4 ? */
    cModel* field_0x4f8;             /* 0x4F8 */
    cModel* field_0x4fc;             /* 0x4FC ? */
    s32 field_0x500;                 /* 0x500 */
    u8 field_0x504[0x1c];            /* 0x504 */
    u8 field_0x520;                  /* 0x520 ? */
    u8 field_0x521[0x1];             /* 0x521 */
    u16 field_0x522;                 /* 0x522 ? */
    s16 field_0x524;                 /* 0x524 ? */
    u8 field_0x526[0x2];             /* 0x526 */
    float field_0x528;               /* 0x528 ? */
    u8 field_0x52c[0x4];             /* 0x52C */
    Vec field_0x530[5];              /* 0x530 ? */
    u8 field_0x580[0x9];             /* 0x580 */
    u8 field_0x589;                  /* 0x589 ? */
    u8 field_0x58a;                  /* 0x58A ? */
    /* size 0x590 or more */

    virtual void beginEvent(u32);
    virtual void move();

    void setParent(cEm*, u32, u32);
    void setFall(tagVec*, float);
};

cEmShield* SetShield(u32, u32, tagVec*, tagVec*);

#endif
