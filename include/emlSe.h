#ifndef EMLSE_H
#define EMLSE_H

#include "types.h"

/* A sound: what to play, or which one is meant and what to change. `flag` says what is given. */
enum {
    SE_FLAG_PRIORITY = 0x1,
    SE_FLAG_GLOBAL = 0x2,
    SE_FLAG_PHYSICAL = 0x4,
    SE_FLAG_BANK = 0x8,
    SE_FLAG_NOTE = 0x10,
    SE_FLAG_ID1 = 0x20,
    SE_FLAG_ID2 = 0x40,
    SE_FLAG_GUID = 0x80,
    SE_FLAG_VOL = 0x100,
    SE_FLAG_PAN = 0x800,
    SE_FLAG_PITCH = 0x2000,
    SE_FLAG_SONG_VOL = 0x10000,
    SE_FLAG_SONG_PAN = 0x20000
};

/* The same for what a caller of mlSeChgGuid() and mlSeChgID() wants to change */
enum {
    SE_CHG_VOL = 0x20,
    SE_CHG_PAN = 0x40,
    SE_CHG_PITCH = 0x80,
    SE_CHG_SONG_VOL = 0x1000,
    SE_CHG_SONG_PAN = 0x2000
};

typedef struct SE_PARAM {
    u32 flag;       /* 0x00 */
    u8 attr;        /* 0x04 */
    u8 priority;    /* 0x05 */
    u8 bank;        /* 0x06 */
    u8 note;        /* 0x07 */
    u8 id1;         /* 0x08 */
    u8 id2;         /* 0x09 */
    s16 vol;        /* 0x0A */
    s16 pan;        /* 0x0C */
    s16 pitch;      /* 0x0E */
    s16 field_0x10; /* 0x10 */
    u8 field_0x12;  /* 0x12 */
    u8 song_vol;    /* 0x13 */
    u8 song_pan;    /* 0x14 */
    u32 field_0x18; /* 0x18 */
    u32 guid;       /* 0x1C */
} SE_PARAM;

#ifdef __cplusplus
extern "C" {
#endif
int mlSeSetLfo(SE_PARAM* se, u16 a, u16 b, u16 c, u16 d);
int mlSeStop(SE_PARAM* se);
int mlSeKeyOff(SE_PARAM* se);
int mlSeStopAll();
int mlSeStopBankAll(int bank);
int mlSeSetRealTimeParam(SE_PARAM* se);
int mlSeSetEffect(int core, int mode, s16 depth, u8 delay, u8 feedback);
int mlSeSendBd2Spu(void* bd, u32 addr, u32 size);
int mlSeKeyOn(SE_PARAM* se, u16 prog);
int mlSeSetMMIX(int core, u16 mix);
int mlSeStopGuid(u32 guid);
int mlSeChgGuid(u32 guid, SE_PARAM* param);
int mlSeChgID(u32 bank, u32 id1, u32 id2, SE_PARAM* param);
#ifdef __cplusplus
}
#endif

#endif
