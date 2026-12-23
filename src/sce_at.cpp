#include "sce_at.h"
#include "EtcModel.h"
#include "area.h"
#include "atari.h"
#include "at_check.h"
#include "cam_ctrl.h"
#include "card.h"
#include "em.h"
#include "em_item.h"
#include "flag.h"
#include "global.h"
#include "include_asm.h"
#include "item.h"
#include "item_model.h"
#include "libc.h"
#include "libgpu.h"
#include "main.h"
#include "main_mem.h"
#include "main_sub.h"
#include "mes.h"
#include "obj.h"
#include "obj19.h"
#include "pad.h"
#include "pl_npc.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2scheduler.h"
#include "ps2snd.h"
#include "roomdata.h"
#include "route.h"
#include "sce_cable.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "sub.h"
#include "vu0math.h"

/* The memory of the model of an item that is gone */
struct SCE_AT_MODEL_FREE {
    s16 time;                        /* 0x00: in frames */
    void* bin;                       /* 0x04 */
    void* tpl;                       /* 0x08 */
};

/* An enemy that will leave an item */
struct SCE_AT_RESERVE {
    cEm* em;                         /* 0x00 */
    u8 save_no;                      /* 0x04: its place in save_item */
};

struct SCE_AT_SYS {
    SCE_AT_HEADER* at_file;          /* 0x00 */
    SCE_AT_DATA* at;                 /* 0x04 */
    SCE_AT_HEADER* item_file;        /* 0x08 */
    SCE_AT_ITEM* item;               /* 0x0C */
    u32 hit_flag[8];                 /* 0x10: by SCE_AT_DATA::id */
    u32 exec_flag[8];                /* 0x30 */
    u32 ot[16];                      /* 0x50: all areas by their priority */
    u32 flag;                        /* 0x90 */
    u32 stop_flag;                   /* 0x94 */
    u8 field_0x98;                   /* 0x98 */
    SCE_AT_RESERVE reserve[16];      /* 0x9C */
    s32 field_0x11c;                 /* 0x11C */
    /* size 0x120 */
};

/* What happens in an area of each type */
struct SCE_AT_FUNC {
    int (*func)(SCE_AT_DATA* at, cModel* model);
    int once;                        /* 0x04: only one of these in a frame */
};

extern int hide_time;
extern SCE_AT_SYS SceAtSys;
extern SCE_AT_MODEL_FREE model_free[8];
extern SCE_AT_SYS* pSceAtSys;
extern SCE_AT_FUNC sce_at_func[];
extern cModel* pShotItem;

/* The line of a message at the bottom of the picture */
#define mesBottom() (336 - cMes.getFontHeight(0) - cMes.getMes(0)->getLineSpace() - 1)

static inline int mesIsOn() { return cMes.getMes(0)->field_0x0c & 1; }

void areaWorldCalc(AREA_HIT_DATA* area, SCE_AT_DATA* at);
int areaHitCheck(SCE_AT_DATA* at, cModel* model, tagVec* pos, tagVec* pos2);
int atDoor(SCE_AT_DATA* at, cModel* model);
void keyExecTask(SCE_AT_DATA* at);
void ladderCamTask(SCE_AT_DATA* at);
void ladderPos(SCE_AT_DATA_LADDER* ladder, tagVec& pos, float& ang);
int ladderFreeCk(SCE_AT_DATA_LADDER* ladder, cEm* em);
void scrAtCreate(SCE_AT_DATA* at);
void scrAtDelete(SCE_AT_DATA* at);
static int itemFlgCk(SCE_AT_DATA_ITEM* item);
static int itemFindFlgCk(SCE_AT_DATA_ITEM* item);
static void itemModelParent(SCE_AT_DATA* at);
void itemCreate(SCE_AT_DATA* at);
void itemDelete(SCE_AT_DATA* at);
INCLUDE_ASM(SceAtInit__FP13SCE_AT_HEADERT0);

SCE_AT_DATA* sceAtSetOtStart()
{
    return (SCE_AT_DATA*)&pSceAtSys->ot[15];
}

