#include "EtcModel.h"
#include "eff_sys.h"
#include "em_bar.h"
#include "em_barred.h"
#include "em_barrel.h"
#include "em_box.h"
#include "em_door.h"
#include "em_item.h"
#include "em_rack.h"
#include "em_switch.h"
#include "em_torch.h"
#include "em_window.h"
#include "et.h"
#include "global.h"
#include "libc.h"
#include "model.h"
#include "new.h"
#include "obj13.h"
#include "roomdata.h"

/* A file in the data file of the models: its data follow. */
struct ETC_FILE {
    u32 size;                        /* 0x00: up to the next one */
    u8 field_0x04[0x1c];             /* 0x04 */
    char name[0x20];                 /* 0x20 */
    u8 data[1];                      /* 0x40 */
};

struct ETC_FILE_HEAD {
    u32 num;                         /* 0x00 */
    u8 field_0x04[0x1c];             /* 0x04 */
    ETC_FILE file[1];                /* 0x20 */
};

/* The colors that are added to the models of a room, by the kind of the room */
static u8 amb_tbl0[ETC_AMB_KIND_MAX][3] = {
    { 0, 0, 0 }, { 150, 150, 150 }, { 0, 0, 0 }, { 150, 150, 150 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 90, 90, 90 }, { 0, 0, 0 }, { 50, 50, 50 }, { 32, 32, 32 }, { 32, 32, 32 },
    { 32, 32, 32 }, { 32, 32, 32 }, { 30, 30, 30 }, { 40, 40, 40 }, { 50, 50, 50 }, { 0, 0, 0 },
};
static u8 amb_tbl1[ETC_AMB_KIND_MAX][3] = {
    { 0, 0, 0 }, { 50, 50, 50 }, { 0, 0, 0 }, { 16, 16, 16 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 90, 90, 90 }, { 0, 0, 0 }, { 16, 16, 16 }, { 32, 32, 32 }, { 32, 32, 32 },
    { 32, 32, 32 }, { 32, 32, 32 }, { 30, 30, 30 }, { 40, 40, 40 }, { 50, 50, 50 }, { 0, 0, 0 },
};
static u8 amb_tbl2[ETC_AMB_KIND_MAX][3] = {
    { 0, 0, 0 }, { 45, 45, 45 }, { 0, 0, 0 }, { 40, 40, 40 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 90, 90, 90 }, { 0, 0, 0 }, { 30, 30, 30 }, { 32, 32, 32 }, { 32, 32, 32 },
    { 32, 32, 32 }, { 32, 32, 32 }, { 30, 30, 30 }, { 40, 40, 40 }, { 50, 50, 50 }, { 0, 0, 0 },
};
static u8 amb_tbl3[ETC_AMB_KIND_MAX][3] = {
    { 0, 0, 0 }, { 64, 64, 64 }, { 0, 0, 0 }, { 64, 64, 64 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 90, 90, 90 }, { 0, 0, 0 }, { 40, 40, 40 }, { 32, 32, 32 }, { 32, 32, 32 },
    { 32, 32, 32 }, { 32, 32, 32 }, { 30, 30, 30 }, { 40, 40, 40 }, { 50, 50, 50 }, { 0, 0, 0 },
};
static u8 amb_tbl4[ETC_AMB_KIND_MAX][3] = {
    { 0, 0, 0 }, { 80, 80, 80 }, { 0, 0, 0 }, { 80, 80, 80 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 90, 90, 90 }, { 0, 0, 0 }, { 70, 70, 70 }, { 32, 32, 32 }, { 40, 40, 40 },
    { 20, 20, 20 }, { 32, 32, 32 }, { 30, 30, 30 }, { 40, 40, 40 }, { 50, 50, 50 }, { 0, 0, 0 },
};

static cEtcTbl etcTbl[ETC_MODEL_MAX];
static u32 etcKindWork[ETC_KIND_MAX];     /* a word for each kind: only cleared here */
static u32 etcDasAddr;
static u32 etcNoMax;

/* The model with this number, if it is of the kind id */
int getRoomEtc(u32 no, ETCMODEL_ID id, void** out, int log)
{
    cEtcTbl* tbl = &etcTbl[no];

    *out = NULL;
    if (!tbl->isAlive()) {
        return 0;
    }
    if (id == tbl->set->id) {
        *out = tbl->model;
        return 1;
    }
    return 0;
}

static u32 getEtcId(u32 no)
{
    cEtcTbl* tbl = &etcTbl[no];

    if (!tbl->isAlive()) {
        return ETC_KIND_MAX;
    }
    return tbl->set->id;
}

/* The address of a file by its name */
u32 GetEtcAddr(u32 head, char* name)
{
    ETC_FILE_HEAD* p = (ETC_FILE_HEAD*)head;
    ETC_FILE* file = p->file;

    for (u32 i = 0; i < p->num; i++) {
        if (strcmp(file->name, name) == 0) {
            return (u32)file->data;
        }
        file = (ETC_FILE*)((u8*)file + file->size);
    }
    return 0;
}

static inline void etcTblInit()
{
    u32 i;

    for (i = 0; i < ETC_MODEL_MAX; i++) {
        etcTbl[i].Init();
    }
    for (i = 0; i < ETC_KIND_MAX; i++) {
        etcKindWork[i] = 0;
    }
    etcNoMax = 0;
    etcDasAddr = 0;
}

void EtcModelInit()
{
    etcTblInit();
}

void EtcModelRoomInit()
{
    etcTblInit();
}

int EtcModelDataLoad(u32 adr)
{
    etcDasAddr = adr;
    return 1;
}

static int etcModelSet(ETS_DATA* set);

int EtcModelListSet(u32 adr)
{
    ETS_HEAD* head = (ETS_HEAD*)adr;
    ETS_DATA* set = head->data;

    for (u32 i = 0; i < head->num; i++) {
        if (etcModelSet(&set[i]) == 1) {
            if (etcNoMax < set[i].no) {
                etcNoMax = set[i].no;
            }
        }
    }
    return 1;
}

int Et01_init(u32 file, ETS_DATA* set, void** out)
{
    u32 tpl;

    EspDataLoad(GetEtcAddr(file, "et01.eff"), EFF_ET00 + 0x01, ESP_DATALOAD_FLG_0);
    u32 bin = GetEtcAddr(file, "et0100.bin");
    if (EspGetEfmTplAddr(4, &tpl)) {
        cEmBox* box = SetBox(bin, tpl, &set->pos, &set->ang, 0, set->no);
        if (box) {
            box->setEff(EFF_ET00 + 0x01);
            box->setNoSuspend(1);
            *out = box;
            return 1;
        }
    }
    return 0;
}

int Et02_init(u32 file, ETS_DATA* set, void** out)
{
    u32 tpl;

    EspDataLoad(GetEtcAddr(file, "et02.eff"), EFF_ET00 + 0x02, ESP_DATALOAD_FLG_0);
    u32 bin = GetEtcAddr(file, "et0200.bin");
    if (EspGetEfmTplAddr(4, &tpl)) {
        cEmBox* box = SetBox(bin, tpl, &set->pos, &set->ang, 1, set->no);
        if (box) {
            box->setEff(EFF_ET00 + 0x02);
            box->setNoSuspend(1);
            *out = box;
            return 1;
        }
    }
    return 0;
}

int Et03_init(u32 file, ETS_DATA* set, void** out)
{
    u32 tpl;

    EspDataLoad(GetEtcAddr(file, "et03.eff"), EFF_ET00 + 0x03, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    u32 bin = GetEtcAddr(file, "et0300.bin");
    if (EspGetEfmTplAddr(0xA, &tpl)) {
        cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 0, set->no);
        if (door) {
            door->setEff(EFF_ET00 + 0x03);
            door->setNoSuspend(1);
            door->setYarare();
            *out = door;
            return 1;
        }
    }
    return 0;
}

