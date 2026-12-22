#ifndef ESP4A_H
#define ESP4A_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

struct ESP4A_WORK {
    u8 type;     /* 0x00: which quake */
    float range; /* 0x04: 0 = everywhere */
};

/* Shakes the camera. */
class cEsp4a : public cEsp {
public:
    ESP4A_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp4a_Create();
void Esp4a_Trans(cEsp*);

#endif
