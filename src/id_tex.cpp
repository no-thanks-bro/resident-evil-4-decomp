#include "id_tex.h"
#include "id_sys.h"
#include "include_asm.h"
#include "ps2global.h"
#include "libdma.h"
#include "libgraph.h"
#include "main_mem.h"
#include "new.h"
#include "ps2_dealtim2.h"
#include "ps2otw.h"
#include "vu0packet.h"

/* The part of a file that its table of offsets gives */
#define IdFileAdr(file, no) ((void*)((u8*)(file) + ((u32*)(file))[no]))

/* A file that begins with the number of its parts and their offsets */
struct ID_PART_FILE {
    u32 num;
    u32 offset[1];
};

#define IdPartAdr(file, no) ((void*)((u8*)(file) + (file)->offset[no]))

/* The numbers of the textures in a file */
struct ID_TEX_TABLE {
    u32 num; /* how many there are; only in the first one */
    u8 no;
    u8 field_0x05[3];
};

cTexSys* g_pIdTexSys;

void IdTexGameInit()
{
    g_pIdTexSys = (cTexSys*)mem_alloc(sizeof(cTexSys), NULL, 0, true, 13, 16);
    g_pIdTexSys->Init("IdTex", 512);
    IdTexRoomInit();
}

void IdTexRoomInit() { g_pIdTexSys->Clear(); }

void IdTexRelease(TEX_OWNER owner) { g_pIdTexSys->TexRelease(owner); }

/* Makes the textures of a file known under their numbers; gives 0 when the file has another form. */
int IdTexDataLoad(u32 adr, TEX_OWNER owner)
{
    u32* data = (u32*)adr;

    if (data[0] != 11) {
        return 0;
    }
    ID_TEX_TABLE* table = (ID_TEX_TABLE*)IdFileAdr(data, 1);
    ID_PART_FILE* tpl = (ID_PART_FILE*)IdFileAdr(data, 6);
    ID_PART_FILE* anm = (ID_PART_FILE*)IdFileAdr(data, 7);
    for (u32 i = 0; i < table->num; i++) {
        int flag;
        u32 tpl_adr = (u32)IdPartAdr(tpl, i);
        u32 anm_adr = (u32)IdPartAdr(anm, i);
        ID_TEX_TABLE* line = &table[i];
        u8 no = line->no;
        switch (no) {
        case 0x01:
        case 0x04:
        case 0x0A:
        case 0x18:
        case 0x1E:
        case 0x1F:
        case 0x46:
        case 0x80:
        case 0xEF:
            flag = 0;
            break;
        default:
            flag = 1;
            break;
        }
        g_pIdTexSys->TexRegist(tpl_adr, anm_adr, no, owner, false, flag);
    }
    return 1;
}

int IdTexSet(u8 id, u32 no, ID_UNIT* unit)
{
    TEXHeader** tex;

    g_pIdTexSys->GetTexObj(id, no, &tex);
    if ((*tex)->field_0x24) {
        PS2TEX::BuildTex(*tex, &unit->field_0x180, 1);
    } else {
        PS2TEX::DivBuild(*tex, &unit->field_0x180, 1, 0xFFFF);
    }
    u32 nop = 0;
    u64 zero = 0;
    AppendQuad(&unit->field_0x180, DMA_CNT(9), VIF_FLUSH, VIF_DIRECT(5));
    AppendQuad(&unit->field_0x180, SCE_GIF_SET_TAG(4, 1, 0, 0, 0, 1), 0xE);
    u16 fbw = 8;
    AppendQuad(&unit->field_0x180, SCE_GS_SET_FRAME(0x70, fbw, 0, 0xFF000000), SCE_GS_FRAME_1);
    AppendQuad(&unit->field_0x180, SCE_GS_SET_ZBUF(0xE0, SCE_GS_PSMZ24, 1), SCE_GS_ZBUF_1);
    AppendQuad(&unit->field_0x180, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_1);
    AppendQuad(&unit->field_0x180, SCE_GS_SET_CLAMP(0, 0, 0x3F0, 0, 0x3F0, 0), SCE_GS_CLAMP_1);
    AppendQuad(&unit->field_0x180, nop, nop, VIF_FLUSHA, VIF_DIRECT(3));
    AppendQuad(&unit->field_0x180, SCE_GIF_SET_TAG(2, 1, 0, 0, 0, 1), 0xE);
    AppendQuad(&unit->field_0x180, zero, SCE_GS_TEXFLUSH);
    AppendQuad(&unit->field_0x180, (*tex)->tex0, SCE_GS_TEX0_1);
    return (*tex)->field_0x06;
}

