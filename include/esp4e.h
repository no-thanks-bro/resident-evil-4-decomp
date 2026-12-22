#ifndef ESP4E_H
#define ESP4E_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

class cEsp4e : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
    virtual void Destruct();
};

int Esp4e_Create();
void Esp4e_Trans(cEsp*);

#endif
