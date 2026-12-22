#ifndef ESP19_H
#define ESP19_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

class cEsp19 : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp19_Create();
void Esp19_Trans(cEsp*);

#endif
