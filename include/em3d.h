#ifndef EM3D_H
#define EM3D_H

#include "types.h"
#include "vec.h"
#include "em.h"

class cObjMissile;

/* What em3d, the helicopter that helps the player, has in addition to every enemy. */
struct EM3D_WORK {
    u32 flag;                        /* 0x0 */
    s32 timer;                       /* 0x4 */
    s32 timer2;                      /* 0x8: at a target the number of enemies it has seen */
    u8 field_0xc[0x4];               /* 0xC */
    s32 warned;                      /* 0x10: it has told the player to go away */
    u8 field_0x14[0x2f0];            /* 0x14 */
    float sway[3];                   /* 0x304 */
    float sway_speed[3];             /* 0x310 */
    Vec speed;                       /* 0x320 */
    u8 field_0x330[0x20];            /* 0x330 */
    Vec patrol_pos;                  /* 0x350 */
    u32 pos_no;                      /* 0x360: the target of the eight */
    u8 target_on;                    /* 0x364: a new target was set */
    s32 field_0x368;                 /* 0x368 */
    cEm* target;                     /* 0x36C */
    s32 voice;                       /* 0x370: the number of the sound */
    s32 voice_timer;                 /* 0x374 */
    float range;                     /* 0x378: around the target it looks for enemies */
    cObjMissile* missile[4];         /* 0x37C */
    u8 field_0x38c[0x1];             /* 0x38C */
    u8 gun_timer;                    /* 0x38D */
};

class cEm3d : public cEm {
public:
    EM3D_WORK wk;                    /* 0x4D0 */

    virtual void move();
    virtual void setNoSuspend(int);
    virtual bool ckSelectEnable();
    virtual void setTarget(u32, float);
    virtual void setTargetPos(u32, tagVec*, float, float);
    virtual void setPatrolPos(tagVec*);
    virtual bool ckMissileFire();
    virtual void setEmLocked();
    virtual void setFreeFire();
};

#endif
