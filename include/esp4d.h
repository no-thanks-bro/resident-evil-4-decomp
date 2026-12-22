#ifndef ESP4D_H
#define ESP4D_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

class cEsp4d : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp4d_Create();
void Esp4d_Trans(cEsp*);

#endif
