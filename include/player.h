#ifndef PLAYER_H
#define PLAYER_H

#include "types.h"
#include "em.h"

class cPlayer : public cEm {
public:
    enum FACE_TYPE { FACE_TYPE_0 };

    cPlayer();
    virtual void beginEvent(u32);
    virtual void endEvent(u32);
    virtual void move();
    virtual void setNoSuspend(int);
    virtual void construct2() {}
    virtual int checkXbutton() { return 0; }
    virtual void setMotion() {}
    virtual void setHead(u32) {}
    virtual void setHead(u32, u32) {}
    virtual void setWound() {}
    virtual void moveMatCalcBefore() {}
    virtual void initCloth() {}
    virtual void moveCloth() {}

    void init0();
    void init1();
    void startUp();
    void motionSet(u32, u32, u32, u32, u8, u16, u16);
    int actionSelect();
    void dmgCheck();
    void setDamage(u8, u32, u32, u8, float);
    void visibleCtrl();
    int subScrCheck();
    void setFootwork();
    void seqSeCtrl();
    int isKamae();
    void checkCtrl();
    void keyConfig();
    void keyConfigTypeA();
    int actCheck();
    void beginDamage();
    void endDamage();
    int getLifeLevel();
    void interrupt();
    int endCamera();
    void endEvent0(u32);
    int checkEvent();
    void beginAction();
    void endAction(u8);
    void setSlow(float);
    void moveEyeNormal();
    void setLaserSight(bool, bool, bool);
    void moveBinocular();
    void dontFireCheck();
    void shadowCtrl();
    int keyReload();
    void adaDressMotReset();
    void subCharLiveCheck();    // inline
    void weaponRelease();
    void weaponLoad(u32, u32);
    void weaponInit();

    // static variable: SPEED_WALK_TURN
    // static variable: SPEED_RUN_TURN
};

void PlayerInit();
void PlayerLifeReset();

#endif