SCE_AT_DATA* sceAtGetOtAddr(SCE_AT_DATA* at)
{
    u32 tag = at->tag;

    while (tag != 0xFFFFFFFF) {
        if (tag > (u32)&pSceAtSys->ot[15]) {
            return (SCE_AT_DATA*)tag;
        }
        tag = *(u32*)tag;
    }
    return NULL;
}

void SceAtClearHitFlg()
{
    memset(pSceAtSys->hit_flag, 0, sizeof(pSceAtSys->hit_flag));
}

void SceAtSetHitFlg(u32 no)
{
    Flg_on(pSceAtSys->hit_flag, no);
}

void SceAtClearExecFlg()
{
    memset(pSceAtSys->exec_flag, 0, sizeof(pSceAtSys->exec_flag));
}

void SceAtSetExecFlg(u32 no)
{
    Flg_on(pSceAtSys->exec_flag, no);
}

void SceAtWorkLoopInit()
{
    pG->field_0x1d0[0] = 0;
    pG->field_0x1d0[1] = 0;
    SceAtClearHitFlg();
    SceAtClearExecFlg();
}

/* The areas of type 0 collect the models in them anew */
void hitModelClear()
{
    SCE_AT_DATA* at = sceAtSetOtStart();

    while ((at = sceAtGetOtAddr(at)) != NULL) {
        if (!(at->flag & 1)) {
            continue;
        }
        if (at->type == 0) {
            memset(at->work, 0, sizeof(at->work));
        }
    }
}

INCLUDE_ASM(SceAtCheck__Fv);

INCLUDE_ASM(func_002665A0);

INCLUDE_ASM(areaWorldCalc__FP13AREA_HIT_DATAP11SCE_AT_DATA);

INCLUDE_ASM(areaHitCheck__FP11SCE_AT_DATAP6cModelP6tagVecT2);

INCLUDE_ASM(atHitModel__FP11SCE_AT_DATAP6cModel);

INCLUDE_ASM(doorLockTask__FP11SCE_AT_DATA);

INCLUDE_ASM(CheckAshleyActive__Fv);

INCLUDE_ASM(CheckDoorJumpWithAshley__Fv);

INCLUDE_ASM(atDoor__FP11SCE_AT_DATAP6cModel);

int atExec(SCE_AT_DATA* at, cModel* model)
{
    if (at->func == NULL) {
        return 0;
    }
    if (at->level == 0) {
        SetTaskModelPtr(model, NULL);
        at->func(at->arg);
    } else {
        SceExec(at->level, (void*)at->func, at->arg, at->task_priority, (SCE_PRIORITY)at->priority, model);
    }
    return 1;
}

void modelFreeInit()
{
    memset(model_free, 0, sizeof(model_free));
}

INCLUDE_ASM(modelFreeSet__FPvT0);

INCLUDE_ASM(modelFreeMove__Fv);

INCLUDE_ASM(itemModelRead__FP11SCE_AT_DATA);

INCLUDE_ASM(itemModelFree__FP11SCE_AT_DATAi);

INCLUDE_ASM(func_00267AD8);

INCLUDE_ASM(func_00268678);

INCLUDE_ASM(func_00268F50);

INCLUDE_ASM(atFlag__FP11SCE_AT_DATAP6cModel);

int atMes(SCE_AT_DATA* at, cModel* model)
{
    SCE_AT_DATA_MES* mes = &at->mes;

    if (mes->cut_no) {
        SceExec(7, (void*)SceAtSetMesThred, mes, 0, (SCE_PRIORITY)2, NULL);
    } else {
        SceAtSetMes(mes);
    }
    return 1;
}

void SceAtSetMesThred(SCE_AT_DATA_MES* mes)
{
    SceAtSetMes(mes);
    SceExit();
}

INCLUDE_ASM(SceAtSetMes__FP15SCE_AT_DATA_MES);

INCLUDE_ASM(atSave__FP11SCE_AT_DATAP6cModel);

int atNone(SCE_AT_DATA* at, cModel* model)
{
    return 0;
}

void atNoHit(SCE_AT_DATA* at)
{
}

