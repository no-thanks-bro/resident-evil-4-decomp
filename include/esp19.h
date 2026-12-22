#ifndef ESP19_H
#define ESP19_H

#include "types.h"
#include "vec.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

class cEsp19 : public cEsp {
public:
    Vec field_0x150;                 /* 0x150 ? */
    float field_0x160;               /* 0x160 ? */
    /* size 0x170 or more */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp19_Create();
void Esp19_Trans(cEsp*);

#endif
