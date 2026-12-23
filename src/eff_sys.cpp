#include "eff_sys.h"
#include "coord.h"
#include "esp.h"
#include "esp_array.h"
#include "esp_call.h"
#include "esp_efm.h"
#include "esp_sub.h"
#include "espgen.h"
#include "est.h"
#include "geometry.h"
#include "global.h"
#include "TexRender.h"
#include "ps2global.h"
#include "light.h"
#include "filter.h"
#include "libc.h"
#include "libdma.h"
#include "libgraph.h"
#include "main_mem.h"
#include "model.h"
#include "new.h"
#include "ps2_dealtim2.h"
#include "ps2otw.h"
#include "ps2vif1.h"
#include "view.h"
#include "vu0math.h"
#include "vu0packet.h"

#define ESP_SYSTEM_SIZE 0x9C00
#define CORE_KIND_SYSTEM 0x5F /* the kinds below are given out by no one */

cEsp g_DmyEsp;
cCoord g_EffParentWorld;
cCoord* pEffParentWorld;
cEspSystem* g_pEspSys;

/* The number of a file of effects by its name, for the tools.
   GUESS: the game removed this function; known is only the list of the names. */
u32 EspGetFileNo(const char* name)
{
    u32 no = 0;

#define FILE_NO(str)              \
    if (strcmp(name, str) == 0) { \
        return no;                \
    }                             \
    no++;

    FILE_NO("CORE") FILE_NO("ROOM") FILE_NO("EM3A") FILE_NO("PL00") FILE_NO("PL01") FILE_NO("PL02")
    FILE_NO("PL03") FILE_NO("PL04") FILE_NO("PL05") FILE_NO("PL06") FILE_NO("PL07") FILE_NO("PL0A")
    FILE_NO("PL0B") FILE_NO("PL0D") FILE_NO("PL0E") FILE_NO("PL0F") FILE_NO("EM10") FILE_NO("EM12")
    FILE_NO("EM15") FILE_NO("EM16") FILE_NO("EM17") FILE_NO("EM18") FILE_NO("EM19") FILE_NO("EM1A")
    FILE_NO("EM1B") FILE_NO("EM20") FILE_NO("EM22") FILE_NO("EM23") FILE_NO("EM24") FILE_NO("EM25")
    FILE_NO("EM26") FILE_NO("EM27") FILE_NO("EM28") FILE_NO("EM29") FILE_NO("EM2A") FILE_NO("EM2B")
    FILE_NO("EM2C") FILE_NO("EM2D") FILE_NO("EM2E") FILE_NO("EM2F") FILE_NO("EM30") FILE_NO("EM31")
    FILE_NO("EM32") FILE_NO("EM34") FILE_NO("EM35") FILE_NO("EM36") FILE_NO("EM38") FILE_NO("EM39")
    FILE_NO("EM3B") FILE_NO("EM3C") FILE_NO("EM3D") FILE_NO("EM3E") FILE_NO("EM3F") FILE_NO("EM4E")
    FILE_NO("EM4B") FILE_NO("WEP00") FILE_NO("WEP01") FILE_NO("WEP02") FILE_NO("WEP03") FILE_NO("WEP04")
    FILE_NO("WEP05") FILE_NO("WEP06") FILE_NO("WEP07") FILE_NO("WEP08") FILE_NO("WEP09") FILE_NO("WEP0A")
    FILE_NO("WEP0B") FILE_NO("WEP0C") FILE_NO("WEP0D") FILE_NO("WEP0E") FILE_NO("WEP0F") FILE_NO("WEP10")
    FILE_NO("WEP11") FILE_NO("WEP12") FILE_NO("WEP13") FILE_NO("WEP14") FILE_NO("WEP15") FILE_NO("WEP16")
    FILE_NO("WEP17") FILE_NO("WEP18") FILE_NO("WEP19") FILE_NO("WEP26") FILE_NO("WEP27") FILE_NO("WEP28")
    FILE_NO("WEP29") FILE_NO("WEP30") FILE_NO("WEP33") FILE_NO("WEP51") FILE_NO("ET00") FILE_NO("ET01")
    FILE_NO("ET02") FILE_NO("ET03") FILE_NO("ET04") FILE_NO("ET05") FILE_NO("ET06") FILE_NO("ET07")
    FILE_NO("ET08") FILE_NO("ET09") FILE_NO("ET0A") FILE_NO("ET0B") FILE_NO("ET0C") FILE_NO("ET0D")
    FILE_NO("ET0E") FILE_NO("ET0F") FILE_NO("ET10") FILE_NO("ET11") FILE_NO("ET12") FILE_NO("ET13")
    FILE_NO("ET14") FILE_NO("ET15") FILE_NO("ET16") FILE_NO("ET17") FILE_NO("ET18") FILE_NO("ET19")
    FILE_NO("ET1A") FILE_NO("ET1B") FILE_NO("ET1C") FILE_NO("ET1D") FILE_NO("ET1E") FILE_NO("ET1F")
    FILE_NO("ET20") FILE_NO("ET21") FILE_NO("ET22") FILE_NO("ET23") FILE_NO("ET24") FILE_NO("ET25")
    FILE_NO("ET26") FILE_NO("ET27") FILE_NO("ET28") FILE_NO("ET29") FILE_NO("ET2A") FILE_NO("ET2B")
    FILE_NO("ET2C") FILE_NO("ET2D") FILE_NO("ET2E") FILE_NO("ET2F") FILE_NO("ET30") FILE_NO("ET31")
    FILE_NO("ET32") FILE_NO("ET33") FILE_NO("ET34") FILE_NO("ET35") FILE_NO("ET36") FILE_NO("ET37")
    FILE_NO("ET38") FILE_NO("ET39") FILE_NO("ET3A") FILE_NO("ET3B") FILE_NO("ET3C") FILE_NO("ET3D")
    FILE_NO("ET3E") FILE_NO("ET3F") FILE_NO("ET40") FILE_NO("ET41") FILE_NO("ET42") FILE_NO("ET43")
    FILE_NO("ET44") FILE_NO("ET45") FILE_NO("ET46") FILE_NO("ET47") FILE_NO("ET48") FILE_NO("ET49")
    FILE_NO("ET4A") FILE_NO("ET4B") FILE_NO("ET4C") FILE_NO("ET4D") FILE_NO("ET4E") FILE_NO("ET4F")
    FILE_NO("ET50") FILE_NO("ET51") FILE_NO("ET52") FILE_NO("ET53") FILE_NO("ET54") FILE_NO("ET55")
    FILE_NO("ET56") FILE_NO("ET57") FILE_NO("ET58") FILE_NO("ET59") FILE_NO("ET5A") FILE_NO("ET5B")
    FILE_NO("ET5C") FILE_NO("ET5D") FILE_NO("ET5E") FILE_NO("ET5F") FILE_NO("ET60") FILE_NO("ET61")
    FILE_NO("ET62") FILE_NO("ET63") FILE_NO("ET64") FILE_NO("ET65") FILE_NO("ET66") FILE_NO("ET67")
    FILE_NO("ET68") FILE_NO("ET69") FILE_NO("ET6A") FILE_NO("ET6B") FILE_NO("ET6C") FILE_NO("ET6D")
    FILE_NO("ET6E") FILE_NO("ET6F") FILE_NO("EV00") FILE_NO("EV01") FILE_NO("EV02") FILE_NO("EV03")
    FILE_NO("OBM1F") FILE_NO("OBM2B") FILE_NO("OBM34") FILE_NO("OBM4C") FILE_NO("OBM66") FILE_NO("OBM83")
    FILE_NO("SUBSCR") FILE_NO("DEBUG")

#undef FILE_NO

    return no;
}

