#ifndef ESP05_H
#define ESP05_H

#include "types.h"
#include "esp_array.h"

struct cEspSeqTbl;

class cEsp05 : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp05_Create();

#endif
