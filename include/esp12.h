#ifndef ESP12_H
#define ESP12_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

struct ESP12_WORK {
    u32 num;    /* 0x00: points of the trace */
    cEsp* line; /* 0x04: the points, newest first */
};

/* A sprite that draws a band behind it. */
class cEsp12 : public cEsp {
public:
    ESP12_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
    virtual void Destruct();
};

cEsp* Esp12_Create();
void Esp12_Trans(cEsp*);

#endif