static const char* no_file_name = "NONE";

static u32 move_loop = 0;

/* The part of a file that its table of offsets gives */
#define EspFileAdr(file, no) ((void*)((u8*)(file) + ((u32*)(file))[no]))

/* A file that begins with the number of its parts and their offsets */
struct ESP_PART_FILE {
    u32 num;
    u32 offset[1];
};

#define EspPartAdr(file, no) ((void*)((u8*)(file) + ((ESP_PART_FILE*)(file))->offset[no]))

static int EspTexDataSet(TEXPalette* tpl, cAnm* anm, u8 id, u32 file);
static int EspEstDataSet(void* adr, SST_TABLE* table, u32 file);
static int EspSstDataSet(void* adr, SST_TABLE* table, u32 file);
static int EspPathDataSet(void* adr, SST_TABLE* table, u32 file);
static int EspEfmDataSet(void* adr, void* tpl, u32* motion, u32* data, u8 id, u32 file);
static int EspTexDataRelease(u32 file);
static int EspEstDataRelease(u32 file);
static int EspSstDataRelease(u32 file);
static int EspPathDataRelease(u32 file);
static int EspEfmDataRelease(u32 file);
static void EspCoreKindInit();
static int EspCoreKindCk(u8 no);
static void EspCoreKindOn(u8 no);
static void EspCoreKindOff(u8 no);
static int EffAreaStateCk(u32 no);
static void EffAreaStateSet(u32 no, int on);

void EspInit()
{
    g_pEspSys = NULL;
    EspFuncTblInit();
    EffSetId();
}

void EspRoomInit()
{
    EffCrearRoomSeFunc();
    g_pEspSys = (cEspSystem*)mem_alloc(ESP_SYSTEM_SIZE, NULL, 0, true, 13, 16);
    memset(g_pEspSys, 0, ESP_SYSTEM_SIZE);
    cEspSystem* sys = g_pEspSys;
    if (View.zfar == 1000000.0f) {
        _esp_l_box = View.frustum;
    }
    sys->area_state = 0;
    EffSetFinalCol(0xFF, 0xFF, 0xFF, 0xFF);
    g_pEspSys->dmy_esp = &g_DmyEsp;
    pEffParentWorld = &g_EffParentWorld;
    PSMTXIdentity(g_EffParentWorld.field_0x10);
    sys->esp_array = NULL;
    sys->field_0x9b44 = CORE_KIND_SYSTEM;
    EspCoreKindInit();
    for (u32 i = 0; i < CORE_KIND_SYSTEM; i++) {
        EspCoreKindOn(i);
    }
    sys->sst_disp_flag = 0xFFFFFFFF;
    u32 i;
    ESP_TEX* tex = sys->tex;
    for (i = 0; i < 256; i++, tex++) {
        tex->file = ESP_FILE_NONE;
    }
    ESP_EFM* efm = sys->efm;
    for (i = 0; i < 256; i++, efm++) {
        efm->file = ESP_FILE_NONE;
    }
    ESP_FILE* est = sys->est_data;
    for (i = 0; i < ESP_FILE_NUM; i++, est++) {
        est->tex_no = ESP_FILE_NONE;
    }
    ESP_FILE* sst = sys->est_file;
    for (i = 0; i < ESP_FILE_NUM; i++, sst++) {
        sst->tex_no = ESP_FILE_NONE;
    }
    ESP_FILE* path = sys->path_file;
    for (i = 0; i < ESP_FILE_NUM; i++, path++) {
        path->tex_no = ESP_FILE_NONE;
    }
    EspDataLoad(DataAdr(pG->field_0x50, 5), EST_COMMON, ESP_DATALOAD_FLG_0);
    EspDataLoad(DataAdr(pG->field_0x50, 20), EST_CORE, ESP_DATALOAD_FLG_0);
    move_loop = 200;
    cModel** list = EspEvModList;
    for (i = 0; i < 128; i++, list++) {
        *list = NULL;
    }
    if (pG->room_no == 0x316) {
        sys->field_0x9b46 = 1;
    }
}

/* Gives num places one behind the other in the table of the textures. */
TEXHeader** EspPullTexObj(u32 num)
{
    cEspSystem* sys = g_pEspSys;
    u32 cnt = 0;
    u32 top = 0;
    while (cnt != num) {
        if (!sys->GetTexObjFlag(top + cnt)) {
            cnt++;
        } else {
            top++;
            cnt = 0;
        }
        if (top + cnt >= ESP_TEX_OBJ_NUM) {
            return NULL;
        }
    }
    TEXHeader** obj = &sys->tex_obj[top];
    for (u32 i = 0; i < num; i++) {
        sys->SetTexObjFlag(top + i, 1);
    }
    return obj;
}

