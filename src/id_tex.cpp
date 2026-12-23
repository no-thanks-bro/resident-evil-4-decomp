#include "id_tex.h"
#include "id_sys.h"
#include "include_asm.h"
#include "libdma.h"
#include "libgraph.h"
#include "main_mem.h"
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

/* Copies the screen into a buffer, and with tex its alpha over it, to be drawn as a texture; gives its TEX0. */
u64 create_screen_tex(OTW* otw, TEXHeader* tex, int (*vtx)[4], tagVec* st);
INCLUDE_ASM(create_screen_tex__FP3OTWP9TEXHeaderPA3_iP6tagVec);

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
