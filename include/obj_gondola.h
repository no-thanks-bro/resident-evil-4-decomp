#ifndef OBJ_GONDOLA_H
#define OBJ_GONDOLA_H

#include "types.h"
#include "obj.h"

struct MOTION_INFO;
class cEm;
struct tagVec;

class cObjGondola : public cObj {
public:
    virtual void move();

    void setMoveMotion(u32, u16);
    int ckRide();
    void setRideEm(cEm*);
    void setGetOffEm(cEm*);
    void setDamage();
    void setBreak();
    void setRidePL();
    void setGetOffPL();
    void setSubMotion(MOTION_INFO*, u32, u32);
    void setVib();
};

int SetGondola(u32, u32, tagVec*, tagVec*);

#endif
