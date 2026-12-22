#ifndef ESP43_H
#define ESP43_H

#include "types.h"
#include "esp_array.h"

struct cEspSeqTbl;

class cEsp43 : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp43_Create();

#endif
