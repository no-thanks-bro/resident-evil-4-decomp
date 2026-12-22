#ifndef ESP44_H
#define ESP44_H

#include "types.h"
#include "esp_array.h"

struct cEspSeqTbl;

class cEsp44 : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp44_Create();

#endif
