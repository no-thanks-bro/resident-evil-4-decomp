#include "TexRender.h"
#include "filter.h"
#include "ps2_dealtim2.h"

TexRenderMng g_RndMgr[8];

/* The part of video memory that they share */
struct RENDER_MEM {
    u32 top;
    u32 end; /* 0x4 */
    u32 ptr; /* 0x8 */

    void reset() { ptr = top; }
    void init(u32 start, u32 stop)
    {
        top = start;
        end = stop;
        reset();
    }
    u32 alloc(u32& addr, u32 width, u32 height, u16 psm)
    {
        u32 size = width * height * PSM_size(psm) >> 8;

        if (ptr + size > end) {
            addr = 0;
        } else {
            addr = ptr;
            ptr += size;
        }
        return addr >> 5;
    }
};

static RENDER_MEM render_mem;
static u32 render_num; /* textures that are given away */

static int render_flag = 0;

static inline void assignUsed(TexRenderMng* p)
{
    if (p->used == 1) {
        p->Assign();
    }
}

/* Every frame: gives the textures that are in use their place. */
void PreTexRender()
{
    render_mem.reset();
    for (u32 i = 0; i < 8; i++) {
        assignUsed(&g_RndMgr[i]);
    }
}

TexRenderMng* GetTexRenderMgrAddr(u32 no)
{
    return &g_RndMgr[no];
}

void TexRenderMgrInit()
{
    render_num = 0;
    for (u32 i = 0; i < 8; i++) {
        g_RndMgr[i].Init();
    }
    render_flag = 0;
    render_mem.init(FILTER::mEnv.render_top, FILTER::mEnv.render_end);
}

void TexRenderMgrRoomInit()
{
    render_num = 0;
    for (u32 i = 0; i < 8; i++) {
        g_RndMgr[i].Init();
    }
    render_flag = 0;
    render_mem.init(FILTER::mEnv.render_top, FILTER::mEnv.render_end);
}

int GetTexRenderMgr(TexRenderMng** p)
{
    u32& num = render_num;

    if (num == 8) {
        return 0;
    }
    *p = &g_RndMgr[num];
    (*p)->Init();
    (*p)->field_0x58 = num + 0xF8;
    (*p)->field_0x5a = 8 << num;
    num++;
    (*p)->used = 1;
    return 1;
}

TexRenderMng::TexRenderMng()
{
    Init();
}

void TexRenderMng::Init()
{
    used = 0;
    field_0x54 = 0;
    field_0x58 = 0;
    field_0x59 = 0;
    field_0x5a = 0;
    type = RTX_REPTYPE_0;
    width = 128;
    height = 128;
}

void TexRenderMng::Assign()
{
    u32 w = width;
    u32 h = height;

    tbp = render_mem.alloc(addr, w, h, 0);
    if (addr) {
        int tw = Calc_twh(w);
        int th = Calc_twh(h);
        tex0 = (u64)addr | (u64)(u16)(w >> 6) << 14 | (u64)(u16)tw << 26 | (u64)(u16)th << 30 | (u64)1 << 34 | (u64)1 << 61;
    }
}

void TexRenderInit(TexRenderMng** p, u32 size, RTX_REPTYPE type)
{
    GetTexRenderMgr(p);
    if (size) {
        (*p)->height = (*p)->width = size;
    }
    (*p)->type = type;
}
