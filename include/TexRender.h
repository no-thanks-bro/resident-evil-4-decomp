#ifndef TEXRENDER_H
#define TEXRENDER_H

#include "types.h"
#include "libgraph.h"
#include "vec.h"

enum RTX_REPTYPE { RTX_REPTYPE_0, RTX_REPTYPE_1, RTX_REPTYPE_2 };

/* A texture that the game draws itself, every frame before the picture. */
class TexRenderMng {
public:
    u32 tbp;            /* 0x00: its place in video memory, as the registers want it */
    u32 addr;           /* 0x04: the same in words, 0 = none */
    union {
        u64 tex0;       /* 0x08: for the register TEX0 */
        sceGsTex0 tex0_bits;
    };
    int used;           /* 0x10 */
    u8 field_0x14[0x40];
    int field_0x54;     /* 0x54 */
    u8 no;              /* 0x58: as the number of a texture, TEXBLEND_TEX::render_no */
    u8 field_0x59;      /* 0x59 */
    u16 est_flag;       /* 0x5A: the bit of this texture for EstSet() */
    int width;          /* 0x5C */
    int height;         /* 0x60 */
    RTX_REPTYPE type;   /* 0x64 */

    TexRenderMng();
    ~TexRenderMng() {}

    void Init();
    void Assign();
};

extern TexRenderMng g_RndMgr[8];

void PreTexRender();
TexRenderMng* GetTexRenderMgrAddr(u32);
void TexRenderMgrInit();
void TexRenderMgrRoomInit();
int GetTexRenderMgr(TexRenderMng**);
void TexRenderInit(TexRenderMng**, u32, RTX_REPTYPE);

#endif
