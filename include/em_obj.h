#ifndef EM_OBJ_H
#define EM_OBJ_H

#include "types.h"
#include "em.h"

struct tagVec;

class cEmObj : public cEm {
public:
    void EmObjInit();
    void EmObjMove();
    void setSat(float, float, float, tagVec*, u32, u32, u32);
    void setSatMain();
    void clrSat();
    void setEat(float, float, float, tagVec*, u32, u32, u32);
    void setEatMain();
    void clrEat();
    void setYarare(u32, float, float, float, tagVec*, u32, u32);
    void setEff(u8);
    int getEff();
    void setEtc(u8);
    int getEtc();
};

#endif
