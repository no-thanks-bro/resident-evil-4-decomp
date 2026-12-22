#ifndef ESP18_H
#define ESP18_H

#include "types.h"
#include "vec.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

struct ESP18_WORK {
    Vec base;           /* 0x00: where it was set */
    float field_0x10;   /* 0x10 */
};

/* Air that shimmers, drawn from the picture behind it. */
class cEsp18 : public cEsp {
public:
    ESP18_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp18_Create();
void Esp18_Trans(cEsp*);

#endif
