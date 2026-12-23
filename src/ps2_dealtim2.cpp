#include "new.h"
#include "ps2_dealtim2.h"
#include "eekernel.h"
#include "filter_base.h"
#include "global.h"
#include "libdma.h"
#include "libgraph.h"
#include "main.h"
#include "main_mem.h"
#include "ps2_dma.h"
#include "ps2global.h"
#include "ps2mtx.h"
#include "ps2otw.h"
#include "vu0math.h"
#include "vu0packet.h"

extern "C" void iFlushCache(int operation);

#define GS_REG(adr) (*(volatile u64*)(adr))
#define IO_REG(adr) (*(volatile u32*)(adr))

#define SCE_GS_SET_XYZF(x, y, z, f) ((u64)(x) | ((u64)(y) << 16) | ((u64)(z) << 32) | ((u64)(f) << 56))
#define SCE_GS_SET_UV(u, v) ((u64)(u) | ((u64)(v) << 16))

u32 VIF1_DMA_REQ = 0;
int DISP_ID = 0;
int DISP_SWAP_REQ = 0;
u8 PS2TEX::tex_flip = 0;
f32 g_zmin = 0.0f;
f32 g_zmax = 524288.0f;

/* Room for a picture file.
   GUESS: the game removed this function; known is only that it uses the name of this file. */
void* tim2_alloc(u32 size)
{
    return mem_alloc(size, "D:/ps2/Bio4/Prog/ps2_dealtim2.cpp", __LINE__, true, 13, 16);
}

/* The number for the graphics synthesizer of a format in a picture file */
int Conv_psm(u8 type)
{
    int psm = 0;

    switch (type) {
    case 3:
        psm = 0;
        break;
    case 2:
        psm = 1;
        break;
    case 1:
        psm = 2;
        break;
    case 4:
        psm = 0x14;
        break;
    case 5:
        psm = 0x13;
        break;
    }
    return psm;
}

/* The power of two that a size fits into */
u16 Calc_twh(u16 size)
{
    u16 n = 0;

    for (u32 i = 0; i < 11; i++) {
        if (size >> i & 1) {
            n = i;
        }
    }
    if (size != 1 << n) {
        n++;
    }
    return n;
}

int Calc_tbs(u16 w, u16 h, u16 psm)
{
    u32 pw = 0;
    u32 ph = 0;

    switch (psm) {
    case 0:
        pw = 64;
        ph = 64;
        break;
    case 1:
        pw = 64;
        ph = 64;
        break;
    case 2:
        pw = 64;
        ph = 64;
        break;
    case 0x14:
        pw = 128;
        ph = 128;
        break;
    case 0x13:
        pw = 128;
        ph = 64;
        break;
    }
    pw = (w + pw - 1) / pw;
    ph = (h + ph - 1) / ph;
    if (ph == 0) {
        ph = 1;
    }
    if (pw == 0) {
        pw = 1;
    }
    return pw * (ph << 5) & 0xFFE0;
}

/* The next power of two */
int Unite_size(u16 size)
{
    int n = 0;

    for (u32 i = 0; i < 11; i++) {
        if (size >> i & 1) {
            n = i;
        }
    }
    if (size & ~(1 << n)) {
        size &= 1 << n;
        size <<= 1;
    }
    return size;
}

/* Bytes of a pixel */
int PSM_size(u16 psm)
{
    int size = 0;

    switch (psm) {
    case 0:
    case 1:
    case 0x30:
    case 0x31:
        size = 4;
        break;
    case 2:
    case 0x32:
    case 0x3A:
        size = 2;
        break;
    }
    return size;
}

