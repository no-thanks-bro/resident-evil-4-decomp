#ifndef ESP0C_H
#define ESP0C_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

class cEsp0c : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp0c_Create();
void Esp0c_Trans(cEsp*);

#endif
