#ifndef ESP43_H
#define ESP43_H

#include "types.h"
#include "esp_array.h"

struct cEspSeqTbl;

class cEsp43 : public cEsp {
public:
    u8 field_0x150[0x10]; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp43_Create();

#endif
