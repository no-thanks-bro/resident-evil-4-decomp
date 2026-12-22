#ifndef ESP05_H
#define ESP05_H

#include "types.h"
#include "vec.h"
#include "esp_array.h"

struct cEspSeqTbl;

class cEsp05 : public cEsp {
public:
    Vec field_0x150;                 /* 0x150 ? */
    /* size 0x160 or more */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp05_Create();

#endif
