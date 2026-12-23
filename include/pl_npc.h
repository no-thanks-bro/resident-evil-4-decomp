#ifndef PL_NPC_H
#define PL_NPC_H

#include "types.h"
#include "vec.h"
#include "motion.h"
#include "cmotbase.h"
#include "at_check.h"
#include "em.h"

class cLight;
struct EMI_POINT;
class cModelInfo;
struct tagVec;

/* r_no[0] of the partner: move_tbl */
enum {
    SUB_R0_CORE,
    SUB_R0_DAMAGE,
    SUB_R0_DIE,
    SUB_R0_BULL,
    SUB_R0_EVENT = 5,
    SUB_R0_DIJECTION
};

/* r_no[1] while she moves by herself: core_tbl */
enum {
    SUB_R1_FOOTWORK,
    SUB_R1_MOVE,
    SUB_R1_BEHIND,
    SUB_R1_KAGAMU = 4,
    SUB_R1_BEHIND2,           /* the same function as SUB_R1_BEHIND */
    SUB_R1_PANTS,
    SUB_R1_DOWN,
    SUB_R1_FENCE,
    SUB_R1_FALL,
    SUB_R1_ACTION,
    SUB_R1_LADDER = 12,
    SUB_R1_BACK = 14,
    SUB_R1_AUX,
    SUB_R1_HIDE,
    SUB_R1_STOOP,
    SUB_R1_FALL_WAIT,
    SUB_R1_LADDER_WAIT,
    SUB_R1_WINDOW_WAIT
};

class cSubChar : public cEm {
public:
    cSubChar* self;                  /* 0x4D0 */
    s32 neck_on;                     /* 0x4D4: neckSet(): he looks at the player in this frame */
    u8 field_0x4d8[0x8];             /* 0x4D8 */
    Vec neck_ang;                    /* 0x4E0 */
    Vec neck_target;                 /* 0x4F0: neckSet() */
    u16 flag;                        /* 0x500 */
    u16 state_flag;                  /* 0x502 */
    u8 back_check_mode;              /* 0x504: backCheckMove(): 1 = the look back is faded out, 2 = in */
    u8 back_check_step;              /* 0x505 */
    u16 back_check_wait;             /* 0x506: until he looks again */
    u8 mot_frame;                    /* 0x508: where the next motion begins */
    u8 mot_hokan;                    /* 0x509: how many frames the last pose goes over into it */
    u8 work_count;                   /* 0x50A: for the action he is at */
    u8 field_0x50b[0x1];             /* 0x50B */
    float mot_blend;                 /* 0x50C: how far a motion is mixed in, on the boat */
    float next_ang;                  /* 0x510: to next_pos, from where he looks */
    float next_dist;                 /* 0x514 */
    u8 field_0x518[0x8];             /* 0x518 */
    Vec next_pos;                    /* 0x520: the place he goes to next */
    float field_0x530;               /* 0x530 ? */
    u8 field_0x534[0xc];             /* 0x534 */
    Vec behind_pos;                  /* 0x540: moveBehind(): his place behind the player */
    s32 pl_status;                   /* 0x550: PlGetStatus() */
    s32 front_attr;                  /* 0x554: anaSatInfo(): the attributes of the wall in front of him, 0 = none */
    u8 field_0x558[0x8];             /* 0x558 */
    Vec front_cross;                 /* 0x560: where that wall is */
    Vec front_norm;                  /* 0x570: its normal */
    MOTION_INFO motion2;             /* 0x580: one that is mixed in */
    cModelInfo* hand;                /* 0x670: Ashley: setHand() */
    cModelInfo* hand2;               /* 0x674: the other one */
    float work_f;                    /* 0x678: for the action he is at */
    s32 work0;                       /* 0x67C: 0x67C to 0x688: for the action he is at */
    s32 work1;                       /* 0x680 */
    s32 work2;                       /* 0x684 */
    s32 work3;                       /* 0x688 */
    s32 voice_wait;                  /* 0x68C: moveFallWait(): until he calls again */
    Vec hide_pos;                    /* 0x690 */
    u8 route_wait;                   /* 0x6A0: until checkAnotherRoute() */
    u8 field_0x6a1[0x3];             /* 0x6A1 */
    EMI_POINT* another_point;        /* 0x6A4: the point of the other way that he goes to */
    u8 field_0x6a8[0x8];             /* 0x6A8 */
    Vec action_pos;                  /* 0x6B0: registPlAction(): where the player did something that he does too */
    float action_ang;                /* 0x6C0 */
    void (*aux_func)(cSubChar*);  /* 0x6C4: moves him, set by SetSubAux and SetSubBulldozer */
    void (*aux_end_func)(cSubChar*); /* 0x6C8: called when something ends aux_func */
    u8 field_0x6cc;                  /* 0x6CC ? */
    u8 field_0x6cd[0x3];             /* 0x6CD */
    Vec go_pos;                      /* 0x6D0: where he is sent to */
    float go_ang;                    /* 0x6E0 */
    u8 action_time;                  /* 0x6E4: how long he still follows action_pos */
    u8 field_0x6e5;                  /* 0x6E5 ? */
    u8 field_0x6e6[0x2];             /* 0x6E6 */
    s32 regist_mot;                  /* 0x6E8: SubCharRegistMotion(): the motion of the room */
    s32 regist_seq;                  /* 0x6EC */
    cMotBase mot_base;               /* 0x6F0 */
    s32 snd_id;                      /* 0x750 */
    float route_height;              /* 0x754: of RouteCkToPos() */
    u8 field_0x758[0x8];             /* 0x758 */
    YARARE_INFO yarare_add[4];       /* 0x760: chest, legs, head */
    u8 field_0x860[0x180];           /* 0x860 */
    cLight* light;                   /* 0x9E0 */
    s32 pants_wait;                  /* 0x9E4: ignorePants(): how long he does not look */
    u8 field_0x9e8[0x8];             /* 0x9E8 */
    Vec field_0x9f0;                 /* 0x9F0 */
    cModelInfo* face_info;           /* 0xA00: for ShapeSet() */
    void (*em_func)();               /* 0xA04: setEmFunc(): moves him while an enemy holds him */
    u8 field_0xa08[0x8];             /* 0xA08 */
    Vec bust_pos[3];                 /* 0xA10 */
    u8 field_0xa40[0x10];            /* 0xA40 */
    /* size 0xA50 or more */

