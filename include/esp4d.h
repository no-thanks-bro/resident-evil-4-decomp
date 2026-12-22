#ifndef ESP4D_H
#define ESP4D_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

struct ESP4D_WORK {
    u8 type; /* 0x00: 0 = up, 1 = down */
};

/* Waves on the water. */
class cEsp4d : public cEsp {
public:
    ESP4D_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp4d_Create();
void Esp4d_Trans(cEsp*);

#endif
