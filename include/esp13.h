#ifndef ESP13_H
#define ESP13_H

#include "types.h"
#include "esp_array.h"

struct cEspSeqTbl;

struct ESP13_WORK {
};

/* An effect that does nothing. */
class cEsp13 : public cEsp {
public:
    ESP13_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp13_Create();

#endif
