#ifndef ESP48_H
#define ESP48_H

#include "types.h"
#include "esp_array.h"
#include "vec.h"

struct cEspSeqTbl;

struct ESP48_WORK {
    float x_width; /* 0x00 */
    float x_speed; /* 0x04 */
    float y_width; /* 0x08 */
    float y_speed; /* 0x0C */
    float z_width; /* 0x10 */
    float z_speed; /* 0x14 */
    float time;    /* 0x18 */
    Vec ang;       /* 0x20: how far it is turned now */
};

/* Swings. */
class cEsp48 : public cEsp {
public:
    ESP48_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp48_Create();

#endif
