#ifndef ESP09_H
#define ESP09_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;
struct tagVec;

class cEsp09 : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp09_Create();
void Esp09_Trans(cEsp*);
void Esp09_HideCheck(cEsp*, tagVec*, tagVec*);

#endif
