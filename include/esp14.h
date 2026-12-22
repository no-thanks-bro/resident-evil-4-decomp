#ifndef ESP14_H
#define ESP14_H

#include "types.h"
#include "esp_array.h"

struct cEspSeqTbl;

class cEsp14 : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp14_Create();

#endif
