#ifndef EM09_H
#define EM09_H

#include "types.h"
#include "vec.h"
#include "at_check.h"
#include "em.h"
#include "motion.h"

class cPlayer;

/* What em09 has in addition to every enemy. */
struct EM09_WORK {
    u32 flag;                        /* 0x0: 0x1 = no way to the player */
    s32 timer;                       /* 0x4 */
    u8 field_0x8[0x8];               /* 0x8 */
    YARARE_INFO field_0x10;          /* 0x10 */
    YARARE_INFO field_0x50;          /* 0x50 */
    YARARE_INFO field_0x90;          /* 0x90 */
    YARARE_INFO field_0xd0;          /* 0xD0 */
    YARARE_INFO field_0x110;         /* 0x110 */
    MOTION_INFO motion_sub;          /* 0x150 */
    float pl_ang;                    /* 0x240: how far it must turn to the player */
    float pl_ang_abs;                /* 0x244 */
    u8 field_0x248[0x8];             /* 0x248 */
    float target_ang;                /* 0x250 */
    float target_ang_abs;            /* 0x254 */
    float target_dist;               /* 0x258 */
    Vec pl_route;                    /* 0x260: where it must go to come to the player */
    u8 field_0x270[0x10];            /* 0x270 */
    Vec target_route;                /* 0x280 */
    cPlayer* target;                 /* 0x290 */
    float turn_ang;                  /* 0x294 */
    u8 atk_hit;                      /* 0x298: the blow has hit */
};

class cEm09 : public cEm {
public:
    EM09_WORK wk;                    /* 0x4D0 */

    virtual void move();
};

/* Sets r_no[0] and r_no[1] and clears the other two at once. */
#define Em09SetState(em, no0, no1) (*(u32*)(em)->r_no = (no0) | (no1) << 8)

#endif
