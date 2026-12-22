#ifndef ESP18_H
#define ESP18_H

#include "types.h"
#include "vec.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

class cEsp18 : public cEsp {
public:
    Vec field_0x150;                 /* 0x150 */
    float field_0x160;               /* 0x160 ? */
    /* size 0x170 or more */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp18_Create();
void Esp18_Trans(cEsp*);

#endif
