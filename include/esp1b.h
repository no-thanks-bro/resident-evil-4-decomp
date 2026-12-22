#ifndef ESP1B_H
#define ESP1B_H

#include "types.h"
#include "esp_array.h"
#include "vec.h"

struct cEspSeqTbl;

struct ESP1B_WORK {
    int num;    /* 0x00: 2 to 64 */
    Vec vec[3]; /* 0x10 */
};

class cEsp1b : public cEsp {
public:
    ESP1B_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp1b_Create();

#endif
