#ifndef ESP42_H
#define ESP42_H

#include "types.h"
#include "esp_array.h"

struct cEspSeqTbl;

class cEsp42 : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp42_Create();

#endif
