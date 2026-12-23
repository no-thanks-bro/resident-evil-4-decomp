#ifndef EM25_H
#define EM25_H

#include "types.h"
#include "vec.h"
#include "em.h"

class cObj16;

/* What the parasite has in addition to every enemy. */
struct EM25_WORK {
    u32 flag;                        /* 0x0 */
    s32 timer;                       /* 0x4 */
    s32 field_0x8;                   /* 0x8 */
    s32 field_0xc;                   /* 0xC */
    YARARE_INFO yarare[3];           /* 0x10: the other parts of its body that can be hit */
    u8 field_0xd0[0x1C0];            /* 0xD0 */
    float field_0x290;               /* 0x290 */
    float field_0x294;               /* 0x294 */
    u8 field_0x298[0x8];             /* 0x298 */
    Vec field_0x2a0;                 /* 0x2A0 */
    Vec field_0x2b0;                 /* 0x2B0 */
    u8 field_0x2c0[0x10];            /* 0x2C0 */
    Vec field_0x2d0;                 /* 0x2D0 */
    s32 field_0x2e0;                 /* 0x2E0 */
    cEm* parent;                     /* 0x2E4: the enemy it sits on */
    u32 parent_parts;                /* 0x2E8 */
    u8 field_0x2ec[0x164];           /* 0x2EC */
    s32 field_0x450;                 /* 0x450 */
    s32 field_0x454;                 /* 0x454 */
    s32 field_0x458;                 /* 0x458 */
    s32 field_0x45c;                 /* 0x45C */
    s32 field_0x460;                 /* 0x460 */
    float field_0x464;               /* 0x464 */
    s32 field_0x468;                 /* 0x468 */
    s32 field_0x46c;                 /* 0x46C */
    s32 field_0x470;                 /* 0x470 */
    u8 field_0x474;                  /* 0x474 */
    u8 field_0x475[0x3];             /* 0x475 */
    s32 field_0x478;                 /* 0x478 */
    s32 field_0x47c;                 /* 0x47C */
    s32 field_0x480;                 /* 0x480 */
    s8 field_0x484;                  /* 0x484 */
    u8 field_0x485;                  /* 0x485 */
    u8 field_0x486;                  /* 0x486 */
    u8 field_0x487;                  /* 0x487 */
    u8 field_0x488[0x8];             /* 0x488 */
    /* size 0x490 */
};

/* The parasite that sits on an enemy or walks on its own. */
class cEm25 : public cEm {
public:
    EM25_WORK wk;                    /* 0x4D0 */
    /* size 0x960 */

    virtual ~cEm25() {}
    virtual void move();
    virtual int ckParent();
    virtual void setParent(cEm*, u32, tagVec*, tagVec*);
    virtual void setWait();
    virtual void setAtk();
    virtual int ckAtkHit();
    virtual void setPoison();
    virtual int ckAtkEnd();
    virtual void setDie();
    virtual int ckDie();
    virtual void setGoOut(u32);
    virtual void setHide();
    virtual int ckHide();
    virtual void setBirth(tagVec*, float);
    virtual int ckAtkEnable();
    virtual void setDamage();
    virtual int ckLock();
};

#endif
