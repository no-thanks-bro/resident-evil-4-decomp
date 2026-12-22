#ifndef PS2SOFDEC_H
#define PS2SOFDEC_H

#include "types.h"

class cSofdec {
public:
    s32 field_0x00;                  /* 0x00 */
    u8 field_0x04[0x4];              /* 0x04 */
    void* field_0x08;                /* 0x08 */
    u8 field_0x0c[0x20];             /* 0x0C */
    s32 field_0x2c;                  /* 0x2C ? */
    s32 field_0x30;                  /* 0x30 ? */
    s32 field_0x34;                  /* 0x34 ? */
    s32 field_0x38;                  /* 0x38 ? */
    s32 field_0x3c;                  /* 0x3C ? */
    s32 field_0x40;                  /* 0x40 ? */
    s32 field_0x44;                  /* 0x44 ? */
    s32 field_0x48;                  /* 0x48 ? */
    s32 field_0x4c;                  /* 0x4C ? */
    u8 field_0x50[0xc];              /* 0x50 */
    s32 field_0x5c;                  /* 0x5C ? */
    long field_0x60;                 /* 0x60 ? */
    long field_0x68;                 /* 0x68 ? */
    long field_0x70;                 /* 0x70 ? */
    long field_0x78;                 /* 0x78 ? */
    s32 field_0x80;                  /* 0x80 ? */
    u8 field_0x84[0x4];              /* 0x84 */
    long field_0x88;                 /* 0x88 ? */
    long field_0x90;                 /* 0x90 ? */
    u8 field_0x98[2][0x20];          /* 0x98 ?: long first in each */
    u8 field_0xd8[0x10];             /* 0xD8 */
    s32 field_0xe8;                  /* 0xE8 ? */
    s32 field_0xec;                  /* 0xEC ? */
    s32 field_0xf0;                  /* 0xF0 ? */
    char field_0xf4;                 /* 0xF4 */
    u8 field_0xf5[0x3f];             /* 0xF5 */
    u16 field_0x134;                 /* 0x134 */
    u8 field_0x136[0x12a];           /* 0x136 */
    s16 field_0x260;                 /* 0x260 */
    s16 field_0x262;                 /* 0x262 */
    s32 field_0x264;                 /* 0x264 ? */
    s32 field_0x268;                 /* 0x268 */
    s32 field_0x26c;                 /* 0x26C */
    s32 field_0x270;                 /* 0x270 */
    u8 field_0x274;                  /* 0x274 */
    s8 field_0x275;                  /* 0x275 */
    u16 field_0x276;                 /* 0x276 ? */
    u16 field_0x278;                 /* 0x278 ? */
    u8 field_0x27a[0x2];             /* 0x27A */
    s32 field_0x27c;                 /* 0x27C */
    u8 field_0x280[0x4];             /* 0x280 */
    char field_0x284;                /* 0x284 */
    u8 field_0x285[0x1f];            /* 0x285 */
    u16 field_0x2a4;                 /* 0x2A4 */
    u8 field_0x2a6[0x2];             /* 0x2A6 */
    /* size 0x2A8 or more */

    void initApp();
    int startApp();
    void initSync();
    int appMain();
    void finishMovie();
    int initWork();
    void Initialize(const char*, u32);
    void initSub(u16, u32);
    int initSubSub(u32);
    int Move();
    void ThreadMove(cSofdec*);
    void PlayPause(bool);
    void PlayCancel();
    void ResetPlayCancel();
    void DispReset();
    int GetFno();
};

void SofdecInit();

#endif
