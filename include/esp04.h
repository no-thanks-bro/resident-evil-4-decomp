#ifndef ESP04_H
#define ESP04_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

class cEsp04 : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp04_Create();
void Esp04_Trans(cEsp*);

#endif
