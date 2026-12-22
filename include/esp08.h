#ifndef ESP08_H
#define ESP08_H

#include "types.h"
#include "esp_array.h"

struct _GXColor;
class cEsp;
struct cEspSeqTbl;
struct tagVec;

class cEsp08 : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp08_Create();
void Esp08_Trans(cEsp*);
void Esp08_ShimmerTransPoly(cEsp*, tagVec*, tagVec*, _GXColor, float, int&);

#endif
