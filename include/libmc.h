/* The memory card (Sony's libmc). */
#ifndef LIBMC_H
#define LIBMC_H

#include "types.h"

/* The file icon.sys: how the console shows a folder */
struct sceMcIconSys {
    char Head[4];
    u16 Reserv1;
    u16 OffsLF;            /* 0x6, where the second line of the title begins */
    u32 Reserv2;
    u32 TransRate;         /* 0xC */
    int BgColor[4][4];     /* 0x10 */
    float LightDir[3][4];  /* 0x50 */
    float LightColor[3][4]; /* 0x80 */
    float Ambient[4];      /* 0xB0 */
    char TitleName[68];    /* 0xC0 */
    char FnameView[64];    /* 0x104 */
    char FnameCopy[64];    /* 0x144 */
    char FnameDel[64];     /* 0x184 */
    u8 Reserve3[512];
};

#endif
