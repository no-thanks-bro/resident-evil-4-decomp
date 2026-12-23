#ifndef EM21_H
#define EM21_H

#include "types.h"
#include "vec.h"
#include "em.h"

/* What the dog has in addition to every enemy. */
struct EM21_WORK {
    u32 flag;                        /* 0x0: 1 = a way to the player, 2 = looks at him or the giant, 4 = runs to escape_pos, 8 = helps against the giant */
    s32 timer;                       /* 0x4 */
    s32 turn_timer;                  /* 0x8 */
    float route_ang;                 /* 0xC: angle to route_pos */
    float route_ang_abs;             /* 0x10 */
    float field_0x14;                /* 0x14 */
    float field_0x18;                /* 0x18 */
    float target_ang;                /* 0x1C */
    float target_ang_abs;            /* 0x20 */
    float target_dist;               /* 0x24 */
    float route_dist;                /* 0x28: how long the way to the player is */
    u8 field_0x2c[0x4];              /* 0x2C */
    Vec route_pos;                   /* 0x30: the next point on the way to the player */
    u8 field_0x40[0x10];             /* 0x40 */
    Vec target_pos;                  /* 0x50 */
    cEm* target;                     /* 0x60 */
    cEm* trap;                       /* 0x64: the trap that holds it */
    cEm* giant;                      /* 0x68 */
    u8 field_0x6c[0x4];              /* 0x6C */
    YARARE_INFO yarare[5];           /* 0x70: the other parts of its body that can be hit */
    float neck_ang_x;                /* 0x1B0 */
    float neck_ang_y;                /* 0x1B4 */
    s32 slow;                        /* 0x1B8 */
    s32 escape;                      /* 0x1BC */
    float way_ang;                   /* 0x1C0 */
    u32 voice;                       /* 0x1C4 */
    float lean;                      /* 0x1C8 */
    u8 field_0x1cc[0x4];             /* 0x1CC */
    Vec escape_pos;                  /* 0x1D0 */
    Vec run_pos;                     /* 0x1E0 */
    /* size 0x1F0 */
};

/* The dog. */
class cEm21 : public cEm {
public:
    EM21_WORK wk;                    /* 0x4D0 */
    /* size 0x6C0 */

    virtual void move();
};

#endif
