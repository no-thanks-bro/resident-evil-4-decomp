#ifndef ESP4A_H
#define ESP4A_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

class cEsp4a : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp4a_Create();
void Esp4a_Trans(cEsp*);

#endif
