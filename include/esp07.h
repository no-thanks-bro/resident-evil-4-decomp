#ifndef ESP07_H
#define ESP07_H

#include "types.h"
#include "esp_array.h"

struct cEspSeqTbl;

class cEsp07 : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp07_Create();

#endif