PS2SET::PS2SET()
{
    width = 1280.0f;
    height = 1280.0f;
    field_0x108 = 1.0f;
    field_0x10c = 512.0f;
    PSMTXIdentity(view_clip);
    PSMTXIdentity(field_0x080);
    xyoffset = SCE_GS_SET_XYOFFSET(1792 << 4, 1824 << 4);
    wide = 0;
    bg.r = 0x20;
    bg.g = 0x20;
    bg.b = 0x20;
    bg.a = 0;
    SYS_OFF(SYSTEM_FLAG_1E);
    mode = DISP_MODE_INTERLACE;
    set_disp_env();
}

/* Takes a change of the settings for the television. */
void PS2SET::watch_dog()
{
    if (pSys->option_flag & 0x40000000) {
        wide = 1;
    } else {
        wide = 0;
    }
    if (SYS_CK(SYSTEM_FLAG_1E)) {
        pRK->wide_off = 0;
    } else {
        pRK->wide_off = 1;
    }
    if (pRK->progressive == 1) {
        if (mode == DISP_MODE_PROGRESSIVE) {
            return;
        }
        mode = DISP_MODE_PROGRESSIVE;
    } else if (pRK->wide_off == 0) {
        if (mode == DISP_MODE_NO_COPY) {
            return;
        }
        mode = DISP_MODE_NO_COPY;
    } else {
        if (mode == DISP_MODE_INTERLACE) {
            return;
        }
        mode = DISP_MODE_INTERLACE;
    }
    set_disp_env();
    reflect_disp_env();
}

/* What the television shows, by the mode */
void PS2SET::set_disp_env()
{
    int magh;

    switch (mode) {
    case DISP_MODE_INTERLACE:
        disp_w = 512;
        disp_h = 448;
        fbw = (disp_w + 63) / 64;
        psm = 0;
        magh = (2560 + fbw * 64 - 1) / (fbw * 64) - 1;
        GS_VALUE(disp[0].pmode) = 0x8067;
        GS_VALUE(disp[0].smode2) = 1;
        GS_VALUE(disp[0].dispfb1) = GS_VALUE(disp[0].dispfb2) = SCE_GS_SET_DISPFB(0, fbw, psm, 0, 0);
        GS_VALUE(disp[0].display2) = SCE_GS_SET_DISPLAY(636, 50, magh, 0, (magh + 1) * disp_w - 1, disp_h - 1);
        GS_VALUE(disp[0].display1) = SCE_GS_SET_DISPLAY(636, 51, magh, 0, (magh + 1) * disp_w - 1, disp_h - 2);
        GS_VALUE(disp[0].bgcolor) = 0;
        disp[1] = disp[0];
        break;
    case DISP_MODE_NO_COPY:
        psm = 10;
        disp_w = 427;
        disp_h = 512;
        fbw = (disp_w + 63) / 64;
        magh = (2560 + fbw * 64 - 1) / (fbw * 64) - 1;
        GS_VALUE(disp[0].pmode) = 0x8067;
        GS_VALUE(disp[0].smode2) = 1;
        GS_VALUE(disp[0].dispfb1) = GS_VALUE(disp[0].dispfb2) = SCE_GS_SET_DISPFB(0, fbw, psm, 0, 0);
        GS_VALUE(disp[0].display2) = SCE_GS_SET_DISPLAY(656, 72, magh, 0, (magh + 1) * disp_w - 1, disp_h - 1);
        GS_VALUE(disp[0].display1) = SCE_GS_SET_DISPLAY(656, 73, magh, 0, (magh + 1) * disp_w - 1, disp_h - 2);
        GS_VALUE(disp[0].bgcolor) = 0;
        disp[1] = disp[0];
        GS_VALUE(disp[1].dispfb1) = GS_VALUE(disp[1].dispfb2) = SCE_GS_SET_DISPFB(0x38, fbw, psm, 0, 0);
        break;
    case DISP_MODE_PROGRESSIVE:
        psm = 10;
        disp_w = 640;
        disp_h = 448;
        fbw = (disp_w + 63) / 64;
        magh = 1;
        GS_VALUE(disp[0].pmode) = 0x8067;
        GS_VALUE(disp[0].smode2) = 2;
        GS_VALUE(disp[0].dispfb1) = GS_VALUE(disp[0].dispfb2) = SCE_GS_SET_DISPFB(0, fbw, psm, 0, 0);
        GS_VALUE(disp[0].display2) = SCE_GS_SET_DISPLAY(316, 52, magh, 0, (magh + 1) * disp_w - 1, disp_h - 1);
        GS_VALUE(disp[0].display1) = SCE_GS_SET_DISPLAY(316, 53, magh, 0, (magh + 1) * disp_w - 1, disp_h - 2);
        GS_VALUE(disp[0].bgcolor) = 0;
        disp[1] = disp[0];
        break;
    }
}

