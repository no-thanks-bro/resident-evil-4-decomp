#ifndef EM3C_H
#define EM3C_H

#include "types.h"
#include "vec.h"
#include "at_check.h"
#include "em.h"
#include "motion.h"
#include "obj16.h"

class cCtrl;
class cPlayer;

/* What a living armor has in addition to every enemy. */
struct EM3C_WORK {
    u32 flag;                         /* 0x0 */
    s32 timer;                        /* 0x4 */
    u8 field_0x8[0x4];                /* 0x8 */
    float turn;                       /* 0xC: where it looks while it turns */
    s32 act_no;                       /* 0x10: the button that helps against its first blow */
    u8 field_0x14[0x1c];              /* 0x14 */
    float pl_ang;                     /* 0x30 */
    float pl_abs_ang;                 /* 0x34 */
    u8 field_0x38[0x8];               /* 0x38 */
    float ang;                        /* 0x40: to goal */
    float abs_ang;                    /* 0x44 */
    float dist;                       /* 0x48 */
    float route_dist;                 /* 0x4C: the way to the player */
    Vec pl_pos;                       /* 0x50: the next point on the way to the player */
    u8 field_0x60[0x10];              /* 0x60 */
    Vec goal;                         /* 0x70: where it goes now */
    cEm* target_em;                   /* 0x80 */
    u8 field_0x84[0x1c];              /* 0x84 */
    s32 field_0xa0;                   /* 0xA0 */
    s32 se_wait;                      /* 0xA4 */
    s32 run_wait;                     /* 0xA8 */
    u8 field_0xac[0x4];               /* 0xAC */
    Vec start_pos;                    /* 0xB0 */
    Vec start_ang;                    /* 0xC0 */
    YARARE_INFO field_0xd0;           /* 0xD0 */
    YARARE_INFO field_0x110;          /* 0x110 */
    YARARE_INFO field_0x150;          /* 0x150 */
    YARARE_INFO field_0x190;          /* 0x190 */
    YARARE_INFO field_0x1d0;          /* 0x1D0 */
    YARARE_INFO field_0x210;          /* 0x210 */
    YARARE_INFO field_0x250;          /* 0x250 */
    YARARE_INFO field_0x290;          /* 0x290 */
    YARARE_INFO field_0x2d0;          /* 0x2D0 */
    YARARE_INFO field_0x310;          /* 0x310 */
    YARARE_INFO field_0x350;          /* 0x350: the parasite */
    u8 field_0x390[0x100];            /* 0x390 */
    s32 head_wait;                    /* 0x490: until the parts of the head disappear */
    cModelInfo* wep_model;            /* 0x494 */
    cModelInfo* field_0x498;          /* 0x498 */
    cObj16* parasite;                 /* 0x49C */
    cObj16* tentacle[4];              /* 0x4A0: at the parasite */
    u8 field_0x4b0[0x4];              /* 0x4B0 */
    s32 atk_wait;                     /* 0x4B4 */
    s32 head_life;                    /* 0x4B8 */
    s32 head_count;                   /* 0x4BC: hits on the head until it staggers */
    u32 stop_count;                   /* 0x4C0: frames in which it did not get on */
    u8 eff_kind;                      /* 0x4C4 */
    u8 hit;                           /* 0x4C5: the blow has hit */
    u8 act_end;                       /* 0x4C6 */
    u8 atk_no;                        /* 0x4C7 */
    u8 wep_type;                      /* 0x4C8: it holds the other weapon */
    u8 parasite_type;                 /* 0x4C9 */
    /* size 0x4D0 */
};

class cEm3c : public cEm {
public:
    EM3C_WORK wk;                     /* 0x4D0 */

    virtual void move();
};

#endif
