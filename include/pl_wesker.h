#ifndef PL_WESKER_H
#define PL_WESKER_H

#include "types.h"
#include "player.h"

struct CLOTH_INFO;

class cPlWesker : public cPlayer {
public:
    cPlWesker();
    virtual void move();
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

void PlClothSetWesker(cEm*, CLOTH_INFO*);
void PlClothMoveWesker(cEm*, CLOTH_INFO*);

#endif