void PS2SET::reflect_disp_env()
{
    sceGsSyncPath(0, 0);
    switch (mode) {
    case DISP_MODE_INTERLACE:
        sceGsResetGraph(0, 1, 2, 0);
        break;
    case DISP_MODE_NO_COPY:
        sceGsResetGraph(0, 1, 3, 0);
        break;
    case DISP_MODE_PROGRESSIVE:
        sceGsResetGraph(0, 0, 0x50, 1);
        break;
    }
    setVSyncCallback(mode == DISP_MODE_NO_COPY);
}

void PS2SET::put_disp_env(bioGsDispEnv* env)
{
    GS_REG(0x12000000) = GS_VALUE(env->pmode);
    GS_REG(0x12000020) = GS_VALUE(env->smode2);
    GS_REG(0x12000090) = GS_VALUE(env->dispfb2);
    GS_REG(0x120000A0) = GS_VALUE(env->display2);
    GS_REG(0x12000070) = GS_VALUE(env->dispfb1);
    GS_REG(0x12000080) = GS_VALUE(env->display1);
    GS_REG(0x120000E0) = GS_VALUE(env->bgcolor);
}

void PS2SET::start_vif1_dma()
{
    if (VIF1_DMA_REQ) {
        iFlushCache(0);
        IO_REG(0x1000E020) = 2;
        IO_REG(0x1000E010) = 2;
        IO_REG(0x10009020) = 0;
        IO_REG(0x10009030) = VIF1_DMA_REQ;
        IO_REG(0x10009000) = 0x145;
        VIF1_DMA_REQ = 0;
    }
}

#define BEGIN_PACKET(otw)                                                                                       \
    u64* dma = (u64*)otw.vif1_ptr;                                                                              \
    u64* gif = dma + 2;                                                                                         \
    otw.vif1_ptr = (u128*)(dma + 4)

