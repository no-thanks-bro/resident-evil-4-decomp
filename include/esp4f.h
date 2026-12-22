#ifndef ESP4F_H
#define ESP4F_H

#include "types.h"
#include "esp_array.h"

struct cEspSeqTbl;

class cEsp4f : public cEsp {
public:
    u8 field_0x150;                  /* 0x150 */
    u8 field_0x151[0xf];             /* 0x151 */
    /* size 0x160 or more */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp4f_Create();

#endif
