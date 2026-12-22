#ifndef ESP4B_H
#define ESP4B_H

#include "types.h"
#include "esp_array.h"

struct cEspSeqTbl;

/* Begins with a given picture, or with any. */
class cEsp4b : public cEsp {
public:
    u8 work[0x10]; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp4b_Create();

#endif