/* Draws the frame into the one that is shown. */
void PS2SET::otw_copy_buffer(short fbp)
{
    OTW otw;
    int i;

    otw.Open();
    BEGIN_PACKET(otw);
    PutQuad(otw.vif1_ptr, SCE_GS_SET_FRAME(fbp, fbw, psm, 0), 0x4C);
    PutQuad(otw.vif1_ptr, SCE_GS_SET_ZBUF(0, 0, 1), 0x4E);
    PutQuad(otw.vif1_ptr, SCE_GS_SET_XYOFFSET(0, 0), 0x18);
    PutQuad(otw.vif1_ptr, 1, 0x1A);
    PutQuad(otw.vif1_ptr, 1, SCE_GS_COLCLAMP);
    PutQuad(otw.vif1_ptr, psm != 0, 0x45);
    PutQuad(otw.vif1_ptr, 0x6071243571603524, 0x44);
    PutQuad(otw.vif1_ptr, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_1);
    PutQuad(otw.vif1_ptr, 6, SCE_GS_PRIM);
    PutQuad(otw.vif1_ptr, SCE_GS_SET_RGBAQ(0, 0, 0, 0, 0x3F800000), SCE_GS_RGBAQ);
    for (i = 0; i < disp_w; i += 64) {
        PutQuad(otw.vif1_ptr, SCE_GS_SET_SCISSOR(i, i + 63, 0, disp_h - 1), 0x40);
        PutQuad(otw.vif1_ptr, SCE_GS_SET_XYZF(0, 0, 0, 0), 4);
        PutQuad(otw.vif1_ptr, SCE_GS_SET_XYZF(disp_w << 4, disp_h << 4, 0, 0), 4);
    }
    PutQuad(otw.vif1_ptr, 0, SCE_GS_TEXFLUSH);
    PutQuad(otw.vif1_ptr, 0x60, 0x14);
    PutQuad(otw.vif1_ptr, SCE_GS_SET_TEX0(3584, 8, 0, 9, 9, 1, 0, 0, 0, 0, 0, 0), 6);
    PutQuad(otw.vif1_ptr, SCE_GS_SET_CLAMP(2, 2, 0, 511, 0, 447), 8);
    PutQuad(otw.vif1_ptr, 0x116, SCE_GS_PRIM);
    u64 c = pSys->bright * 2;
    PutQuad(otw.vif1_ptr, SCE_GS_SET_RGBAQ(c, c, c, 0x80, 0), SCE_GS_RGBAQ);

    int y;
    if (wide == 1) {
        y = 0;
    } else {
        y = mode == DISP_MODE_NO_COPY ? 0x40 : 0x38;
    }
    for (i = 0; i < disp_w; i += 32) {
        PutQuad(otw.vif1_ptr, SCE_GS_SET_SCISSOR(i, i + 31, 0, disp_h - 1), 0x40);
        PutQuad(otw.vif1_ptr, SCE_GS_SET_UV(0, 0), SCE_GS_UV);
        PutQuad(otw.vif1_ptr, SCE_GS_SET_XYZF(0, y << 4, 0, 0), 4);
        PutQuad(otw.vif1_ptr, SCE_GS_SET_UV(512 << 4, 448 << 4), SCE_GS_UV);
        PutQuad(otw.vif1_ptr, SCE_GS_SET_XYZF(disp_w << 4, (disp_h - y) << 4, 0, 0), 4);
    }

    u32 size = ((u32)otw.vif1_ptr - (u32)gif) >> 4;
    u64* tag = dma;
    AddTag(tag, DMA_TAG(size, 1), VIF_FLUSHE, VIF_DIRECT(size));
    tag = gif;
    AddQuad(tag, GifTag(size - 1, 1, 0, 0, 0, 1), 0xE);
    otw.Close();
}

