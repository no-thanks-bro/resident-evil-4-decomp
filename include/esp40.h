#ifndef ESP40_H
#define ESP40_H

#include "types.h"
#include "esp_array.h"

struct cEspSeqTbl;

class cEsp40 : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp40_Create();

#endif