int Et04_init(u32 file, ETS_DATA* set, void** out)
{
    u32 tpl;

    EspDataLoad(GetEtcAddr(file, "et04.eff"), EFF_ET00 + 0x04, ESP_DATALOAD_FLG_0);
    u32 bin = GetEtcAddr(file, "et0400.bin");
    if (EspGetEfmTplAddr(0, &tpl)) {
        cEmRack* rack = SetRack(bin, tpl, &set->pos, &set->ang, 0, set->no);
        if (rack) {
            rack->setEff(EFF_ET00 + 0x04);
            rack->setNoSuspend(1);
            *out = rack;
            return 1;
        }
    }
    return 0;
}

int Et05_init(u32 file, ETS_DATA* set, void** out)
{
    u32 tpl;

    EspDataLoad(GetEtcAddr(file, "et05.eff"), EFF_ET00 + 0x05, ESP_DATALOAD_FLG_0);
    u32 bin = GetEtcAddr(file, "et0500.bin");
    if (EspGetEfmTplAddr(3, &tpl)) {
        cEmRack* rack = SetRack(bin, tpl, &set->pos, &set->ang, 1, set->no);
        if (rack) {
            rack->setEff(EFF_ET00 + 0x05);
            rack->setNoSuspend(1);
            *out = rack;
            return 1;
        }
    }
    return 0;
}

int Et15_init(u32 file, ETS_DATA* set, void** out)
{
    EspDataLoad(GetEtcAddr(file, "et15.eff"), EFF_ET00 + 0x15, ESP_DATALOAD_FLG_0);
    u32 bin = GetEtcAddr(file, "et1500.bin");
    u32 tpl = GetEtcAddr(file, "et1500.tpl");
    cEmRack* rack = SetRack(bin, tpl, &set->pos, &set->ang, 2, set->no);
    if (rack == NULL) {
        return 0;
    }
    rack->setEff(EFF_ET00 + 0x15);
    rack->setNoSuspend(1);
    *out = rack;
    return 1;
}

int Et06_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et0600.bin");
    u32 tpl = GetEtcAddr(file, "et0600.tpl");
    cObjLadder* ladder = SetLadder(bin, tpl, &set->pos, &set->ang, set->no);
    if (ladder == NULL) {
        return 0;
    }
    u32 data[20];

    EspDataLoad(GetEtcAddr(file, "et06.eff"), EFF_ET00 + 0x06, ESP_DATALOAD_FLG_0);
    data[0] = GetEtcAddr(file, "pl00017.fcv");
    data[1] = GetEtcAddr(file, "pl00018.fcv");
    data[2] = GetEtcAddr(file, "pl00019.fcv");
    data[3] = GetEtcAddr(file, "pl00020.fcv");
    data[4] = GetEtcAddr(file, "pl00021.fcv");
    data[5] = GetEtcAddr(file, "pl00024.fcv");
    data[6] = GetEtcAddr(file, "et06000.fcv");
    data[7] = GetEtcAddr(file, "et06001.fcv");
    data[8] = GetEtcAddr(file, "et06002.fcv");
    data[9] = GetEtcAddr(file, "pl00025.fcv");
    data[10] = GetEtcAddr(file, "et06003.fcv");
    data[11] = GetEtcAddr(file, "et060000.seq");
    data[12] = GetEtcAddr(file, "et060010.seq");
    data[13] = GetEtcAddr(file, "et060020.seq");
    data[14] = GetEtcAddr(file, "et060030.seq");
    data[15] = GetEtcAddr(file, "et060031.seq");
    data[16] = GetEtcAddr(file, "pl01106.fcv");
    data[17] = GetEtcAddr(file, "pl01107.fcv");
    data[18] = GetEtcAddr(file, "pl01108.fcv");
    data[19] = GetEtcAddr(file, "pl01118.fcv");
    ladder->setMotion(data);
    ladder->setLadderInfo(6, 0);
    ladder->setNoSuspend(1);
    *out = ladder;
    return 1;
}

int Et08_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et0800.bin");
    u32 tpl = GetEtcAddr(file, "et0800.tpl");
    cObjLadder* ladder = SetLadder(bin, tpl, &set->pos, &set->ang, set->no);
    if (ladder == NULL) {
        return 0;
    }
    u32 data[20];

    EspDataLoad(GetEtcAddr(file, "et08.eff"), EFF_ET00 + 0x08, ESP_DATALOAD_FLG_0);
    data[0] = GetEtcAddr(file, "pl00017.fcv");
    data[1] = GetEtcAddr(file, "pl00018.fcv");
    data[2] = GetEtcAddr(file, "pl00019.fcv");
    data[3] = GetEtcAddr(file, "pl00020.fcv");
    data[4] = GetEtcAddr(file, "pl00021.fcv");
    data[5] = GetEtcAddr(file, "pl00024.fcv");
    data[6] = GetEtcAddr(file, "et06000.fcv");
    data[7] = GetEtcAddr(file, "et06001.fcv");
    data[8] = GetEtcAddr(file, "et06002.fcv");
    data[9] = GetEtcAddr(file, "pl00025.fcv");
    data[10] = GetEtcAddr(file, "et06003.fcv");
    data[11] = GetEtcAddr(file, "et060000.seq");
    data[12] = GetEtcAddr(file, "et060010.seq");
    data[13] = GetEtcAddr(file, "et060020.seq");
    data[14] = GetEtcAddr(file, "et060030.seq");
    data[15] = GetEtcAddr(file, "et060031.seq");
    data[16] = GetEtcAddr(file, "pl01106.fcv");
    data[17] = GetEtcAddr(file, "pl01107.fcv");
    data[18] = GetEtcAddr(file, "pl01108.fcv");
    data[19] = GetEtcAddr(file, "pl01118.fcv");
    ladder->setMotion(data);
    ladder->setLadderInfo(8, 1);
    ladder->setNoSuspend(1);
    *out = ladder;
    return 1;
}

int Et09_init(u32 file, ETS_DATA* set, void** out)
{
    EspDataLoad(GetEtcAddr(file, "et09.eff"), EFF_ET00 + 0x09, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm4c.eff"), EFF_OBM4C, ESP_DATALOAD_FLG_0);
    u32 bin = GetEtcAddr(file, "et0900.bin");
    u32 tpl = GetEtcAddr(file, "et0900.tpl");
    cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 3, set->no);
    if (door == NULL) {
        return 0;
    }
    door->setEff(EFF_ET00 + 0x09);
    door->setNoSuspend(1);
    bin = GetEtcAddr(file, "obm4c00.bin");
    tpl = GetEtcAddr(file, "obm4c00.tpl");
    door->setChain(bin, tpl);
    *out = door;
    return 1;
}

int Et0a_init(u32 file, ETS_DATA* set, void** out)
{
    u32 tpl;

    EspDataLoad(GetEtcAddr(file, "et0a.eff"), EFF_ET00 + 0x0A, ESP_DATALOAD_FLG_0);
    u32 bin = GetEtcAddr(file, "et0a00.bin");
    if (EspGetEfmTplAddr(0x4B, &tpl)) {
        cEmTorch* torch = SetTorch(bin, tpl, &set->pos, &set->ang, 5, set->no);
        if (torch) {
            torch->setEff(EFF_ET00 + 0x0A);
            torch->setNoSuspend(1);
            *out = torch;
            return 1;
        }
    }
    return 0;
}

int Et0b_init(u32 file, ETS_DATA* set, void** out)
{
    u32 tpl;

    EspDataLoad(GetEtcAddr(file, "et0b.eff"), EFF_ET00 + 0x0B, ESP_DATALOAD_FLG_0);
    u32 bin = GetEtcAddr(file, "et0b00.bin");
    if (EspGetEfmTplAddr(0xD, &tpl)) {
        cEmTorch* torch = SetTorch(bin, tpl, &set->pos, &set->ang, 1, set->no);
        if (torch) {
            torch->setEff(EFF_ET00 + 0x0B);
            torch->setNoSuspend(1);
            *out = torch;
            return 1;
        }
    }
    return 0;
}

int Et0c_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et0c00.bin");
    u32 tpl = GetEtcAddr(file, "et0c00.tpl");
    cEmTorch* torch = SetTorch(bin, tpl, &set->pos, &set->ang, 2, set->no);
    if (torch == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et0c.eff"), EFF_ET00 + 0x0C, ESP_DATALOAD_FLG_0);
    torch->setEff(EFF_ET00 + 0x0C);
    torch->setNoSuspend(1);
    *out = torch;
    return 1;
}

