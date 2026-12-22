#ifndef ESP05_H
#define ESP05_H

#include "types.h"
#include "esp_array.h"

struct cEspSeqTbl;

struct ESP05_WORK {
    float width; /* 0x00 */
    float speed; /* 0x04 */
    float phase; /* 0x08 */
};

/* Floats, like dust. */
class cEsp05 : public cEsp {
public:
    ESP05_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp05_Create();

#endif
