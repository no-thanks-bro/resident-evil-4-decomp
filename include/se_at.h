#ifndef SE_AT_H
#define SE_AT_H

#include "types.h"
#include "vec.h"

/* A place in a room that makes a sound by itself. */
struct SE_AT {
    Vec pos;
    u8 flag;      /* 0x10: 1 = on */
    u8 id;        /* 0x11 */
    u16 attr;     /* 0x12: 1 = without a position */
    u16 bank;     /* 0x14 */
    u16 field_0x16;
    u16 se;       /* 0x18 */
    u16 field_0x1a;
    u16 interval; /* 0x1C: frames from one sound to the next, 0 = random */
    u16 delay;    /* 0x1E: frames before the first one */
    u16 timer;    /* 0x20 */
    s16 count;    /* 0x22: how often, 0 = always, -1 = it is over */
    u16 rnd_min;  /* 0x24 */
    u16 rnd_num;  /* 0x26 */
    u8 field_0x28[8];
};

/* The file "ESE" of a room */
struct SE_AT_FILE {
    char id[4];
    u16 version;      /* 0x4 */
    u16 num;          /* 0x6 */
    u8 field_0x08[8];
    SE_AT item[1];    /* 0x10 */
};

void SeAtInit();
void SeAtCheck();
int SeAtSetOnOff(u32 id, u8 on);
SE_AT* GetSeAtPtr(u32 id);
int SeAtSndCall(u32 id);

#endif
