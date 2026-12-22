#ifndef FILTER_H
#define FILTER_H

#include "types.h"

class FILTER;
class OTW;

class FILTER {
public:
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

    // static variable: mEnv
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
