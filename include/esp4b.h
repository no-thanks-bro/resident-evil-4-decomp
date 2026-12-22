#ifndef ESP4B_H
#define ESP4B_H

#include "types.h"
#include "esp_array.h"

struct cEspSeqTbl;

class cEsp4b : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp4b_Create();

#endif
