#ifndef EM39_H
#define EM39_H

#include "types.h"
#include "vec.h"
#include "at_check.h"
#include "em.h"
#include "roomdata.h"
#include "motion.h"

class cEmDoor;
class cEmWep;
class cObj12;

/* What Krauser has in addition to every enemy. */
struct EM39_WORK {
    u32 flag;                         /* 0x00 */
    s32 timer;                        /* 0x04: counts down */
    s32 work0;                        /* 0x08: by r_no[1], mostly a second timer */
    s32 work1;                        /* 0x0C: by r_no[1]: a third timer, or 1 = cannot be hurt */
    u32 work2;                        /* 0x10: by r_no[1]: how many shots are left, which buttons, or 1 = has been done */
    s32 work3;                        /* 0x14: 1 = too late for the button */
    float work_f0;                    /* 0x18: by r_no[1]: an angle, a way per frame or the gravity */
    u8 field_0x1c[0x4];               /* 0x1C */
    Vec rest_way;                     /* 0x20: what is left of the way to goto_pos, a tenth of it per frame */
    Vec speed;                        /* 0x30: of a jump or a fall */
    YARARE_INFO yarare[20];           /* 0x40 */
    float pl_ang_dir;                 /* 0x540: angle to the player, with its sign */
    float pl_ang;                     /* 0x544: and without */
    u8 field_0x548[0x8];              /* 0x548 */
    float target_ang_dir;             /* 0x550: the same for the place it goes to: the player or dest_pos */
    float target_ang;                 /* 0x554: and without */
    float target_dist;                /* 0x558: square of the distance */
    u8 field_0x55c[0x4];              /* 0x55C */
    Vec pl_route;                     /* 0x560: where it must go to come to the player */
    u8 field_0x570[0x10];             /* 0x570 */
    Vec target_route;                 /* 0x580: the same for the player or dest_pos */
    cPlayer* target;                  /* 0x590 */
    u8 field_0x594[0x14c];            /* 0x594 */
    cEmWep* wep;                      /* 0x6E0 */
    cEmWep* wep2;                     /* 0x6E4 */
    cEmWep* wep3;                     /* 0x6E8 */
    cEmWep* wep4;                     /* 0x6EC */
    cEmWep* grenade;                  /* 0x6F0: in its hand */
    cEmWep* bomb;                     /* 0x6F4 */
    float neck_ang_x;                 /* 0x6F8 */
    float neck_ang_y;                 /* 0x6FC */
    u8 field_0x700[0xc4];             /* 0x700 */
    cModelInfo* hand_model;           /* 0x7C4: Em39SetHandModel() */
    cModelInfo* hand_model2;          /* 0x7C8: another one, not of type 2 and 3 */
    cModelInfo* wep_put_model;        /* 0x7CC: the weapon where it is worn: seen while wep is not */
    u8 hand_no;                       /* 0x7D0: the last one of Em39SetHandModel() */
    u8 field_0x7d1[0x3];              /* 0x7D1 */
    cObj12* head_obj;                 /* 0x7D4: on its head, falls off */
    s32 head_obj_life;                /* 0x7D8: how many more hits head_obj stays on */
    u8 field_0x7dc[0x2];              /* 0x7DC */
    s16 warp_damage;                  /* 0x7DE: taken since Em39WarpCk() put it to a point: it leaves the point after 400 */
    s32 act_wait;                     /* 0x7E0: frames until it does something new */
    s32 atk_wait;                     /* 0x7E4: frames until some of its attacks may come again */
    s32 dash_wait;                    /* 0x7E8: the same for the dash, r_no[1] = 0x12 */
    s32 field_0x7ec;                  /* 0x7EC */
    s32 aimed_count;                  /* 0x7F0: frames in which the player aims at it */
    s32 dodge_wait;                   /* 0x7F4: frames until it dodges again */
    s32 dm_damage;                    /* 0x7F8: taken since it last staggered: it does so after 200 */
    s32 hide_damage;                  /* 0x7FC: taken since it last hid: it goes away after 500 or 1000, by battle_step */
    s32 walk_time;                    /* 0x800: frames in which it walks and does not run */
    s8 atari_wait;                    /* 0x804: frames until atari_info has its usual size again */
    u8 field_0x805[0xb];              /* 0x805 */
    Vec goto_pos;                     /* 0x810: where it jumps, climbs or drops to */
    float goto_ang;                   /* 0x820: and how it stands then */
    u8 field_0x824[0xc];              /* 0x824 */
    Vec dest_pos;                     /* 0x830: where it goes instead of to the player */
    u8 dest_set;                      /* 0x840: 1 = dest_pos counts */
    u8 field_0x841[0x3];              /* 0x841 */
    EMI_POINT* point;                 /* 0x844 */
    cEmDoor* door;                    /* 0x848: the one it breaks open */
    float aim;                        /* 0x84C: how far it aims up or down, -255 to 255 */
    s32 aim_hokan;                    /* 0x850 */
    u32 aim_frame;                    /* 0x854 */
    u8 field_0x858[0x8];              /* 0x858 */
    MOTION_INFO motion2;              /* 0x860 */
    void* aim_mot;                    /* 0x950: for Em39AimMotionSet() */
    void* aim_mot2;                   /* 0x954 */
    void* aim_mot3;                   /* 0x958 */
    void* aim_seq;                    /* 0x95C */
    u8 field_0x960[0x10];             /* 0x960 */
    MOTION_INFO arm_motion;           /* 0x970: of the arm of type 2 and 3 */
    u32 stop_count;                   /* 0xA60: frames in which it did not get on */
    s32 warp_wait;                    /* 0xA64: frames until Em39WarpCk() is asked again */
    s32 field_0xa68;                  /* 0xA68 */
    s32 fire_wait;                    /* 0xA6C: frames until DmgMgr can hurt it again */
    s32 seen_time;                    /* 0xA70: frames since it is seen: it talks only after 450 */
    u16 field_0xa74;                  /* 0xA74 */
    u8 field_0xa76[0x2];              /* 0xA76 */
    u32 voice_id;                     /* 0xA78 */
    s32 str_id;                       /* 0xA7C: SndStrReq() */
    u8 wep_type;                      /* 0xA80: the weapon that is seen, 1 = wep, 3 = wep2, 4 = wep3 */
    u8 pl_side;                       /* 0xA81: on which side of the player it is */
    u8 hit;                           /* 0xA82: 1 = this attack has hit */
    u8 avoid;                         /* 0xA83: 1 = the player pressed the button, or it is too late for that */
    s16 voice_wait;                   /* 0xA84: frames until voice_no is called */
    u8 voice_no;                      /* 0xA86 */
    u8 arm_step;                      /* 0xA87: Em39ArmMove() */
    u8 arm_pose;                      /* 0xA88: how arm_motion holds the arm at the moment */
    u8 field_0xa89[0x3];              /* 0xA89 */
    u32 warp_point_no;                /* 0xA8C: the last point of Em39WarpCk() */
    u8 battle_step;                   /* 0xA90: set2ndBattle(), set1stDoorClear(), set2ndDoorClear() */
    u8 atk_side;                      /* 0xA91: changes with every attack of r_no[1] = 0x10 */
    u8 eff_kind;                      /* 0xA92: of the effects of its attacks */
    u8 arrow_eff_kind;                /* 0xA93: Em39ArrowEffSet() */
    u8 field_0xa94[0xc];              /* 0xA94 */
    /* size 0xAA0 */
};

class cEm39 : public cEm {
public:
    EM39_WORK wk;                     /* 0x4D0 */
    /* size 0xF70 */

    virtual ~cEm39();
    virtual void move();
    virtual void setNoSuspend(int);
    virtual void set2ndBattle();
    virtual int ckHide();
    virtual void set1stDoorClear();
    virtual void set2ndDoorClear();
    virtual void setDie();
    virtual void setDieCancel();
    virtual int ckTalk1st();
    virtual void setTalk1st();
    virtual void setTalk1stCancel();
    virtual int ckTalk2nd();
    virtual void setTalk2nd();
    virtual void setTalk2ndCancel();
    virtual int ckBombCutEnable();
};

/* Sets r_no[0] and r_no[1] and clears the other two at once. */
#define Em39SetState(em, no0, no1) (*(u32*)(em)->r_no = (no0) | (no1) << 8)

#endif
