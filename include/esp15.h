#ifndef ESP15_H
#define ESP15_H

#include "types.h"
#include "esp_array.h"

struct cEspSeqTbl;

struct ESP15_WORK {
    float range;     /* 0x00: size of the space around the camera it stays in */
    float fade;      /* 0x04 */
    float a;         /* 0x08 */
    float floor;     /* 0x0C: 0 = none */
    u8 stop_time;    /* 0x10 */
    u8 stop_count;   /* 0x11 */
};

/* Snow or dust everywhere around the camera. */
class cEsp15 : public cEsp {
public:
    ESP15_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp15_Create();

#endif
