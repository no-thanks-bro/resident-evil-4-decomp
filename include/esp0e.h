#ifndef ESP0E_H
#define ESP0E_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

class cEsp0e : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp0e_Create();
void Esp0e_Trans(cEsp*);

#endif
