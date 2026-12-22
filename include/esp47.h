#ifndef ESP47_H
#define ESP47_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

/* A sprite in screen coordinates that comes back on the other side. */
class cEsp47 : public cEsp {
public:
    u8 work[0x10]; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp47_Create();
void Esp47_Trans(cEsp*);

#endif