int IdGetAnmAddr(u8 id, cAnm** anm) { return g_pIdTexSys->GetAnmAddr(id, anm); }

TEX_WORK* IdGetTexWk(u8 id, int flag) { return g_pIdTexSys->GetTexWk(id, flag); }

#include "filter.h"

/* Writes the GIF tag for everything behind it; gives the size with the tag. */
static inline u32 EndGif(OTW* otw, u64* gif_tag, u32 eop)
{
    u32 num = ((u32)otw->vif1_ptr - (u32)gif_tag) >> 4;
    num--;
    u32 pre = 0;
    u32 prim = 0;
    AddQuad(gif_tag, SCE_GIF_SET_TAG(num, eop, pre, prim, 0, 1), 0xE);
    return num + 1;
}

/* Copies the screen into a buffer, and with tex its alpha over it, to be drawn as a texture; gives its TEX0. */
u64 create_screen_tex(OTW* otw, TEXHeader* tex, int (*vtx)[4], tagVec* st)
{
    u16 x = 0x700;
    u16 y = 0x720;
    u16 tbp = 0xE00;
    u16 tbw = 8;
    u16 fbw = FILTER::mEnv.fbw;
    u16 tw = 9;
    u16 th = 9;
    u16 env_tw = FILTER::mEnv.tw;
    u16 env_th = FILTER::mEnv.th;
    u16 w = 512;
    u16 h = 448;
    u32 zbp = 0xE0;
    u32 zpsm = SCE_GS_PSMZ24;
    u16 psm = 0;
    u16 env_w = FILTER::mEnv.width;
    u16 env_h = FILTER::mEnv.height;
    u64* dma_tag;
    u64* gif_tag;
    BeginTag(otw, dma_tag);
    BeginTag(otw, gif_tag);

    AppendQuad(otw, SCE_GS_SET_FRAME(FILTER::mEnv.fbp[2], fbw, psm, 0), SCE_GS_FRAME_1);
    AppendQuad(otw, SCE_GS_SET_ZBUF(zbp, zpsm, 1), SCE_GS_ZBUF_1);
    AppendQuad(otw, SCE_GS_SET_XYOFFSET(x << 4, y << 4), SCE_GS_XYOFFSET_1);
    AppendQuad(otw, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_1);
    AppendQuad(otw, SCE_GS_SET_PRIM(6, 0, 1, 0, 0, 0, 1, 0, 0), SCE_GS_PRIM);
    AppendQuad(otw, SCE_GS_SET_CLAMP(2, 2, 0, w - 1, 1, h - 1), SCE_GS_CLAMP_1);
    AppendQuad(otw, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_1);
    AppendQuad(otw, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
    AppendQuad(otw, 0, SCE_GS_TEXFLUSH);
    AppendQuad(otw, SCE_GS_SET_TEX0(tbp, tbw, psm, tw, th, 0, 1, 0, 0, 0, 0, 1), SCE_GS_TEX0_1);
    AppendQuad(otw, SCE_GS_SET_TEXA(0, 0, 0x80), SCE_GS_TEXA);
    for (u32 i = 0; i < fbw; i++) {
        AppendQuad(otw, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, env_h - 1), SCE_GS_SCISSOR_1);
        AppendQuad(otw, SCE_GS_SET_UV(8, 8), SCE_GS_UV);
        AppendQuad(otw, SCE_GS_SET_XYZ(x << 4, y << 4, 0xFFFFFF), SCE_GS_XYZ3);
        AppendQuad(otw, SCE_GS_SET_UV((w << 4) + 9, (h << 4) + 9), SCE_GS_UV);
        AppendQuad(otw, SCE_GS_SET_XYZ((x + env_w) << 4, (y + env_h) << 4, 0xFFFFFF), SCE_GS_XYZ2);
    }

    if (tex) {
        AppendQuad(otw, SCE_GS_SET_FRAME(FILTER::mEnv.fbp[2], fbw, psm, 0xFFFFFF), SCE_GS_FRAME_1);
        AppendQuad(otw, 0, SCE_GS_TEXFLUSH);
        AppendQuad(otw, SCE_GS_SET_CLAMP(2, 2, 0, env_w - 1, 1, env_h - 1), SCE_GS_CLAMP_1);
        AppendQuad(otw, SCE_GS_SET_PRIM(6, 0, 0, 0, 0, 0, 0, 0, 0), SCE_GS_PRIM);
        AppendQuad(otw, SCE_GS_SET_RGBAQ(0, 0, 0, 0, 0x3F800000), SCE_GS_RGBAQ);
        AppendQuad(otw, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_1);
        for (u32 i = 0; i < fbw; i++) {
            AppendQuad(otw, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, env_h - 1), SCE_GS_SCISSOR_1);
            AppendQuad(otw, SCE_GS_SET_XYZ(x << 4, y << 4, 0xFFFFFF), SCE_GS_XYZ3);
            AppendQuad(otw, SCE_GS_SET_XYZ((x + env_w) << 4, (y + env_h) << 4, 0xFFFFFF), SCE_GS_XYZ2);
        }
        /* the alpha of the texture is written as it is, not multiplied */
        tex->tex0 = (tex->tex0 & ~((u64)3 << 35)) | ((u64)1 << 35);
        AppendQuad(otw, tex->tex0, SCE_GS_TEX0_1);
        AppendQuad(otw, SCE_GS_SET_SCISSOR(0, env_w - 1, 0, env_h - 1), SCE_GS_SCISSOR_1);
        AppendQuad(otw, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
        AppendQuad(otw, SCE_GS_SET_PRIM(4, 0, 1, 0, 0, 0, 0, 0, 0), SCE_GS_PRIM);
        if (tex->field_0x06 & 1) {
            AppendST(otw, st[0].y, st[0].x);
            AppendQuad(otw, SCE_GS_SET_XYZ((u16)vtx[0][0], (u16)vtx[0][1], 0xFFFFFF), SCE_GS_XYZ3);
            AppendST(otw, st[1].y, st[1].x);
            AppendQuad(otw, SCE_GS_SET_XYZ((u16)vtx[1][0], (u16)vtx[1][1], 0xFFFFFF), SCE_GS_XYZ3);
            AppendST(otw, st[3].y, st[3].x);
            AppendQuad(otw, SCE_GS_SET_XYZ((u16)vtx[3][0], (u16)vtx[3][1], 0xFFFFFF), SCE_GS_XYZ2);
            AppendST(otw, st[2].y, st[2].x);
            AppendQuad(otw, SCE_GS_SET_XYZ((u16)vtx[2][0], (u16)vtx[2][1], 0xFFFFFF), SCE_GS_XYZ2);
        } else {
            AppendST(otw, st[0].x, st[0].y);
            AppendQuad(otw, SCE_GS_SET_XYZ((u16)vtx[0][0], (u16)vtx[0][1], 0xFFFFFF), SCE_GS_XYZ3);
            AppendST(otw, st[1].x, st[1].y);
            AppendQuad(otw, SCE_GS_SET_XYZ((u16)vtx[1][0], (u16)vtx[1][1], 0xFFFFFF), SCE_GS_XYZ3);
            AppendST(otw, st[3].x, st[3].y);
            AppendQuad(otw, SCE_GS_SET_XYZ((u16)vtx[3][0], (u16)vtx[3][1], 0xFFFFFF), SCE_GS_XYZ2);
            AppendST(otw, st[2].x, st[2].y);
            AppendQuad(otw, SCE_GS_SET_XYZ((u16)vtx[2][0], (u16)vtx[2][1], 0xFFFFFF), SCE_GS_XYZ2);
        }
        tex->tex0 = tex->tex0 & ~((u64)3 << 35);
    }

    u32 num = EndGif(otw, gif_tag, 1);
    AddTag(dma_tag, DMA_TAG(num, 1), VIF_FLUSHE, VIF_DIRECT(num));

    u64 tex0 = SCE_GS_SET_TEX0(FILTER::mEnv.tbp[2], fbw, 0, env_tw, env_th, 1, 0, 0, 0, 0, 0, 1);
    PS2TEX::tex_current += 0x20;
    u64 offset = ps2gl.xyoffset;
    u32 nop = 0;
    AppendQuad(otw, DMA_CNT(5), nop, VIF_DIRECT(5));
    AppendQuad(otw, SCE_GIF_SET_TAG(4, 1, 0, 0, 0, 1), 0xE);
    AppendQuad(otw, 0, SCE_GS_TEXFLUSH);
    AppendQuad(otw, offset, SCE_GS_XYOFFSET_1);
    AppendQuad(otw, SCE_GS_SET_SCISSOR(0, 511, 0, 447), SCE_GS_SCISSOR_1);
    AppendQuad(otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
    return tex0;
}

/* The picture behind the unit becomes its texture, with the alpha of the texture when there are corners. */
int IdTexSetShimmer(u8 id, u32 no, ID_UNIT* unit, int (*vtx)[4], tagVec* st)
{
    TEXHeader** tex;
    u64 tex0;

    if (vtx && st) {
        g_pIdTexSys->GetTexObj(id, no, &tex);
        PS2TEX::BuildTex(*tex, &unit->field_0x180, 1);
        tex0 = create_screen_tex(&unit->field_0x180, *tex, vtx, st);
    } else {
        tex0 = create_screen_tex(&unit->field_0x180, NULL, NULL, NULL);
    }
    u32 nop = 0;
    u64 zero = 0;
    AppendQuad(&unit->field_0x180, DMA_CNT(9), VIF_FLUSH, VIF_DIRECT(5));
    AppendQuad(&unit->field_0x180, SCE_GIF_SET_TAG(4, 1, 0, 0, 0, 1), 0xE);
    u16 fbw = 8;
    AppendQuad(&unit->field_0x180, SCE_GS_SET_FRAME(0x70, fbw, 0, 0xFF000000), SCE_GS_FRAME_1);
    AppendQuad(&unit->field_0x180, SCE_GS_SET_ZBUF(0xE0, SCE_GS_PSMZ24, 1), SCE_GS_ZBUF_1);
    AppendQuad(&unit->field_0x180, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_1);
    AppendQuad(&unit->field_0x180, SCE_GS_SET_CLAMP(0, 0, 0x3F0, 0, 0x3F0, 0), SCE_GS_CLAMP_1);
    AppendQuad(&unit->field_0x180, nop, nop, VIF_FLUSHA, VIF_DIRECT(3));
    AppendQuad(&unit->field_0x180, SCE_GIF_SET_TAG(2, 1, 0, 0, 0, 1), 0xE);
    AppendQuad(&unit->field_0x180, zero, SCE_GS_TEXFLUSH);
    AppendQuad(&unit->field_0x180, tex0, SCE_GS_TEX0_1);
    return 0;
}
