#include "new.h"
#include "ps2otw.h"
#include "geometry.h"
#include "include_asm.h"
#include "global.h"
#include "libdma.h"
#include "libgraph.h"
#include "ps2_dealtim2.h"
#include "view.h"
#include "vu0math.h"
#include "vu0packet.h"

/* The upper bits of an address choose how the cache is used. */
#define UNCACHED_ACCELERATED 0x30000000
#define PHYSICAL 0x0FFFFFFF

#define VIF_MSKPATH3 0x06000000

enum DMA_ID { ID_CNT = 1, ID_REF = 3, ID_END = 7 };

/* All fields of a DMA tag */
inline u64 DmaTag(u32 qwc, u32 pce, u32 id, u32 irq, u32 addr, u32 spr)
{
    return (u64)qwc | (u64)pce << 26 | (u64)id << 28 | (u64)irq << 31 | (u64)(addr & PHYSICAL) << 32 | (u64)spr << 63;
}

/* All fields of a GIF tag */
inline u64 GifTag(u32 nloop, u32 eop, u32 pre, u32 prim, u32 flg, u32 nreg)
{
    return SCE_GIF_SET_TAG(nloop, eop, pre, prim, flg, nreg);
}

/* Sends 16 x 16 colours; the place in the graphics synthesizer's memory and the address of the colours are filled in. */
const u32 OTW::clt_packet[8][4] __attribute__((aligned(16))) = {
    { 0x10000006, 0, 0, 0x50000006 },
    { 0x00000004, 0x10000000, 0x0E, 0 },
    { 0, 0x00010000, SCE_GS_BITBLTBUF, 0 },
    { 0, 0, SCE_GS_TRXPOS, 0 },
    { 16, 16, SCE_GS_TRXREG, 0 },
    { 0, 0, SCE_GS_TRXDIR, 0 },
    { 0x40, 0x08000000, 0, 0 },
    { 0x30000040, 0, 0, 0x50000040 },
};

/* The same for a picture */
const u32 OTW::tex_packet[8][4] __attribute__((aligned(16))) = {
    { 0x10000006, 0, 0, 0x50000006 },
    { 0x00000004, 0x10000000, 0x0E, 0 },
    { 0, 0, SCE_GS_BITBLTBUF, 0 },
    { 0, 0, SCE_GS_TRXPOS, 0 },
    { 0, 0, SCE_GS_TRXREG, 0 },
    { 0, 0, SCE_GS_TRXDIR, 0 },
    { 0x8000, 0x08000000, 0, 0 },
    { 0x30000000, 0, 0, 0x50000000 },
};

const u32 OTW::ot_depth_tbl[OT_TYPE_NUM] = { 10, 10, 3, 4, 6, 8, 128, 3, 3, 5, 1024, 1024, 10, 10, 3, 4, 1, 2 };

PS2OT* OTW::ot[OT_TYPE_NUM];
u32 OTW::store_num;

OTW::OTW()
{
    vif1_start = NULL;
    vif1_ptr = NULL;
    gif_start = NULL;
    gif_ptr = NULL;
}

OTW::~OTW()
{
    vif1_start = NULL;
    vif1_ptr = NULL;
    gif_start = NULL;
    gif_ptr = NULL;
}

void OTW::Init()
{
    for (u32 i = 0; i < OT_TYPE_NUM; i++) {
        ot[i] = new PS2OT;
    }
    store_num = 0;
    PS2OT::m_num = 0;
}

void OTW::OtReset()
{
    store_num = 0;
    PS2OT::m_num = 0;
    for (u32 i = 0; i < OT_TYPE_NUM; i++) {
        ClearOt((OT_TYPE)i);
    }
}

void OTW::ClearOt(OT_TYPE type)
{
    u32 size = ot_depth_tbl[type];
    PS2OT* p = ot[type];
    p->m_size = size;
    p->reset();
}

void OTW::Render()
{
    OTW otw;

    otw.Open();
    otw.InsEND();
    otw.Close();
}