INCLUDE_ASM(atDamage__FP11SCE_AT_DATAP6cModel);

int atScrAt(SCE_AT_DATA* at, cModel* model)
{
    return 0;
}

int atField(SCE_AT_DATA* at, cModel* model)
{
    if (*(int*)at->work == 0) {
        model->state.field_0x00 |= 1;
    }
    return 0;
}

int atCrouch(SCE_AT_DATA* at, cModel* model)
{
    PlSetCrouch();
    return 0;
}

int atKeyExec(SCE_AT_DATA* at, cModel* model)
{
    pSceAtSys->stop_flag = pG->stop_flag[0];
    KeyStop(0x540EFCF1000ULL);
    pG->stop_flag[0] = 0xFFFFFFFF;
    TaskExec(1, (void*)keyExecTask, at);
    return 0;
}

INCLUDE_ASM(keyExecTask__FP11SCE_AT_DATA);

/* The camera while the player climbs */
void ladderCamTask(SCE_AT_DATA* at)
{
    CamCtrl.CutCall(at->ladder.cut_no[0] - 1);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    if (at->ladder.cut_no[1]) {
        CamCtrl.CutCall(at->ladder.cut_no[1] - 1);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
    }
    if (at->ladder.cut_no[2]) {
        CamCtrl.CutCall(at->ladder.cut_no[2] - 1);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
    }
    while (PlGetStatus() & 0x40000) {
        SceSleep(1);
    }
    CamCtrl.Comeback(0);
    SceSys.field_0x13c = 0;
    SceExit();
}

int atLadder(SCE_AT_DATA* at, cModel* model)
{
    Vec pos;
    float ang;

    ladderPos(&at->ladder, pos, ang);
    PlSetLadder(pos, ang, at->ladder.step);
    if (at->ladder.cut_no[0]) {
        SceSys.field_0x13c = (s32)SceExec(7, (void*)ladderCamTask, at, 0, (SCE_PRIORITY)2, NULL);
    }
    return 0;
}

INCLUDE_ASM(ladderPos__FP18SCE_AT_DATA_LADDERR6tagVecRf);

INCLUDE_ASM(ladderFreeCk__FP18SCE_AT_DATA_LADDERP3cEm);

int atItemUse(SCE_AT_DATA* at, cModel* model)
{
    ItemMgr.available(*(u16*)at->work);
    return 0;
}

int atHide(SCE_AT_DATA* at, cModel* model)
{
    SubCharCtrlHide(at->field_0x60, at->work[0x10]);
    at->work[0x13] = 1;
    SndCall(6, 0x5E, NULL, 0, 0, NULL);
    return 0;
}

void SceAtDataSet_hide(u32 id, void* data)
{
    SCE_AT_DATA* at = SceAtPtr(id);

    if (at && at->type == 0x12) {
        at->hide = data;
    }
}

INCLUDE_ASM(ashleyHideCk__Fv);

INCLUDE_ASM(ashleyHideMove__Fv);

int atPlMove(SCE_AT_DATA* at, cModel* model)
{
    Vec ang;

    pPL->setPos(at->field_0x60);
    ang.x = 0.0f;
    ang.y = at->field_0x70.x;
    ang.z = 0.0f;
    pPL->setAng(ang);
    CamCtrl.qfps.setPlayerLocation(pPL->field_0x10, pPL->field_0x150);
    return 0;
}

int atWire(SCE_AT_DATA* at, cModel* model)
{
    SceExec(0x14, (void*)SceAdaHookShot, at, 0, (SCE_PRIORITY)2, NULL);
    return 0;
}

void SceAtStopSemiautoCheck()
{
    pSceAtSys->flag |= 0x80000000;
}

INCLUDE_ASM(SceAtRoomSet__Fv);

INCLUDE_ASM(scrAtCreate__FP11SCE_AT_DATA);

INCLUDE_ASM(scrAtDelete__FP11SCE_AT_DATA);

