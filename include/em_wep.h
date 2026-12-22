#ifndef EM_WEP_H
#define EM_WEP_H

#include "types.h"
#include "em.h"

struct ATK_INFO;
class cEm;
struct tagVec;

class cEmWep : public cEm {
public:
    virtual void beginEvent(u32);
    virtual void move();

    void setParent(cEm*, u32, u32);
    void setFall(u8, tagVec*, float);
    void setThrow(tagVec*, ATK_INFO*, float);
    void setThrowScythe(tagVec*, ATK_INFO*);
    void setShot(tagVec*, ATK_INFO*);
    void setShotArrow(tagVec*, ATK_INFO*);
    void setRocket(cEm*, tagVec*, ATK_INFO*);
    void setBombThrow(tagVec*, u32);
    void setFlashThrow(tagVec*, u32);
    void setGrenadeThrow(tagVec*, u32, u32, u32, u32, u32);
    void setSeFall(u8, u8, u8);
    void setSeDamage(u8, u8, u8);
    void setSeHit(u8, u8, u8);
    void setSeHitWall(u8, u8, u8);
    void setSeThrow(u8, u8, u8, u8);
    void setSeAlways(u8, u8, u8, u8);
    void setEffFall(u8, u8);
    void setEffDamage(u8, u8);
    void setEffHit(u8, u8);
    void setEffWater(u8, u8);
    void setEffAlways(u8, u8);
    void setEffAlways2(u8, u8, u8, tagVec*, short);
    void setYarare(float, float, tagVec*);
    void setYarareCube(float, float, float, tagVec*);
    void setTransMode(u32);
    void setAtNo(int);
    void setLost();
    void setWaitDrop();
    void setCloth(cEm*);
    void moveCloth();
    void setParentMatCalc(u32);
};

int SetWeapon(u32, u32, tagVec*, tagVec*, u8);
int emWepShotHitVaseCk(tagVec*, tagVec*);
int emWepShotHitWindowCk(tagVec*, tagVec*);

#endif
