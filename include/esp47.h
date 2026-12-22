#ifndef ESP47_H
#define ESP47_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

class cEsp47 : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp47_Create();
void Esp47_Trans(cEsp*);

#endif
