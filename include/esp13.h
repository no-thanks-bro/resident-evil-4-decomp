#ifndef ESP13_H
#define ESP13_H

#include "types.h"
#include "esp_array.h"

struct cEspSeqTbl;

class cEsp13 : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp13_Create();

#endif
