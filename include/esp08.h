#ifndef ESP08_H
#define ESP08_H

#include "types.h"
#include "esp_array.h"

struct _GXColor;
class cEsp;
struct cEspSeqTbl;
struct tagVec;

struct ESP08_WORK {
    float rep_x;       /* 0x00: how often the picture is repeated */
    float rep_y;       /* 0x04 */
    float speed_x;     /* 0x08: the picture moves over the square */
    float speed_y;     /* 0x0C */
    float scroll_x;    /* 0x10: 0 to 1 */
    float scroll_y;    /* 0x14 */
    u8 type;           /* 0x18: 0 or 1 */
    float a;           /* 0x1C: opacity at the start */
    u8 stop_time;      /* 0x20: frames until it is gone while the game is stopped */
    u8 stop_count;     /* 0x21 */
};

/* A square whose picture is repeated and moves. */
class cEsp08 : public cEsp {
public:
    ESP08_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp08_Create();
void Esp08_Trans(cEsp*);
void Esp08_ShimmerTransPoly(cEsp*, tagVec*, tagVec*, _GXColor, float, int&);

#endif
