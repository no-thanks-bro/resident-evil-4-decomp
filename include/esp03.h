#ifndef ESP03_H
#define ESP03_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

class cEsp03 : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp03_Create();
void Esp03_Trans(cEsp*);

#endif
