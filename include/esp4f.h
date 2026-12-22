#ifndef ESP4F_H
#define ESP4F_H

#include "types.h"
#include "esp_array.h"

struct cEspSeqTbl;

class cEsp4f : public cEsp {
public:
    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp4f_Create();

#endif