int Et0d_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et0d00.bin");
    u32 tpl = GetEtcAddr(file, "et0d00.tpl");
    cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 1, set->no);
    if (door == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et0d.eff"), EFF_ET00 + 0x0D, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    door->setEff(EFF_ET00 + 0x0D);
    door->setNoSuspend(1);
    *out = door;
    return 1;
}

int Et10_init(u32 file, ETS_DATA* set, void** out)
{
    u32 tpl;

    EspDataLoad(GetEtcAddr(file, "et10.eff"), EFF_ET00 + 0x10, ESP_DATALOAD_FLG_0);
    u32 bin = GetEtcAddr(file, "et1000.bin");
    if (EspGetEfmTplAddr(0xF, &tpl)) {
        cEmTorch* torch = SetTorch(bin, tpl, &set->pos, &set->ang, 4, set->no);
        if (torch) {
            torch->setEff(EFF_ET00 + 0x10);
            torch->setNoSuspend(1);
            *out = torch;
            return 1;
        }
    }
    return 0;
}

int Et0e_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et0e00.bin");
    u32 tpl = GetEtcAddr(file, "et0e00.tpl");
    cEmSwitch* sw = SetEmSwitch(bin, tpl, &set->pos, &set->ang, set->no);
    if (sw == NULL) {
        return 0;
    }
    sw->setNoSuspend(1);
    *out = sw;
    return 1;
}

int Et0f_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et0f00.bin");
    u32 tpl = GetEtcAddr(file, "et0f00.tpl");
    cEmBarred* barred = SetEmBarred(bin, tpl, &set->pos, &set->ang, set->no, 1);
    if (barred == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et0f.eff"), EFF_ET00 + 0x0F, ESP_DATALOAD_FLG_0);
    barred->setEff(EFF_ET00 + 0x0F);
    *out = barred;
    return 1;
}

int Et11_init(u32 file, ETS_DATA* set, void** out)
{
    u32 tpl;

    EspDataLoad(GetEtcAddr(file, "et11.eff"), EFF_ET00 + 0x11, ESP_DATALOAD_FLG_0);
    u32 bin = GetEtcAddr(file, "et1100.bin");
    if (EspGetEfmTplAddr(9, &tpl)) {
        cEmBox* box = SetBox(bin, tpl, &set->pos, &set->ang, 3, set->no);
        if (box) {
            box->setEff(EFF_ET00 + 0x11);
            box->setNoSuspend(1);
            *out = box;
            return 1;
        }
    }
    return 0;
}

int Et12_init(u32 file, ETS_DATA* set, void** out)
{
    u32 tpl;

    EspDataLoad(GetEtcAddr(file, "et12.eff"), EFF_ET00 + 0x12, ESP_DATALOAD_FLG_0);
    u32 bin = GetEtcAddr(file, "et1200.bin");
    if (EspGetEfmTplAddr(0xB, &tpl)) {
        cEmBarrel* barrel = SetBarrel(bin, tpl, &set->pos, &set->ang, 0, set->no);
        if (barrel) {
            barrel->setEff(EFF_ET00 + 0x12);
            barrel->setNoSuspend(1);
            *out = barrel;
            return 1;
        }
    }
    return 0;
}

int Et13_init(u32 file, ETS_DATA* set, void** out)
{
    u32 tpl;

    EspDataLoad(GetEtcAddr(file, "et13.eff"), EFF_ET00 + 0x13, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    u32 bin = GetEtcAddr(file, "et1300.bin");
    if (EspGetEfmTplAddr(0xC, &tpl)) {
        cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 0, set->no);
        if (door) {
            door->setEff(EFF_ET00 + 0x13);
            door->setNoSuspend(1);
            door->setYarare();
            *out = door;
            return 1;
        }
    }
    return 0;
}

int Et14_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et1400.bin");
    u32 tpl = GetEtcAddr(file, "et1400.tpl");
    cEmTorch* torch = SetTorch(bin, tpl, &set->pos, &set->ang, 0, set->no);
    if (torch == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et14.eff"), EFF_ET00 + 0x14, ESP_DATALOAD_FLG_0);
    torch->setEff(EFF_ET00 + 0x14);
    torch->setNoSuspend(1);
    *out = torch;
    return 1;
}

int Et16_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et1600.bin");
    u32 tpl = GetEtcAddr(file, "et1600.tpl");
    cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 1, set->no);
    if (door == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et16.eff"), EFF_ET00 + 0x16, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    door->setEff(EFF_ET00 + 0x16);
    door->setNoSuspend(1);
    *out = door;
    return 1;
}

int Et17_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et1700.bin");
    u32 tpl = GetEtcAddr(file, "et1700.tpl");
    cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 1, set->no);
    if (door == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et17.eff"), EFF_ET00 + 0x17, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    door->setEff(EFF_ET00 + 0x17);
    door->setNoSuspend(1);
    *out = door;
    return 1;
}

int Et18_init(u32 file, ETS_DATA* set, void** out)
{
    u32 tpl;

    EspDataLoad(GetEtcAddr(file, "et18.eff"), EFF_ET00 + 0x18, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    u32 bin = GetEtcAddr(file, "et1800.bin");
    if (EspGetEfmTplAddr(0x1E, &tpl)) {
        cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 0, set->no);
        if (door) {
            door->setEff(EFF_ET00 + 0x18);
            door->setNoSuspend(1);
            door->setYarare();
            *out = door;
            return 1;
        }
    }
    return 0;
}

int Et19_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et1400.bin");
    u32 tpl = GetEtcAddr(file, "et1400.tpl");
    cEmTorch* torch = SetTorch(bin, tpl, &set->pos, &set->ang, 0, set->no);
    if (torch == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et19.eff"), EFF_ET00 + 0x19, ESP_DATALOAD_FLG_0);
    torch->setEff(EFF_ET00 + 0x19);
    torch->setNoSuspend(1);
    *out = torch;
    return 1;
}

int Et1a_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et1a00.bin");
    u32 tpl = GetEtcAddr(file, "et1a00.tpl");
    cEmItem* item = SetEmItem(bin, tpl, &set->pos, &set->ang, 1, set->no);
    if (item == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et1a.eff"), EFF_ET00 + 0x1A, ESP_DATALOAD_FLG_0);
    item->setEff(EFF_ET00 + 0x1A);
    item->setNoSuspend(1);
    *out = item;
    return 1;
}

int Et1b_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et1b00.bin");
    u32 tpl = GetEtcAddr(file, "et1b00.tpl");
    cEmBarred* barred = SetEmBarred(bin, tpl, &set->pos, &set->ang, set->no, 0);
    if (barred == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et0f.eff"), EFF_ET00 + 0x0F, ESP_DATALOAD_FLG_0);
    barred->setEff(EFF_ET00 + 0x0F);
    *out = barred;
    return 1;
}

int Et1c_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et1c00.bin");
    u32 tpl = GetEtcAddr(file, "et1c00.tpl");
    cEmTorch* torch = SetTorch(bin, tpl, &set->pos, &set->ang, 2, set->no);
    if (torch == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et1c.eff"), EFF_ET00 + 0x1C, ESP_DATALOAD_FLG_0);
    torch->setEff(EFF_ET00 + 0x1C);
    torch->setNoSuspend(1);
    *out = torch;
    return 1;
}

int Et1e_init(u32 file, ETS_DATA* set, void** out)
{
    u32 tpl;

    EspDataLoad(GetEtcAddr(file, "et11.eff"), EFF_ET00 + 0x11, ESP_DATALOAD_FLG_0);
    u32 bin = GetEtcAddr(file, "et1e00.bin");
    if (EspGetEfmTplAddr(9, &tpl)) {
        cEmBox* box = SetBox(bin, tpl, &set->pos, &set->ang, 5, set->no);
        if (box) {
            box->setEff(EFF_ET00 + 0x11);
            box->setNoSuspend(1);
            *out = box;
            return 1;
        }
    }
    return 0;
}