/* Clears the frame that is drawn next and sets the registers for it. */
void PS2SET::otw_draw_env()
{
    OTW otw;

    otw.Open();
    BEGIN_PACKET(otw);
    PutQuad(otw.vif1_ptr, SCE_GS_SET_FRAME(0x70, 8, 0, 0), SCE_GS_FRAME_1);
    PutQuad(otw.vif1_ptr, SCE_GS_SET_ZBUF(0xE0, 0x31, 0), 0x4E);
    PutQuad(otw.vif1_ptr, SCE_GS_SET_XYOFFSET(0, 0), 0x18);
    PutQuad(otw.vif1_ptr, 1, 0x1A);
    PutQuad(otw.vif1_ptr, 1, SCE_GS_COLCLAMP);
    PutQuad(otw.vif1_ptr, 0, 0x45);
    PutQuad(otw.vif1_ptr, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_1);
    PutQuad(otw.vif1_ptr, 6, SCE_GS_PRIM);
    PutQuad(otw.vif1_ptr, SCE_GS_SET_RGBAQ(bg.r, bg.g, bg.b, bg.a, 0x3F800000), SCE_GS_RGBAQ);
    for (int i = 0; i < 512; i += 64) {
        PutQuad(otw.vif1_ptr, SCE_GS_SET_SCISSOR(i, i + 63, 0, 447), 0x40);
        PutQuad(otw.vif1_ptr, SCE_GS_SET_XYZF(0, 0, 0, 0), 4);
        PutQuad(otw.vif1_ptr, SCE_GS_SET_XYZF(512 << 4, 448 << 4, 0, 0), 4);
    }
    PutQuad(otw.vif1_ptr, SCE_GS_SET_XYOFFSET(1792 << 4, 1824 << 4), 0x18);
    PutQuad(otw.vif1_ptr, SCE_GS_SET_SCISSOR(0, 511, 0, 447), 0x40);
    PutQuad(otw.vif1_ptr, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
    PutQuad(otw.vif1_ptr, SCE_GS_SET_FRAME(0x70, 8, 0, 0), SCE_GS_FRAME_2);
    PutQuad(otw.vif1_ptr, SCE_GS_SET_ZBUF(0xE0, 0x31, 0), SCE_GS_ZBUF_2);
    PutQuad(otw.vif1_ptr, SCE_GS_SET_XYOFFSET(1792 << 4, 1824 << 4), SCE_GS_XYOFFSET_2);
    PutQuad(otw.vif1_ptr, SCE_GS_SET_SCISSOR(0, 511, 0, 447), SCE_GS_SCISSOR_2);
    PutQuad(otw.vif1_ptr, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 2), SCE_GS_TEST_2);

    u32 size = ((u32)otw.vif1_ptr - (u32)gif) >> 4;
    u64* tag = dma;
    AddTag(tag, DMA_TAG(size, 1), VIF_FLUSHE, VIF_DIRECT(size));
    tag = gif;
    AddQuad(tag, GifTag(size - 1, 1, 0, 0, 0, 1), 0xE);
    otw.Close();
}

void PS2SET::put_draw_env()
{
    if (mode != DISP_MODE_NO_COPY && !SYS_CK(SYSTEM_FLAG_15)) {
        otw_copy_buffer(0);
    }
    otw_draw_env();
}

void PS2SET::dma_request()
{
    if (mode == DISP_MODE_NO_COPY && !SYS_CK(SYSTEM_FLAG_15)) {
        OTW otw;
        otw.Open();
        u32 packet = (u32)otw.vif1_ptr;
        otw.Close();
        otw_copy_buffer(DISP_ID ? 0 : 0x38);
        OTW end;
        end.Open();
        end.InsEND();
        end.Close();
        PS2DMA::ExecVIF1(packet & 0x0FFFFFFF, true);
        DISP_SWAP_REQ = 1;
    }
    VIF1_DMA_REQ = (u32)PS2VIF1::nose_vif1;
}

void PS2SET::clip_matrix(float znear, float zfar)
{
    float w = znear * width / field_0x110;
    float h = znear * height / field_0x110;
    PSMTXIdentity(clip);
    clip[0][0] = (znear + znear) / (w + w);
    clip[1][1] = (znear + znear) / (h + h);
    clip[2][2] = -((zfar + znear) / (zfar - znear));
    clip[2][3] = -1.0f;
    clip[3][2] = zfar * znear * -2.0f / (zfar - znear);
    clip[3][3] = 0.0f;
    PSMTXConcat(clip, pG->camera.view, view_clip);
    PSMTXIdentity(screen);
    screen[0][0] = -(field_0x110 * 0.863f * w / znear);
    screen[1][1] = field_0x110 * (4.0f / 3.0f) * h / znear;
    screen[2][2] = -(g_zmax - g_zmin) * 0.5f;
    screen[3][0] = -2048.0f;
    screen[3][1] = -2048.0f;
    screen[3][2] = -((g_zmax * znear - g_zmin * zfar) * -2.0f - (g_zmax - g_zmin) * (zfar + znear)) / ((zfar - znear) + (zfar - znear));
    screen[3][3] = 1.0f;
}

/* The colour of the empty frame: black, or a dark grey to find holes */
void Bg_color_setting(bool black)
{
    if (black == true) {
        ps2gl.bg.r = 0;
        ps2gl.bg.g = 0;
        ps2gl.bg.b = 0;
        ps2gl.bg.a = 0;
    } else {
        ps2gl.bg.r = 0x20;
        ps2gl.bg.g = 0x20;
        ps2gl.bg.b = 0x20;
        ps2gl.bg.a = 0;
    }
}

