#ifndef EM2D_H
#define EM2D_H

#include "types.h"
#include "vec.h"
#include "at_check.h"
#include "camera.h"
#include "em.h"
#include "motion.h"

class cCtrl;
class cPlayer;

/* What em2d, a flying insect, has in addition to every enemy. */
struct EM2D_WORK {
    u32 flag;                         /* 0x0 */
    s32 timer;                        /* 0x4: counts down */
    s32 work0;                        /* 0x8: by r_no[1], mostly a second timer */
    u32 work1;                        /* 0xC: by r_no[1] */
    float work_f0;                    /* 0x10: by r_no[1]: an angle, a speed or a rate */
    u8 field_0x14[0xc];               /* 0x14 */
    Vec work_vec0;                    /* 0x20: r_no[1] = 0x1C: how fast hover_ang_x to _z turn */
    YARARE_INFO yarare[13];           /* 0x30: the other parts of its body that can be hit */
    u8 field_0x370[0x80];             /* 0x370 */
    float pl_ang_dir;                 /* 0x3F0: the same as pl_ang, with its sign */
    float pl_ang;                     /* 0x3F4: angle to pl_route, without sign */
    u8 field_0x3f8[0x8];              /* 0x3F8 */
    float target_ang_dir;             /* 0x400: the same for target_route */
    float target_ang;                 /* 0x404 */
    float target_dist;                /* 0x408: square of the distance */
    float pl_route_dist;              /* 0x40C: how long the way to the player is */
    float guard_pl_dist;              /* 0x410: how long the way from guard_pos to the player is */
    u8 field_0x414[0xc];              /* 0x414 */
    Vec pl_route;                     /* 0x420: where it must go to come to the player */
    u8 field_0x430[0x10];             /* 0x430 */
    Vec target_route;                 /* 0x440: where it goes: the same, or back to guard_pos */
    cPlayer* target;                  /* 0x450 */
    float move_ang;                   /* 0x454: by r_no[1]: the direction it turns to or flies in */
    u8 field_0x458[0x8];              /* 0x458 */
    Vec guard_pos;                    /* 0x460: the place it guards: guard_r counts from here */
    Vec set_pos;                      /* 0x470: where it was set, for setReset() */
    Vec set_ang;                      /* 0x480 */
    u8 set_no;                        /* 0x490: em->set_no, for setReset() */
    u8 field_0x491[0x3];              /* 0x491 */
    s32 em_flag;                      /* 0x494: goes back into em->em_flag, but what was put in is set_no */
    float wall_pl_ang_dir;            /* 0x498: the same as wall_pl_ang, with its sign */
    float wall_pl_ang;                /* 0x49C: angle to the player as seen from the wall or ceiling it sits on, without sign */
    CAMERA camera;                    /* 0x4A0 */
    Vec speed;                        /* 0x5E0: of a jump or a fall */
    u8 field_0x5f0[0x10];             /* 0x5F0 */
    float hover_ang_x;                /* 0x600: it never hangs quite still in the air */
    float hover_ang_y;                /* 0x604 */
    float hover_ang_z;                /* 0x608 */
    s32 flash_wait;                   /* 0x60C: until it can be seen for a moment while it is invisible */
    s32 flash_time;                   /* 0x610: how long that lasts */
    s32 hide_wait;                    /* 0x614: until it can become invisible again */
    s32 area_dmg_wait;                /* 0x618: until DmgMgr can hurt it again */
    s32 reset_time;                   /* 0x61C: after setReset(): so long nothing can hit it */
    s32 atk_wait;                     /* 0x620: until it attacks again */
    s32 far_atk_wait;                 /* 0x624: until it attacks from a distance again */
    s32 acid_wait;                    /* 0x628: until it spits again */
    s32 no_atk_count;                 /* 0x62C: frames without an attack: above 450 it gives up walking on the walls */
    u32 stop_count;                   /* 0x630: frames in which something was in its way */
    s32 dmg_sum;                      /* 0x634: all damage since it staggered last; an attack may start with so much that the next hit is enough */
    float sca_y;                      /* 0x638: it sinks together when it is dead */
    u8 field_0x63c[0x4];              /* 0x63C */
    Vec normal;                       /* 0x640: of the ground, wall or ceiling it is on */
    s32 aimed_count;                  /* 0x650: frames in which the player aims at it */
    s32 down_time;                    /* 0x654: until it gets up again */
    s32 acid_se;                      /* 0x658: the sound before Em2dAcidSet() */
    float water_y;                    /* 0x65C: height of the water, if there is any */
    cCtrl* ctrl12;                    /* 0x660: waiting times that all enemies share */
    cCtrl* ctrl11;                    /* 0x664: voices */
    u8 field_0x668[0x8];              /* 0x668 */
    Vec jump_pos;                     /* 0x670: the place on the wall that it looks at after the jump there */
    u8 kick_btn;                      /* 0x680: 0 or 1 for Em2dKickBtnSet(), which does not look at it */
    u8 atk_hit;                       /* 0x681: 1 = this attack has hit */
    u8 blend_ratio;                   /* 0x682: setBlendRatio(): 255 = invisible */
    u8 field_0x683;                   /* 0x683 */
    u8 eff_kind;                      /* 0x684: of the effects it always has */
    u8 field_0x685;                   /* 0x685 */
    s8 eff_wait;                      /* 0x686: until the next effect 5 */
    u8 field_0x687[0x1];              /* 0x687 */
    s8 wing_se_wait;                  /* 0x688: until the next sound of the wings */
    u8 eff_type;                      /* 0x689: Em2dEffMove(): which effect it has now */
    u8 reset_ok;                      /* 0x68A: ckReset(): 1 = dead and gone, setReset() can bring it back */
};

class cEm2d : public cEm {
public:
    EM2D_WORK wk;                     /* 0x4D0 */

    virtual void move();
    virtual int ckFindPL();
    virtual int ckReset();
    virtual void setReset(tagVec*, tagVec*);
};

/* Sets r_no[0] and r_no[1] and clears the other two at once. */
#define Em2dSetState(em, no0, no1) (*(u32*)(em)->r_no = (no0) | (no1) << 8)

#endif
