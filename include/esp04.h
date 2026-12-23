#ifndef ESP04_H
#define ESP04_H

#include "types.h"
#include "vec.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

struct ESP04_WORK {
    Vec pos;      /* 0x00: without the shaking */
    u8 repeat;    /* 0x10: bit 0: side by side, bit 1: one below the other, until the screen is full */
    s8 shake_x;   /* 0x11 */
    s8 shake_y;   /* 0x12 */
    s8 alpha_add; /* 0x13 */
    u8 wait;      /* 0x14: until the alpha value changes */
};

/* A picture that covers the screen. */
class cEsp04 : public cEsp {
public:
    ESP04_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp04_Create();
void Esp04_Trans(cEsp*);

#endif
