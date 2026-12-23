#ifndef EM4E_H
#define EM4E_H

#include "types.h"
#include "vec.h"
#include "em.h"

class cObj;

/* What the gun turret has in addition to every enemy. */
struct EM4E_WORK {
    u8 is_se;                        /* 0x0: the sound of the turning barrels is on */
    s32 se;                          /* 0x4 */
    cEm* target;                     /* 0x8 */
    s32 shot_count;                  /* 0xC: the gatling gun fires in every third frame */
    YARARE_INFO yarare[2];           /* 0x10: the other parts of it that can be hit */
    u8 field_0x90[0xC0];             /* 0x90 */
    Vec base_pos;                    /* 0x150 */
    u8 field_0x160[0x4];             /* 0x160 */
    s32 max_hp;                      /* 0x164: 0 as soon as it smokes */
    s32 motion;                      /* 0x168: of setMotionNo(), or -1 */
    s32 shot_time;                   /* 0x16C */
    s32 wait_time;                   /* 0x170 */
    cObj* shell;                     /* 0x174 */
    s32 shell_se;                    /* 0x178 */
    s32 is_shell;                    /* 0x17C: a shell is on its way */
    Vec shell_pos;                   /* 0x180 */
    s32 is_snipe_pos;                /* 0x190: aims at snipe_em instead of the player */
    u8 field_0x194[0xC];             /* 0x194 */
    u8 snipe_em[0xC0];               /* 0x1A0: a cEm of which only the position is used */
    Vec snipe_pos;                   /* 0x260 */
    u8 field_0x270[0x400];           /* 0x270 */
    s32 field_0x670;                 /* 0x670 */
    s32 is_delay;                    /* 0x674: setDelay() was called */
    s32 is_voice;                    /* 0x678 */
    u32 turn_time;                   /* 0x67C */
    float turn_x;                    /* 0x680 */
    float turn_y;                    /* 0x684 */
    u8 field_0x688[0x8];             /* 0x688 */
    s32 is_voice_stop;               /* 0x690 */
    s32 voice;                       /* 0x694 */
    s32 shot_se;                     /* 0x698 */
    u8 field_0x69c[0x364];           /* 0x69C */
    /* size 0xA00 */
};

/* A gun turret with an enemy at it: field_0x11d 0 = gatling gun, 1 = cannon. */
class cEm4e : public cEm {
public:
    EM4E_WORK wk;                    /* 0x4D0 */
    /* size 0xED0 */

    virtual ~cEm4e();
    virtual void move();
    void setBreak();
    void CannonBomb();
    void setMotionNo(u32 no);
    void setDelay(u32 shot, u32 wait);
    void SniperModeStart(tagVec* pos);
    void SniperModeEnd();
    void setTurnRound(tagVec* pos);
    void SetSnipePos(tagVec* pos, u32 time);
    cEm* getMyTarget();
    void setGatlingSound(int type);
};

#endif
