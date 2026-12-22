#ifndef ESP02_H
#define ESP02_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

class cEsp02 : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp02_Create();
void Esp02_Trans(cEsp*);

#endif
