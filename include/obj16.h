#ifndef OBJ16_H
#define OBJ16_H

#include "types.h"
#include "obj.h"

class cEm;
class cObj;
struct tagVec;

class cObj16 : public cObj {
public:
    virtual void move();

    void setScale(tagVec*);
    void setDieEff();
    void clearLostWait();
    void clearLostJpn();
    void setLostWait(int);
    void setMotData(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
    void setPlDmgMot(u32, u32);
    void setAtk(u8);
    void setCritical();
    void setDamage();
    int ckAtkEnable();
    void setBurn();
    int ckAtkHit();
};

int SetObj16(u32, u32, cEm*, cEm*, u32, u32, tagVec*, tagVec*);
void MotSetObj16(cObj*, u32, u32, u32);

#endif
