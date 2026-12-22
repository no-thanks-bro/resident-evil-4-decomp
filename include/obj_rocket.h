#ifndef OBJ_ROCKET_H
#define OBJ_ROCKET_H

#include "types.h"
#include "obj.h"
#include "obj_wep.h"

class cModel;
class cPlayer;

class cObjRocket : public cObj {
public:
    virtual void beginEvent(u32);
    virtual void move();

    void init();
    void fire();
};

class cObjLauncher : public cObjWep {
public:
    cObjLauncher();
    virtual ~cObjLauncher();
    virtual void setNoSuspend(int);    // inline
    virtual void moveFire();
    virtual void moveDrop();
    virtual void init(const cModel*);
    virtual void setMotion(cPlayer*);
    virtual void setHand();
    virtual void interrupt();
    virtual int keyKamae();

    void loadRocket();
    int ckBoss();
    void launch();
    void drop(bool);
    void grip(bool);
    void gripBack();
};

#endif
