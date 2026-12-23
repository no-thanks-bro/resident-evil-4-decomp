#ifndef PL_ADA_H
#define PL_ADA_H

#include "types.h"
#include "player.h"

struct CLOTH_INFO;

class cPlAda : public cPlayer {
public:
    cPlAda();
    virtual void move();
    virtual void construct2();
    virtual void setModel();
    virtual void setMotion();
    virtual void setRightHand(u32);
    virtual void setLeftHand(u32);
    virtual void setFace(cPlayer::FACE_TYPE);
    virtual void setHead(u32);
    virtual void setHead(u32, u32);
    virtual void initCloth();
    virtual void moveCloth();
};

void PlClothSetAda2(cEm*, CLOTH_INFO*, CLOTH_INFO*, CLOTH_INFO*, u32);
void PlClothMoveAda2(cEm*, CLOTH_INFO*, CLOTH_INFO*, CLOTH_INFO*);
void PlClothSetAda3(cEm*, CLOTH_INFO*, CLOTH_INFO*, CLOTH_INFO*, u32);
void PlClothMoveAda3(cEm*, CLOTH_INFO*, CLOTH_INFO*, CLOTH_INFO*);

#endif