int Et1f_init(u32 file, ETS_DATA* set, void** out)
{
    EspDataLoad(GetEtcAddr(file, "et1f.eff"), EFF_ET00 + 0x1F, ESP_DATALOAD_FLG_0);
    u32 bin = GetEtcAddr(file, "et1f00.bin");
    u32 tpl = GetEtcAddr(file, "et1f00.tpl");
    cEmBox* box = SetBox(bin, tpl, &set->pos, &set->ang, 4, set->no);
    if (box == NULL) {
        return 0;
    }
    box->setEff(EFF_ET00 + 0x1F);
    box->setNoSuspend(1);
    *out = box;
    return 1;
}

int Et20_init(u32 file, ETS_DATA* set, void** out)
{
    u32 tpl;

    EspDataLoad(GetEtcAddr(file, "et20.eff"), EFF_ET00 + 0x20, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    u32 bin = GetEtcAddr(file, "et2000.bin");
    if (EspGetEfmTplAddr(0x27, &tpl)) {
        cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 0, set->no);
        if (door) {
            door->setEff(EFF_ET00 + 0x20);
            door->setNoSuspend(1);
            door->setYarare();
            *out = door;
            return 1;
        }
    }
    return 0;
}

int Et21_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et2100.bin");
    u32 tpl = GetEtcAddr(file, "et2100.tpl");
    cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 1, set->no);
    if (door == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et21.eff"), EFF_ET00 + 0x21, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    door->setEff(EFF_ET00 + 0x21);
    door->setNoSuspend(1);
    *out = door;
    return 1;
}

int Et22_init(u32 file, ETS_DATA* set, void** out)
{
    u32 tpl;

    EspDataLoad(GetEtcAddr(file, "et22.eff"), EFF_ET00 + 0x22, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    u32 bin = GetEtcAddr(file, "et2200.bin");
    if (EspGetEfmTplAddr(0x2C, &tpl)) {
        cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 0, set->no);
        if (door) {
            door->setEff(EFF_ET00 + 0x22);
            door->setNoSuspend(1);
            door->setYarare();
            *out = door;
            return 1;
        }
    }
    return 0;
}

int Et23_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et2300.bin");
    u32 tpl = GetEtcAddr(file, "et2300.tpl");
    cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 2, set->no);
    if (door == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et23.eff"), EFF_ET00 + 0x23, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    door->setEff(EFF_ET00 + 0x23);
    door->setNoSuspend(1);
    *out = door;
    return 1;
}

int Et24_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et2400.bin");
    u32 tpl = GetEtcAddr(file, "et2400.tpl");
    cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 1, set->no);
    if (door == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et24.eff"), EFF_ET00 + 0x24, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    door->setEff(EFF_ET00 + 0x24);
    door->setNoSuspend(1);
    *out = door;
    return 1;
}

int Et26_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et2600.bin");
    u32 tpl = GetEtcAddr(file, "et2600.tpl");
    cEmBarred* barred = SetEmBarred(bin, tpl, &set->pos, &set->ang, set->no, 2);
    if (barred == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et0f.eff"), EFF_ET00 + 0x0F, ESP_DATALOAD_FLG_0);
    barred->setEff(EFF_ET00 + 0x0F);
    *out = barred;
    return 1;
}

int Et27_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et2700.bin");
    u32 tpl = GetEtcAddr(file, "et2700.tpl");
    cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 6, set->no);
    if (door == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et27.eff"), EFF_ET00 + 0x27, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    door->setEff(EFF_ET00 + 0x27);
    door->setNoSuspend(1);
    *out = door;
    return 1;
}

int Et28_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et2800.bin");
    u32 tpl = GetEtcAddr(file, "et2800.tpl");
    cEmBarred* barred = SetEmBarred(bin, tpl, &set->pos, &set->ang, set->no, 3);
    if (barred == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et0f.eff"), EFF_ET00 + 0x0F, ESP_DATALOAD_FLG_0);
    barred->setEff(EFF_ET00 + 0x0F);
    *out = barred;
    return 1;
}

int Et2a_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et2a00.bin");
    u32 tpl = GetEtcAddr(file, "et2a00.tpl");
    cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 1, set->no);
    if (door == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et0d.eff"), EFF_ET00 + 0x2A, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    door->setEff(EFF_ET00 + 0x2A);
    door->setNoSuspend(1);
    *out = door;
    return 1;
}

int Et2b_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et2b00.bin");
    u32 tpl = GetEtcAddr(file, "et2b00.tpl");
    cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 1, set->no);
    if (door == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et0d.eff"), EFF_ET00 + 0x2B, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    door->setEff(EFF_ET00 + 0x2B);
    door->setNoSuspend(1);
    *out = door;
    return 1;
}

int Et2d_init(u32 file, ETS_DATA* set, void** out)
{
    u32 tpl;

    EspDataLoad(GetEtcAddr(file, "et2d.eff"), EFF_ET00 + 0x2D, ESP_DATALOAD_FLG_0);
    u32 bin = GetEtcAddr(file, "et2d00.bin");
    if (EspGetEfmTplAddr(0x44, &tpl)) {
        cEmBarrel* barrel = SetBarrel(bin, tpl, &set->pos, &set->ang, 2, set->no);
        if (barrel) {
            barrel->setEff(EFF_ET00 + 0x2D);
            barrel->setNoSuspend(1);
            *out = barrel;
            return 1;
        }
    }
    return 0;
}

int Et30_init(u32 file, ETS_DATA* set, void** out)
{
    EspDataLoad(GetEtcAddr(file, "et30.eff"), EFF_ET00 + 0x30, ESP_DATALOAD_FLG_0);
    u32 bin = GetEtcAddr(file, "et3000.bin");
    u32 tpl = GetEtcAddr(file, "et3000.tpl");
    cEmRack* rack = SetRack(bin, tpl, &set->pos, &set->ang, 3, set->no);
    if (rack == NULL) {
        return 0;
    }
    rack->setEff(EFF_ET00 + 0x30);
    rack->setNoSuspend(1);
    *out = rack;
    return 1;
}

int Et2e_init(u32 file, ETS_DATA* set, void** out)
{
    u32 tpl;

    EspDataLoad(GetEtcAddr(file, "et2e.eff"), EFF_ET00 + 0x2E, ESP_DATALOAD_FLG_0);
    u32 bin = GetEtcAddr(file, "et2e00.bin");
    if (EspGetEfmTplAddr(0x45, &tpl)) {
        cEmBox* box = SetBox(bin, tpl, &set->pos, &set->ang, 6, set->no);
        if (box) {
            u32 break_bin = GetEtcAddr(file, "et2e01.bin");
            box->setBreakModel(break_bin, tpl);
            box->setEff(EFF_ET00 + 0x2E);
            box->setNoSuspend(1);
            *out = box;
            return 1;
        }
    }
    return 0;
}

int Et2f_init(u32 file, ETS_DATA* set, void** out)
{
    u32 tpl;

    EspDataLoad(GetEtcAddr(file, "et2f.eff"), EFF_ET00 + 0x2F, ESP_DATALOAD_FLG_0);
    u32 bin = GetEtcAddr(file, "et2f00.bin");
    if (EspGetEfmTplAddr(0x46, &tpl)) {
        cEmBox* box = SetBox(bin, tpl, &set->pos, &set->ang, 7, set->no);
        if (box) {
            u32 break_bin = GetEtcAddr(file, "et2f01.bin");
            box->setBreakModel(break_bin, tpl);
            box->setEff(EFF_ET00 + 0x2F);
            box->setNoSuspend(1);
            *out = box;
            return 1;
        }
    }
    return 0;
}

int Et31_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et3100.bin");
    u32 tpl = GetEtcAddr(file, "et3100.tpl");
    cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 2, set->no);
    if (door == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et31.eff"), EFF_ET00 + 0x31, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    door->setEff(EFF_ET00 + 0x31);
    door->setNoSuspend(1);
    *out = door;
    return 1;
}

int Et32_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et3200.bin");
    u32 tpl = GetEtcAddr(file, "et3200.tpl");
    cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 4, set->no);
    if (door == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et32.eff"), EFF_ET00 + 0x32, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    door->setEff(EFF_ET00 + 0x32);
    door->setNoSuspend(1);
    door->setYarare();
    *out = door;
    return 1;
}