/* Brings a texture and its smaller copies into the memory of the graphics synthesizer, if it is not there yet. */
void PS2TEX::BuildTex(TEXHeader*& tex, OTW* otw, u64& tex1, bool& sent)
{
    u32 mip;

    if (tex->field_0x0a) {
        mip = tex->mip[0]->field_0x08 + tex->mip[1]->field_0x08;
        tex1 = SCE_GS_SET_TEX1(0, lod_num, 1, lod_type, 0, lod_pow, (s16)lod_bias);
    } else {
        mip = 0;
        tex1 = SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0);
    }
    for (u32 i = 0; i < m_num; i++) {
        if (host[i].tex == tex) {
            tex->tex0 = host[i].tex0;
            tex->miptbp1 = host[i].miptbp1;
            sent = false;
            return;
        }
    }
    u32 size = tex->field_0x08 + 0x20;
    if (tex_current + size + mip >= tex_tail[tex_flip]) {
        tex_flip ^= 1;
        m_num = 0;
        tex_current = tex_nose[tex_flip];
    }
    if (tex->field_0x24) {
        tex->tex0_bits.CBP = tex_current;
        tex_current += 0x20;
        otw->InsCLT(tex);
    }
    tex->tex0_bits.TBP0 = tex_current;
    tex_current += tex->field_0x08;
    if (tex->field_0x0a) {
        tex->mip[0]->tex0_bits.TBP0 = tex_current;
        tex_current += tex->mip[0]->field_0x08;
        if (tex->mip[0]->field_0x06 & 2) {
            otw->InsP32(tex->mip[0], 0);
        } else {
            otw->InsTEX(tex->mip[0], 0);
        }
        tex->miptbp1_bits.TBP1 = tex->mip[0]->tex0_bits.TBP0;
        tex->mip[1]->tex0_bits.TBP0 = tex_current;
        tex_current += tex->mip[1]->field_0x08;
        if (tex->mip[1]->field_0x06 & 2) {
            otw->InsP32(tex->mip[1], 0);
        } else {
            otw->InsTEX(tex->mip[1], 0);
        }
        tex->miptbp1_bits.TBP2 = tex->mip[1]->tex0_bits.TBP0;
    }
    if (tex->field_0x06 & 2) {
        otw->InsP32(tex, 1);
    } else {
        otw->InsTEX(tex, 1);
    }
    host[m_num].tex = tex;
    host[m_num].tex0 = tex->tex0;
    host[m_num].miptbp1 = tex->miptbp1;
    m_num++;
    sent = true;
}

