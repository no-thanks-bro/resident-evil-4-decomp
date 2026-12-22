#ifndef ESP1A_H
#define ESP1A_H

#include "types.h"
#include "vec.h"
#include "esp_array.h"

struct cEspSeqTbl;
struct tagVec;

class cEsp1a : public cEsp {
public:
    Vec field_0x150;                 /* 0x150 ? */
    Vec field_0x160;                 /* 0x160 ? */
    /* size 0x170 or more */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp1a_Create();
void get_angle(const tagVec&, float&, float&);

#endif
