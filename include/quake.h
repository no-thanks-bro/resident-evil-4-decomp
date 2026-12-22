#ifndef QUAKE_H
#define QUAKE_H

#include "types.h"

/* The directions of a quake, seen from the camera */
enum { QUAKE_X = 1, QUAKE_Y = 2, QUAKE_Z = 4 };

struct QUAKE_WORK {
    u8 flag;     /* 0x0: 1 = in use */
    u8 id;       /* 0x1 */
    u16 delay;   /* 0x2 */
    s16 time;    /* 0x4 */
    float power; /* 0x8 */
    u8 axis;     /* 0xC */

    void clear()
    {
        flag = 0;
        id = 0;
        delay = 0;
        time = 0;
        power = 0.0f;
    }
};

/* All quakes that run, and what they give together */
struct QUAKE {
    int active;
    float power;         /* 0x004: the strongest one */
    QUAKE_WORK work[16]; /* 0x008 */
    u8 rnd_no;           /* 0x108 */
    u32 axis;            /* 0x10C */
};

extern QUAKE Quake;

void QuakeMove();
void QuakeInit();
void QuakeExec(u32 id, u32 delay, int time, float power, u32 axis);
void QuakeKill(u32 id);

#endif
