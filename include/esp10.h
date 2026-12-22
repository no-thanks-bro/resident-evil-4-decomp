#ifndef ESP10_H
#define ESP10_H

#include "types.h"
#include "esp_array.h"

struct cEspSeqTbl;
struct tagVec;

/* Put on the ground, or on the water. */
class cEsp10 : public cEsp {
public:
    u8 work[0x10]; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp10_Create();
float getFloor_attr(tagVec*, tagVec**, float, float, u32);

#endif