    enum MODE {
        MODE_STOP,                   /* does nothing at all */
        MODE_WAIT,
        MODE_FOLLOW,
        MODE_WARP,                   /* to the player, and follows him */
        MODE_GO,                     /* to go_pos */
        MODE_INIT,
        MODE_STAY                    /* waits, and the player can not call her */
    };

    cSubChar();
    virtual ~cSubChar();
    virtual void beginEvent(u32);
    virtual void endEvent(u32);
    virtual void move();
    virtual void modelSet() = 0;
    virtual void setFace(u32) {}
    virtual void setHand(u32) {}
    virtual void initCloth() {}
    virtual void moveCloth() {}
    virtual void setEmFunc(void (*)());

    void onFlag(u16 bit) { flag |= bit; }
    void offFlag(u16 bit) { flag &= ~bit; }
    bool ckFlag(u32 bit) { return (flag & bit) != 0; }

    int mot_ck();
    void init();
    void moveCore();
    void moveFootwork();
    void moveMove();
    int readyOkCheck();
    void moveBehind();
    void moveKagamu();
    void movePants();
    void moveDown();
    int getScrActionPoint(tagVec&, tagVec&, u32);
    void moveFance();
    int landCheck();
    void moveFall();
    void moveAction();
    void moveLadder();
    float getJumpAdjY();
    void jumpAdjust();
    void moveBack();
    void moveAux();
    int checkArriveHide(tagVec&);
    void moveHide();
    void moveStoop();
    void moveFallWait();
    void moveLadderWait();
    void moveWindowWait();
    int checkSatAttr(float);
    float getAdjustX(u32);
    void moveDamage();
    void moveDie();
    void moveBull();
    void moveEvent();
    void moveDijection();
    void movePos(tagVec&, float);
    void neckInit();
    void neckCtrl();
    void neckSet(const tagVec&);
    int actCheck();
    int cautionCheck();
    int plDownCheck();
    int fanceCheck();
    u32 windowCheck();
    int fallLadderCheck();
    int doorCheck();
    int readyCheck();
    int actionCheck();
    int ladder2Check();
    float getCliffHeight(float);
    void pantsCheck();
    int ckPlRun();
    void seqSeCtrl();
    void backCheckSet(void*);
    void backCheckMove();
    void backCheckCtrlFootwork();
    void backCheckCtrlMove();
    int checkBackEm();
    void analyze();
    void frontCheck();
    void anaSatInfo();
    void control(MODE);
    int checkAnotherRoute();
    int moveAnotherRoute();
    void damageCheck();
    void setDamage(u8, u32, u32, u8, float);
    void registPlAction(const tagVec&, float, u8);
    void moveBust();
    void moveFace();
    void shadowCtrl();
    void dmgCheck();
    void beginDamage();
    void endDamage();
    void interrupt();
    void inSat();
    int voiceSet(u16, u16);
    void voiceStop();
    void ignorePants(int);

    static const Vec atckPos;        /* where he stands behind the player, from him */
    static const Vec atckPos2;       /* the same when the player holds a large weapon */
};

inline int ckState(cSubChar* sub, u32 bit) { return sub->state_flag & bit; }

int SubCharGetStatus();
int SubCharHideCheck();
int SubCharGetCondition();
int SubCharVoiceSet(u16, u16);

#endif
