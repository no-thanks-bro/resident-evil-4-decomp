#ifndef OBJ_ADABOW_H
#define OBJ_ADABOW_H

#include "obj_wep.h"

/* The arrow on Ada's bow */
class cObjAdaAllow : public cObjWep {
public:
    virtual void moveFire();
    virtual void init(const cModel*);
    virtual void setMotion(cPlayer*);
};

/* Ada's bow */
class cObjAdaBow : public cObjWep {
public:
    cObjWep* allow; /* 0x440 */

    virtual void moveReady();
    virtual void moveFire();
    virtual void moveDown();
    virtual void moveReload();
    virtual void init(const cModel*);
    virtual void setMotion(cPlayer*);
    virtual void setHand();
    virtual void interrupt();

    void setDispAllow(bool);
    void setAllow();
};

#endif
