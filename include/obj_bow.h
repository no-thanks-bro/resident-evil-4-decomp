#ifndef OBJ_BOW_H
#define OBJ_BOW_H

#include "obj_wep.h"

/* The arrow on Krauser's bow */
class cObjAllow : public cObjWep {
public:
    virtual void moveFire();
    virtual void init(const cModel*);
    virtual void setMotion(cPlayer*);
};

/* Krauser's bow */
class cObjBow : public cObjWep {
public:
    cObjWep* allow; /* 0x440 */

    virtual void moveReady();
    virtual void moveFire();
    virtual void moveDown();
    virtual void init(const cModel*);
    virtual void setMotion(cPlayer*);
    virtual void setHand();
    virtual int keyKamae();
    virtual void interrupt();

    void setDispAllow(bool);
    void setAllow();
};

#endif
