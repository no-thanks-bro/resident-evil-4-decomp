#ifndef ESP0C_H
#define ESP0C_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

struct ESP0C_WORK {
    u8 eff_no;       /* 0x00 */
    u8 est_no;       /* 0x01 */
    u8 water_eff_no; /* 0x02 */
    u8 water_est_no; /* 0x03 */
    int in_water;    /* 0x04 */
};

/* Starts another effect on the ground, or on the water. */
class cEsp0c : public cEsp {
public:
    ESP0C_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp0c_Create();
void Esp0c_Trans(cEsp*);

#endif
