#ifndef ESP16_H
#define ESP16_H

#include "types.h"
#include "vec.h"
#include "esp_array.h"

class cCoord;
class cEsp;
struct cEspSeqTbl;

struct ESP16_WORK {
    u32 num;          /* 0x00: points of the string */
    cEsp* pos_buf;    /* 0x04 */
    cEsp* speed_buf;  /* 0x08 */
    Vec gravity;      /* 0x10 */
    Vec shake;        /* 0x20 */
    float spring;     /* 0x30 */
    float speed_rate; /* 0x34 */
    float length;     /* 0x38: between two points */
    cCoord* end;      /* 0x3C: the part of the model that holds the other end */
};

/* A string that hangs down from a place, or between two. */
class cEsp16 : public cEsp {
public:
    ESP16_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
    virtual void Destruct();
};

cEsp* Esp16_Create();
void Esp16_Trans(cEsp*);

#endif
