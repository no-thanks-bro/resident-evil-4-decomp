#ifndef OBJ_LASER_H
#define OBJ_LASER_H

#include "obj_wep.h"

/* The laser weapon that has to be charged. */
class cObjLaser : public cObjWep {
public:
    s32 sound;                       /* 0x440: the sound of charging */
    s32 wait;                        /* 0x444: frames since the last shot */
    s32 wait_max;                    /* 0x448 */
    s32 charge;                      /* 0x44C: frames the button is held */
    s32 charge_max;                  /* 0x450 */

    /* in field_0x419 */
    enum { FLAG_CHARGE = 2, FLAG_FULL = 4, FLAG_SCOPE = 8, FLAG_READY = 0x10 };

    virtual void moveAll();
    virtual void moveReady();
    virtual void moveSet();
    virtual void moveFire();
    virtual void moveDown();
    virtual void moveReload(); /* nowhere defined */
    virtual void init(const cModel*);
    virtual void setMotion(cPlayer*);
    virtual void setHand();
    virtual void interrupt();

    void setBullet();
};

inline bool ckState(cObjLaser* wep, u32 bits)
{
    return (wep->field_0x419 & bits) != 0;
}

#endif
