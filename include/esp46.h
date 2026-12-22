#ifndef ESP46_H
#define ESP46_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

class cEsp46 : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp46_Create();
void Esp46_Trans(cEsp*);

#endif
