#ifndef PS2_DEALTIM2_H
#define PS2_DEALTIM2_H

#include "types.h"

class OTW;

struct TEXHeader {
};

struct TEXPalette {
};

struct bioGsDispEnv {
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
    void BuildTex(TEXHeader*&, OTW*, u64&, bool&);
    int BuildTex(TEXHeader*&, OTW*, u8);
    int DivBuild(TEXHeader*&, OTW*, u8, u32);
    void Assign(TEXPalette*);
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

#endif
