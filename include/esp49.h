#ifndef ESP49_H
#define ESP49_H

#include "types.h"
#include "esp_array.h"

struct cEspSeqTbl;

class cEsp49 : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp49_Create();

#endif