/* The same into a packet of its own (open: the packet is open already); returns what field_0x06 of the texture says. */
int PS2TEX::BuildTex(TEXHeader*& tex, OTW* otw, u8 open)
{
    TEXHeader* p = tex;
    int flag = p->field_0x06;

    if (!open) {
        otw->Open();
    }
    for (u32 i = 0; i < m_num; i++) {
        if (host[i].tex == p) {
            p->tex0 = host[i].tex0;
            p->miptbp1 = host[i].miptbp1;
            return flag;
        }
    }
    u32 mip = 0;
    if (p->field_0x0a) {
        mip = p->mip[0]->field_0x08 + p->mip[1]->field_0x08;
    }
    u32 size = p->field_0x08 + 0x20;
    if (tex_current + size + mip >= tex_tail[tex_flip]) {
        tex_flip ^= 1;
        m_num = 0;
        tex_current = tex_nose[tex_flip];
    }
    if (p->field_0x24) {
        p->tex0_bits.CBP = tex_current;
        tex_current += 0x20;
        otw->InsCLT(p);
    }
    p->tex0_bits.TBP0 = tex_current;
    tex_current += p->field_0x08;
    if (p->field_0x0a) {
        p->mip[0]->tex0_bits.TBP0 = tex_current;
        tex_current += p->mip[0]->field_0x08;
        if (tex->mip[0]->field_0x06 & 2) {
            otw->InsP32(tex->mip[0], 0);
        } else {
            otw->InsTEX(tex->mip[0], 0);
        }
        p->miptbp1_bits.TBP1 = p->mip[0]->tex0_bits.TBP0;
        p->mip[1]->tex0_bits.TBP0 = tex_current;
        tex_current += p->mip[1]->field_0x08;
        if (tex->mip[1]->field_0x06 & 2) {
            otw->InsP32(tex->mip[1], 0);
        } else {
            otw->InsTEX(tex->mip[1], 0);
        }
        p->miptbp1_bits.TBP2 = p->mip[1]->tex0_bits.TBP0;
    }
    if (tex->field_0x06 & 2) {
        otw->InsP32(tex, 1);
    } else {
        otw->InsTEX(tex, 1);
    }
    if (!open) {
        otw->Close();
    }
    host[m_num].tex = p;
    host[m_num].tex0 = p->tex0;
    host[m_num].miptbp1 = p->miptbp1;
    m_num++;
    return flag;
}

/* The same for a large texture, in pieces; adr = where to put it, 0xFFFF = behind the last one. */
int PS2TEX::DivBuild(TEXHeader*& tex, OTW* otw, u8 open, u32 adr)
{
    TEXHeader* p = tex;
    int flag = p->field_0x06;

    if (!open) {
        otw->Open();
    }
    for (u32 i = 0; i < m_num; i++) {
        if (host[i].tex == p) {
            p->tex0 = host[i].tex0;
            p->miptbp1 = host[i].miptbp1;
            return flag;
        }
    }
    if (adr != 0xFFFF) {
        VRAMDirect(adr);
    }
    u32 cur = tex_current;
    u32 size = p->field_0x08 + 0x20;
    if (cur + size >= 0x3FFF) {
        m_num = 0;
        tex_current = tex_nose_addr;
    }
    if (p->field_0x24) {
        p->tex0_bits.CBP = tex_current;
        tex_current += 0x20;
        otw->InsCLT(p);
    }
    p->tex0_bits.TBP0 = tex_current;
    tex_current += p->field_0x08;

    int line = 0;
    switch (p->tex0_bits.PSM) {
    case 0:
        line = p->field_0x00 * 4;
        break;
    case 0x13:
        line = p->field_0x00;
        break;
    case 0x14:
        line = p->field_0x00 >> 1;
        break;
    }
    int num = 0x7FFC0 / line;
    for (int y = 0; y < p->field_0x02; y += num) {
        if (y + num > p->field_0x02) {
            num = p->field_0x02 - y;
        }
        otw->InsIMG(p->field_0x20 + line * y, p->tex0_bits.TBP0, p->tex0_bits.TBW, p->tex0_bits.PSM, 0, y, p->field_0x00, num);
    }
    if (!open) {
        otw->Close();
    }
    host[m_num].tex = p;
    host[m_num].tex0 = p->tex0;
    host[m_num].miptbp1 = p->miptbp1;
    m_num++;
    return flag;
}

/* Turns the offsets of a texture file into addresses, once. */
void PS2TEX::Assign(TEXPalette* tpl)
{
    if (tpl != NULL && !(tpl->field_0x0c & 0x08000000)) {
        tpl->header = (TEXHeader*)((u32)tpl + (u32)tpl->header);
        TEXHeader* p = tpl->header;
        for (u32 i = 0; i < tpl->num; i++, p++) {
            p->field_0x20 = (u32)tpl + p->field_0x20;
            if (p->field_0x24) {
                p->field_0x24 = (void*)((u32)tpl + (u32)p->field_0x24);
            }
            if (p->field_0x0a >= 3) {
                p->field_0x0a = 0;
            }
            for (u32 j = 0; j < 2; j++) {
                if (p->mip[j] != NULL) {
                    p->mip[j] = (TEXHeader*)((u32)tpl + (u32)p->mip[j]);
                    p->mip[j]->field_0x20 = (u32)tpl + p->mip[j]->field_0x20;
                    p->mip[j]->field_0x24 = (void*)((u32)tpl + (u32)p->mip[j]->field_0x24);
                }
            }
        }
        tpl->field_0x0c |= 0x08000000;
    }
}

