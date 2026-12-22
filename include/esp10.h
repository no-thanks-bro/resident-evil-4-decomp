#ifndef ESP10_H
#define ESP10_H

#include "types.h"
#include "esp_array.h"

struct cEspSeqTbl;
struct tagVec;

class cEsp10 : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp10_Create();
float getFloor_attr(tagVec*, tagVec**, float, float, u32);

#endif
