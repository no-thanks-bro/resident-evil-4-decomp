#ifndef ESP4F_H
#define ESP4F_H

#include "types.h"
#include "esp_array.h"

struct cEspSeqTbl;

struct ESP4F_WORK {
    u8 area_no; /* 0x00: seen only outside of this area */
};

/* Disappears in an area of the room. */
class cEsp4f : public cEsp {
public:
    ESP4F_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp4f_Create();

#endif
