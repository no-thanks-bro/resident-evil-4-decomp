#ifndef ESP48_H
#define ESP48_H

#include "types.h"
#include "esp_array.h"

struct cEspSeqTbl;

class cEsp48 : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp48_Create();

#endif
