#ifndef FILTER_H
#define FILTER_H

#include "types.h"
#include "vector.h"

class OTW;

/* A full screen effect: Trans() enters it into the order table, Draw() makes its packets. */
class FILTER {
public:
    /* The buffers: four of a quarter of the screen, and the screen itself */
    enum BUFFTYPE { BUFF_0, BUFF_1, BUFF_2, BUFF_3, BUFF_SCREEN };

    /* Where the buffers lie in the memory of the graphics synthesizer */
    class FILENV {
    public:
        u32 fbp[4]; /* 0x00: address as a frame buffer */
        u32 tbp[4]; /* 0x10: address as a texture; 1 to 2 is also the place for the textures of TexRenderMng */
        u16 y;      /* 0x20: the part of the screen that is drawn to */
        u16 h;      /* 0x22 */
        u16 fbw;    /* 0x24: width in units of 64 pixels */
        u32 width;  /* 0x28 */
        u32 height; /* 0x2C */
        u32 tw;     /* 0x30: size as a texture, power of 2 */
        u32 th;     /* 0x34 */

        FILENV() : fbw(4), width(256), height(224), tw(8), th(8) {}
        void Setting();
    };

    void* field_0x00;                /* 0x00 */
    void* field_0x04;                /* 0x04 */
    long field_0x08;                 /* 0x08 ? */
    u8 field_0x10;                   /* 0x10 */
    u8 field_0x11[0xf];              /* 0x11 */
    u8 work[0x80] __attribute__((aligned(16))); /* 0x20: of the single filter */
    /* 0xA0: virtual table */

    virtual ~FILTER() {}
    virtual void Trans() = 0;
    virtual void Init() = 0;
    virtual void Draw() = 0;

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
    static void convert_clut_csm(u32*, u32*);
    void gif_str(OTW*, u8, u64);
    void gif_end(OTW*);
    void dma_str(OTW*);
    void dma_end(OTW*);
    void end_fil(OTW*);
    static void ClearStcl(u8, u8, u8, u8, BUFFTYPE);

    static FILENV mEnv;
    static int use_blur;
    static int create_depth_map;
    // static variable: depth_clut
};

class ADJUSTSCREEN : public FILTER {
public:
    virtual ~ADJUSTSCREEN() {}
    virtual void Trans();
    virtual void Init() {}
    virtual void Draw();

    static void Render(void*);
};

/* Their places in the list */
enum FILTER_NO {
    FILTER_NO_00,
    FILTER_NO_03,
    FILTER_NO_01,
    FILTER_NO_0C,
    FILTER_NO_09,
    FILTER_NO_06,
    FILTER_NO_ADJUST,
    FILTER_NO_07,
    FILTER_NO_0A,
    FILTER_NO_0D
};

/* The list of all filters. */
class FILTER_LIST {
public:
    _STL::vector<FILTER*, cAllocator<FILTER*> >* list;

    FILTER_LIST() : list(NULL) {}
    FILTER* get(u32 no)
    {
        if (no >= list->size()) {
            return NULL;
        }
        return list->at(no);
    }
};

extern FILTER_LIST g_filter;

extern int filter_test;

int FilterInit();
int FilterRoomInit();
void FilterTrans();

#endif
