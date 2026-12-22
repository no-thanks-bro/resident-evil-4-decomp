#ifndef ESP0A_H
#define ESP0A_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

struct ESP0A_WORK {
    u8 type;  /* 0x00: 0 = the way it will go as a row of sprites, 1 = a ray, weaker when seen from the front */
    u8 alpha; /* 0x01 */
};

/* A light with a trace. */
class cEsp0a : public cEsp {
public:
    ESP0A_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp0a_Create();
void Esp0a_Trans(cEsp*);

#endif
