#ifndef ESP41_H
#define ESP41_H

#include "types.h"
#include "esp_array.h"
#include "vec.h"

struct cEspSeqTbl;

struct ESP41_WORK {
    float range; /* 0x00 */
    float power; /* 0x04 */
    Vec offset;  /* 0x10: from the player */
    u8 type;     /* 0x20: only 0 is used */
};

/* Is pushed away by the player. */
class cEsp41 : public cEsp {
public:
    ESP41_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp41_Create();

#endif
