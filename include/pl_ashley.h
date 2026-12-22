#ifndef PL_ASHLEY_H
#define PL_ASHLEY_H

#include "types.h"
#include "player.h"

class cPlAshley : public cPlayer {
public:
    cPlAshley();
    virtual void move();
    virtual void setModel();
    virtual void setRightHand(u32);
    virtual void setLeftHand(u32);
    virtual void setFace(cPlayer::FACE_TYPE);
    virtual void moveMatCalcBefore();
    virtual void initCloth();    // inline
    virtual void moveCloth();    // inline

    void moveBust();
};

#endif