void SceAtCheckMoveScrAt()
{
    SCE_AT_DATA* at = sceAtSetOtStart();

    while ((at = sceAtGetOtAddr(at)) != NULL) {
        if (!(at->flag & 1)) {
            continue;
        }
        if (at->type != 11) {
            continue;
        }
        if (at->parent) {
            if (at->scr_at.sat) {
                at->scr_at.sat->setCoord(at->parent->pos, at->parent->ang);
            }
            if (at->scr_at.eat) {
                at->scr_at.eat->setCoord(at->parent->pos, at->parent->ang);
            }
        }
    }
}

SCE_AT_DATA* SceAtPtr(u32 id)
{
    SCE_AT_DATA* at = sceAtSetOtStart();

    while ((at = sceAtGetOtAddr(at)) != NULL) {
        if (at->id == id) {
            return at;
        }
    }
    return NULL;
}

/* A number that no area has yet */
int newId(u8* id)
{
    u32 used[8];
    SCE_AT_DATA* at;

    memset(used, 0, sizeof(used));
    at = sceAtSetOtStart();
    while ((at = sceAtGetOtAddr(at)) != NULL) {
        Flg_on(used, at->id);
    }
    for (u32 i = 0; i < 256; i++) {
        if (!Flg_ck(used, i)) {
            *id = i;
            return 1;
        }
    }
    return 0;
}

INCLUDE_ASM(SceAtSetDoorFunc__FUiPvT1);

INCLUDE_ASM(SceAtDataSet_exec__FUi9SCE_LEVELUiPvT3Uc);

INCLUDE_ASM(SceAtDataReset__FUi);

void SceAtSetEnable(u32 id, bool on)
{
    SCE_AT_DATA* at = SceAtPtr(id);

    if (at == NULL) {
        return;
    }
    if (on == true) {
        at->flag |= 1;
    } else {
        at->flag &= ~1;
    }
    switch (at->type) {
    case 3:
        if (on == true) {
            itemCreate(at);
        } else {
            itemDelete(at);
        }
        break;
    case 11:
        if (on == true) {
            scrAtCreate(at);
        } else {
            scrAtDelete(at);
        }
        break;
    }
}

int SceAtCheckEnable(u32 id)
{
    SCE_AT_DATA* at = SceAtPtr(id);

    if (at == NULL) {
        return 0;
    }
    return at->flag & 1;
}

int SceAtHitCheck(u32 id)
{
    return Flg_ck(pSceAtSys->hit_flag, id) != 0;
}

void SceAtExecute(u32 id)
{
    SCE_AT_DATA* at = SceAtPtr(id);

    if (at) {
        sce_at_func[at->type].func(at, NULL);
    }
}

int SceAtCheckHitModel(u32 id, cModel* model)
{
    SCE_AT_DATA* at = SceAtPtr(id);

    if (at == NULL) {
        return 0;
    }
    for (u32 i = 0; i < 16; i++) {
        if (at->model[i] == model) {
            return 1;
        }
    }
    return 0;
}

void SceAtSetActColor(u32 id, SCEAT_ACT_COL color)
{
    SCE_AT_DATA* at = SceAtPtr(id);

    if (at) {
        at->act_color = color;
    }
}

void SceAtSetActType(u32 id, u8 type)
{
    SCE_AT_DATA* at = SceAtPtr(id);

    if (at) {
        at->act_type = type;
    }
}

void SceAtGetCenterPos(tagVec& pos, u32 id)
{
    AREA_HIT_DATA area;
    SCE_AT_DATA* at = SceAtPtr(id);

    if (at) {
        areaWorldCalc(&area, at);
        AreaGetCenterPos(pos, area);
    }
}

INCLUDE_ASM(SceAtSetParent__FP11SCE_AT_DATAP6cModelUi);

INCLUDE_ASM(SceAtSetParent__FUiP6cModelUi);

/* The point is in the middle of the picture */
int InScreenCheck(const tagVec* pos)
{
    Vec scr;

    GetScreenPos(*(Vec*)pos, &scr);
    if (scr.x > Screen.w * 0.25f && scr.x < Screen.w * 0.75f && scr.y > Screen.h * 0.1f && scr.y < Screen.h * 0.9f) {
        return 1;
    }
    return 0;
}

