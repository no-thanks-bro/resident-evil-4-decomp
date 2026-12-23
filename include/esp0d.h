#ifndef ESP0D_H
#define ESP0D_H

#include "types.h"
#include "esp_array.h"

struct cEspSeqTbl;

struct ESP0D_WORK {
};

/* An effect that does nothing. */
class cEsp0d : public cEsp {
public:
    ESP0D_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp0d_Create();

#endif
