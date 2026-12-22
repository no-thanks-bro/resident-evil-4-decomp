#ifndef ESP0A_H
#define ESP0A_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

class cEsp0a : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp0a_Create();
void Esp0a_Trans(cEsp*);

#endif
