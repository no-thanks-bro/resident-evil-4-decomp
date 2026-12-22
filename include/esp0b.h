#ifndef ESP0B_H
#define ESP0B_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

class cEsp0b : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp0b_Create();
void Esp0b_Trans(cEsp*);

#endif
