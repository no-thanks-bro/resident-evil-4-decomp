#ifndef ESP46_H
#define ESP46_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

struct ESP46_WORK {
    int type;      /* 0x00 */
    u8 priority;   /* 0x04 */
    u8 filter_flag; /* 0x05 */
};

/* The glare filter. */
class cEsp46 : public cEsp {
public:
    ESP46_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp46_Create();
void Esp46_Trans(cEsp*);

#endif
