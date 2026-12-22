#ifndef ESP14_H
#define ESP14_H

#include "types.h"
#include "vec.h"
#include "esp_array.h"

struct cEspSeqTbl;

struct ESP14_WORK {
    float rate;   /* 0x00: how much longer it gets with the distance */
    float height; /* 0x04 */
    Vec pos;      /* 0x10: from the middle of the area */
    Vec size;     /* 0x20: half of the area it stays in */
};

/* A reflection on the ground, long towards the camera. */
class cEsp14 : public cEsp {
public:
    ESP14_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp14_Create();

#endif
