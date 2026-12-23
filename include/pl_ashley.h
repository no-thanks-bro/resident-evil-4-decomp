#ifndef PL_ASHLEY_H
#define PL_ASHLEY_H

#include "types.h"
#include "global_data.h"
#include "pl_class.h"
#include "pl_sub.h"
#include "player.h"

class cPlAshley : public cPlayer {
public:
    Vec bust_pos[3];                 /* 0x9A0: of parts 29, 30 and 26, at rest */
    /* size 0x9D0 */

    cPlAshley();
    virtual void move();
    virtual void setModel();
    virtual void setRightHand(u32);
    virtual void setLeftHand(u32);
    virtual void setFace(cPlayer::FACE_TYPE);
    virtual void moveMatCalcBefore();
    virtual void initCloth() { PlClothSetGirl(this, &girlHair, &girlSkirt, &girlSweater, 0); }
    virtual void moveCloth() { PlClothMoveGirl(this, &girlHair, &girlSkirt, &girlSweater); }

    void moveBust();
};

#endif
