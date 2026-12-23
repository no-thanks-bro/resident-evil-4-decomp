#ifndef ESP0F_H
#define ESP0F_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

struct ESP0F_WORK {
};

/* An effect that does nothing. */
class cEsp0f : public cEsp {
public:
    ESP0F_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp0f_Create();
void Esp0f_Trans(cEsp*);

#endif
