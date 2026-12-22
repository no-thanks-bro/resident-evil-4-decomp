#ifndef ESP15_H
#define ESP15_H

#include "types.h"
#include "esp_array.h"

struct cEspSeqTbl;

class cEsp15 : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp15_Create();

#endif