void SceAtExecRoomJump(u16 room_no, const tagVec& pos, const tagVec& ang, u8 kind, DOOR_EFF_TYPE eff_type)
{
    SCE_AT_DATA at;

    at.field_0x52 = 0;
    memset(&at, 0, sizeof(at));
    at.door.pos.x = pos.x;
    at.door.pos.y = pos.y;
    at.door.pos.z = pos.z;
    at.door.pos.w = ang.y;
    at.door.room[0] = room_no >> 8;
    at.door.room[1] = room_no;
    at.door.field_0x18 = kind;
    at.door.func = NULL;
    at.door.field_0x12 = 0;
    at.door.field_0x13 = 0;
    if (eff_type) {
        at.door.eff_type = eff_type;
    }
    atDoor(&at, NULL);
}

SCE_AT_DATA_FIELD_INFO* SceAtCheckFieldInfo(tagVec& pos)
{
    SCE_AT_DATA* at;

    if (pSceAtSys == NULL) {
        return NULL;
    }
    at = sceAtSetOtStart();
    while ((at = sceAtGetOtAddr(at)) != NULL) {
        if (!(at->flag & 1)) {
            continue;
        }
        if (at->type != 13) {
            continue;
        }
        if (areaHitCheck(at, NULL, &pos, &pos) == 1) {
            return (SCE_AT_DATA_FIELD_INFO*)at->work;
        }
    }
    return NULL;
}

int SceAtCheckLadder(cEm* em, tagVec& pos, float& ang, s8& step)
{
    SCE_AT_DATA* at;

    if (pSceAtSys == NULL) {
        return 0;
    }
    if (em == NULL) {
        return 0;
    }
    at = sceAtSetOtStart();
    while ((at = sceAtGetOtAddr(at)) != NULL) {
        if (!(at->flag & 1)) {
            continue;
        }
        if (at->type != 16) {
            continue;
        }
        if (areaHitCheck(at, NULL, &em->pos, &em->pos) == 1) {
            if (ladderFreeCk(&at->ladder, em) == 1) {
                ladderPos(&at->ladder, pos, ang);
                step = at->ladder.step;
                return 1;
            }
        }
    }
    return 0;
}

INCLUDE_ASM(SceAtSearchLadder__FP3cEmR6tagVecRfRSc);

INCLUDE_ASM(func_0026B4B0);

INCLUDE_ASM(func_0026B950);

INCLUDE_ASM(SceAtItemEmItemDelete__Fv);

void SceAtItemFlgOn(u16 flag_no, u16 room_flag_no)
{
    if (flag_no) {
        Flg_on(pG->item_flag, flag_no);
    } else if (room_flag_no) {
        if (RoomData.getRoomSavePtr(pG->room_no)) {
            Flg_on(RoomData.getRoomSavePtr(pG->room_no)->item_flag, room_flag_no);
        }
    }
}

int SceAtItemFlgCk(u32 id)
{
    SCE_AT_DATA* at = SceAtPtr(id);

    if (at && at->type == 3) {
        return itemFlgCk(&at->item);
    }
    return 0;
}

int SceAtItemFindFlgCk(u32 id)
{
    SCE_AT_DATA* at = SceAtPtr(id);

    if (at && at->type == 3) {
        return itemFindFlgCk(&at->item);
    }
    return 0;
}

void itemFlgOn(SCE_AT_DATA_ITEM* item)
{
    if (item->flag_no) {
        Flg_on(pG->item_flag, item->flag_no);
    } else if (item->room_flag_no) {
        if (RoomData.getRoomSavePtr(pG->room_no)) {
            Flg_on(RoomData.getRoomSavePtr(pG->room_no)->item_flag, item->room_flag_no);
        }
    }
}

static int itemFlgCk(SCE_AT_DATA_ITEM* item)
{
    u32 ret = 0;

    if (item->flag_no) {
        ret = Flg_ck(pG->item_flag, item->flag_no);
    } else if (item->room_flag_no) {
        if (RoomData.getRoomSavePtr(pG->room_no)) {
            ret = Flg_ck(RoomData.getRoomSavePtr(pG->room_no)->item_flag, item->room_flag_no);
        }
    }
    return ret != 0;
}

