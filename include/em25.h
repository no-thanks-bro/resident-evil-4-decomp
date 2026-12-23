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
    s32 hokan;                       /* 0x8: so long it still moves to its place in a catch */
    u32 se;                          /* 0xC */
    YARARE_INFO yarare[3];           /* 0x10: the other parts of its body that can be hit */
    u8 field_0xd0[0x1C0];            /* 0xD0 */
    float route_ang;                 /* 0x290: angle to route_pos */
    float route_ang_abs;             /* 0x294 */
    u8 field_0x298[0x8];             /* 0x298 */
    float target_ang;                /* 0x2A0 */
    float target_ang_abs;            /* 0x2A4 */
    float target_dist;               /* 0x2A8 */
    u8 field_0x2ac[0x4];             /* 0x2AC */
    Vec route_pos;                   /* 0x2B0: the next point on the way to the player */
    u8 field_0x2c0[0x10];            /* 0x2C0 */
    Vec target_pos;                  /* 0x2D0 */
    cEm* target;                     /* 0x2E0 */
    cEm* parent;                     /* 0x2E4: the enemy it sits on */
    u32 parent_parts;                /* 0x2E8 */
    u8 field_0x2ec[0x164];           /* 0x2EC */
    cObj16* tentacle[3];             /* 0x450: its long legs */
    u32 hit_num;                     /* 0x45C */
    s32 life_time;                   /* 0x460: on its own it dies after so many frames */
    float scale_y;                   /* 0x464: how flat it is */
    s32 mode;                        /* 0x468: 1 = it sits on an enemy */
    s32 atk_wait;                    /* 0x46C */
    s32 fire_time;                   /* 0x470: so long it does not catch fire again */
    u8 eff_id;                       /* 0x474: its effects */
    u8 field_0x475[0x3];             /* 0x475 */
    s32 se_timer;                    /* 0x478 */
    s32 field_0x47c;                 /* 0x47C */
    s32 eff_timer;                   /* 0x480 */
    s8 oba_time;                     /* 0x484: so long it can stand inside the player */
    u8 die;                          /* 0x485 */
    u8 atk_hit;                      /* 0x486 */
    u8 atk_enable;                   /* 0x487 */
    u8 field_0x488[0x8];             /* 0x488 */
    /* size 0x490 */
};

/* The parasite that sits on an enemy or walks on its own. */
class cEm25 : public cEm {
public:
    EM25_WORK wk;                    /* 0x4D0 */
    /* size 0x960 */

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
