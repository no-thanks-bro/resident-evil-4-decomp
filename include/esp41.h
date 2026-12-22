#ifndef ESP41_H
#define ESP41_H

#include "types.h"
#include "esp_array.h"

struct cEspSeqTbl;

class cEsp41 : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp41_Create();

#endif
