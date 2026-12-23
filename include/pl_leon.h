#ifndef PL_LEON_H
#define PL_LEON_H

#include "types.h"
#include "global_data.h"
#include "pl_class.h"
#include "pl_sub.h"
#include "player.h"

class cPlLeon : public cPlayer {
public:
    cPlLeon();
    virtual void move();
    virtual void construct2();
    virtual int checkXbutton();
    virtual void setModel();
    virtual void setMotion();
    virtual void setRightHand(u32);
    virtual void setLeftHand(u32);
    virtual void setFace(cPlayer::FACE_TYPE);
    virtual void setHead(u32);
    virtual void setHead(u32, u32);
    virtual void setWound();
    virtual void initCloth()
    {
        if (pG->field_0x7eeb != 2) {
            PlClothSetLeon(this, &leonHair, &leonJacket, &leonHolster);
        }
    }
    virtual void moveCloth()
    {
        if (pG->field_0x7eeb != 2) {
            PlClothMoveLeon(this, &leonHair, &leonJacket, &leonHolster);
        }
    }
};

#endif
