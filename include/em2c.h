#ifndef EM2C_H
#define EM2C_H

#include "types.h"
#include "vec.h"
#include "at_check.h"
#include "camera.h"
#include "em.h"
#include "em_cloth.h"
#include "motion.h"

class cCtrl;
class cPlayer;
class TexRenderMng;

/* What em2c has in addition to every enemy. */
struct EM2C_WORK {
    u32 flag;                         /* 0x00 */
    s32 timer;                        /* 0x04: counts down */
    s32 work0;                        /* 0x08: by r_no[1], mostly a second timer */
    s32 work1;                        /* 0x0C: by r_no[1] */
    s32 work2;                        /* 0x10: by r_no[1], mostly a random number */
    float work_f0;                    /* 0x14: by r_no[1]: the angle that is left of a turn */
    u8 field_0x18[0x10];              /* 0x18 */
    float field_0x28;                 /* 0x28 */
    u8 field_0x2c[0x4];               /* 0x2C */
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
    Vec target_route;                 /* 0x440: where it goes, the same as pl_route */
    cPlayer* target;                  /* 0x450 */
    float move_ang;                   /* 0x454: by r_no[1]: the direction it turns to */
    u8 field_0x458[0x8];              /* 0x458 */
    Vec guard_pos;                    /* 0x460: where it began: guard_pl_dist counts from here */
    Vec set_pos;                      /* 0x470: where it was set */
    Vec set_ang;                      /* 0x480 */
    u8 field_0x490[0x8];              /* 0x490 */
    CLOTH_INFO cloth;                 /* 0x498 */
    float wall_pl_ang_dir;            /* 0x4F8: the same as wall_pl_ang, with its sign */
    float wall_pl_ang;                /* 0x4FC: angle to the player as seen from the wall or ceiling it sits on, without sign */
    CAMERA camera;                    /* 0x500 */
    Vec speed;                        /* 0x640: of a jump or a fall */
    u8 field_0x650[0x1c];             /* 0x650 */
    s32 field_0x66c;                  /* 0x66C */
    s32 field_0x670;                  /* 0x670 */
    s32 area_dmg_wait;                /* 0x674: until DmgMgr can hurt it again */
    s32 eff_wait;                     /* 0x678: until the next effect 5, while it is frozen */
    s32 atk_wait;                     /* 0x67C: until it attacks again */
    s32 field_0x680;                  /* 0x680 */
    u8 field_0x684[0x4];              /* 0x684 */
    s32 no_atk_count;                 /* 0x688: frames without an attack: above 450 it gives up walking on the walls */
    u32 stop_count;                   /* 0x68C: frames in which something was in its way */
    s32 dmg_sum;                      /* 0x690: all damage since it staggered last; an attack may start with so much that the next hit is enough */
    float sca_y;                      /* 0x694: it sinks together when it is dead */
    u8 field_0x698[0x8];              /* 0x698 */
    Vec normal;                       /* 0x6A0: of the ground, wall or ceiling it is on */
    s32 aimed_count;                  /* 0x6B0: frames in which the player aims at it */
    s32 down_time;                    /* 0x6B4: until it gets up again */
    s32 run_wait;                     /* 0x6B8: until it runs again, r_no[1] = 2 */
    s32 door_wait;                    /* 0x6BC: until it strikes against a door again */
    Vec jump_pos;                     /* 0x6C0: the place on the wall that it looks at after the jump there */
    float neck_ang;                   /* 0x6D0: Em2cNeckMove() */
    s32 freeze_time;                  /* 0x6D4: so long it stays frozen (flag 0x800); damage makes it shorter */
    cEm* hide_em;                     /* 0x6D8: Em2cHideOn(): the one of type 1, that attacks while this one is hidden */
    cCtrl* ctrl12;                    /* 0x6DC */
    TexRenderMng* tex_render;         /* 0x6E0 */
    TEXBLEND_TBL tex_blend;           /* 0x6E4 */
    float aim_rate;                   /* 0x704: Em2cAimMotionSet(): -255 to 255, how much of the second motion is mixed in */
    s32 aim_hokan;                    /* 0x708 */
    u32 aim_frame;                    /* 0x70C */
    MOTION_INFO motion2;              /* 0x710 */
    s32 walk_mot;                     /* 0x800 */
    s32 walk_mot_l;                   /* 0x804: mixed in for a curve; when it runs: the fast motion */
    s32 walk_mot_r;                   /* 0x808 */
    s32 walk_seq;                     /* 0x80C */
    s32 walk_seq_l;                   /* 0x810 */
    s32 walk_seq_r;                   /* 0x814 */
    s32 walk_flag;                    /* 0x818 */
    u32 find_se;                      /* 0x81C: the sound of Em2cFindSet() */
    s16 find_se_wait;                 /* 0x820: until it is called again */
    u8 field_0x822[0x1];              /* 0x822 */
    u8 atk_hit;                       /* 0x823: 1 = this attack has hit */
    u8 act_end;                       /* 0x824: 1 = the player has pressed the button: he kicks or gets out of the way */
    u8 field_0x825[0x1];              /* 0x825 */
    u8 atk_eff_kind;                  /* 0x826: of the effects of its attacks and quick moves: damage ends them */
    u8 eff_kind;                      /* 0x827: of the effects it always has */
    u8 field_0x828;                   /* 0x828 */
};

class cEm2c : public cEm {
public:
    EM2C_WORK wk;                     /* 0x4D0 */

    virtual void move();
};

/* Sets r_no[0] and r_no[1] and clears the other two at once. */
#define Em2cSetState(em, no0, no1) (*(u32*)(em)->r_no = (no0) | (no1) << 8)

/* The flag of room 221 that he sets with his first blow from the ceiling: the music of the chase begins. */
enum R221_EM2C_FLAG {
    RMF_BOSS_STRUCK = 1
};

#endif
