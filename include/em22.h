#ifndef EM22_H
#define EM22_H

#include "types.h"
#include "vec.h"
#include "at_check.h"
#include "em.h"
#include "motion.h"
#include "camera.h"
#include "obj16.h"

class cCtrl;
class cPlayer;

/* What a wolf has in addition to every enemy. */
struct EM22_WORK {
    u32 flag;                         /* 0x0 */
    s32 timer;                        /* 0x4 */
    s32 timer2;                       /* 0x8 */
    float turn;                       /* 0xC: still to turn or to climb */
    s32 camera_no;                    /* 0x10 */
    float pl_ang;                     /* 0x14 */
    float pl_abs_ang;                 /* 0x18 */
    u8 field_0x1c[0x8];               /* 0x1C */
    float ang;                        /* 0x24: to goal */
    float abs_ang;                    /* 0x28 */
    float dist;                       /* 0x2C */
    float route_dist;                 /* 0x30: the way to the player */
    u8 field_0x34[0xc];               /* 0x34 */
    Vec pl_pos;                       /* 0x40: the next point on the way to the player */
    u8 field_0x50[0x10];              /* 0x50 */
    Vec goal;                         /* 0x60: where it goes now */
    cEm* target_em;                   /* 0x70 */
    u8 field_0x74[0xc];               /* 0x74 */
    Vec speed;                        /* 0x80: while it flies after a hit */
    s32 goto_flag;                    /* 0x90 */
    u8 field_0x94[0xc];               /* 0x94 */
    Vec goto_pos;                     /* 0xA0 */
    CAMERA camera;                    /* 0xB0 */
    YARARE_INFO field_0x1f0;          /* 0x1F0 */
    YARARE_INFO field_0x230;          /* 0x230 */
    YARARE_INFO field_0x270;          /* 0x270 */
    YARARE_INFO field_0x2b0;          /* 0x2B0 */
    YARARE_INFO field_0x2f0;          /* 0x2F0 */
    cObj16* tentacle[5];              /* 0x330 */
    cObj16* tentacle2[3];             /* 0x344: for the attack from afar */
    cCtrl* ctrl12;                    /* 0x350 */
    cCtrl* ctrl11;                    /* 0x354 */
    float neck_ang_x;                 /* 0x358 */
    float neck_ang_y;                 /* 0x35C */
    s32 atk_wait;                     /* 0x360 */
    s32 slow_time;                    /* 0x364 */
    s32 escape_time;                  /* 0x368 */
    s32 stop_count;                   /* 0x36C: frames in which it did not get on */
    s32 tentacle_wait;                /* 0x370 */
    s32 aimed_count;                  /* 0x374 */
    u32 se_id;                        /* 0x378 */
    u32 se_id2;                       /* 0x37C */
    u32 se_id3;                       /* 0x380 */
    u32 voice_id;                     /* 0x384 */
    s32 breath_wait;                  /* 0x388 */
    s32 field_0x38c;                  /* 0x38C */
    s32 se_wait;                      /* 0x390 */
    float lean;                       /* 0x394: to the side, when it turns */
    float scale_y;                    /* 0x398: it melts */
    u8 eff_kind;                      /* 0x39C */
    /* size 0x3A0 */
};

class cEm22 : public cEm {
public:
    EM22_WORK wk;                     /* 0x4D0 */

    virtual void move();
    virtual void setGoto(tagVec*, u32);
};

#endif
