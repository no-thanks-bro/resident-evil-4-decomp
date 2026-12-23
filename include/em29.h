#ifndef EM29_H
#define EM29_H

#include "types.h"
#include "vec.h"
#include "em.h"

class cCtrl;

/* What em29, the bat, has in addition to every enemy. */
struct EM29_WORK {
    u32 flag;                        /* 0x0 */
    s32 timer;                       /* 0x4 */
    u8 field_0x8[0x4];               /* 0x8 */
    float turn;                      /* 0xC: for each frame while it falls */
    float route_ang;                 /* 0x10: to the next point of the way to the player */
    float route_ang_abs;             /* 0x14 */
    u8 field_0x18[0x8];              /* 0x18 */
    float goal_ang;                  /* 0x20 */
    float goal_ang_abs;              /* 0x24 */
    float goal_dist;                 /* 0x28: square of the distance */
    Vec route_pos;                   /* 0x30 */
    u8 field_0x40[0x10];             /* 0x40 */
    Vec goal;                        /* 0x50: where it flies to */
    cEm* target;                     /* 0x60 */
    Vec speed;                       /* 0x70 */
    Vec speed_goal;                  /* 0x80: the speed comes nearer to this in each frame */
    Vec home;                        /* 0x90: where it began */
    Vec home_ang;                    /* 0xA0 */
    float gravity;                   /* 0xB0 */
    s32 wait_timer;                  /* 0xB4 */
    s32 escape_timer;                /* 0xB8: so long it keeps away from the player */
    s32 field_0xbc;                  /* 0xBC */
    cCtrl* ctrl11;                   /* 0xC0 */
    cCtrl* ctrl12;                   /* 0xC4 */
    u8 field_0xc8[0x4];              /* 0xC8 */
    u8 hit;                          /* 0xCC: this attack has hit */
};

class cEm29 : public cEm {
public:
    EM29_WORK wk;                    /* 0x4D0 */

    virtual void move();
};

#endif