/* Takes over what an effect file holds: textures, effects, the effects of the areas, ways, models. */
int EspDataLoad(u32 adr, u32 no, ESP_DATALOAD_FLG flg)
{
    cEspSystem* sys = g_pEspSys;
    u32* data = (u32*)adr;
    if (data == NULL) {
        return 0;
    }
    if (sys->file_cnt[no] < 200) {
        sys->file_cnt[no]++;
    }
    if (sys->file_cnt[no] != 1) {
        int ret = 0;
        if (flg != ESP_DATALOAD_FLG_1) {
            ret = 1;
        }
        return ret;
    }
    if (data[0] != 11) {
        return 0;
    }
    u32 i;
    if (data[1]) {
        SST_TABLE* table = (SST_TABLE*)EspFileAdr(data, 1);
        u32* tpl = (u32*)EspFileAdr(data, 6);
        u32* anm = (u32*)EspFileAdr(data, 7);
        for (i = 0; i < table->num; i++) {
            EspTexDataSet((TEXPalette*)EspFileAdr(tpl, i + 1), (cAnm*)EspFileAdr(anm, i + 1), table->line[i].no, no);
        }
    }
    if (data[2]) {
        EspEstDataSet(EspFileAdr(data, 8), (SST_TABLE*)EspFileAdr(data, 2), no);
    }
    if (data[3]) {
        EspSstDataSet(EspFileAdr(data, 9), (SST_TABLE*)EspFileAdr(data, 3), no);
    }
    if (data[4]) {
        EspPathDataSet(EspFileAdr(data, 10), (SST_TABLE*)EspFileAdr(data, 4), no);
    }
    if (data[5]) {
        SST_TABLE* table = (SST_TABLE*)EspFileAdr(data, 5);
        u32* efm = (u32*)EspFileAdr(data, 11);
        for (i = 0; i < table->num; i++) {
            u32* p = (u32*)EspFileAdr(efm, i + 1);
            u32* motion = p[3] ? (u32*)EspFileAdr(p, 3) : NULL;
            u32* sub = p[4] ? (u32*)EspFileAdr(p, 4) : NULL;
            EspEfmDataSet(EspFileAdr(p, 1), EspFileAdr(p, 2), motion, sub, table->line[i].no, no);
        }
    }
    return 1;
}

int EffAreaDataLoad(u32 adr)
{
    cEspSystem* sys = g_pEspSys;
    if (sys->sst_area) {
        return 0;
    }
    sys->sst_area = (SST_AREA_DATA*)adr;
    return 1;
}

/* once = 1: only when no one else has loaded the file too */
int EspDataRelease(u32 file, int once, int)
{
    cEspSystem* sys = g_pEspSys;
    u8* cnt = sys->file_cnt;
    if (cnt[file] == 0) {
        return 0;
    }
    cnt[file]--;
    if (once == 1) {
        if (cnt[file]) {
            return 1;
        }
    } else {
        cnt[file] = 0;
    }
    EspTexDataRelease(file);
    EspEstDataRelease(file);
    EspSstDataRelease(file);
    EspPathDataRelease(file);
    EspEfmDataRelease(file);
    return 1;
}

ESP_TEX* EspGetTexWk(u8 id, int)
{
    ESP_TEX* tex = &g_pEspSys->tex[id];
    return tex->file == ESP_FILE_NONE ? NULL : tex;
}

/* Calls the packet with the settings, then switches the depth off for writing. */
static inline void EspTexPacket(OTW* otw)
{
    u32 nop = 0;
    AppendQuad(otw, DMA_CALL(PS2VIF1::gs_setting), 0);
    AppendQuad(otw, DMA_CNT(3), nop, VIF_DIRECT(3));
    AppendQuad(otw, SCE_GIF_SET_TAG(2, 1, 0, 0, 0, 1), 0xE);
    AppendQuad(otw, SCE_GS_SET_ZBUF(0xE0, SCE_GS_PSMZ24, 1), SCE_GS_ZBUF_1);
}

u16 EspTexSet(u8 id, u32 no, cEsp* esp)
{
    TEXHeader** tex = EspGetTexObj(id, no);
    PS2TEX::BuildTex(*tex, &esp->otw, 0);
    esp->otw.Open();
    EspTexPacket(&esp->otw);
    AppendQuad(&esp->otw, (*tex)->tex0, SCE_GS_TEX0_1);
    esp->otw.Close();
    return (*tex)->field_0x06;
}

/* The picture behind the effect becomes its texture, moved by the texture of the effect. */
int EspTexSetShimmer(u8 id, u32 no, cEsp* esp, int (*vtx)[4], tagVec* st, int num)
{
    u64 tex0;
    if (num > 0) {
        int sci_vtx[10][4];
        Vec sci_st[10];
        EspGetScissorPos(sci_vtx, sci_st, num, 1);
        TEXHeader** tex = EspGetTexObj(id, no);
        PS2TEX::BuildTex(*tex, &esp->otw, 0);
        esp->otw.Open();
        tex0 = create_screen_tex_sci(esp, *tex, sci_vtx, sci_st, num);
    } else if (vtx && st) {
        TEXHeader** tex = EspGetTexObj(id, no);
        PS2TEX::BuildTex(*tex, &esp->otw, 0);
        esp->otw.Open();
        tex0 = create_screen_tex(esp, *tex, vtx, st);
    } else {
        esp->otw.Open();
        tex0 = create_screen_tex(esp, NULL, NULL, NULL);
    }
    EspTexPacket(&esp->otw);
    AppendQuad(&esp->otw, tex0, SCE_GS_TEX0_1);
    esp->otw.Close();
    return 0;
}

TEXHeader** EspGetTexObj(u8 id, u32 no)
{
    ESP_TEX* tex = &g_pEspSys->tex[id];
    if (tex->file == ESP_FILE_NONE) {
        return NULL;
    }
    return &tex->obj[no];
}

int EspGetTplAddr(u8 id, u32* adr)
{
    ESP_TEX* tex = &g_pEspSys->tex[id];
    if (tex->file == ESP_FILE_NONE) {
        return 0;
    }
    *adr = (u32)tex->tpl;
    return 1;
}

int EspGetAnmAddr(u8 id, cAnm** anm)
{
    ESP_TEX* tex = &g_pEspSys->tex[id];
    if (tex->file == ESP_FILE_NONE) {
        return 0;
    }
    *anm = tex->anm;
    return 1;
}

