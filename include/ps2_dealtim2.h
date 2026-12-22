#ifndef PS2_DEALTIM2_H
#define PS2_DEALTIM2_H

#include "types.h"
#include "vec.h"

struct TEXHeader;
class OTW;

struct TEXHeader {
    u16 field_0x00;                  /* 0x00 */
    u16 field_0x02;                  /* 0x02 */
    u16 field_0x04;                  /* 0x04 ? */
    u16 field_0x06;                  /* 0x06 */
    u16 field_0x08;                  /* 0x08 */
    u16 field_0x0a;                  /* 0x0A */
    u16 field_0x0c;                  /* 0x0C */
    u8 field_0x0e[0x2];              /* 0x0E */
    TEXHeader* field_0x10;           /* 0x10 */
    TEXHeader* field_0x14;           /* 0x14 */
    long field_0x18;                 /* 0x18 ? */
    s32 field_0x20;                  /* 0x20 */
    void* field_0x24;                /* 0x24 ? */
    long field_0x28;                 /* 0x28 ? */
    Vec field_0x30;                  /* 0x30 ? */
    Vec field_0x40;                  /* 0x40 ? */
    Vec field_0x50;                  /* 0x50 ? */
    Vec field_0x60;                  /* 0x60 ? */
    Vec field_0x70;                  /* 0x70 ? */
    /* size 0x80 or more */
};

struct TEXPalette {
};

struct bioGsDispEnv {
    long field_0x00;                 /* 0x00 ? */
    long field_0x08;                 /* 0x08 ? */
    long field_0x10;                 /* 0x10 ? */
    long field_0x18;                 /* 0x18 ? */
    long field_0x20;                 /* 0x20 ? */
    long field_0x28;                 /* 0x28 ? */
    long field_0x30;                 /* 0x30 ? */
    /* size 0x38 or more */
};

class PS2SET {
public:
    PS2SET();

    void watch_dog();
    void set_disp_env();
    void reflect_disp_env();
    void put_disp_env(bioGsDispEnv*);
    void start_vif1_dma();
    void otw_copy_buffer(short);
    void otw_draw_env();
    void put_draw_env();
    void dma_request();
    void clip_matrix(float, float);

    u8 field_0x000[0x110];
    f32 field_0x110;
    u8 field_0x114[0x9C]; /* 0x114 */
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

    void BuildTex(TEXHeader*&, OTW*, u64&, bool&);
    int BuildTex(TEXHeader*&, OTW*, u8);
    int DivBuild(TEXHeader*&, OTW*, u8, u32);
    static void Assign(TEXPalette*);
    void TEXReset();
    void VRAMDirect(u32);
    void BuildTexThermo(TEXHeader*&, OTW*, u64&, bool&, int);

    // static variable: tex_flip
    // static variable: tex_nose
    // static variable: tex_current
    // static variable: lod_pow
    // static variable: lod_num
    // static variable: lod_type
    // static variable: lod_bias
    // static variable: m_num
    // static variable: host
    // static variable: tex_tail
    // static variable: tex_nose_addr
};

int Conv_psm(u8);
int Calc_twh(u16);
int Calc_tbs(u16, u16, u16);
int Unite_size(u16);
int PSM_size(u16);
void Bg_color_setting(bool);

/* The nearest and the farthest value of the depth buffer */
extern f32 g_zmin;
extern f32 g_zmax;

#endif
