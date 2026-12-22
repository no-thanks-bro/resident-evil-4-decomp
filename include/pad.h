#ifndef PAD_H
#define PAD_H

#include "types.h"

enum {
    VIB_RANDOM = 0x8000 /* the strength changes all the time */
};

/* A stretch of a vibration */
struct VIB_DATA {
    u16 type;  /* 0x00 */
    u16 wait;  /* 0x02 */
    u16 time;  /* 0x04 */
    u8 start;  /* 0x06: the strength at the start and at the end */
    u8 end;    /* 0x07 */
};

struct VIB_INFO {
    u32 num;          /* 0x00 */
    VIB_DATA data[1]; /* 0x04 */
};

/* A vibration that runs. */
struct VIB_WORK {
    u16 type;  /* 0x00 */
    u16 wait;  /* 0x02: how long until it begins */
    u16 time;  /* 0x04: how long it still lasts */
    int power; /* 0x08 */
    int add;   /* 0x0C: to the strength in each frame */
};

/* A controller */
struct JOY {
    s8 stick_x;        /* 0x00 */
    s8 stick_y;        /* 0x01 */
    s8 substick_x;     /* 0x02 */
    s8 substick_y;     /* 0x03 */
    u8 trigger_l;      /* 0x04 */
    u8 trigger_r;      /* 0x05 */
    u8 analog_a;       /* 0x06 */
    u8 analog_b;       /* 0x07 */
    s8 err;            /* 0x08 */
    u32 old;           /* 0x0C: held down in the frame before */
    u32 on;            /* 0x10: held down */
    u32 trg;           /* 0x14: pressed in this frame */
    u32 rel;           /* 0x18: let go in this frame */
    u32 rep;           /* 0x1C: pressed, and again and again while held down */
    u32 rep2;          /* 0x20: the same, faster */
    s8 rep_time[32];   /* 0x24: how long until the next time */
    s8 rep2_time[32];  /* 0x44 */
    u8 motor;          /* 0x64 */
    VIB_WORK vib[32];  /* 0x68 */
};

/* The keys of the game, one bit each; Key_type_tbl says which buttons they are. */
struct KEY_WORK {
    s8 stick_x;        /* 0x00 */
    s8 stick_y;        /* 0x01 */
    s8 substick_x;     /* 0x02 */
    s8 substick_y;     /* 0x03 */
    u8 trigger_l;      /* 0x04 */
    u8 trigger_r;      /* 0x05 */
    u8 analog_a;       /* 0x06 */
    u8 analog_b;       /* 0x07 */
    u64 old;           /* 0x08: held down in the frame before */
    u64 on;            /* 0x10: held down */
    u64 trg;           /* 0x18: pressed in this frame */
    u64 rel;           /* 0x20: let go in this frame */
    u64 rep;           /* 0x28: pressed, and again and again while held down */
    u64 rep2;          /* 0x30: the same, faster */
    s8 rep_time[64];   /* 0x38: how long until the next time */
    s8 rep2_time[64];  /* 0x78 */
};

extern u32 Key_type_tbl[2][64];
extern JOY Joy[4];
extern KEY_WORK Key;

void PadInit();
void PadRead();
void KeyStop(u64);
void KeyClear(u64);
void VibControl();
void VibSet(u32, u32, u32, u32);
void VibSetDataCore(VIB_INFO*, u32);
void VibSetData(u32, u32, u32);
void VibSetClear();
void VibSetClearType(u32);

#endif
