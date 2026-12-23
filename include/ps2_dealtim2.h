#ifndef PS2_DEALTIM2_H
#define PS2_DEALTIM2_H

#include "types.h"
#include "gx.h"
#include "libgraph.h"
#include "vec.h"

struct TEXHeader;
class OTW;

struct TEXHeader {
    u16 width;                       /* 0x00 */
    u16 height;                      /* 0x02 */
    u16 field_0x04;                  /* 0x04 ? */
    u16 flag;                        /* 0x06: 1 = with alpha, 2 = goes to the video memory as 32 bit */
    u16 vram_size;                   /* 0x08: in blocks */
    u16 mip_num;                     /* 0x0A */
    u16 qwc;                         /* 0x0C: of the picture */
    u8 field_0x0e[0x2];              /* 0x0E */
    TEXHeader* mip[2];               /* 0x10: the same picture, smaller */
    union {
        u64 miptbp1;                 /* 0x18: for the register MIPTBP1 */
        sceGsMiptbp1 miptbp1_bits;
    };
    s32 image;                       /* 0x20: first an offset, then the address */
    void* clut;                      /* 0x24: the same, NULL = none */
    union {
        u64 tex0;                    /* 0x28: for the register TEX0 */
        sceGsTex0 tex0_bits;
    };
    /* size 0x30 */
};

/* A texture file: its pictures */
struct TEXPalette {
    u8 field_0x00[4];
    u32 num;                         /* 0x04 */
    TEXHeader* header;               /* 0x08 */
    u32 flag;                        /* 0x0C: 0x08000000 = the offsets are addresses now */
};

/* A register of the graphics synthesizer in memory: two words, written as one number */
struct GsRegister {
    u32 lo;
    u32 hi;
};

#define GS_VALUE(reg) (*(u64*)&(reg))

/* What the picture on the television is read from (as sceGsDispEnv, with the two read circuits) */
struct bioGsDispEnv {
    GsRegister pmode;
    GsRegister smode2;               /* 0x08 */
    GsRegister dispfb2;              /* 0x10 */
    GsRegister display2;             /* 0x18 */
    GsRegister dispfb1;              /* 0x20 */
    GsRegister display1;             /* 0x28 */
    GsRegister bgcolor;              /* 0x30 */
};

enum DISP_MODE {
    DISP_MODE_INTERLACE,
    DISP_MODE_NO_COPY, /* the frame is shown as it is */
    DISP_MODE_PROGRESSIVE
};

class PS2SET {
public:
    PS2SET();

    void watch_dog();
    void set_disp_env();
    void reflect_disp_env();
    void put_disp_env(bioGsDispEnv*);
    void put_disp_env_no(int no) { put_disp_env(&disp[no]); }
    void start_vif1_dma();
    void otw_copy_buffer(short);
    void otw_draw_env();
    void put_draw_env();
    void dma_request();
    void clip_matrix(float, float);

    Mtx clip;           /* 0x000: from the camera to the volume that is cut */
    Mtx view_clip;      /* 0x040: the same from the world */
    Mtx field_0x080;    /* 0x080 */
    Mtx screen;         /* 0x0C0: from the volume to the screen */
    f32 width;          /* 0x100 */
    f32 height;         /* 0x104 */
    f32 field_0x108;    /* 0x108 */
    f32 field_0x10c;    /* 0x10C */
    f32 scr_dist;       /* 0x110: from the eye to the screen, in its pixels */
    u64 xyoffset;       /* 0x118: where the screen lies in the drawing area */
    bioGsDispEnv disp[2]; /* 0x120: the two frames */
    int mode;           /* 0x190: DISP_MODE */
    int wide;           /* 0x194 */
    s16 psm;            /* 0x198: of the frame that is shown */
    s16 disp_w;         /* 0x19A */
    s16 disp_h;         /* 0x19C */
    s16 fbw;            /* 0x19E */
    _GXColor bg;        /* 0x1A0 */
    u8 field_0x1a4[0xC]; /* 0x1A4 */
};

/* A texture that lies in the memory of the graphics synthesizer */
struct TEXHost {
    TEXHeader* tex;
    u64 tex0;                        /* 0x08 */
    u64 miptbp1;                     /* 0x10 */
};

class PS2TEX {
public:
    TEXHeader* field_0x00;           /* 0x00 */
    s32 field_0x04;                  /* 0x04 ? */
    PS2TEX* field_0x08;              /* 0x08 ? */
    s32 field_0x0c;                  /* 0x0C */
    PS2TEX* field_0x10;              /* 0x10 ? */
    s32 field_0x14[3];               /* 0x14 ? */
    PS2TEX* field_0x20;              /* 0x20 ? */
    PS2TEX* field_0x24;              /* 0x24 ? */
    u8 field_0x28[0x28];             /* 0x28 */
    PS2TEX* field_0x50;              /* 0x50 ? */
    s32 field_0x54;                  /* 0x54 ? */
    /* size 0x58 or more */

    static void BuildTex(TEXHeader*&, OTW*, u64&, bool&);
    static int BuildTex(TEXHeader*&, OTW*, u8);
    static int DivBuild(TEXHeader*&, OTW*, u8, u32);
    static void Assign(TEXPalette*);
    static void TEXReset();
    static void VRAMDirect(u32);
    static void BuildTexThermo(TEXHeader*&, OTW*, u64&, bool&, int);

    static u8 tex_flip;
    static u32 tex_nose[2]; /* of each frame: where its textures begin and end */
    static u32 tex_current;
    static u32 tex_tail[2];
    static u32 tex_nose_addr;
    static u32 m_num;
    static u32 lod_pow;
    static u32 lod_num;
    static u32 lod_type;
    static f32 lod_bias;
    static TEXHost host[];
};

int Conv_psm(u8);
u16 Calc_twh(u16);
int Calc_tbs(u16, u16, u16);
int Unite_size(u16);
int PSM_size(u16);
void Bg_color_setting(bool);

extern u32 VIF1_DMA_REQ; /* address of the packet that the next vertical blank sends */
extern int DISP_ID;      /* the frame that is shown */
extern int DISP_SWAP_REQ;

/* The nearest and the farthest value of the depth buffer */
extern f32 g_zmin;
extern f32 g_zmax;

#endif
