#ifndef ESP12_H
#define ESP12_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

class cEsp12 : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
    virtual void Destruct();
};

int Esp12_Create();
void Esp12_Trans(cEsp*);

#endif
