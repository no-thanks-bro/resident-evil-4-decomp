#ifndef ESP1B_H
#define ESP1B_H

#include "types.h"
#include "esp_array.h"

struct cEspSeqTbl;

class cEsp1b : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp1b_Create();

#endif
