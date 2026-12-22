#ifndef ESP45_H
#define ESP45_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

class cEsp45 : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp45_Create();
void Esp45_Trans(cEsp*);

#endif
