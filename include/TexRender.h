#ifndef TEXRENDER_H
#define TEXRENDER_H

#include "types.h"
#include "vec.h"

class TexRenderMng;

enum RTX_REPTYPE { RTX_REPTYPE_0 };

class TexRenderMng {
public:
    s32 field_0x00;                  /* 0x00 */
    s32 field_0x04;                  /* 0x04 ? */
    void* field_0x08;                /* 0x08 */
    u8 field_0x0c[0x4];              /* 0x0C */
    s32 field_0x10;                  /* 0x10 */
    s32 field_0x14;                  /* 0x14 ? */
    u8 field_0x18[0x12];             /* 0x18 */
    u8 field_0x2a;                   /* 0x2A */
    u8 field_0x2b[0x29];             /* 0x2B */
    s32 field_0x54;                  /* 0x54 ? */
    u8 field_0x58;                   /* 0x58 */
    u8 field_0x59;                   /* 0x59 ? */
    u16 field_0x5a;                  /* 0x5A */
    s32 field_0x5c;                  /* 0x5C ? */
    s32 field_0x60;                  /* 0x60 ? */
    s32 field_0x64;                  /* 0x64 ? */
    u8 field_0x68[0x58];             /* 0x68 */
    Vec field_0xc0;                  /* 0xC0 */
    float field_0xd0;                /* 0xD0 ? */
    float field_0xd4;                /* 0xD4 */
    u8 field_0xd8[0x38];             /* 0xD8 */
    void* field_0x110;               /* 0x110 */
    u8 field_0x114[0x4];             /* 0x114 */
    u8 field_0x118;                  /* 0x118 ? */
    u8 field_0x119;                  /* 0x119 ? */
    u8 field_0x11a;                  /* 0x11A ? */
    u8 field_0x11b;                  /* 0x11B ? */
    u8 field_0x11c[0x3b];            /* 0x11C */
    u8 field_0x157;                  /* 0x157 ? */
    u8 field_0x158[0x2e2];           /* 0x158 */
    u8 field_0x43a;                  /* 0x43A */
    u8 field_0x43b[0x5d];            /* 0x43B */
    float field_0x498;               /* 0x498 ? */
    u8 field_0x49c[0x10];            /* 0x49C */
    s32 field_0x4ac;                 /* 0x4AC */
    u16 field_0x4b0;                 /* 0x4B0 */
    /* size 0x4C0 or more */

    TexRenderMng();

    void Init();
    void Assign();
};

void PreTexRender();
TexRenderMng* GetTexRenderMgrAddr(u32);
void TexRenderMgrInit();
void TexRenderMgrRoomInit();
int GetTexRenderMgr(TexRenderMng**);
void TexRenderInit(TexRenderMng**, u32, RTX_REPTYPE);

#endif