void SceAtItemFindFlgOn(u16 flag_no, u16 room_flag_no)
{
    if (flag_no) {
        Flg_on(pG->item_find_flag, flag_no);
    } else if (room_flag_no) {
        if (RoomData.getRoomSavePtr(pG->room_no)) {
            Flg_on(RoomData.getRoomSavePtr(pG->room_no)->item_find_flag, room_flag_no);
        }
    }
}

void itemFindFlgOn(SCE_AT_DATA_ITEM* item)
{
    SceAtItemFindFlgOn(item->flag_no, item->room_flag_no);
}

int SceAtItemFindFlgCk(u16 flag_no, u16 room_flag_no)
{
    u32 ret = 0;

    if (flag_no) {
        ret = Flg_ck(pG->item_find_flag, flag_no);
    } else if (room_flag_no) {
        if (RoomData.getRoomSavePtr(pG->room_no)) {
            ret = Flg_ck(RoomData.getRoomSavePtr(pG->room_no)->item_find_flag, room_flag_no);
        }
    }
    return ret != 0;
}

static int itemFindFlgCk(SCE_AT_DATA_ITEM* item)
{
    return SceAtItemFindFlgCk(item->flag_no, item->room_flag_no);
}

int SceAtDestroy(u32 id)
{
    SCE_AT_DATA* at = SceAtPtr(id);

    if (at == NULL) {
        return 0;
    }
    SceAtSetEnable(at->id, false);
    DelPrim(&pSceAtSys->ot[15], &at->tag);
    if (at->flag & 4) {
        Mem_free(at);
    }
    return 1;
}

INCLUDE_ASM(SceAtCreateExecAt__FP6cModelP6tagVecfUcUcUcUcffUc9SCE_LEVELPvT11_Uc);

INCLUDE_ASM(SceAtCreateFieldAt__FP6cModelP6tagVecfUcUcUcUcffUc8FIELD_IDPP22SCE_AT_DATA_FIELD_INFO);

INCLUDE_ASM(SceAtCreateItemAt__FRC6tagVecUsUiSciP6cModels);

INCLUDE_ASM(SceAtReserveItemAt__FP3cEmRC6tagVecUsUiSci);

void SceAtCancelItemAt(cEm* em)
{
    for (int i = 0; i < 16; i++) {
        if (SceAtSys.reserve[i].em == em) {
            memset(&pG->save_item[SceAtSys.reserve[i].save_no], 0, sizeof(SAVE_ITEM));
            SceAtSys.reserve[i].em = NULL;
            SceAtSys.reserve[i].save_no = 0;
            break;
        }
    }
}

INCLUDE_ASM(itemEffType__FUs);

INCLUDE_ASM(itemSaveCk__FUsSc);

INCLUDE_ASM(SceAtLinkEtcDead__FUiUiUi);

INCLUDE_ASM(func_0026D030);

INCLUDE_ASM(SceAtSetEmItem__FP3cEmUi);

int SceAtSetEmItem(cEm* em, SCE_AT_ITEM* at)
{
    if (em == NULL) {
        return 0;
    }
    em->setItem(at->item.id, at->item.num, at->item.flag_no, at->item.room_flag_no, at->item.field_0x2c);
    at->field_0x46 = 0;
    return 1;
}

INCLUDE_ASM(SceAtSetSaveItem__Fv);

int saveItemFree()
{
    for (int i = 0; i < 256; i++) {
        if (pG->save_item[i].field_0x04 == 0) {
            return i;
        }
    }
    return -1;
}

void SceAtInitSaveItem()
{
    memset(pG->save_item, 0, sizeof(pG->save_item));
}