int EspChkTexId(u8 id) { return g_pEspSys->tex[id].file != ESP_FILE_NONE; }

static int EspTexDataSet(TEXPalette* tpl, cAnm* anm, u8 id, u32 file)
{
    ESP_TEX* tex = &g_pEspSys->tex[id];
    if (tex->file != ESP_FILE_NONE) {
        return 0;
    }
    PS2TEX::Assign(tpl);
    tex->num = tpl->num;
    tex->obj = EspPullTexObj(tex->num);
    if (tex->obj == NULL) {
        return 0;
    }
    tex->tpl = tpl;
    tex->anm = anm;
    tex->file = file;
    TEXHeader* header = tpl->header;
    for (u32 i = 0; i < tex->num; i++) {
        tex->obj[i] = header++;
    }
    return 1;
}

static int EspEstDataSet(void* adr, SST_TABLE* table, u32 file)
{
    cEspSystem* sys = g_pEspSys;
    if (file >= ESP_FILE_NUM) {
        return 0;
    }
    ESP_FILE* p = &sys->est_data[file];
    if (p->tex_no != ESP_FILE_NONE) {
        return 0;
    }
    p->adr = adr;
    p->sub = table;
    p->tex_no = file;
    return 1;
}

/* The place of this number in the table; -1 = not there */
static inline u32 EspTableSearch(SST_TABLE* table, u32 no)
{
    u32 ret = 0xFFFFFFFF;
    for (u32 i = 0; i < table->num; i++) {
        if (table->line[i].no == (u16)no) {
            ret = i;
            break;
        }
    }
    return ret;
}

cEspSeqHead* EspGetEstAddr(u32 file, u8 id, int)
{
    cEspSystem* sys = g_pEspSys;
    if (file >= ESP_FILE_NUM) {
        return NULL;
    }
    ESP_FILE* p = &sys->est_data[file];
    if (p->tex_no == ESP_FILE_NONE) {
        return NULL;
    }
    u32 no = EspTableSearch((SST_TABLE*)p->sub, id);
    if (no != 0xFFFFFFFF) {
        return (cEspSeqHead*)EspPartAdr(p->adr, no);
    }
    return NULL;
}

tagPATH_HEADER* EspGetPathAddr(u32 file, u8 id)
{
    cEspSystem* sys = g_pEspSys;
    if (file >= ESP_FILE_NUM) {
        return NULL;
    }
    ESP_FILE* p = &sys->path_file[file];
    if (p->tex_no == ESP_FILE_NONE) {
        return NULL;
    }
    u32 no = EspTableSearch((SST_TABLE*)p->sub, id);
    if (no == 0xFFFFFFFF) {
        return NULL;
    }
    return (tagPATH_HEADER*)EspPartAdr(p->adr, no);
}

static int EspSstDataSet(void* adr, SST_TABLE* table, u32 file)
{
    cEspSystem* sys = g_pEspSys;
    if (file >= ESP_FILE_NUM) {
        return 0;
    }
    ESP_FILE* p = &sys->est_file[file];
    if (p->tex_no != ESP_FILE_NONE) {
        return 0;
    }
    p->adr = adr;
    p->sub = table;
    p->tex_no = file;
    return 1;
}

static int EspPathDataSet(void* adr, SST_TABLE* table, u32 file)
{
    cEspSystem* sys = g_pEspSys;
    if (file >= ESP_FILE_NUM) {
        return 0;
    }
    ESP_FILE* p = &sys->path_file[file];
    if (p->tex_no != ESP_FILE_NONE) {
        return 0;
    }
    p->adr = adr;
    p->sub = table;
    p->tex_no = file;
    return 1;
}

static int EspEfmDataSet(void* adr, void* tpl, u32* motion, u32* data, u8 id, u32 file)
{
    cEspSystem* sys = g_pEspSys;
    if (file >= ESP_FILE_NUM) {
        return 0;
    }
    ESP_EFM* efm = &sys->efm[id];
    if (efm->file == ESP_FILE_NONE) {
        efm->adr = adr;
        efm->tpl = tpl;
        efm->motion = motion;
        efm->field_0x0c = data;
        efm->file = file;
        return 1;
    }
    return 0;
}

static int EspTexDataRelease(u32 file)
{
    cEspSystem* sys = g_pEspSys;
    ESP_TEX* tex = sys->tex;
    for (u32 i = 0; i < 256; i++, tex++) {
        if (tex->file == file) {
            tex->file = ESP_FILE_NONE;
            u32 top = tex->obj - sys->tex_obj;
            for (u32 no = top; no < top + tex->num; no++) {
                sys->SetTexObjFlag(no, 0);
            }
        }
    }
    return 1;
}

static int EspEstDataRelease(u32 file)
{
    cEspSystem* sys = g_pEspSys;
    for (u32 i = 0; i < ESP_FILE_NUM; i++) {
        ESP_FILE* p = &sys->est_data[i];
        if (p->tex_no == file) {
            p->tex_no = ESP_FILE_NONE;
        }
    }
    return 1;
}

static int EspSstDataRelease(u32 file)
{
    cEspSystem* sys = g_pEspSys;
    for (u32 i = 0; i < ESP_FILE_NUM; i++) {
        ESP_FILE* p = &sys->est_file[i];
        if (p->tex_no == file) {
            p->tex_no = ESP_FILE_NONE;
        }
    }
    return 1;
}

static int EspPathDataRelease(u32 file)
{
    cEspSystem* sys = g_pEspSys;
    for (u32 i = 0; i < ESP_FILE_NUM; i++) {
        ESP_FILE* p = &sys->path_file[i];
        if (p->tex_no == file) {
            p->tex_no = ESP_FILE_NONE;
        }
    }
    return 1;
}

static int EspEfmDataRelease(u32 file)
{
    cEspSystem* sys = g_pEspSys;
    for (u32 i = 0; i < 256; i++) {
        ESP_EFM* efm = &sys->efm[i];
        if (efm->file == file) {
            efm->file = ESP_FILE_NONE;
        }
    }
    return 1;
}

int EspGetEfmAddr(u8 id, u32* adr, u32* tpl)
{
    ESP_EFM* efm = &g_pEspSys->efm[id];
    if (efm->file == ESP_FILE_NONE) {
        return 0;
    }
    *adr = (u32)efm->adr;
    *tpl = (u32)efm->tpl;
    return 1;
}

