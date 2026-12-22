#ifndef ESP40_H
#define ESP40_H

#include "types.h"
#include "esp_array.h"
#include "vec.h"

struct cEspSeqTbl;

struct ESP40_WORK {
    Vec pos;      /* 0x00: in the space of the parent */
    float height; /* 0x10: above the water */
    float y;      /* 0x14 */
    float speed;  /* 0x18 */
    float accel;  /* 0x1C */
};

/* Floats on the water. */
class cEsp40 : public cEsp {
public:
    ESP40_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp40_Create();

#endif
