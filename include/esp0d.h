#ifndef ESP0D_H
#define ESP0D_H

#include "types.h"
#include "esp_array.h"

struct cEspSeqTbl;

class cEsp0d : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp0d_Create();

#endif
