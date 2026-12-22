#ifndef ESP18_H
#define ESP18_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

class cEsp18 : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp18_Create();
void Esp18_Trans(cEsp*);

#endif
