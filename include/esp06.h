#ifndef ESP06_H
#define ESP06_H

#include "types.h"
#include "esp_array.h"

struct cEspSeqTbl;

class cEsp06 : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp06_Create();

#endif
