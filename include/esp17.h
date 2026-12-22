#ifndef ESP17_H
#define ESP17_H

#include "types.h"
#include "esp_array.h"

struct cEspSeqTbl;

class cEsp17 : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp17_Create();

#endif
