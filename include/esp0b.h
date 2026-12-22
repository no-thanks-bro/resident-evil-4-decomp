#ifndef ESP0B_H
#define ESP0B_H

#include "types.h"
#include "vec.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

struct ESP0B_WORK {
    Vec shake;      /* 0x00: what was added to the position */
    float width;    /* 0x10: how far it shakes */
    float height;   /* 0x14 */
    float near_ofs; /* 0x18: nearer to the camera by this */
    Vec base;       /* 0x20: position without the shaking */
    u16 flag;       /* 0x30: 1 = it does not move by itself */
};

/* Shakes, like the air around a flame. */
class cEsp0b : public cEsp {
public:
    ESP0B_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp0b_Create();
void Esp0b_Trans(cEsp*);

#endif