int Et33_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et3300.bin");
    u32 tpl = GetEtcAddr(file, "et3300.tpl");
    cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 1, set->no);
    if (door == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et0d.eff"), EFF_ET00 + 0x33, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    door->setEff(EFF_ET00 + 0x33);
    door->setNoSuspend(1);
    *out = door;
    return 1;
}

int Et34_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et3400.bin");
    u32 tpl = GetEtcAddr(file, "et3400.tpl");
    cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 1, set->no);
    if (door == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et0d.eff"), EFF_ET00 + 0x34, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    door->setEff(EFF_ET00 + 0x34);
    door->setNoSuspend(1);
    *out = door;
    return 1;
}

int Et37_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et3700.bin");
    u32 tpl = GetEtcAddr(file, "et3700.tpl");
    cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 2, set->no);
    if (door == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et37.eff"), EFF_ET00 + 0x37, ESP_DATALOAD_FLG_0);
    door->setEff(EFF_ET00 + 0x37);
    door->setNoSuspend(1);
    *out = door;
    return 1;
}

int Et38_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et0c00.bin");
    u32 tpl = GetEtcAddr(file, "et0c00.tpl");
    cEmTorch* torch = SetTorch(bin, tpl, &set->pos, &set->ang, 2, set->no);
    if (torch == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et38.eff"), EFF_ET00 + 0x38, ESP_DATALOAD_FLG_0);
    torch->setEff(EFF_ET00 + 0x38);
    torch->setNoSuspend(1);
    *out = torch;
    return 1;
}

int Et39_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et3900.bin");
    u32 tpl = GetEtcAddr(file, "et3900.tpl");
    cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 5, set->no);
    if (door == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et0d.eff"), EFF_ET00 + 0x39, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    door->setEff(EFF_ET00 + 0x39);
    door->setNoSuspend(1);
    *out = door;
    return 1;
}

int Et3a_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et3a00.bin");
    u32 tpl = GetEtcAddr(file, "et3a00.tpl");
    cEmBarred* barred = SetEmBarred(bin, tpl, &set->pos, &set->ang, set->no, 4);
    if (barred == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et3a.eff"), EFF_ET00 + 0x3A, ESP_DATALOAD_FLG_0);
    barred->setEff(EFF_ET00 + 0x3A);
    *out = barred;
    return 1;
}

int Et3b_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et3b00.bin");
    u32 tpl = GetEtcAddr(file, "et3b00.tpl");
    cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 1, set->no);
    if (door == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et0d.eff"), EFF_ET00 + 0x3B, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    door->setEff(EFF_ET00 + 0x3B);
    door->setNoSuspend(1);
    *out = door;
    return 1;
}

int Et3c_init(u32 file, ETS_DATA* set, void** out)
{
    u32 tpl;

    EspDataLoad(GetEtcAddr(file, "et3c.eff"), EFF_ET00 + 0x3C, ESP_DATALOAD_FLG_0);
    u32 bin = GetEtcAddr(file, "et3c00.bin");
    if (EspGetEfmTplAddr(0x51, &tpl)) {
        cEmBarrel* barrel = SetBarrel(bin, tpl, &set->pos, &set->ang, 2, set->no);
        if (barrel) {
            barrel->setEff(EFF_ET00 + 0x3C);
            barrel->setNoSuspend(1);
            *out = barrel;
            return 1;
        }
    }
    return 0;
}

int Et3d_init(u32 file, ETS_DATA* set, void** out)
{
    u32 tpl;

    EspDataLoad(GetEtcAddr(file, "et3d.eff"), EFF_ET00 + 0x3D, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    u32 bin = GetEtcAddr(file, "et3d00.bin");
    if (EspGetEfmTplAddr(0x55, &tpl)) {
        cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 0, set->no);
        if (door) {
            door->setEff(EFF_ET00 + 0x3D);
            door->setNoSuspend(1);
            door->setYarare();
            *out = door;
            return 1;
        }
    }
    return 0;
}

int Et3e_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et3e00.bin");
    u32 tpl = GetEtcAddr(file, "et3e00.tpl");
    cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 1, set->no);
    if (door == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et0d.eff"), EFF_ET00 + 0x3E, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    door->setEff(EFF_ET00 + 0x3E);
    door->setNoSuspend(1);
    *out = door;
    return 1;
}

int Et3f_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et3f00.bin");
    u32 tpl = GetEtcAddr(file, "et3f00.tpl");
    cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 1, set->no);
    if (door == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et0d.eff"), EFF_ET00 + 0x3F, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    door->setEff(EFF_ET00 + 0x3F);
    door->setNoSuspend(1);
    *out = door;
    return 1;
}

int Et40_init(u32 file, ETS_DATA* set, void** out)
{
    u32 tpl;

    EspDataLoad(GetEtcAddr(file, "et40.eff"), EFF_ET00 + 0x40, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    u32 bin = GetEtcAddr(file, "et4000.bin");
    if (EspGetEfmTplAddr(0x83, &tpl)) {
        cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 0, set->no);
        if (door) {
            door->setEff(EFF_ET00 + 0x40);
            door->setNoSuspend(1);
            door->setYarare();
            *out = door;
            return 1;
        }
    }
    return 0;
}

int Et41_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et4100.bin");
    u32 tpl = GetEtcAddr(file, "et4100.tpl");
    cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 7, set->no);
    if (door == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et0d.eff"), EFF_ET00 + 0x41, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    door->setEff(EFF_ET00 + 0x41);
    door->setNoSuspend(1);
    *out = door;
    return 1;
}

int Et42_init(u32 file, ETS_DATA* set, void** out)
{
    u32 tpl;

    EspDataLoad(GetEtcAddr(file, "et42.eff"), EFF_ET00 + 0x42, ESP_DATALOAD_FLG_0);
    u32 bin = GetEtcAddr(file, "et4200.bin");
    if (EspGetEfmTplAddr(0x5D, &tpl)) {
        cEmBar* bar = SetBar(bin, tpl, &set->pos, &set->ang, set->no);
        if (bar) {
            bar->setEff(EFF_ET00 + 0x42);
            u32 motion = GetEtcAddr(file, "pl00591.fcv");
            bar->setMotion(motion);
            bar->setNoSuspend(1);
            *out = bar;
            return 1;
        }
    }
    return 0;
}

int Et43_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et4300.bin");
    u32 tpl = GetEtcAddr(file, "et4300.tpl");
    cEmBarred* barred = SetEmBarred(bin, tpl, &set->pos, &set->ang, set->no, 5);
    if (barred == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et43.eff"), EFF_ET00 + 0x43, ESP_DATALOAD_FLG_0);
    barred->setEff(EFF_ET00 + 0x43);
    *out = barred;
    return 1;
}

int Et45_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et4500.bin");
    u32 tpl = GetEtcAddr(file, "et4500.tpl");
    cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 7, set->no);
    if (door == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et0d.eff"), EFF_ET00 + 0x45, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    door->setEff(EFF_ET00 + 0x45);
    door->setNoSuspend(1);
    *out = door;
    return 1;
}

int Et46_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et4600.bin");
    u32 tpl = GetEtcAddr(file, "et4600.tpl");
    cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 4, set->no);
    if (door == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et46.eff"), EFF_ET00 + 0x46, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    door->setEff(EFF_ET00 + 0x46);
    door->setNoSuspend(1);
    door->setYarare();
    *out = door;
    return 1;
}

int Et47_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et4700.bin");
    u32 tpl = GetEtcAddr(file, "et4700.tpl");
    cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 7, set->no);
    if (door == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et0d.eff"), EFF_ET00 + 0x47, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    door->setEff(EFF_ET00 + 0x47);
    door->setNoSuspend(1);
    *out = door;
    return 1;
}

int Et49_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et4900.bin");
    u32 tpl = GetEtcAddr(file, "et4900.tpl");
    cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 1, set->no);
    if (door == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et0d.eff"), EFF_ET00 + 0x49, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    door->setEff(EFF_ET00 + 0x49);
    door->setNoSuspend(1);
    *out = door;
    return 1;
}

