#ifndef ESP4C_H
#define ESP4C_H

#include "types.h"
#include "esp_array.h"
#include "espgen45.h"

class cEsp;
struct cEspSeqTbl;

/* The surface of the water (espgen45) with other colors and sizes. */
class cEsp4c : public cEsp {
public:
    tagESP4C_WK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
    virtual void Destruct();
};

cEsp* Esp4c_Create();
void Esp4c_Trans(cEsp*);

#endif
