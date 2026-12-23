#ifndef EM34_H
#define EM34_H

#include "types.h"
#include "vec.h"
#include "at_check.h"
#include "em.h"
#include "em_cloth.h"

class cModelInfo;
class cObj16;
class cPlayer;

/* What em34 has in addition to every enemy. */
struct EM34_WORK {
    u32 flag;                        /* 0x0: 0x1 = no way to the player, 0x2 = pSUB is there too, 0x4 = pSUB is the target, 0x10 = the head turns */
    s32 timer;                       /* 0x4 */
    YARARE_INFO yarare[10];          /* 0x10: the other parts of the body that can be hit */
    float pl_ang;                    /* 0x290: how far it must turn to the player */
    float pl_ang_abs;                /* 0x294 */
    float sub_ang;                   /* 0x298: the same for pSUB */
    float sub_ang_abs;               /* 0x29C */
    float target_ang;                /* 0x2A0: the same for the nearer one */
    float target_ang_abs;            /* 0x2A4 */
    float target_dist;               /* 0x2A8 */
    Vec pl_route;                    /* 0x2B0: where it must go to come to the player */
    Vec sub_route;                   /* 0x2C0 */
    Vec target_route;                /* 0x2D0 */
    cPlayer* target;                 /* 0x2E0 */
    float neck_ang;                  /* 0x2E4 */
    CLOTH_INFO cloth0;               /* 0x2E8 */
    CLOTH_INFO cloth1;               /* 0x348 */
    cModelInfo* add_model0;          /* 0x3A8: the other models of its body */
    cModelInfo* add_model1;          /* 0x3AC */
    cModelInfo* add_model2;          /* 0x3B0 */
    u8 atk_hit;                      /* 0x3B4: the blow has hit */
};

class cEm34 : public cEm {
public:
    EM34_WORK wk;                    /* 0x4D0 */

    virtual void move();
};

#endif