int Et4b_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et4b00.bin");
    u32 tpl = GetEtcAddr(file, "et4b00.tpl");
    cEmBarred* barred = SetEmBarred(bin, tpl, &set->pos, &set->ang, set->no, 6);
    if (barred == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et4b.eff"), EFF_ET00 + 0x4B, ESP_DATALOAD_FLG_0);
    barred->setEff(EFF_ET00 + 0x4B);
    *out = barred;
    return 1;
}

int Et4c_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et4c00.bin");
    u32 tpl = GetEtcAddr(file, "et4c00.tpl");
    cEmBarred* barred = SetEmBarred(bin, tpl, &set->pos, &set->ang, set->no, 7);
    if (barred == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et4c.eff"), EFF_ET00 + 0x4C, ESP_DATALOAD_FLG_0);
    barred->setEff(EFF_ET00 + 0x4C);
    *out = barred;
    return 1;
}

int Et4d_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et4d00.bin");
    u32 tpl = GetEtcAddr(file, "et4d00.tpl");
    cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 1, set->no);
    if (door == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et0d.eff"), EFF_ET00 + 0x4D, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    door->setEff(EFF_ET00 + 0x4D);
    door->setNoSuspend(1);
    *out = door;
    return 1;
}

int Et4e_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et4e00.bin");
    u32 tpl = GetEtcAddr(file, "et4e00.tpl");
    cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 5, set->no);
    if (door == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et0d.eff"), EFF_ET00 + 0x4E, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    door->setEff(EFF_ET00 + 0x4E);
    door->setNoSuspend(1);
    *out = door;
    return 1;
}

int Et4f_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et4f00.bin");
    u32 tpl = GetEtcAddr(file, "et4f00.tpl");
    cEmBarred* barred = SetEmBarred(bin, tpl, &set->pos, &set->ang, set->no, 6);
    if (barred == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et4b.eff"), EFF_ET00 + 0x4F, ESP_DATALOAD_FLG_0);
    barred->setEff(EFF_ET00 + 0x4F);
    *out = barred;
    return 1;
}

int Et59_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et5900.bin");
    u32 tpl = GetEtcAddr(file, "et5900.tpl");
    cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 1, set->no);
    if (door == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et0d.eff"), EFF_ET00 + 0x59, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    door->setEff(EFF_ET00 + 0x59);
    door->setNoSuspend(1);
    *out = door;
    return 1;
}

int Et61_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et6100.bin");
    u32 tpl = GetEtcAddr(file, "et6100.tpl");
    cEmBarred* barred = SetEmBarred(bin, tpl, &set->pos, &set->ang, set->no, 8);
    if (barred == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et61.eff"), EFF_ET00 + 0x61, ESP_DATALOAD_FLG_0);
    barred->setEff(EFF_ET00 + 0x61);
    *out = barred;
    return 1;
}

int Et62_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et6200.bin");
    u32 tpl = GetEtcAddr(file, "et6200.tpl");
    cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 7, set->no);
    if (door == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et0d.eff"), EFF_ET00 + 0x62, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    door->setEff(EFF_ET00 + 0x62);
    door->setNoSuspend(1);
    *out = door;
    return 1;
}

int Et63_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et6300.bin");
    u32 tpl = GetEtcAddr(file, "et6300.tpl");
    cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 1, set->no);
    if (door == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et0d.eff"), EFF_ET00 + 0x63, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    door->setEff(EFF_ET00 + 0x63);
    door->setNoSuspend(1);
    *out = door;
    return 1;
}

int Et66_init(u32 file, ETS_DATA* set, void** out)
{
    EspDataLoad(GetEtcAddr(file, "et66.eff"), EFF_ET00 + 0x66, ESP_DATALOAD_FLG_0);
    u32 bin = GetEtcAddr(file, "et6600.bin");
    u32 tpl = GetEtcAddr(file, "et6600.tpl");
    cEmRack* rack = SetRack(bin, tpl, &set->pos, &set->ang, 5, set->no);
    if (rack == NULL) {
        return 0;
    }
    rack->setEff(EFF_ET00 + 0x66);
    rack->setNoSuspend(1);
    *out = rack;
    return 1;
}

int Et67_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et6700.bin");
    u32 tpl = GetEtcAddr(file, "et6700.tpl");
    cEmBarred* barred = SetEmBarred(bin, tpl, &set->pos, &set->ang, set->no, 8);
    if (barred == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et67.eff"), EFF_ET00 + 0x67, ESP_DATALOAD_FLG_0);
    barred->setEff(EFF_ET00 + 0x67);
    *out = barred;
    return 1;
}

int Et68_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et6800.bin");
    u32 tpl = GetEtcAddr(file, "et6800.tpl");
    cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 1, set->no);
    if (door == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et0d.eff"), EFF_ET00 + 0x0D, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    door->setEff(EFF_ET00 + 0x0D);
    door->setNoSuspend(1);
    *out = door;
    return 1;
}

int Et69_init(u32 file, ETS_DATA* set, void** out)
{
    u32 bin = GetEtcAddr(file, "et6900.bin");
    u32 tpl = GetEtcAddr(file, "et6900.tpl");
    cEmDoor* door = SetDoor(bin, tpl, &set->pos, &set->ang, 1, set->no);
    if (door == NULL) {
        return 0;
    }
    EspDataLoad(GetEtcAddr(file, "et0d.eff"), EFF_ET00 + 0x0D, ESP_DATALOAD_FLG_0);
    EspDataLoad(GetEtcAddr(file, "obm2b.eff"), EFF_OBM2B, ESP_DATALOAD_FLG_0);
    door->setEff(EFF_ET00 + 0x0D);
    door->setNoSuspend(1);
    *out = door;
    return 1;
}