int EspGetEfmTplAddr(u8 id, u32* tpl)
{
    ESP_EFM* efm = &g_pEspSys->efm[id];
    if (efm->file == ESP_FILE_NONE) {
        return 0;
    }
    *tpl = (u32)efm->tpl;
    return 1;
}

int EspGetEfmMotAddr(u8 id, u32 no, u32* adr)
{
    ESP_EFM* efm = &g_pEspSys->efm[id];
    if (efm->file == ESP_FILE_NONE) {
        return 0;
    }
    u32* motion = efm->motion;
    if (motion == NULL) {
        return 0;
    }
    if (no >= motion[0]) {
        return 0;
    }
    *adr = (u32)EspPartAdr(motion, no);
    return 1;
}

static void EspCoreKindInit()
{
    cEspSystem* sys = g_pEspSys;
    for (u32 i = 0; i < 32; i++) {
        sys->core_kind_flag[i] = 0;
    }
}

static int EspCoreKindCk(u8 no)
{
    cEspSystem* sys = g_pEspSys;
    u8 bit = 1 << (no & 7);
    if (sys->core_kind_flag[no >> 3] & bit) {
        return 1;
    }
    return 0;
}

static void EspCoreKindOn(u8 no)
{
    cEspSystem* sys = g_pEspSys;
    EspCoreKindCk(no);
    u8 bit = 1 << (no & 7);
    sys->core_kind_flag[no >> 3] |= bit;
}

static void EspCoreKindOff(u8 no)
{
    cEspSystem* sys = g_pEspSys;
    EspCoreKindCk(no);
    u32 idx = no >> 3;
    u8 bit = 1 << (no & 7);
    sys->core_kind_flag[idx] &= ~bit;
}

/* A kind of effects that no one else uses, to remove them together; 0 = none left */
int EspPullCoreKind()
{
    u8 ret = 0;
    for (u32 i = 0; i < 0xFF; i++) {
        if (!EspCoreKindCk(i)) {
            EspCoreKindOn(i);
            ret = i;
            break;
        }
    }
    return ret != 0xFF ? ret : 0;
}

int EspPushCoreKind(u8 no)
{
    EspCoreKindOff(no);
    return 1;
}

int cEspSystem::GetTexObjFlag(u32 no)
{
    if (no >= ESP_TEX_OBJ_NUM) {
        return 0;
    }
    return (tex_obj_flag[no >> 3] >> (no & 7)) & 1;
}

void cEspSystem::SetTexObjFlag(u32 no, int on)
{
    u8 bit = 1 << (no & 7);
    if (on == 1) {
        tex_obj_flag[no >> 3] |= bit;
    } else {
        tex_obj_flag[no >> 3] &= ~bit;
    }
}

int EspGenGetMoveLoop() { return move_loop; }

void EspGenSetMoveLoop(u32 num) { move_loop = num; }

/* Moves the effects of a room so often before it is shown. */
void EspGenLoopMove()
{
    if (move_loop > 0x400) {
        move_loop = 0x400;
    }
    for (u32 i = 0; i < move_loop; i++) {
        EspgenMove();
        EspMove();
        LightMgr.move();
    }
    move_loop = 0;
}

int EffIsSetFinalCol() { return g_pEspSys->no_final_col; }

void EffGetFinalCol(_GXColor& col)
{
    cEspSystem* sys = g_pEspSys;
    col.r = sys->final_col.r;
    col.g = sys->final_col.g;
    col.b = sys->final_col.b;
    col.a = sys->final_col.a;
}

void EffSetFinalCol(u8 r, u8 g, u8 b, u8 a)
{
    cEspSystem* sys = g_pEspSys;
    sys->final_col.r = r;
    sys->final_col.g = g;
    sys->final_col.b = b;
    sys->final_col.a = a;
    u64 col = *(u32*)&sys->final_col;
    if (col == 0xFFFFFFFF) {
        sys->no_final_col = 1;
    } else {
        sys->no_final_col = 0;
    }
}

static int EffAreaStateCk(u32 no)
{
    if (g_pEspSys->area_state & (1 << no)) {
        return 1;
    }
    return 0;
}

static void EffAreaStateSet(u32 no, int on)
{
    cEspSystem* sys = g_pEspSys;
    u32 bit = 1 << no;
    if (on == 1) {
        sys->area_state |= bit;
    } else {
        sys->area_state &= ~bit;
    }
}

int EffGetAreaState(u32 no) { return EffAreaStateCk(no); }

/* Shows the effects of an area of the room, or removes them. */
void EffSetAreaState(u32 no, int on)
{
    if (EffAreaStateCk(no) != on) {
        if (on) {
            SstSet(EST_ROOM, no, (ESP_CORE_KIND)(no + 12), 0, 47, 0);
        } else {
            EffectEspDelete(0, no + 12, NULL, NULL);
            EffectEspgenDelete(0, no + 12, NULL);
            EffectEfmDelete(0, no + 12, NULL);
        }
        EffAreaStateSet(no, on);
    }
}

int EffGetToolState() { return g_pEspSys->tool_state; }

void EffClearToolState() { g_pEspSys->tool_state = 0; }

void EffSetToolStateCallBack(u8 no, void (*on)(), void (*off)())
{
    cEspSystem* sys = g_pEspSys;
    sys->tool_on_func[no] = on;
    sys->tool_off_func[no] = off;
}

void EffCallToolStateCallBack()
{
    cEspSystem* sys = g_pEspSys;
    if (EffGetToolState() & 3) {
        if (sys->tool_on_func[0]) {
            sys->tool_on_func[0]();
        }
    } else {
        if (sys->tool_off_func[0]) {
            sys->tool_off_func[0]();
        }
    }
}

/* Makes a model of the room one that effects can use. */
void RoomEfmRegist(cModel* model, u8 id)
{
    EspEfmDataSet(model->model_info->model_data, model->model_info->tex_palette, NULL, NULL, id, EST_ROOM);
}

