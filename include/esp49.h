#ifndef ESP49_H
#define ESP49_H

#include "types.h"
#include "esp_array.h"

struct cEspSeqTbl;

struct ESP49_WORK {
    float depth_min; /* 0x00: at this depth it ends */
    float depth_max; /* 0x04: from this depth on it fades */
    float a;         /* 0x08: alpha without the fading */
    u8 type;         /* 0x0C: 1 = ends with an effect */
    u8 eff_no;       /* 0x0D */
    u8 est_no;       /* 0x0E */
};

/* Fades just below the surface of the water, and ends there. */
class cEsp49 : public cEsp {
public:
    ESP49_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp49_Create();

#endif
