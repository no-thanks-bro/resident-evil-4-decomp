#ifndef ESP4C_H
#define ESP4C_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

class cEsp4c : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
    virtual void Destruct();
};

int Esp4c_Create();
void Esp4c_Trans(cEsp*);

#endif
