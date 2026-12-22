#ifndef PL_LEON_H
#define PL_LEON_H

#include "types.h"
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
    virtual void initCloth();    // inline
    virtual void moveCloth();    // inline
};

#endif
