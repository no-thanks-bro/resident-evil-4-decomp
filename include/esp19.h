#ifndef ESP19_H
#define ESP19_H

#include "types.h"
#include "vec.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

struct ESP19_WORK {
    Vec end;     /* 0x00: where the line ends */
    float range; /* 0x10: its greatest length */
};

/* A line to a point, like the one of a laser sight. */
class cEsp19 : public cEsp {
public:
    ESP19_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp19_Create();
void Esp19_Trans(cEsp*);

#endif