int SceAtCheckSaveItemId(u32 id, u16 room_no)
{
    for (int i = 0; i < 256; i++) {
        if (pG->save_item[i].field_0x04 == 0) {
            continue;
        }
        if (pG->save_item[i].field_0x06 != id) {
            continue;
        }
        if (room_no == 0xFFFF) {
            return 1;
        }
        if (room_no == pG->save_item[i].field_0x04) {
            return 1;
        }
    }
    return 0;
}

/* An item that lies in an area of type 20 belongs to its model */
void itemParentSet(SCE_AT_DATA* item)
{
    SCE_AT_DATA* at;

    if (item->parent) {
        return;
    }
    at = sceAtSetOtStart();
    while ((at = sceAtGetOtAddr(at)) != NULL) {
        if (!(at->flag & 1)) {
            continue;
        }
        if (at->type != 20) {
            continue;
        }
        if (at->parent && areaHitCheck(at, NULL, &item->item.pos, &item->item.pos) == 1) {
            SceAtSetParent(item, at->parent, 0);
        }
    }
}

static void itemModelParent(SCE_AT_DATA* at)
{
    if (at->parent) {
        Vec sca = { 0.0f, 0.0f, 0.0f };
        if (at->parent->sca.x != 0.0f) {
            sca.x = 1.0f / at->parent->sca.x;
        }
        if (at->parent->sca.y != 0.0f) {
            sca.y = 1.0f / at->parent->sca.y;
        }
        if (at->parent->sca.z != 0.0f) {
            sca.z = 1.0f / at->parent->sca.z;
        }
        at->item.model->be_flag &= ~0x4000;
        at->item.model->parts->sca = sca;
        at->item.model->setParent(at->parent, at->item.model->pos, at->item.model->ang);
    }
}

INCLUDE_ASM(SceAtSetItemModel__FUiP4cObj);

int SceAtSetItemModel(SCE_AT_ITEM* at, cObj* obj)
{
    if (at == NULL || obj == NULL) {
        return 0;
    }
    at->item.model = obj;
    if (at->item.id == 0xAF) {
        obj->field_0x157 = 1;
    }
    obj->pos.x = at->item.pos.x;
    obj->pos.y = at->item.pos.y;
    obj->pos.z = at->item.pos.z;
    if (at->field_0xa0 > 0.0f) {
        obj->ang.x = at->item.ang_x;
        obj->ang.y = at->item.ang_y;
        obj->ang.z = 0.0f;
    }
    obj->setNoSuspend(0);
    itemModelParent(at);
    return 1;
}

int SceAtSetShootDownItem(SCE_AT_ITEM* at, u32 bin, u32 tpl)
{
    Vec ang = { 0.0f, 0.0f, 0.0f };

    if (at->field_0xa0 > 0.0f) {
        ang.x = at->item.ang_x;
        ang.y = at->item.ang_y;
    }
    cEmItem* em = SetEmItem(bin, tpl, &at->item.pos, &ang, 0, 0);
    if (em == NULL) {
        at->item.model = NULL;
        return 0;
    }
    switch (at->item.id) {
    case 0x58:
    case 0x59:
        YarareInitCube(em, 0.0f, -85.0f, 0.0f, 85.0f, 170.0f, 300.0f, 0, 1);
        break;
    }
    em->setNoSuspend(1);
    at->item.model = em;
    return 1;
}

cModel* SceAtItemModelPtr(u32 id)
{
    SCE_AT_DATA* at = SceAtPtr(id);

    if (at && at->type == 3) {
        return at->item.model;
    }
    return NULL;
}

INCLUDE_ASM(SceAtItemHitCheck__FP11SCE_AT_ITEMP6tagVec);

INCLUDE_ASM(SceAtCheckSystemItemSet__FUiRUiT1RC6tagVecT3);

INCLUDE_ASM(itemCreate__FP11SCE_AT_DATA);

INCLUDE_ASM(SceAtItemAutoArea__FR13AREA_HIT_DATARC6tagVecf);

INCLUDE_ASM(itemDelete__FP11SCE_AT_DATA);

INCLUDE_ASM(itemEffDelete__FP16SCE_AT_DATA_ITEM);

INCLUDE_ASM(func_0026E870);

INCLUDE_ASM(func_0026F0F0);