u32 OTW::Capacity(OT_TYPE type)
{
    return ot_depth_tbl[type];
}

void OTW::Open()
{
    vif1_start = vif1_ptr = (u128*)((u32)GetVIF1Buff() | UNCACHED_ACCELERATED);
    gif_start = gif_ptr = (u128*)((u32)GetGIFBuff() | UNCACHED_ACCELERATED);
}

void OTW::Close()
{
    if (vif1_start != vif1_ptr) {
        SetVIF1Buff((u128*)((u32)vif1_ptr & PHYSICAL));
        SetGIFBuff((u128*)((u32)gif_ptr & PHYSICAL));
    }
}

void OTW::Append(void* data, void (*func)(void*), OT_TYPE type, u16 no)
{
    ot[type]->append(data, func, no);
    store_num++;
}

void OTW::ExecOt(OT_TYPE type)
{
    ot[type]->exec();
}

/* The end of the frame's packets */
void OTW::InsEND()
{
    PutQuad(vif1_ptr, DmaTag(25, 0, ID_END, 0, 0, 0), 0, 0);
    for (int i = 0; i < 24; i++) {
        PutQuad(vif1_ptr, (u128)0);
    }
    PutQuad(vif1_ptr, 0, 0, 0, VIF_MSKPATH3);
}

INCLUDE_ASM(InsCLT__3OTWPC9TEXHeader);

INCLUDE_ASM(InsCLTNonTexture__3OTWPC9TEXHeaderi);

/* Sends a picture to the memory of the graphics synthesizer, to the place its TEX0 names. */
void OTW::InsTEX(const TEXHeader* tex, u32 eop)
{
    PutQuad(vif1_ptr, DmaTag(6, 0, ID_CNT, 0, 0, 0), 0, VIF_DIRECT(6));
    PutQuad(vif1_ptr, GifTag(4, 0, 0, 0, 0, 1), 0xE);
    PutQuad(vif1_ptr, SCE_GS_SET_BITBLTBUF(0, 0, 0, tex->tex0 & 0x3FFF, tex->tex0 >> 14 & 0x3F, tex->tex0 >> 20 & 0x3F),
            SCE_GS_BITBLTBUF);
    PutQuad(vif1_ptr, SCE_GS_SET_TRXPOS(0, 0, 0, 0, 0), SCE_GS_TRXPOS);
    PutQuad(vif1_ptr, SCE_GS_SET_TRXREG(tex->field_0x00, tex->field_0x02), SCE_GS_TRXREG);
    PutQuad(vif1_ptr, SCE_GS_SET_TRXDIR(0), SCE_GS_TRXDIR);
    PutQuad(vif1_ptr, GifTag(tex->field_0x0c, eop, 0, 0, 2, 0), 0);
    PutQuad(vif1_ptr, DmaTag(tex->field_0x0c, 0, ID_REF, 0, tex->field_0x20, 0), 0,
            VIF_DIRECT(tex->field_0x0c));
}

/* The same for one of 4 or 8 bits, sent as if it had 32: that is faster. */
void OTW::InsP32(const TEXHeader* tex, u32 eop)
{
    u32 dbw = tex->field_0x00 >> 7;
    u16 w = tex->field_0x00 >> 1;
    u32 h;

    if (dbw == 0) {
        dbw = 1;
    }
    if ((tex->tex0 >> 20 & 0x3F) == 0x14) {
        h = tex->field_0x02 >> 2;
    } else {
        h = tex->field_0x02 >> 1;
    }
    PutQuad(vif1_ptr, DmaTag(6, 0, ID_CNT, 0, 0, 0), 0, VIF_DIRECT(6));
    PutQuad(vif1_ptr, GifTag(4, 0, 0, 0, 0, 1), 0xE);
    PutQuad(vif1_ptr, SCE_GS_SET_BITBLTBUF(0, 0, 0, tex->tex0 & 0x3FFF, dbw, 0), SCE_GS_BITBLTBUF);
    PutQuad(vif1_ptr, SCE_GS_SET_TRXPOS(0, 0, 0, 0, 0), SCE_GS_TRXPOS);
    PutQuad(vif1_ptr, SCE_GS_SET_TRXREG(w, h), SCE_GS_TRXREG);
    PutQuad(vif1_ptr, SCE_GS_SET_TRXDIR(0), SCE_GS_TRXDIR);
    PutQuad(vif1_ptr, GifTag(tex->field_0x0c, eop, 0, 0, 2, 0), 0);
    PutQuad(vif1_ptr, DmaTag(tex->field_0x0c, 0, ID_REF, 0, tex->field_0x20, 0), 0,
            VIF_DIRECT(tex->field_0x0c));
}

