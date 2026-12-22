#ifndef ESP07_H
#define ESP07_H

#include "types.h"
#include "vec.h"
#include "esp_array.h"

struct cEspSeqTbl;

struct ESP07_WORK {
    Vec rate;       /* 0x00: x = along the ground, y = upwards: what is left of the speed */
    u8 eff_no;      /* 0x10: the effect where it hits the ground */
    u8 est_no;      /* 0x11 */
    u8 wall_eff_no; /* 0x12: the effect where it hits a wall */
    u8 wall_est_no; /* 0x13 */
    u32 type;       /* 0x14: 0 = the floor under its start, 1 = the floor under it, 2 = walls too */
    u32 end;        /* 0x18: 1 = effect and gone, 2 = effect, 3 = gone */
    u32 flag;       /* 0x1C: 1 = lies still, 2 = floor is known */
    float floor;    /* 0x20 */
    u8 se;          /* 0x24: 3 = heard from everywhere */
};

/* Falls and jumps up from the ground, like a cartridge case. */
class cEsp07 : public cEsp {
public:
    ESP07_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp07_Create();

#endif
