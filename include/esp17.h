#ifndef ESP17_H
#define ESP17_H

#include "types.h"
#include "esp_array.h"
#include "vec.h"

struct cEspSeqTbl;

struct ESP17_WORK {
    Vec pos; /* 0x00: in the space of the camera */
};

/* Stays in front of the camera. */
class cEsp17 : public cEsp {
public:
    ESP17_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp17_Create();

#endif
