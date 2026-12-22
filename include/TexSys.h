#ifndef TEXSYS_H
#define TEXSYS_H

#include "types.h"

struct TEXHeader;

enum TEX_OWNER { TEX_OWNER_0 };

/* Head of the pictures of an animation. */
struct cAnm {
    u8 field_0x00[8]; /* 0x00 */
    u16 num;          /* 0x08: pictures */
    u8 field_0x0a;    /* 0x0A */
    u8 loop;          /* 0x0B: 0 = ends, 1 = from the start again, 2 = stays at the last one */
};

class cTexSys {
public:
    s32 field_0x00;                  /* 0x00 */
    u16 field_0x04;                  /* 0x04 */
    u8 field_0x06[0x2];              /* 0x06 */
    s32 field_0x08;                  /* 0x08 ? */
    s32 field_0x0c;                  /* 0x0C */
    s32 field_0x10;                  /* 0x10 */
    u8 field_0x14[0x5c];             /* 0x14 */
    u8 field_0x70[254][0x60];        /* 0x70 ?: int first in each */
    u8 field_0x5fb0[0x50];           /* 0x5FB0 */
    s32 field_0x6000;                /* 0x6000 */
    s32 field_0x6004;                /* 0x6004 */
    char* field_0x6008;              /* 0x6008 ? */
    u16 field_0x600c;                /* 0x600C ? */
    u16 field_0x600e;                /* 0x600E */
    /* size 0x6010 or more */

    void Init(char*, u32);
    void Clear();
    int GetTexObjFlag(u32);
    void set_tex_obj_flag(u32, bool);
    int create(u32);
    int TexRegist(u32, u32, u8, TEX_OWNER, bool, bool);
    int GetTexObj(u8, u8, TEXHeader***);
    int GetAnmAddr(u8, cAnm**);
    int GetTexWk(u8, bool);
    int TexRelease(TEX_OWNER);
};

#endif