static int etcModelSet(ETS_DATA* set)
{
    int ret = 0;
    cModel* model = NULL;
    u32 das;

    if (set->no >= ETC_MODEL_MAX) {
        return 0;
    }
    if (EtcGetDasAddr(set->id, &das)) {
        switch (set->id) {
        case 0x0:
            ret = Et00_init(das, set, (void**)&model, 0);
            break;
        case 0x1:
            ret = Et01_init(das, set, (void**)&model);
            break;
        case 0x2:
            ret = Et02_init(das, set, (void**)&model);
            break;
        case 0x3:
            ret = Et03_init(das, set, (void**)&model);
            break;
        case 0x4:
            ret = Et04_init(das, set, (void**)&model);
            break;
        case 0x5:
            ret = Et05_init(das, set, (void**)&model);
            break;
        case 0x6:
            ret = Et06_init(das, set, (void**)&model);
            break;
        case 0x7:
            ret = Et07_init(das, set, (void**)&model, 1);
            break;
        case 0x8:
            ret = Et08_init(das, set, (void**)&model);
            break;
        case 0x9:
            ret = Et09_init(das, set, (void**)&model);
            break;
        case 0xa:
            ret = Et0a_init(das, set, (void**)&model);
            break;
        case 0xb:
            ret = Et0b_init(das, set, (void**)&model);
            break;
        case 0xc:
            ret = Et0c_init(das, set, (void**)&model);
            break;
        case 0xd:
            ret = Et0d_init(das, set, (void**)&model);
            break;
        case 0xe:
            ret = Et0e_init(das, set, (void**)&model);
            break;
        case 0xf:
            ret = Et0f_init(das, set, (void**)&model);
            break;
        case 0x10:
            ret = Et10_init(das, set, (void**)&model);
            break;
        case 0x11:
            ret = Et11_init(das, set, (void**)&model);
            break;
        case 0x12:
            ret = Et12_init(das, set, (void**)&model);
            break;
        case 0x13:
            ret = Et13_init(das, set, (void**)&model);
            break;
        case 0x14:
            ret = Et14_init(das, set, (void**)&model);
            break;
        case 0x15:
            ret = Et15_init(das, set, (void**)&model);
            break;
        case 0x16:
            ret = Et16_init(das, set, (void**)&model);
            break;
        case 0x17:
            ret = Et17_init(das, set, (void**)&model);
            break;
        case 0x18:
            ret = Et18_init(das, set, (void**)&model);
            break;
        case 0x19:
            ret = Et19_init(das, set, (void**)&model);
            break;
        case 0x1a:
            ret = Et1a_init(das, set, (void**)&model);
            break;
        case 0x1b:
            ret = Et1b_init(das, set, (void**)&model);
            break;
        case 0x1c:
            ret = Et1c_init(das, set, (void**)&model);
            break;
        case 0x1d:
            ret = Et1d_init(das, set, (void**)&model, 2);
            break;
        case 0x1e:
            ret = Et1e_init(das, set, (void**)&model);
            break;
        case 0x1f:
            ret = Et1f_init(das, set, (void**)&model);
            break;
        case 0x20:
            ret = Et20_init(das, set, (void**)&model);
            break;
        case 0x21:
            ret = Et21_init(das, set, (void**)&model);
            break;
        case 0x22:
            ret = Et22_init(das, set, (void**)&model);
            break;
        case 0x23:
            ret = Et23_init(das, set, (void**)&model);
            break;
        case 0x24:
            ret = Et24_init(das, set, (void**)&model);
            break;
        case 0x25:
            ret = Et25_init(das, set, (void**)&model, 3);
            break;
        case 0x26:
            ret = Et26_init(das, set, (void**)&model);
            break;
        case 0x27:
            ret = Et27_init(das, set, (void**)&model);
            break;
        case 0x28:
            ret = Et28_init(das, set, (void**)&model);
            break;
        case 0x29:
            ret = Et29_init(das, set, (void**)&model, 4);
            break;
        case 0x2a:
            ret = Et2a_init(das, set, (void**)&model);
            break;
        case 0x2b:
            ret = Et2b_init(das, set, (void**)&model);
            break;
        case 0x2c:
            ret = Et2c_init(das, set, (void**)&model, 5);
            break;
        case 0x2d:
            ret = Et2d_init(das, set, (void**)&model);
            break;
        case 0x2e:
            ret = Et2e_init(das, set, (void**)&model);
            break;
        case 0x2f:
            ret = Et2f_init(das, set, (void**)&model);
            break;
        case 0x30:
            ret = Et30_init(das, set, (void**)&model);
            break;
        case 0x31:
            ret = Et31_init(das, set, (void**)&model);
            break;
        case 0x32:
            ret = Et32_init(das, set, (void**)&model);
            break;
        case 0x33:
            ret = Et33_init(das, set, (void**)&model);
            break;
        case 0x34:
            ret = Et34_init(das, set, (void**)&model);
            break;
        case 0x35:
            ret = Et35_init(das, set, (void**)&model, 6);
            break;
        case 0x36:
            ret = Et36_init(das, set, (void**)&model, 7);
            break;
        case 0x37:
            ret = Et37_init(das, set, (void**)&model);
            break;
        case 0x38:
            ret = Et38_init(das, set, (void**)&model);
            break;
        case 0x39:
            ret = Et39_init(das, set, (void**)&model);
            break;
        case 0x3a:
            ret = Et3a_init(das, set, (void**)&model);
            break;
        case 0x3b:
            ret = Et3b_init(das, set, (void**)&model);
            break;
        case 0x3c:
            ret = Et3c_init(das, set, (void**)&model);
            break;
        case 0x3d:
            ret = Et3d_init(das, set, (void**)&model);
            break;
        case 0x3e:
            ret = Et3e_init(das, set, (void**)&model);
            break;
        case 0x3f:
            ret = Et3f_init(das, set, (void**)&model);
            break;
        case 0x40:
            ret = Et40_init(das, set, (void**)&model);
            break;
        case 0x41:
            ret = Et41_init(das, set, (void**)&model);
            break;
        case 0x42:
            ret = Et42_init(das, set, (void**)&model);
            break;
        case 0x43:
            ret = Et43_init(das, set, (void**)&model);
            break;
        case 0x44:
            ret = Et44_init(das, set, (void**)&model, 8);
            break;
        case 0x45:
            ret = Et45_init(das, set, (void**)&model);
            break;
        case 0x46:
            ret = Et46_init(das, set, (void**)&model);
            break;
        case 0x47:
            ret = Et47_init(das, set, (void**)&model);
            break;
        case 0x48:
            ret = Et48_init(das, set, (void**)&model, 9);
            break;
        case 0x49:
            ret = Et49_init(das, set, (void**)&model);
            break;
        case 0x4a:
            ret = Et4a_init(das, set, (void**)&model, 10);
            break;
        case 0x4b:
            ret = Et4b_init(das, set, (void**)&model);
            break;
        case 0x4c:
            ret = Et4c_init(das, set, (void**)&model);
            break;
        case 0x4d:
            ret = Et4d_init(das, set, (void**)&model);
            break;
        case 0x4e:
            ret = Et4e_init(das, set, (void**)&model);
            break;
        case 0x4f:
            ret = Et4f_init(das, set, (void**)&model);
            break;
        case 0x50:
            ret = Et50_init(das, set, (void**)&model, 11);
            break;
        case 0x51:
            ret = Et51_init(das, set, (void**)&model, 12);
            break;
        case 0x52:
            ret = Et52_init(das, set, (void**)&model, 13);
            break;
        case 0x53:
            ret = Et53_init(das, set, (void**)&model, 14);
            break;
        case 0x54:
            ret = Et54_init(das, set, (void**)&model, 15);
            break;
        case 0x55:
            ret = Et55_init(das, set, (void**)&model, 16);
            break;
        case 0x56:
            ret = Et56_init(das, set, (void**)&model, 17);
            break;
        case 0x57:
            ret = Et57_init(das, set, (void**)&model, 18);
            break;
        case 0x58:
            ret = Et58_init(das, set, (void**)&model, 19);
            break;
        case 0x5a:
            ret = Et5a_init(das, set, (void**)&model, 20);
            break;
        case 0x5b:
            ret = Et5b_init(das, set, (void**)&model, 21);
            break;
        case 0x5c:
            ret = Et5c_init(das, set, (void**)&model, 22);
            break;
        case 0x5d:
            ret = Et5d_init(das, set, (void**)&model, 23);
            break;
        case 0x5e:
            ret = Et5e_init(das, set, (void**)&model, 24);
            break;
        case 0x5f:
            ret = Et5f_init(das, set, (void**)&model, 25);
            break;
        case 0x60:
            ret = Et60_init(das, set, (void**)&model, 26);
            break;
        case 0x64:
            ret = Et64_init(das, set, (void**)&model, 27);
            break;
        case 0x65:
            ret = Et65_init(das, set, (void**)&model, 28);
            break;
        case 0x59:
            ret = Et59_init(das, set, (void**)&model);
            break;
        case 0x61:
            ret = Et61_init(das, set, (void**)&model);
            break;
        case 0x62:
            ret = Et62_init(das, set, (void**)&model);
            break;
        case 0x63:
            ret = Et63_init(das, set, (void**)&model);
            break;
        case 0x66:
            ret = Et66_init(das, set, (void**)&model);
            break;
        case 0x67:
            ret = Et67_init(das, set, (void**)&model);
            break;
        case 0x68:
            ret = Et68_init(das, set, (void**)&model);
            break;
        case 0x69:
            ret = Et69_init(das, set, (void**)&model);
            break;
        default:
            return 0;
        }
    }
    if (ret == 1) {
        etcTbl[set->no].Set(model, set);
        model->field_0x156 = 6;
    } else {
        return 0;
    }
    return ret;
}

/* The data file with the models */
int EtcGetDasAddr(u32 id, u32* adr)
{
    if (etcDasAddr == 0) {
        *adr = 0;
        return 0;
    }
    *adr = etcDasAddr;
    return 1;
}

/* What the game remembers of a model */
u16* GetEtcFlgPtr(u32 no, u16 room)
{
    if (no < ETC_MODEL_MAX) {
        ROOM_SAVE* save = RoomData.getRoomSavePtr(room);
        if (save) {
            return &save->etc_flag[no];
        }
    }
    return NULL;
}

/* Something that can break */
int getRoomEtcBreak(u32 no, cEm** out, int log)
{
    if (getRoomEtcWindow(no, (cEmWindow**)out, 0) == 1
        || getRoomEtcBox(no, (cEmBox**)out, 0) == 1
        || getRoomEtcDoor(no, (cEmDoor**)out, 0) == 1
        || getRoomEtcTorch(no, (cEmTorch**)out, 0) == 1
        || getRoomEtcRack(no, (cEmRack**)out, 0) == 1
        || getRoomEtcDram(no, (cEmBarrel**)out, 0) == 1) {
        return 1;
    }
    if (log) {
        getEtcId(no);
    }
    return 0;
}

