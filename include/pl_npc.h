#ifndef PL_NPC_H
#define PL_NPC_H

#include "types.h"
#include "em.h"

struct tagVec;

class cSubChar : public cEm {
public:
    enum MODE { MODE_0 };

    cSubChar();
    virtual ~cSubChar();
    virtual void beginEvent(u32);
    virtual void endEvent(u32);
    virtual void move();
    virtual void setFace(u32) {}
    virtual void setHand(u32) {}
    virtual void initCloth() {}
    virtual void moveCloth() {}
    virtual void setEmFunc(void (*)());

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
    int windowCheck();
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
    void voiceSet(u16, u16);
    void voiceStop();
    void ignorePants(int);

    // static variable: atckPos
    // static variable: atckPos2
};

int SubCharGetStatus();
int SubCharHideCheck();
int SubCharGetCondition();
int SubCharVoiceSet(u16, u16);

#endif
