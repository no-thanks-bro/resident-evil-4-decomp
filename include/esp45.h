#ifndef ESP45_H
#define ESP45_H

#include "types.h"
#include "vec.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

struct ESP45_WORK {
    Vec pos;        /* 0x00: in the world */
    float x;        /* 0x10: on the screen */
    float y;        /* 0x14 */
    u8 type;        /* 0x18 */
    u8 alpha;       /* 0x19 */
    u8 blend;       /* 0x1A */
    float size;     /* 0x1C */
    float z;        /* 0x20: distance from the camera */
    float old_x;    /* 0x24: the same three of the frame before */
    float old_y;    /* 0x28 */
    float old_z;    /* 0x2C */
    float rate;     /* 0x30 */
    float prm;      /* 0x34 */
    float field_0x38; /* 0x38 */
    u16 flag;       /* 0x3C: 2 = grows weaker and stronger */
    float dist;     /* 0x40: farther away it is not seen */
    float speed;    /* 0x44: of the rate */
};

/* A light that spreads over the picture. */
class cEsp45 : public cEsp {
public:
    ESP45_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp45_Create();
void Esp45_Trans(cEsp*);

#endif