/* AddST with the pointer in a variable of its own while the quadword is written. */
static inline void AppendSTReg(OTW* otw, f32 s, f32 t)
{
    u128* p = otw->vif1_ptr;
    u64 reg = SCE_GS_ST;
    AddST<const f32&>(p, s, t, reg);
    otw->vif1_ptr = p;
}

/* Writes the DMA tag and the GIF tag for everything behind them. */
static inline void EndTags(OTW* otw, u64* dma_tag, u64* gif_tag, u32 eop, u64 adr)
{
    u32 num = ((u32)otw->vif1_ptr - (u32)gif_tag) >> 4;
    AddQuad(gif_tag, SCE_GIF_SET_TAG(num - 1, eop, 0, 0, 0, 1), 0xE);
    AddTag(dma_tag, DMA_TAG(num, 1) | adr, VIF_FLUSHE, VIF_DIRECT(num));
}

/* Copies the screen into a buffer, and with tex its alpha over it, to be drawn as a texture; gives its TEX0. */
u64 create_screen_tex(cEsp* esp, TEXHeader* tex, int (*vtx)[4], tagVec* st)
{
    u16 tbp = 0xE00;
    u16 tbw = 8;
    u16 fbw = FILTER::mEnv.fbw;
    u16 tw = 9;
    u16 th = 9;
    u16 env_tw = FILTER::mEnv.tw;
    u16 env_th = FILTER::mEnv.th;
    u16 w = 512;
    u16 h = 448;
    u16 x = 0x700;
    u16 y = 0x720;
    u32 zbp = 0xE0;
    u32 zpsm = SCE_GS_PSMZ24;
    u16 psm = 0;
    u16 env_w = FILTER::mEnv.width;
    u16 env_h = FILTER::mEnv.height;
    u64* dma_tag = BeginTag(&esp->otw);
    u64* gif_tag = BeginTag(&esp->otw);

    if (esp->flag & 0x10000) {
        int no = -1;
        if (esp->core.field_0x00 & 8) {
            no = 0;
        } else if (esp->core.field_0x00 & 0x10) {
            no = 1;
        } else if (esp->core.field_0x00 & 0x20) {
            no = 2;
        } else if (esp->core.field_0x00 & 0x40) {
            no = 3;
        } else if (esp->core.field_0x00 & 0x80) {
            no = 4;
        }
        if (no >= 0) {
            TexRenderMng* rnd = GetTexRenderMgrAddr(no);
            if (rnd && rnd->tbp) {
                w = rnd->width;
                tbp = rnd->addr;
                h = rnd->height;
                tbw = w / 64;
                tw = Calc_twh(w);
                th = Calc_twh(h);
            }
        }
    }

    AppendQuad(&esp->otw, SCE_GS_SET_FRAME(FILTER::mEnv.fbp[2], fbw, 0, 0), SCE_GS_FRAME_1);
    AppendQuad(&esp->otw, SCE_GS_SET_ZBUF(zbp, zpsm, 1), SCE_GS_ZBUF_1);
    AppendQuad(&esp->otw, SCE_GS_SET_XYOFFSET(x << 4, y << 4), SCE_GS_XYOFFSET_1);
    AppendQuad(&esp->otw, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_1);
    AppendQuad(&esp->otw, SCE_GS_SET_PRIM(6, 0, 1, 0, 0, 0, 1, 0, 0), SCE_GS_PRIM);
    AppendQuad(&esp->otw, SCE_GS_SET_CLAMP(2, 2, 0, w - 1, 1, h - 1), SCE_GS_CLAMP_1);
    AppendQuad(&esp->otw, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_1);
    AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
    AppendQuad(&esp->otw, 0, SCE_GS_TEXFLUSH);
    AppendQuad(&esp->otw, SCE_GS_SET_TEX0(tbp, tbw, psm, tw, th, 0, 1, 0, 0, 0, 0, 1), SCE_GS_TEX0_1);
    AppendQuad(&esp->otw, SCE_GS_SET_TEXA(0, 0, 0x80), SCE_GS_TEXA);
    for (u32 i = 0; i < fbw; i++) {
        AppendQuad(&esp->otw, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, env_h - 1), SCE_GS_SCISSOR_1);
        AppendQuad(&esp->otw, SCE_GS_SET_UV(8, 8), SCE_GS_UV);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ(x << 4, y << 4, 0xFFFFFF), SCE_GS_XYZ3);
        AppendQuad(&esp->otw, SCE_GS_SET_UV((w << 4) + 9, (h << 4) + 9), SCE_GS_UV);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((x + env_w) << 4, (y + env_h) << 4, 0xFFFFFF), SCE_GS_XYZ2);
    }

    if (tex) {
        AppendQuad(&esp->otw, SCE_GS_SET_FRAME(FILTER::mEnv.fbp[2], fbw, psm, 0xFFFFFF), SCE_GS_FRAME_1);
        AppendQuad(&esp->otw, 0, SCE_GS_TEXFLUSH);
        AppendQuad(&esp->otw, SCE_GS_SET_CLAMP(2, 2, 0, env_w - 1, 1, env_h - 1), SCE_GS_CLAMP_1);
        AppendQuad(&esp->otw, SCE_GS_SET_PRIM(6, 0, 0, 0, 0, 0, 0, 0, 0), SCE_GS_PRIM);
        AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(0, 0, 0, 0, 0x3F800000), SCE_GS_RGBAQ);
        AppendQuad(&esp->otw, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_1);
        for (u32 i = 0; i < fbw; i++) {
            AppendQuad(&esp->otw, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, env_h - 1), SCE_GS_SCISSOR_1);
            AppendQuad(&esp->otw, SCE_GS_SET_XYZ(x << 4, y << 4, 0xFFFFFF), SCE_GS_XYZ3);
            AppendQuad(&esp->otw, SCE_GS_SET_XYZ((x + env_w) << 4, (y + env_h) << 4, 0xFFFFFF), SCE_GS_XYZ2);
        }
        /* the alpha of the texture is written as it is, not multiplied */
        tex->tex0 = (tex->tex0 & ~((u64)3 << 35)) | ((u64)1 << 35);
        AppendQuad(&esp->otw, tex->tex0, SCE_GS_TEX0_1);
        AppendQuad(&esp->otw, SCE_GS_SET_SCISSOR(0, env_w - 1, 0, env_h - 1), SCE_GS_SCISSOR_1);
        AppendQuad(&esp->otw, SCE_GS_SET_PRIM(4, 0, 1, 0, 0, 0, 0, 0, 0), SCE_GS_PRIM);
        if (esp->field_0x13 == 1) {
            AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, *(u32*)&st[0].w), SCE_GS_RGBAQ);
            if (tex->field_0x06 & 1) {
                AppendSTReg(&esp->otw, st[0].y, st[0].x);
            } else {
                AppendSTReg(&esp->otw, st[0].x, st[0].y);
            }
            AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)vtx[0][0], (u16)vtx[0][1], 0xFFFFFF), SCE_GS_XYZ3);
            AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, *(u32*)&st[1].w), SCE_GS_RGBAQ);
            if (tex->field_0x06 & 1) {
                AppendSTReg(&esp->otw, st[1].y, st[1].x);
            } else {
                AppendSTReg(&esp->otw, st[1].x, st[1].y);
            }
            AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)vtx[1][0], (u16)vtx[1][1], 0xFFFFFF), SCE_GS_XYZ3);
            AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, *(u32*)&st[3].w), SCE_GS_RGBAQ);
            if (tex->field_0x06 & 1) {
                AppendSTReg(&esp->otw, st[3].y, st[3].x);
            } else {
                AppendSTReg(&esp->otw, st[3].x, st[3].y);
            }
            AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)vtx[3][0], (u16)vtx[3][1], 0xFFFFFF), SCE_GS_XYZ2);
            AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, *(u32*)&st[2].w), SCE_GS_RGBAQ);
            if (tex->field_0x06 & 1) {
                AppendSTReg(&esp->otw, st[2].y, st[2].x);
            } else {
                AppendSTReg(&esp->otw, st[2].x, st[2].y);
            }
            AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)vtx[2][0], (u16)vtx[2][1], 0xFFFFFF), SCE_GS_XYZ2);
        } else {
            AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
            if (tex->field_0x06 & 1) {
                AppendSTReg(&esp->otw, st[0].y, st[0].x);
            } else {
                AppendSTReg(&esp->otw, st[0].x, st[0].y);
            }
            AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)vtx[0][0], (u16)vtx[0][1], 0xFFFFFF), SCE_GS_XYZ3);
            if (tex->field_0x06 & 1) {
                AppendSTReg(&esp->otw, st[1].y, st[1].x);
            } else {
                AppendSTReg(&esp->otw, st[1].x, st[1].y);
            }
            AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)vtx[1][0], (u16)vtx[1][1], 0xFFFFFF), SCE_GS_XYZ3);
            if (tex->field_0x06 & 1) {
                AppendSTReg(&esp->otw, st[3].y, st[3].x);
            } else {
                AppendSTReg(&esp->otw, st[3].x, st[3].y);
            }
            AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)vtx[3][0], (u16)vtx[3][1], 0xFFFFFF), SCE_GS_XYZ2);
            if (tex->field_0x06 & 1) {
                AppendSTReg(&esp->otw, st[2].y, st[2].x);
            } else {
                AppendSTReg(&esp->otw, st[2].x, st[2].y);
            }
            AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)vtx[2][0], (u16)vtx[2][1], 0xFFFFFF), SCE_GS_XYZ2);
        }
        tex->tex0 = tex->tex0 & ~((u64)3 << 35);
    }

    u64 adr = 0;
    EndTags(&esp->otw, dma_tag, gif_tag, 1, adr);

    u64 tex0 = SCE_GS_SET_TEX0(FILTER::mEnv.tbp[2], fbw, 0, env_tw, env_th, 1, 0, 0, 0, 0, 0, 1);
    PS2TEX::tex_current += 0x20;
    u64 offset = ps2gl.xyoffset;
    u32 nop = 0;
    AppendQuad(&esp->otw, DMA_CNT(6), nop, VIF_DIRECT(6));
    AppendQuad(&esp->otw, SCE_GIF_SET_TAG(5, 1, 0, 0, 0, 1), 0xE);
    AppendQuad(&esp->otw, 0, SCE_GS_TEXFLUSH);
    AppendQuad(&esp->otw, offset, SCE_GS_XYOFFSET_1);
    AppendQuad(&esp->otw, SCE_GS_SET_SCISSOR(0, 511, 0, 447), SCE_GS_SCISSOR_1);
    AppendQuad(&esp->otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
    AppendQuad(&esp->otw, SCE_GS_SET_CLAMP(0, 0, 0x3F0, 0, 0x3F0, 0), SCE_GS_CLAMP_1);
    return tex0;
}

