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
    Vec field_0x3f0;                 /* 0x3F0 */
    s32 field_0x400;                 /* 0x400 */
    /* size 0x410 or more */

    virtual void beginEvent(u32);
    virtual void move();

    void init();
    void fire();
};

class cObjLauncher : public cObjWep {
public:
    s32 field_0x440;                 /* 0x440 */
    u8 field_0x444[0xc];             /* 0x444 */
    Vec field_0x450;                 /* 0x450 */
    Vec field_0x460;                 /* 0x460 ? */
    cObjRocket* field_0x470;         /* 0x470 */
    /* size 0x480 or more */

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
