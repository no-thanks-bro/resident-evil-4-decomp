#ifndef ESP02_H
#define ESP02_H

#include "types.h"
#include "vec.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

struct ESP02_WORK {
    Mtx mat; /* 0x00: of the parent when it left it */
    Vec pos; /* 0x40 */
};

/* A flat sprite with a direction of its own. */
class cEsp02 : public cEsp {
public:
    ESP02_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp02_Create();
void Esp02_Trans(cEsp*);

#endif
