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

class cSubChar : public cEm {
public:
    cSubChar* self;                  /* 0x4D0 */
    s32 field_0x4d4;                 /* 0x4D4 */
    u8 field_0x4d8[0x8];             /* 0x4D8 */
    Vec neck_ang;                    /* 0x4E0 */
    Vec field_0x4f0;                 /* 0x4F0 */
    u16 flag;                        /* 0x500 */
    u16 state_flag;                  /* 0x502 */
    u8 field_0x504;                  /* 0x504 */
    u8 field_0x505;                  /* 0x505 */
    u16 field_0x506;                 /* 0x506 */
    u8 mot_frame;                    /* 0x508: where the next motion begins */
    u8 mot_hokan;                    /* 0x509: how many frames the last pose goes over into it */
    u8 field_0x50a;                  /* 0x50A */
    u8 field_0x50b[0x1];             /* 0x50B */
    float mot_blend;                 /* 0x50C: how far a motion is mixed in, on the boat */
    float next_ang;                  /* 0x510: to next_pos, from where he looks */
    float next_dist;                 /* 0x514 */
    u8 field_0x518[0x8];             /* 0x518 */
    Vec next_pos;                    /* 0x520: the place he goes to next */
    float field_0x530;               /* 0x530 ? */
    u8 field_0x534[0xc];             /* 0x534 */
    Vec field_0x540;                 /* 0x540 */
    s32 field_0x550;                 /* 0x550 */
    s32 field_0x554;                 /* 0x554 */
    u8 field_0x558[0x8];             /* 0x558 */
    Vec field_0x560;                 /* 0x560 */
    Vec field_0x570;                 /* 0x570 */
    MOTION_INFO field_0x580;         /* 0x580 */
    cModelInfo* field_0x670;         /* 0x670 ? */
    cModelInfo* field_0x674;         /* 0x674 ? */
    float field_0x678;               /* 0x678 */
    s32 work0;                       /* 0x67C: 0x67C to 0x688: for the action he is at */
    s32 work1;                       /* 0x680 */
    s32 work2;                       /* 0x684 */
    s32 work3;                       /* 0x688 */
    s32 field_0x68c;                 /* 0x68C ? */
    Vec hide_pos;                    /* 0x690 */
    u8 field_0x6a0;                  /* 0x6A0 */
    u8 field_0x6a1[0x3];             /* 0x6A1 */
    EMI_POINT* field_0x6a4;          /* 0x6A4: the point of the other way that he goes to */
    u8 field_0x6a8[0x8];             /* 0x6A8 */
    Vec field_0x6b0;                 /* 0x6B0 */
    float field_0x6c0;               /* 0x6C0 */
    void (*aux_func)(cSubChar*);  /* 0x6C4: moves him, set by SetSubAux and SetSubBulldozer */
    void (*field_0x6c8)(cSubChar*);  /* 0x6C8 */
    u8 field_0x6cc;                  /* 0x6CC ? */
    u8 field_0x6cd[0x3];             /* 0x6CD */
    Vec go_pos;                      /* 0x6D0: where he is sent to */
    float go_ang;                    /* 0x6E0 */
    u8 field_0x6e4;                  /* 0x6E4 */
    u8 field_0x6e5;                  /* 0x6E5 ? */
    u8 field_0x6e6[0x2];             /* 0x6E6 */
    s32 field_0x6e8;                 /* 0x6E8 */
    s32 field_0x6ec;                 /* 0x6EC */
    cMotBase field_0x6f0;            /* 0x6F0 */
    s32 snd_id;                      /* 0x750 */
    float field_0x754;               /* 0x754 */
    u8 field_0x758[0x8];             /* 0x758 */
    YARARE_INFO field_0x760;         /* 0x760 */
    YARARE_INFO field_0x7a0;         /* 0x7A0 */
    YARARE_INFO field_0x7e0;         /* 0x7E0 */
    YARARE_INFO field_0x820;         /* 0x820 */
    u8 field_0x860[0x180];           /* 0x860 */
    cLight* field_0x9e0;             /* 0x9E0 */
    s32 field_0x9e4;                 /* 0x9E4 */
    u8 field_0x9e8[0x8];             /* 0x9E8 */
    Vec field_0x9f0;                 /* 0x9F0 */
    cModelInfo* field_0xa00;         /* 0xA00 */
    void (*field_0xa04)();           /* 0xA04: moves him while an enemy holds him */
    u8 field_0xa08[0x8];             /* 0xA08 */
    Vec bust_pos[3];                 /* 0xA10 */
    u8 field_0xa40[0x10];            /* 0xA40 */
    /* size 0xA50 or more */

    enum MODE { MODE_0, MODE_1, MODE_2, MODE_3, MODE_4, MODE_5, MODE_6 };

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
