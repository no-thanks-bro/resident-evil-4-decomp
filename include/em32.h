#ifndef EM32_H
#define EM32_H

#include "types.h"
#include "vec.h"
#include "at_check.h"
#include "cam_ctrl.h"
#include "camera.h"
#include "em.h"
#include "em_cloth.h"
#include "motion.h"
#include "roomdata.h"

class cCtrl;
class cObj00;
class cObjWep;
class cPlayer;

/* What em32 has in addition to every enemy. */
struct EM32_WORK {
    u32 flag;                         /* 0x00 */
    s32 timer;                        /* 0x04: counts down */
    s32 work0;                        /* 0x08: by r_no[1], mostly a second timer */
    s32 work1;                        /* 0x0C: by r_no[1], mostly a third timer */
    s32 work2;                        /* 0x10: by r_no[1]: a sound, or which buttons */
    s32 work3;                        /* 0x14: by r_no[1]: a sound */
    u8 field_0x18[0x8];               /* 0x18 */
    Vec rest_way;                     /* 0x20: what is left of the way to goto_pos or point, a part of it per frame */
    float turn_ang;                   /* 0x30: how it will stand after the turn of r_no[1] = 0x0E */
    u8 field_0x34[0xc];               /* 0x34 */
    YARARE_INFO yarare[30];           /* 0x40 */
    float pl_ang_dir;                 /* 0x7C0: angle to the player, with its sign */
    float pl_ang;                     /* 0x7C4: and without */
    u8 field_0x7c8[0x8];              /* 0x7C8 */
    float target_ang_dir;             /* 0x7D0: the same for target_route */
    float target_ang;                 /* 0x7D4 */
    float target_dist;                /* 0x7D8 */
    u8 field_0x7dc[0x4];              /* 0x7DC */
    Vec pl_route;                     /* 0x7E0: where it must go to come to the player */
    u8 field_0x7f0[0x10];             /* 0x7F0 */
    Vec target_route;                 /* 0x800: the same, always the player */
    cPlayer* target;                  /* 0x810 */
    EMI_POINT* point;                 /* 0x814 */
    u8 break_no;                      /* 0x818: getBreakNo(): what it breaks at point in this frame, 0xFF = nothing */
    u8 break_no2;                     /* 0x819: getBreakNo2() */
    u8 field_0x81a[0x6];              /* 0x81A */
    Vec pl_next_pos;                  /* 0x820: where the player will be in 18 frames */
    float pl_next_ang_dir;            /* 0x830: the angle to that place, with its sign */
    float pl_next_ang;                /* 0x834: and without */
    float pl_next_dist;               /* 0x838: square of the distance */
    u8 field_0x83c[0x4];              /* 0x83C */
    CAMERA camera;                    /* 0x840 */
    Vec goto_pos;                     /* 0x980: where it dives in or comes out */
    u8 field_0x990[0x10];             /* 0x990 */
    Vec dest_pos;                     /* 0x9A0: with flag 0x1000: where it goes instead of to the player */
    float dest_ang;                   /* 0x9B0: and how it stands there */
    u32 next_no;                      /* 0x9B4: what setNext was last called with */
    float turn;                       /* 0x9B8: how far it turns as it walks, -255 to 255 */
    u32 turn_hokan;                   /* 0x9BC */
    u32 turn_frame;                   /* 0x9C0 */
    u8 field_0x9c4[0xc];              /* 0x9C4 */
    MOTION_INFO motion2;              /* 0x9D0 */
    void* turn_mot;                   /* 0xAC0: for Em32TurnMotionSet() */
    void* turn_mot2;                  /* 0xAC4 */
    void* turn_mot3;                  /* 0xAC8 */
    void* turn_seq;                   /* 0xACC */
    u8 field_0xad0[0x8];              /* 0xAD0 */
    u32 turn_flag;                    /* 0xAD8 */
    CLOTH_INFO cloth;                 /* 0xADC */
    MOTION_INFO* sub_motion;          /* 0xB3C: Em32SubMotionMove() */
    s32 field_0xb40;                  /* 0xB40 */
    u8 field_0xb44[0x4];              /* 0xB44 */
    cObj00* pl_die_obj;               /* 0xB48: the player in two parts, for Em32PlDieSet() */
    cObj00* pl_die_obj2;              /* 0xB4C */
    cObjWep* pl_wep;                  /* 0xB50: what the player holds in Em32PlCatch_02() */
    float neck_ang;                   /* 0xB54 */
    float scale_y;                    /* 0xB58: with flag 0x20: how flat it is when it dies */
    cCtrl* ctrl12;                    /* 0xB5C */
    u8 field_0xb60[0x24];             /* 0xB60 */
    s32 act_wait;                     /* 0xB84: frames until it does something new */
    s32 point_wait;                   /* 0xB88: frames until it may go to a point again */
    s32 atk_wait;                     /* 0xB8C: frames until the attack of r_no[1] = 0x12 may come again */
    s32 dm_point;                     /* 0xB90: what it has taken since it last staggered: it does so after 100 */
    s32 field_0xb94;                  /* 0xB94 */
    s32 fire_wait;                    /* 0xB98: frames until DmgMgr can hurt it again */
    u32 stop_count;                   /* 0xB9C: frames in which it did not get on */
    u8 field_0xba0[0x2];              /* 0xBA0 */
    s16 se_wait;                      /* 0xBA2: frames until sound 0x30 comes again */
    u32 voice_id;                     /* 0xBA4 */
    s16 voice_wait;                   /* 0xBA8: frames until voice_id is called again */
    u8 eff_kind;                      /* 0xBAA: of the effects that stay on its body */
    u8 eff_kind2;                     /* 0xBAB: of the change of form, the catches, the attacks of form 2 and its death */
    u8 eff_kind3;                     /* 0xBAC: of its attacks */
    u8 hit;                           /* 0xBAD: 1 = this attack has hit */
    u8 avoid;                         /* 0xBAE: 1 = the player pressed the button, or it is too late for that */
    u8 form;                          /* 0xBAF: 0, 1, 2: it changes twice */
    ATTACH_CAMERA attach_camera;      /* 0xBB0 */
    /* size 0xC80 */
};

class cEm32 : public cEm {
public:
    EM32_WORK wk;                     /* 0x4D0 */
    /* size 0x1150 */

    virtual void move();
    virtual void setNext(u32 no);
    virtual int getBreakNo();
    virtual int getBreakNo2();
    virtual int ckDie();
};

/* Sets r_no[0] and r_no[1] and clears the other two at once. */
#define Em32SetState(em, no0, no1) (*(u32*)(em)->r_no = (no0) | (no1) << 8)

#endif