/* Sends w * h pixels from an address to the place x, y of a picture. */
void OTW::InsIMG(u32 addr, u16 dbp, u16 dbw, u16 psm, u16 x, u16 y, u16 w, u16 h)
{
    u32 size = 0;

    switch (psm) {
    case 0:
        size = w * h / 4;
        break;
    case 0x13:
        size = w * h / 16;
        break;
    case 0x14:
        size = w * h / 32;
        break;
    }
    PutQuad(vif1_ptr, DmaTag(6, 0, ID_CNT, 0, 0, 0), 0, VIF_DIRECT(6));
    PutQuad(vif1_ptr, GifTag(4, 0, 0, 0, 0, 1), 0xE);
    PutQuad(vif1_ptr, SCE_GS_SET_BITBLTBUF(0, 0, 0, dbp, dbw, psm), SCE_GS_BITBLTBUF);
    PutQuad(vif1_ptr, SCE_GS_SET_TRXPOS(0, 0, x, y, 0), SCE_GS_TRXPOS);
    PutQuad(vif1_ptr, SCE_GS_SET_TRXREG(w, h), SCE_GS_TRXREG);
    PutQuad(vif1_ptr, SCE_GS_SET_TRXDIR(0), SCE_GS_TRXDIR);
    PutQuad(vif1_ptr, GifTag(size, 1, 0, 0, 2, 1), 0);
    PutQuad(vif1_ptr, DmaTag(size, 0, ID_REF, 0, addr, 0), 0, VIF_DIRECT(size));
}

/* 0 = outside of what the camera sees */
int sphere_clip(tagVec* pos, float r)
{
    if (pos != NULL && r != 0.0f) {
        tagGEOM_HEXAHEDRON* view = &View.frustum_world;
        tagGEOM_SPHERE sphere;
        sphere.pos = *(Vec*)pos;
        sphere.radius = r;
        if (!collision_sphere_hexahedron(&sphere, view)) {
            return 0;
        }
    }
    return 1;
}

/* The place in an ordering table by the distance from the camera, 0xFFFF = not to be drawn */
void OtSort(tagVec* pos, float r, float near, OT_TYPE type, u16& no)
{
    if (sphere_clip(pos, r) != 1) {
        goto out;
    }
    if (type == OT_TYPE_0A || type == OT_TYPE_06 || type == OT_TYPE_0B) {
        Vec front;
        Vec d;
        front.x = -pG->camera.back.x;
        front.y = -pG->camera.back.y;
        front.z = -pG->camera.back.z;
        d.x = pos->x - pG->camera.pos.x;
        d.y = pos->y - pG->camera.pos.y;
        d.z = pos->z - pG->camera.pos.z;
        float z = PSVECDotProduct(&front, &d);
        if (z + r < near) {
            if (near != 0.0f) {
                goto out;
            }
            z = near;
        }
        if (type == OT_TYPE_0A || type == OT_TYPE_0B || type == OT_TYPE_06) {
            no = (int)(z * 0.01f);
        } else {
            no = (int)(z * 0.05f);
        }
        u32 num = OTW::Capacity(type);
        if (no >= num) {
            no = num - 1;
        }
    }
    return;
out:
    no = 0xFFFF;
}