/* Shares the memory for textures between the two frames. */
void PS2TEX::TEXReset()
{
    u32 adr = FILTER::mEnv.tbp[3];
    u32 mid = adr + (0x4000 - adr) / 2;

    tex_nose_addr = adr;
    tex_current = adr;
    tex_nose[0] = adr;
    tex_nose[1] = mid;
    tex_tail[0] = mid;
    tex_tail[1] = 0x4000;
    tex_flip = 0;
    m_num = 0;
}

void PS2TEX::VRAMDirect(u32 adr)
{
    if (tex_nose[1] < adr) {
        tex_flip = 1;
    } else {
        tex_flip = 0;
    }
    m_num = 0;
    tex_current = adr;
}

/* The same with other colours for the view of the heat: brings a texture and its smaller copies into the memory of the graphics synthesizer, if it is not there yet. */
void PS2TEX::BuildTexThermo(TEXHeader*& tex, OTW* otw, u64& tex1, bool& sent, int color)
{
    u32 mip;

    if (tex->field_0x0a) {
        mip = tex->mip[0]->field_0x08 + tex->mip[1]->field_0x08;
        tex1 = SCE_GS_SET_TEX1(0, lod_num, 1, lod_type, 0, lod_pow, (s16)lod_bias);
    } else {
        mip = 0;
        tex1 = SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0);
    }
    for (u32 i = 0; i < m_num; i++) {
        if (host[i].tex == tex) {
            tex->tex0 = host[i].tex0;
            tex->miptbp1 = host[i].miptbp1;
            sent = false;
            return;
        }
    }
    u32 size = tex->field_0x08 + 0x20;
    if (tex_current + size + mip >= tex_tail[tex_flip]) {
        tex_flip ^= 1;
        m_num = 0;
        tex_current = tex_nose[tex_flip];
    }
    if (tex->field_0x24) {
        tex->tex0_bits.CBP = tex_current;
        tex_current += 0x20;
        if (color == 0) {
            otw->InsCLT(tex);
        } else {
            otw->InsCLTNonTexture(tex, color);
        }
    }
    tex->tex0_bits.TBP0 = tex_current;
    tex_current += tex->field_0x08;
    if (tex->field_0x0a) {
        tex->mip[0]->tex0_bits.TBP0 = tex_current;
        tex_current += tex->mip[0]->field_0x08;
        if (tex->mip[0]->field_0x06 & 2) {
            otw->InsP32(tex->mip[0], 0);
        } else {
            otw->InsTEX(tex->mip[0], 0);
        }
        tex->miptbp1_bits.TBP1 = tex->mip[0]->tex0_bits.TBP0;
        tex->mip[1]->tex0_bits.TBP0 = tex_current;
        tex_current += tex->mip[1]->field_0x08;
        if (tex->mip[1]->field_0x06 & 2) {
            otw->InsP32(tex->mip[1], 0);
        } else {
            otw->InsTEX(tex->mip[1], 0);
        }
        tex->miptbp1_bits.TBP2 = tex->mip[1]->tex0_bits.TBP0;
    }
    if (tex->field_0x06 & 2) {
        otw->InsP32(tex, 1);
    } else {
        otw->InsTEX(tex, 1);
    }
    host[m_num].tex = tex;
    host[m_num].tex0 = tex->tex0;
    host[m_num].miptbp1 = tex->miptbp1;
    m_num++;
    sent = true;
}