int getRoomEtcOnLight(u32 no, cEm** out, int log)
{
    if (getRoomEtcTorch(no, (cEmTorch**)out, 0)) {
        return 1;
    }
    if (log) {
        getEtcId(no);
    }
    return 0;
}

int getRoomEtcWindow(u32 no, cEmWindow** out, int log)
{
    if (getRoomEtc(no, (ETCMODEL_ID)0x00, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x07, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x1D, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x25, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x29, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x2C, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x35, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x36, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x44, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x48, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x4A, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x50, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x51, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x52, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x53, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x54, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x55, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x56, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x57, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x58, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x5A, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x5B, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x5C, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x5D, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x5E, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x5F, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x60, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x64, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x65, (void**)out, 0) == 1) {
        return 1;
    }
    if (log) {
        getEtcId(no);
    }
    return 0;
}

int getRoomEtcBox(u32 no, cEmBox** out, int log)
{
    if (getRoomEtc(no, (ETCMODEL_ID)0x01, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x02, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x11, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x1E, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x1F, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x2E, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x2F, (void**)out, 0) == 1) {
        return 1;
    }
    if (log) {
        getEtcId(no);
    }
    return 0;
}

int getRoomEtcDoor(u32 no, cEmDoor** out, int log)
{
    if (getRoomEtc(no, (ETCMODEL_ID)0x03, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x13, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x18, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x20, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x22, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x3D, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x40, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x0D, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x16, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x17, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x21, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x24, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x27, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x2A, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x2B, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x39, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x3B, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x32, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x33, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x34, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x3E, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x3F, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x41, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x45, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x46, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x47, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x49, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x4D, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x59, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x63, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x62, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x23, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x37, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x31, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x4E, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x09, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x68, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x69, (void**)out, 0) == 1) {
        return 1;
    }
    if (log) {
        getEtcId(no);
    }
    return 0;
}

int getRoomEtcRack(u32 no, cEmRack** out, int log)
{
    if (getRoomEtc(no, (ETCMODEL_ID)0x04, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x05, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x15, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x30, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x66, (void**)out, 0) == 1) {
        return 1;
    }
    if (log) {
        getEtcId(no);
    }
    return 0;
}

int getRoomEtcLadder(u32 no, cObjLadder** out, int log)
{
    if (getRoomEtc(no, (ETCMODEL_ID)0x06, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x08, (void**)out, 0) == 1) {
        return 1;
    }
    if (log) {
        getEtcId(no);
    }
    return 0;
}

int getRoomEtcTorch(u32 no, cEmTorch** out, int log)
{
    if (getRoomEtc(no, (ETCMODEL_ID)0x14, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x0A, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x19, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x0B, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x10, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x0C, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x1C, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x38, (void**)out, 0) == 1) {
        return 1;
    }
    if (log) {
        getEtcId(no);
    }
    return 0;
}

int getRoomEtcSwitch(u32 no, cEmSwitch** out, int log)
{
    if (getRoomEtc(no, (ETCMODEL_ID)0x0E, (void**)out, 0) == 1) {
        return 1;
    }
    if (log) {
        getEtcId(no);
    }
    return 0;
}

int getRoomEtcBarred(u32 no, cEmBarred** out, int log)
{
    if (getRoomEtc(no, (ETCMODEL_ID)0x0F, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x1B, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x26, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x28, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x3A, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x4C, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x43, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x4B, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x4F, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x61, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x67, (void**)out, 0) == 1) {
        return 1;
    }
    if (log) {
        getEtcId(no);
    }
    return 0;
}

int getRoomEtcDram(u32 no, cEmBarrel** out, int log)
{
    if (getRoomEtc(no, (ETCMODEL_ID)0x12, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x2D, (void**)out, 0) == 1) {
        return 1;
    }
    if (getRoomEtc(no, (ETCMODEL_ID)0x3C, (void**)out, 0) == 1) {
        return 1;
    }
    if (log) {
        getEtcId(no);
    }
    return 0;
}

int getRoomEtcItem(u32 no, cEmItem** out, int log)
{
    if (getRoomEtc(no, (ETCMODEL_ID)0x1A, (void**)out, 0) == 1) {
        return 1;
    }
    if (log) {
        getEtcId(no);
    }
    return 0;
}

int GetEtcAmbType()
{
    if (pG->room_no == 0x400 || pG->room_no == 0x403) {
        return 0;
    }
    if (pG->room_no == 0x402) {
        return 3;
    }
    if (pG->room_no >= 0x404 && pG->room_no <= 0x411) {
        return 1;
    }
    if (pG->room_no == 0x331) {
        return 2;
    }
    if (pG->room_no == 0x108 || pG->room_no == 0x502) {
        return 1;
    }
    if (pG->room_no == 0x106 || pG->room_no == 0x507) {
        return 4;
    }
    if (pG->room_no == 0x102 || pG->room_no == 0x109 || pG->room_no == 0x119 || pG->room_no == 0x10A || pG->room_no == 0x10B
        || pG->room_no == 0x327 || pG->room_no == 0x30F || pG->room_no == 0x334 || pG->room_no == 0x31D || pG->room_no == 0x501) {
        return 2;
    }
    if (pG->room_no >= 0x100 && pG->room_no <= 0x10B) {
        return 0;
    }
    if (pG->room_no >= 0x10C && pG->room_no <= 0x11E) {
        return 1;
    }
    if (pG->room_no == 0x509 || pG->room_no == 0x503 || pG->room_no == 0x508 || pG->room_no == 0x50A) {
        return 1;
    }
    if (pG->room_no >= 0x200 && pG->room_no <= 0x22A) {
        return 3;
    }
    if (pG->room_no >= 0x50C && pG->room_no <= 0x510) {
        return 3;
    }
    if (pG->room_no >= 0x300) {
        return 1;
    }
    if (pG->room_no > 0x510) {
        return 1;
    }
    return 0;
}

/* Do the eyes of the villagers shine in this room? */
int GetEm10EyeEffectEnable()
{
    if (pG->room_no == 0x108 || pG->room_no == 0x106 || pG->room_no == 0x102 || pG->room_no == 0x109 || pG->room_no == 0x119
        || pG->room_no == 0x10A || pG->room_no == 0x10B) {
        return 0;
    }
    if (pG->room_no >= 0x100 && pG->room_no <= 0x10B) {
        return 0;
    }
    if (pG->room_no >= 0x10C && pG->room_no <= 0x11E) {
        return 1;
    }
    if (pG->room_no >= 0x200 && pG->room_no <= 0x22A) {
        return 0;
    }
    if (pG->room_no >= 0x300 && pG->room_no <= 0x4FF) {
        return 1;
    }
    if (pG->room_no >= 0x50C && pG->room_no <= 0x510) {
        return 0;
    }
    if (pG->room_no > 0x507) {
        return 1;
    }
    return 0;
}

void EtcSetAddAmb(cModel* model, ETC_AMB_KIND kind)
{
    u8 r = 0;
    u8 g = 0;
    u8 b = 0;

    switch (GetEtcAmbType()) {
    case 0:
        r = amb_tbl0[kind][0];
        g = amb_tbl0[kind][1];
        b = amb_tbl0[kind][2];
        break;
    case 1:
        r = amb_tbl1[kind][0];
        g = amb_tbl1[kind][1];
        b = amb_tbl1[kind][2];
        break;
    case 2:
        r = amb_tbl2[kind][0];
        g = amb_tbl2[kind][1];
        b = amb_tbl2[kind][2];
        break;
    case 3:
        r = amb_tbl3[kind][0];
        g = amb_tbl3[kind][1];
        b = amb_tbl3[kind][2];
        break;
    case 4:
        r = amb_tbl4[kind][0];
        g = amb_tbl4[kind][1];
        b = amb_tbl4[kind][2];
        break;
    }
    model->setAddColor(r, g, b);
}
