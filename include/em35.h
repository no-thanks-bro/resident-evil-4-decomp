#ifndef EM35_H
#define EM35_H

#include "types.h"
#include "vec.h"
#include "at_check.h"
#include "camera.h"
#include "em.h"
#include "em_cloth.h"
#include "motion.h"

class cObj;
class cPlayer;

/* What Mendez has in addition to every enemy. */
struct EM35_WORK {
    u32 flag;                         /* 0x0 */
    s32 timer;                        /* 0x4: counts down */
    s32 work0;                        /* 0x8: by r_no[1]: a second timer, or counts the frames */
    s32 timer2;                       /* 0xC: counts down too */
    s32 work1;                        /* 0x10: by r_no[1]: the motion of his walk, or 1 = the button has been pressed once */
    float dest_ang;                   /* 0x14: the angle he turns to */
    u8 field_0x18[0x8];               /* 0x18 */
    Vec move_rest;                    /* 0x20: the way that is left of a jump along the beam or up to it */
    YARARE_INFO yarare[30];           /* 0x30: the other parts of the body that can be hit */
    float pl_ang_dir;                 /* 0x7B0: the same as pl_ang, with its sign */
    float pl_ang;                     /* 0x7B4: angle to pl_route, without sign */
    u8 field_0x7b8[0x8];              /* 0x7B8 */
    float target_ang_dir;             /* 0x7C0: the same for target_route */
    float target_ang;                 /* 0x7C4 */
    float target_dist;                /* 0x7C8: square of the distance */
    u8 field_0x7cc[0x4];              /* 0x7CC */
    Vec pl_route;                     /* 0x7D0: where he must go to come to the player */
    u8 field_0x7e0[0x10];             /* 0x7E0 */
    Vec target_route;                 /* 0x7F0: where he goes next: the same, or a way around when the player is above him */
    cPlayer* target;                  /* 0x800 */
    u8 field_0x804[0xc];              /* 0x804 */
    CAMERA camera;                    /* 0x810 */
    float neck_ang;                   /* 0x950: Em35NeckMove() */
    CLOTH_INFO cloth;                 /* 0x954 */
    CLOTH_INFO cloth2;                /* 0x9B4 */
    float heart_ang;                  /* 0xA14: how far the beat of his heart is, for SINF */
    cModelInfo* add_model;            /* 0xA18: a second model that only type 0 has */
    cObj* obj[4];                     /* 0xA1C: Em35ObjSet() */
    s32 wait_time;                    /* 0xA2C: until he goes on after a blow that has hit */
    s32 atk_wait;                     /* 0xA30: until he may do the attacks from 2 to 3.5 m again */
    s32 head_dmg;                     /* 0xA34: damage on the head: above 400 he staggers */
    s32 dmg_sum;                      /* 0xA38: all damage since he staggered last */
    s32 area_dmg_wait;                /* 0xA3C: until DmgMgr can hurt him again */
    s32 voice_id;                     /* 0xA40: of the cry when he is hurt */
    float aim_rate;                   /* 0xA44: Em35AimMotionSet(): -255 to 255, how far to the side the blow goes */
    u32 aim_hokan;                    /* 0xA48 */
    u32 aim_frame;                    /* 0xA4C */
    MOTION_INFO motion2;              /* 0xA50 */
    s16 eff_wait;                     /* 0xB40: until the next effect 5 of the upper half */
    s16 se_wait;                      /* 0xB42: until the next sound of type 0 */
    u8 atk_hit;                       /* 0xB44: 1 = this attack has hit */
    u8 avoid;                         /* 0xB45: 1 = the player gets out of the way, Em35ActAvoid() */
    u8 way_no;                        /* 0xB46: the beam he stands on, 0xFF = none */
    u8 way_type;                      /* 0xB47: EM35_WAY::type of way_no */
    u8 eff_kind;                      /* 0xB48: of his effects */
    /* size 0xB50 */
};

class cEm35 : public cEm {
public:
    EM35_WORK wk;                     /* 0x4D0 */
    /* size 0x1020 */

    virtual void move();
    virtual void setDiePose();
    virtual void setUpperStart();
};

/* Sets r_no[0] and r_no[1] and clears the other two at once. */
#define Em35SetState(em, no0, no1) (*(u32*)(em)->r_no = (no0) | (no1) << 8)

#endif