u64 create_screen_tex_sci(cEsp* esp, TEXHeader* tex, int (*vtx)[4], tagVec* st, int num)
{
    u16 tbp = 0xE00;
    u16 tbw = 8;
    u16 fbw = FILTER::mEnv.fbw;
    u16 tw = 9;
    u16 th = 9;
    u16 env_tw = FILTER::mEnv.tw;
    u16 env_th = FILTER::mEnv.th;
    u16 w = 512;
    u16 h = 448;
    u16 x = 0x700;
    u16 y = 0x720;
    u32 zbp = 0xE0;
    u32 zpsm = SCE_GS_PSMZ24;
    u16 psm = 0;
    u16 env_w = FILTER::mEnv.width;
    u16 env_h = FILTER::mEnv.height;
    u64* dma_tag = BeginTag(&esp->otw);
    u64* gif_tag = BeginTag(&esp->otw);

    if (esp->flag & 0x10000) {
        int no = -1;
        if (esp->core.field_0x00 & 8) {
            no = 0;
        } else if (esp->core.field_0x00 & 0x10) {
            no = 1;
        } else if (esp->core.field_0x00 & 0x20) {
            no = 2;
        } else if (esp->core.field_0x00 & 0x40) {
            no = 3;
        } else if (esp->core.field_0x00 & 0x80) {
            no = 4;
        }
        if (no >= 0) {
            TexRenderMng* rnd = GetTexRenderMgrAddr(no);
            if (rnd && rnd->tbp) {
                w = rnd->width;
                tbp = rnd->addr;
                h = rnd->height;
                tbw = w / 64;
                tw = Calc_twh(w);
                th = Calc_twh(h);
            }
        }
    }

    AppendQuad(&esp->otw, SCE_GS_SET_FRAME(FILTER::mEnv.fbp[2], fbw, 0, 0), SCE_GS_FRAME_1);
    AppendQuad(&esp->otw, SCE_GS_SET_ZBUF(zbp, zpsm, 1), SCE_GS_ZBUF_1);
    AppendQuad(&esp->otw, SCE_GS_SET_XYOFFSET(x << 4, y << 4), SCE_GS_XYOFFSET_1);
    AppendQuad(&esp->otw, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_1);
    AppendQuad(&esp->otw, SCE_GS_SET_PRIM(6, 0, 1, 0, 0, 0, 1, 0, 0), SCE_GS_PRIM);
    AppendQuad(&esp->otw, SCE_GS_SET_CLAMP(2, 2, 0, w - 1, 1, h - 1), SCE_GS_CLAMP_1);
    AppendQuad(&esp->otw, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_1);
    AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
    AppendQuad(&esp->otw, 0, SCE_GS_TEXFLUSH);
    AppendQuad(&esp->otw, SCE_GS_SET_TEX0(tbp, tbw, psm, tw, th, 0, 1, 0, 0, 0, 0, 1), SCE_GS_TEX0_1);
    AppendQuad(&esp->otw, SCE_GS_SET_TEXA(0, 0, 0x80), SCE_GS_TEXA);
    for (u32 i = 0; i < fbw; i++) {
        AppendQuad(&esp->otw, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, env_h - 1), SCE_GS_SCISSOR_1);
        AppendQuad(&esp->otw, SCE_GS_SET_UV(8, 8), SCE_GS_UV);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ(x << 4, y << 4, 0xFFFFFF), SCE_GS_XYZ3);
        AppendQuad(&esp->otw, SCE_GS_SET_UV((w << 4) + 9, (h << 4) + 9), SCE_GS_UV);
        AppendQuad(&esp->otw, SCE_GS_SET_XYZ((x + env_w) << 4, (y + env_h) << 4, 0xFFFFFF), SCE_GS_XYZ2);
    }

    if (tex) {
        AppendQuad(&esp->otw, SCE_GS_SET_FRAME(FILTER::mEnv.fbp[2], fbw, psm, 0xFFFFFF), SCE_GS_FRAME_1);
        AppendQuad(&esp->otw, 0, SCE_GS_TEXFLUSH);
        AppendQuad(&esp->otw, SCE_GS_SET_CLAMP(2, 2, 0, env_w - 1, 1, env_h - 1), SCE_GS_CLAMP_1);
        AppendQuad(&esp->otw, SCE_GS_SET_PRIM(6, 0, 0, 0, 0, 0, 0, 0, 0), SCE_GS_PRIM);
        AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(0, 0, 0, 0, 0x3F800000), SCE_GS_RGBAQ);
        AppendQuad(&esp->otw, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_1);
        for (u32 i = 0; i < fbw; i++) {
            AppendQuad(&esp->otw, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, env_h - 1), SCE_GS_SCISSOR_1);
            AppendQuad(&esp->otw, SCE_GS_SET_XYZ(x << 4, y << 4, 0xFFFFFF), SCE_GS_XYZ3);
            AppendQuad(&esp->otw, SCE_GS_SET_XYZ((x + env_w) << 4, (y + env_h) << 4, 0xFFFFFF), SCE_GS_XYZ2);
        }
        /* the alpha of the texture is written as it is, not multiplied */
        tex->tex0 = (tex->tex0 & ~((u64)3 << 35)) | ((u64)1 << 35);
        AppendQuad(&esp->otw, tex->tex0, SCE_GS_TEX0_1);
        AppendQuad(&esp->otw, SCE_GS_SET_SCISSOR(0, env_w - 1, 0, env_h - 1), SCE_GS_SCISSOR_1);
        AppendQuad(&esp->otw, SCE_GS_SET_PRIM(5, 0, 1, 0, 0, 0, 0, 0, 0), SCE_GS_PRIM);
        if (esp->field_0x13 == 1) {
            for (int i = 0; i < num; i++) {
                AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, *(u32*)&st[i].w), SCE_GS_RGBAQ);
                if (tex->field_0x06 & 1) {
                    AppendSTReg(&esp->otw, st[i].y, st[i].x);
                } else {
                    AppendSTReg(&esp->otw, st[i].x, st[i].y);
                }
                AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)vtx[i][0], (u16)vtx[i][1], 0xFFFFFF), SCE_GS_XYZ2);
            }
        } else {
            AppendQuad(&esp->otw, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000), SCE_GS_RGBAQ);
            for (int i = 0; i < num; i++) {
                if (tex->field_0x06 & 1) {
                    AppendSTReg(&esp->otw, st[i].y, st[i].x);
                } else {
                    AppendSTReg(&esp->otw, st[i].x, st[i].y);
                }
                AppendQuad(&esp->otw, SCE_GS_SET_XYZ((u16)vtx[i][0], (u16)vtx[i][1], 0xFFFFFF), SCE_GS_XYZ2);
            }
        }
        tex->tex0 = tex->tex0 & ~((u64)3 << 35);
    }

    u64 adr = 0;
    EndTags(&esp->otw, dma_tag, gif_tag, 1, adr);

    u64 tex0 = SCE_GS_SET_TEX0(FILTER::mEnv.tbp[2], fbw, 0, env_tw, env_th, 1, 0, 0, 0, 0, 0, 1);
    PS2TEX::tex_current += 0x20;
    u64 offset = ps2gl.xyoffset;
    u32 nop = 0;
    AppendQuad(&esp->otw, DMA_CNT(6), nop, VIF_DIRECT(6));
    AppendQuad(&esp->otw, SCE_GIF_SET_TAG(5, 1, 0, 0, 0, 1), 0xE);
    AppendQuad(&esp->otw, 0, SCE_GS_TEXFLUSH);
    AppendQuad(&esp->otw, offset, SCE_GS_XYOFFSET_1);
    AppendQuad(&esp->otw, SCE_GS_SET_SCISSOR(0, 511, 0, 447), SCE_GS_SCISSOR_1);
    AppendQuad(&esp->otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
    AppendQuad(&esp->otw, SCE_GS_SET_CLAMP(0, 0, 0x3F0, 0, 0x3F0, 0), SCE_GS_CLAMP_1);
    return tex0;
}
