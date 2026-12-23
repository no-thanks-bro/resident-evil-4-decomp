#ifndef ESP4E_H
#define ESP4E_H

#include "types.h"
#include "vec.h"
#include "gx.h"
#include "esp_array.h"

struct TEXHeader;
class Cloth;
class cEsp;
struct cEspSeqTbl;

struct ESP4E_WORK {
    Cloth* cloth;      /* 0x00 */
    TEXHeader* tex;    /* 0x04 */
    _GXTlutObj tlut;   /* 0x08 */
    float ang_y;       /* 0x14: of the wave, down */
    float ang_x;       /* 0x18: and across */
    s8 speed_y;        /* 0x1C */
    s8 speed_x;        /* 0x1D */
    s8 wave_y;         /* 0x1E: height of the wave */
    s8 wave_x;         /* 0x1F */
    float num_y;       /* 0x20: angle from the first to the last point */
    float num_x;       /* 0x24 */
    float push;        /* 0x28 */
    float gust_ang;    /* 0x2C */
    float gust_speed;  /* 0x30 */
    float gust;        /* 0x34 */
    float wave_rand;   /* 0x38 */
};

/* A flag or a curtain that moves in the wind. */
class cEsp4e : public cEsp {
public:
    ESP4E_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
    virtual void Destruct();
};

cEsp* Esp4e_Create();
void Esp4e_Trans(cEsp*);

#endif
