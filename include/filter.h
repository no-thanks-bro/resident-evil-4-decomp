#ifndef FILTER_H
#define FILTER_H

#include "types.h"

class FILTER;
class OTW;

struct FILTER_ENV {
    u8 field_0x00[0x14];
    u32 render_top;      /* 0x14: video memory for the textures of TexRenderMng */
    u32 render_end;      /* 0x18 */
    /* at least this long */
};

class FILTER {
public:
    void* field_0x00;                /* 0x00 */
    void* field_0x04;                /* 0x04 */
    long field_0x08;                 /* 0x08 ? */
    u8 field_0x10;                   /* 0x10 */
    u8 field_0x11[0xf];              /* 0x11 */
    u8 field_0x20[0x20];             /* 0x20 ? */
    s32 field_0x40;                  /* 0x40 ? */
    float field_0x44;                /* 0x44 */
    float field_0x48;                /* 0x48 */
    float field_0x4c;                /* 0x4C */
    float field_0x50;                /* 0x50 */
    s32 field_0x54;                  /* 0x54 ? */
    u8 field_0x58;                   /* 0x58 ? */
    u8 field_0x59[0x47];             /* 0x59 */
    /* 0xA0: virtual table */
    /* size 0xA8 */

    enum BUFFTYPE { BUFFTYPE_0 };
    class FILENV {
    public:
        void Setting();
    };

    virtual ~FILTER();    // inline

    void draw_scrn(OTW*, int, int, BUFFTYPE, BUFFTYPE, u32, u32);
    void draw_scrn(OTW*, float, float, float, float, BUFFTYPE);
    void filer_setting(OTW*);
    void scan_frame(OTW*, BUFFTYPE, BUFFTYPE, u32, u16, u32);
    void copy_frame(OTW*, u32, u32, BUFFTYPE);
    void copy_screen(OTW*, BUFFTYPE, u32, u32, BUFFTYPE, u32, u32, u32);
    void paint_over(OTW*, u32, u8, u8, u8, u8, BUFFTYPE, u32, u32);
    void ga_convert(OTW*);
    void depth_map();
    void trans_clut(OTW*, u32, u32*);
    void convert_clut_csm(u32*, u32*);
    void gif_str(OTW*, u8, u64);
    void gif_end(OTW*);
    void dma_str(OTW*);
    void dma_end(OTW*);
    void end_fil(OTW*);
    void ClearStcl(u8, u8, u8, u8, BUFFTYPE);

    static FILTER_ENV mEnv;
    // static variable: use_blur
    // static variable: create_depth_map
    // static variable: depth_clut
};

class ADJUSTSCREEN : public FILTER {
public:
    virtual void Trans();
    virtual void Init() {}
    virtual void Draw();

    void Render(void*);
};

int FilterInit();
int FilterRoomInit();
void FilterTrans();

#endif
