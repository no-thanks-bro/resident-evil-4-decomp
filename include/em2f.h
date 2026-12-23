#ifndef EM2F_H
#define EM2F_H

#include "types.h"
#include "motion.h"
#include "vec.h"
#include "at_check.h"
#include "em.h"

class cCtrl;
class cObj16;

/* What the monster of the lake has in addition to every enemy. */
struct EM2F_WORK {
    u32 flag;                        /* 0x0: 0x10 = under the water, 0x20 = the mirrored motions, 0x40 = hit */
    s32 timer;                       /* 0x4 */
    s32 timer2;                      /* 0x8 */
    u8 field_0xc[0x4];               /* 0xC */
    YARARE_INFO yarare[7];           /* 0x10: the other parts of its body that can be hit */
    u8 field_0x1d0[0x340];           /* 0x1D0 */
    float blend;                     /* 0x510: how much of the second motion, below 0 the left one */
    s32 blend_hokan;                 /* 0x514 */
    u32 blend_frame;                 /* 0x518 */
    u8 field_0x51c[0x4];             /* 0x51C */
    MOTION_INFO motion2;             /* 0x520 */
    float route_ang;                 /* 0x610: angle to route_pos */
    float route_ang_abs;             /* 0x614 */
    float sub_ang;                   /* 0x618: angle to sub_pos */
    float sub_ang_abs;               /* 0x61C */
    float target_ang;                /* 0x620 */
    float target_ang_abs;            /* 0x624 */
    float target_dist;               /* 0x628 */
    u8 field_0x62c[0x4];             /* 0x62C */
    Vec route_pos;                   /* 0x630: the next point on the way to the player */
    Vec sub_pos;                     /* 0x640: the same to his companion */
    Vec target_pos;                  /* 0x650 */
    cEm* target;                     /* 0x660 */
    u8 field_0x664[0xc];             /* 0x664 */
    Vec rest_pos;                    /* 0x670: the point of the lake it swims to */
    cEm* boat;                       /* 0x680: the boat of the player */
    u8 field_0x684[0xc];             /* 0x684 */
    Vec cam_pos;                     /* 0x690: where the camera goes when it eats him at the shore */
    Vec cam_target;                  /* 0x6A0 */
    cCtrl* ctrl;                     /* 0x6B0 */
    cObj16* tentacle[6];             /* 0x6B4 */
    float start_y;                   /* 0x6CC */
    s32 field_0x6d0;                 /* 0x6D0 */
    float neck_scale;                /* 0x6D4 */
    float water_y;                   /* 0x6D8 */
    float move_y;                    /* 0x6DC: how far it still goes up or down */
    s32 deep_eff_timer;              /* 0x6E0 */
    s32 wave_eff_timer;              /* 0x6E4 */
    s32 swim_eff_timer;              /* 0x6E8 */
    u8 field_0x6ec[0x4];             /* 0x6EC */
    s32 wait;                        /* 0x6F0 */
    u32 point_no;                    /* 0x6F4: the point of the room it swims to */
    s32 jump_num;                    /* 0x6F8: how often it still comes out of the water */
    s32 swim_se_timer;               /* 0x6FC */
    s32 water_se_timer;              /* 0x700 */
    s32 voice_timer;                 /* 0x704 */
    s32 swim_se;                     /* 0x708 */
    s32 water_se;                    /* 0x70C */
    s32 tentacle_se_timer;           /* 0x710 */
    u8 eff_kind;                     /* 0x714: of the effects on it */
    u8 neck_mode;                    /* 0x715 */
    u8 field_0x716[0x1];             /* 0x716 */
    u8 field_0x717;                  /* 0x717 */
    u8 depth;                        /* 0x718: of the last point */
    u8 depth_next;                   /* 0x719: of the point it swims to */
    u8 damage;                       /* 0x71A: hit since it began to dive */
    u8 act_enable;                   /* 0x71B */
    u8 act_type;                     /* 0x71C: which attack comes next */
    u8 field_0x71d[0x3];             /* 0x71D */
    /* size 0x720 */
};

/* The monster of the lake */
class cEm2f : public cEm {
public:
    EM2F_WORK wk;                    /* 0x4D0 */
    /* size 0xBF0 */

    virtual void move();
};

#endif
