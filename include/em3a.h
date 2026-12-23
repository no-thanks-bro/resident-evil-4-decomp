#ifndef EM3A_H
#define EM3A_H

#include "types.h"
#include "vec.h"
#include "at_check.h"
#include "em.h"

class cObjMissile;
struct EMI_POINT;

/* What the flying robot has in addition to every enemy. */
struct EM3A_WORK {
    u32 flag;                        /* 0x0 */
    s32 timer;                       /* 0x4 */
    u8 field_0x8[0x8];               /* 0x8 */
    s32 turn;                        /* 0x10: 1, 2 = it turns to one side */
    u8 field_0x14[0x1C];             /* 0x14 */
    YARARE_INFO yarare[4];           /* 0x30: the other parts of its body that can be hit */
    u8 field_0x130[0x190];           /* 0x130 */
    float route_ang;                 /* 0x2C0: angle to route_pos */
    float route_ang_abs;             /* 0x2C4 */
    u8 field_0x2c8[0x28];            /* 0x2C8 */
    Vec route_pos;                   /* 0x2F0: where it goes next */
    u8 field_0x300[0x4];             /* 0x300 */
    cObjMissile* missile;            /* 0x304: the one that hangs on it */
    float hover_ang_x;               /* 0x308: it never hangs quite still in the air */
    float hover_ang_y;               /* 0x30C */
    float hover_ang_z;               /* 0x310 */
    u8 field_0x314[0xC];             /* 0x314 */
    Vec hover_speed;                 /* 0x320: how fast these angles turn */
    Vec speed;                       /* 0x330 */
    u32 se;                          /* 0x340: the sound of its propellers */
    s32 se_timer;                    /* 0x344 */
    s32 atk_wait;                    /* 0x348: it does not shoot for so long */
    s32 far_time;                    /* 0x34C: so long the player is far away */
    s32 near_time;                   /* 0x350: so long the player is near; then it explodes */
    EMI_POINT* point;                /* 0x354: where it flies to on its round */
    u8 field_0x358[0x1];             /* 0x358 */
    u8 eff_id;                       /* 0x359: its effects */
    /* size 0x360 */
};

class cEm3a : public cEm {
public:
    EM3A_WORK wk;                    /* 0x4D0 */
    /* size 0x830 */

    virtual void move();
    virtual void setNoSuspend(int);
    virtual void setAtkWait(int);
};

#endif
