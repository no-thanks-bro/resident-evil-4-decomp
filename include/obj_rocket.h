#ifndef OBJ_ROCKET_H
#define OBJ_ROCKET_H

#include "types.h"
#include "vec.h"
#include "obj.h"
#include "obj_wep.h"

class cObjRocket;
class cModel;
class cPlayer;

class cObjRocket : public cObj {
public:
    Vec last_pos;                    /* 0x3F0: where it was in the last frame */
    s32 time;                        /* 0x400: until it is gone */
    /* size 0x410 or more */

    virtual void beginEvent(u32);
    virtual void move();

    void init();
    void fire();
};

class cObjLauncher : public cObjWep {
public:
    u32 flag;                        /* 0x440: 0x1 = fired, it is thrown away */
    u8 field_0x444[0xc];             /* 0x444 */
    Vec start;                       /* 0x450: from where to where the rocket flies */
    Vec target;                      /* 0x460 */
    cObjRocket* rocket;              /* 0x470: the one in it */
    /* size 0x480 or more */

    cObjLauncher();
    virtual ~cObjLauncher();
    virtual void setNoSuspend(int on)
    {
        cModel::setNoSuspend(on);
        if (rocket) {
            rocket->setNoSuspend(on);
        }
    }
    virtual void moveFire();
    virtual void moveDrop();
    virtual void init(const cModel*);
    virtual void setMotion(cPlayer*);
    virtual void setHand();
    virtual void interrupt();
    virtual int keyKamae();

    void loadRocket();
    bool ckBoss();
    void launch();
    void drop(bool);
    void grip(bool);
    void gripBack();
};

#endif
