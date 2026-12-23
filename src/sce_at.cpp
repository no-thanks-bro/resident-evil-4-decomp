/* The places of a room and what happens there: doors, messages, items, functions of the room. */
#include "sce_at.h"
#include "noname.h"
#include "new.h"
#include "vector_at.h"
#include "EtcModel.h"
#include "area.h"
#include "act_btn.h"
#include "atari.h"
#include "at_check.h"
#include "cam_ctrl.h"
#include "card.h"
#include "em.h"
#include "em_atck.h"
#include "em_item.h"
#include "em_set.h"
#include "eprintf.h"
#include "est.h"
#include "eff_sys.h"
#include "event.h"
#include "examine.h"
#include "light.h"
#include "filter00.h"
#include "geometry.h"
#include "dmg.h"
#include "dvd.h"
#include "cockpit.h"
#include "pl_wep.h"
#include "angle.h"
#include "flag.h"
#include "global.h"
#include "item.h"
#include "item_model.h"
#include "libc.h"
#include "libgpu.h"
#include "main.h"
#include "main_mem.h"
#include "main_sub.h"
#include "mes.h"
#include "motion.h"
#include "obj.h"
#include "obj19.h"
#include "obj_wep.h"
#include "pad.h"
#include "pl_npc.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2scheduler.h"
#include "ps2snd.h"
#include "ps2vif1.h"
#include "pzl.h"
#include "read.h"
#include "roomdata.h"
#include "route.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "sscrn.h"
#include "sub.h"
#include "vu0math.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/sce_at.cpp"

#define RAD_TO_DEG (180.0f / PI)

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
    u8 hide_on;                      /* 0x98: Ashley hides, or comes out of it */
    SCE_AT_RESERVE reserve[16];      /* 0x9C */
    SCE_AT_DATA_CORNER* corner;      /* 0x11C: the camera looks around it now */
    /* size 0x120 */
};

/* What happens in an area of each type */
struct SCE_AT_FUNC {
    int (*func)(SCE_AT_DATA* at, cModel* model);
    int once;                        /* 0x04: only one of these in a frame */
};

static SCE_AT_DATA_CORNER pl_corner;
SCE_AT_SYS SceAtSys;
static SCE_AT_MODEL_FREE model_free[8];
static SCE_AT_SYS* pSceAtSys;

/* The line of a message at the bottom of the picture */
#define mesBottom() (336 - cMes.getMes(0)->getLineSpace() - cMes.getMes(0)->height - 1)

static inline int mesIsOn() { return cMes.mes[0].flag & 1; }

static void areaWorldCalc(AREA_HIT_DATA* area, SCE_AT_DATA* at);
static int areaHitCheck(SCE_AT_DATA* at, cModel* model, tagVec* pos, tagVec* pos2);
static void doorLockTask(SCE_AT_DATA* at);
static int atDoor(SCE_AT_DATA* at, cModel* model);
static int atCheck(cModel* model, u32 who);
static void itemGetTask(SCE_AT_DATA* at);
static void itemFullTask(SCE_AT_DATA* at);
static void itemMove();
static void cornerMove();
static void itemLinkMove();
static void modelFreeMove();
static void ashleyHideMove();
static void atNoHit(SCE_AT_DATA* at);
static void modelFreeInit();
static void modelFreeSet(void* bin, void* tpl);
static void keyExecTask(SCE_AT_DATA* at);
static void ladderCamTask(SCE_AT_DATA* at);
static void ladderPos(SCE_AT_DATA_LADDER* ladder, tagVec& pos, float& ang);
static int ladderFreeCk(SCE_AT_DATA_LADDER* ladder, cEm* em);
static int ashleyHideCk();
static void scrAtCreate(SCE_AT_DATA* at);
static void scrAtDelete(SCE_AT_DATA* at);
static int newId(u8* id);
static int itemFlgCk(SCE_AT_DATA_ITEM* item);
static int itemFindFlgCk(SCE_AT_DATA_ITEM* item);
static void itemFlgOn(SCE_AT_DATA_ITEM* item);
static void itemFindFlgOn(SCE_AT_DATA_ITEM* item);
static int itemEffType(u16 id);
static void itemParentSet(SCE_AT_DATA* item);
static int itemSaveCk(u16 id, s8 eff_type);
static int saveItemFree();
static void itemModelParent(SCE_AT_DATA* at);
static void itemCreate(SCE_AT_DATA* at);
static void itemDelete(SCE_AT_DATA* at);
static void itemEffDelete(SCE_AT_DATA_ITEM* item);
static void itemEffSet(SCE_AT_DATA* at, cModel* model);
static void itemEffSetEnd(SCE_AT_DATA* at, cModel* model);
static int atCrouch(SCE_AT_DATA* at, cModel* model);
static int atDamage(SCE_AT_DATA* at, cModel* model);
static int atExec(SCE_AT_DATA* at, cModel* model);
static int atField(SCE_AT_DATA* at, cModel* model);
static int atFlag(SCE_AT_DATA* at, cModel* model);
static int atHide(SCE_AT_DATA* at, cModel* model);
static int atHitModel(SCE_AT_DATA* at, cModel* model);
static int atItem(SCE_AT_DATA* at, cModel* model);
static int atItemUse(SCE_AT_DATA* at, cModel* model);
static int atKeyExec(SCE_AT_DATA* at, cModel* model);
static int atLadder(SCE_AT_DATA* at, cModel* model);
static int atMes(SCE_AT_DATA* at, cModel* model);
static int atNone(SCE_AT_DATA* at, cModel* model);
static int atPlMove(SCE_AT_DATA* at, cModel* model);
static int atSave(SCE_AT_DATA* at, cModel* model);
static int atScrAt(SCE_AT_DATA* at, cModel* model);
static int atWire(SCE_AT_DATA* at, cModel* model);

static SCE_AT_FUNC sce_at_func[] = {
    { atHitModel, 0 },
    { atDoor, 1 },
    { atExec, 0 },
    { atItem, 1 },
    { atFlag, 0 },
    { atMes, 1 },
    { atHitModel, 1 },
    { atHitModel, 0 },
    { atSave, 1 },
    { atNone, 0 },
    { atDamage, 0 },
    { atScrAt, 0 },
    { atHitModel, 0 },
    { atField, 0 },
    { atCrouch, 0 },
    { atKeyExec, 1 },
    { atLadder, 1 },
    { atItemUse, 0 },
    { atHide, 0 },
    { atPlMove, 0 },
    { atHitModel, 0 },
    { atWire, 0 },
};
static cModel* pShotItem = NULL; /* the item that is still to be shot, while its model is shown */

static inline void saveItemSet(int no, const tagVec& pos, u16 id, u32 num, s8 eff_type)
{
    pG->save_item[no].room_no = pG->room_no;
    pG->save_item[no].type = 0;
    pG->save_item[no].at_id = 0;
    pG->save_item[no].id = id;
    pG->save_item[no].num = num;
    pG->save_item[no].eff_type = eff_type;
    pG->save_item[no].x = (s16)(pos.x / 10.0f);
    pG->save_item[no].y = (s16)(pos.y / 10.0f);
    pG->save_item[no].z = (s16)(pos.z / 10.0f);
}

static inline bool isEasy() { return pG->not_easy == 0; }

static inline u8 itemKind(u16 id)
{
    ITEM_INFO info;

    itemInfo(id, &info);
    return info.type;
}

/* How many of it one finds */
static inline u8 itemFindNum(u16 id)
{
    ITEM_INFO info;

    itemInfo(id, &info);
    return info.num;
}

void SceAtInit(SCE_AT_HEADER* at_file, SCE_AT_HEADER* item_file)
{
    int i;

    pSceAtSys = &SceAtSys;
    SceAtSys.at_file = NULL;
    SceAtSys.at = NULL;
    SceAtSys.corner = NULL;
    SceAtSys.hide_on = 0;
    ClearOTagR(SceAtSys.ot, 16);
    modelFreeInit();
    for (i = 0; i < 16; i++) {
        SceAtSys.reserve[i].em = NULL;
        SceAtSys.reserve[i].save_no = 0;
    }
    SceAtWorkLoopInit();

    if (at_file && strcmp(at_file->id, "AEV") == 0 && at_file->version == 0x104) {
        pSceAtSys->at_file = at_file;
        pSceAtSys->at = (SCE_AT_DATA*)(at_file + 1);
        for (i = pSceAtSys->at_file->num - 1; i >= 0; i--) {
            AddPrim(&pSceAtSys->ot[pSceAtSys->at[i].priority], &pSceAtSys->at[i].tag);
        }
    }
    if (item_file && strcmp(item_file->id, "ITA") == 0 && item_file->version == 0x105) {
        pSceAtSys->item_file = item_file;
        pSceAtSys->item = (SCE_AT_ITEM*)(item_file + 1);
        for (i = pSceAtSys->item_file->num - 1; i >= 0; i--) {
            pSceAtSys->item[i].id += 0x80;
            AddPrim(&pSceAtSys->ot[pSceAtSys->item[i].priority], &pSceAtSys->item[i].tag);
        }
    }
}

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
    pG->loop_flag[0] = 0;
    pG->loop_flag[1] = 0;
    SceAtClearHitFlg();
    SceAtClearExecFlg();
}

/* The areas of type 0 collect the models in them anew */
static void hitModelClear()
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

void SceAtCheck()
{
    if (ashleyHideCk() == 1 && !Flg_ck(pG->status_flag, 11)) {
        ashleyHideMove();
    }
    itemLinkMove();
    if (Flg_ck(pG->stop_flag, 9)) {
        return;
    }
    modelFreeMove();
    SceAtWorkLoopInit();
    if (Flg_ck(pG->debug_flag, 69)) {
        return;
    }
    ItemMgr.flagclear();
    hitModelClear();
    itemMove();
    cornerMove();
    if (pSceAtSys->flag & 0x80000000) {
        if (Flg_ck(pG->status_flag, 1)) {
            pSceAtSys->flag &= ~0x80000000;
        } else {
            Flg_off(pG->status_flag, 2);
        }
    }
    atCheck(pPL, 1);
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* em = EmMgr.fastAt(i);
        if (pSUB && pSUB == em) {
            atCheck(em, 8);
        } else {
            switch (em->id) {
            case 0:
            case 33:
            case 35:
            case 36:
            case 38:
            case 39:
            case 40:
            case 41:
            case 42:
            case 46:
            case 59:
                break;
            default:
                if (em->id >= EM_ID_OBJ) {
                    break;
                }
            case 0x55:
                if (EmMoveActiveCheck(em)) {
                    atCheck(em, 2);
                }
                break;
            }
        }
    }
    Flg_off(pG->status_flag, 1);
    Flg_off(pG->status_flag, 2);
}

/* Looks which areas a character stands in and starts what they do */
static int atCheck(cModel* model, u32 who)
{
    Vec pos;
    Vec front;
    u32 trigger = 1;
    int once;
    SCE_AT_DATA* at;

    model->state.at_flag &= ~1;
    pos = model->pos;
    pos.y += 250.0f;
    front.x = 0.0f;
    front.y = 250.0f;
    front.z = 550.0f;
    PSMTXMultVec(model->mat, &front, &front);
    if (who & 1) {
        if (Flg_ck(pG->status_flag, 1)) {
            trigger = 3;
        }
        if (Flg_ck(pG->status_flag, 2)) {
            trigger |= 4;
        }
        SatMgr.hitCheck(pos, front, &front, NULL, 0, 0);
    }

    once = 0;
    at = sceAtSetOtStart();
    while ((at = sceAtGetOtAddr(at)) != NULL) {
        int type;

        if (!(at->flag & 1)) {
            continue;
        }
        if (!(at->who & who)) {
            continue;
        }
        if (!areaHitCheck(at, model, &front, &pos)) {
            if (at->type == 9) {
                atNoHit(at);
            }
            continue;
        }
        SceAtSetHitFlg(at->id);
        if (at->type == 2 && at->func == NULL) {
            continue;
        }
        if (at->func) {
            type = 2;
        } else {
            type = at->type;
        }
        if (at->hit_type & 8) {
            u32 disp = 0;
            u8 act_type = at->act_type;

            switch (at->act_color) {
            case SCEAT_ACT_COL_NORMAL:
                break;
            case SCEAT_ACT_COL_GREEN:
                disp = 0x80;
                break;
            case SCEAT_ACT_COL_RED:
                disp = 0x100;
                break;
            }
            if (at->type == 1) {
                disp |= 0x80;
            } else if (at->type == 21) {
                disp |= 0x100;
            }
            switch (type) {
            case 1:
                disp |= 0x80;
                break;
            case 14:
                if (PlGetStatus() & 0x8000) {
                    continue;
                }
                break;
            case 18: {
                if (pSUB == NULL) {
                    continue;
                }
                Vec from = pPL->pos;
                Vec to = pSUB->pos;
                from.y += 500.0f;
                to.y += 500.0f;
                if (ashleyHideCk()) {
                    continue;
                }
                if (SubCharHideCheck() != 1) {
                    continue;
                }
                if (!(RouteCkPosToPosDis(&from, &to) < 5000.0f)) {
                    continue;
                }
                ActBtn.set((ACTION_TYPE)act_type, (SCE_PRIORITY)at->priority, (void*)sce_at_func[type].func, at, 1,
                           ActionButton::BTN_SUB, ACTION_FUNC_TYPE_SCE_AT, model);
                continue;
            }
            case 3:
                if (pG->field_0x04) {
                    if (itemKind(at->item.id) != ITEM_TYPE_KEY) {
                        continue;
                    }
                }
                break;
            case 21:
                if (at->hit_ck_flag & 1) {
                    if (ABSF(Muku(&model->pos, &at->wire.to, model->ang.y, PI)) > 60.0f * DEG_TO_RAD) {
                        continue;
                    }
                }
                disp |= 0x100;
                break;
            }
            ActBtn.set((ACTION_TYPE)act_type, (SCE_PRIORITY)at->priority, (void*)sce_at_func[type].func, at, disp,
                       ActionButton::BTN_A, ACTION_FUNC_TYPE_SCE_AT, model);
        } else if ((at->type == 1 && at->func == NULL && at->hit_type & 2 && trigger & 4) || at->hit_type & trigger) {
            if (type < 22u) {
                if (once && sce_at_func[type].once) {
                    continue;
                }
                SceAtSetExecFlg(at->id);
                if (sce_at_func[type].func(at, model) == 1) {
                    once = 1;
                }
                if (at->hit_type & 0x80) {
                    if (type == 2 && at->func == NULL) {
                        continue;
                    }
                    SceAtSetEnable(at->id, false);
                }
            }
        }
    }
    return once;
}

/* The area where its model is now */
static void areaWorldCalc(AREA_HIT_DATA* area, SCE_AT_DATA* at)
{
    *area = at->area;
    if (at->parent) {
        Mtx mat;
        Mtx parent;

        if (at->parts >= 0) {
            cParts* parts = at->parent->getPartsPtr(at->parts);
            parent = parts->mat;
        } else {
            parent = at->parent->mat;
        }
        if (at->flag & 8) {
            low_RotMatrix(mat, (Vec){ 0.0f, 0.0f, 0.0f });
            mat[3][0] = parent[3][0];
            mat[3][1] = parent[3][1];
            mat[3][2] = parent[3][2];
        } else {
            mat = parent;
        }
        Vec point[4];
        switch (area->type) {
        case AREA_TYPE_SQUARE:
            point[0].y = point[1].y = point[2].y = point[3].y = area->square.y;
            point[0].x = area->square.corner[0][0];
            point[0].z = area->square.corner[0][1];
            point[1].x = area->square.corner[1][0];
            point[1].z = area->square.corner[1][1];
            point[2].x = area->square.corner[2][0];
            point[2].z = area->square.corner[2][1];
            point[3].x = area->square.corner[3][0];
            point[3].z = area->square.corner[3][1];
            PSMTXMultVec(mat, &point[0], &point[0]);
            PSMTXMultVec(mat, &point[1], &point[1]);
            PSMTXMultVec(mat, &point[2], &point[2]);
            PSMTXMultVec(mat, &point[3], &point[3]);
            area->square.y = point[0].y;
            area->square.corner[0][0] = point[0].x;
            area->square.corner[0][1] = point[0].z;
            area->square.corner[1][0] = point[1].x;
            area->square.corner[1][1] = point[1].z;
            area->square.corner[2][0] = point[2].x;
            area->square.corner[2][1] = point[2].z;
            area->square.corner[3][0] = point[3].x;
            area->square.corner[3][1] = point[3].z;
            break;
        case AREA_TYPE_CIRCLE:
        case AREA_TYPE_CONE:
            point[0].x = area->square.corner[0][0];
            point[0].y = area->square.y;
            point[0].z = area->square.corner[0][1];
            PSMTXMultVec(mat, &point[0], &point[0]);
            area->square.corner[0][0] = point[0].x;
            area->square.y = point[0].y;
            area->square.corner[0][1] = point[0].z;
            break;
        }
    }
}

static int areaHitCheck(SCE_AT_DATA* at, cModel* model, tagVec* front, tagVec* pos)
{
    AREA_HIT_DATA area;
    int hit;
    float ang;

    areaWorldCalc(&area, at);
    ang = at->hit_ang * 2 * DEG_TO_RAD;
    if (at->parent) {
        float ang_y;
        if (at->parts >= 0) {
            ang_y = at->parent->getPartsPtr(at->parts)->ang.y;
        } else {
            ang_y = at->parent->ang.y;
        }
        if (!(at->flag & 8)) {
            ang += ang_y;
            ang = LIMIT_ANGLE(ang);
        }
    }
    hit = 0;
    if (area.type == AREA_TYPE_CONE) {
        /* The view is never filled in: its cone is whatever lies on the stack. */
        Vec center = (Vec){ area.cone.x, area.cone.y, area.cone.z };
        tagGEOM_CONE_REV view;
        if (AreaViewCheck(&area, &view) == 1 && InScreenCheck(&center) == 1) {
            hit = 1;
        }
    } else {
        if (at->hit_ck_flag & 1) {
            if (front) {
                hit = AreaHitCheck(&area, front) == 1;
            }
        } else {
            if (pos) {
                hit = AreaHitCheck(&area, pos) == 1;
            }
        }
        if (model && at->hit_ck_flag & 2 && hit == 1) {
            float dir = ang - model->ang.y;
            dir = LIMIT_ANGLE(dir);
            if (dir < -at->hit_ang_width * 2 * DEG_TO_RAD || dir > at->hit_ang_width * 2 * DEG_TO_RAD) {
                hit = 0;
            }
        }
        if (at->type == 3 && hit == 1) {
            if (!SceAtItemHitCheck((SCE_AT_ITEM*)at, NULL)) {
                hit = 0;
            }
        }
    }
    return hit;
}

/* Notes the model as one that is in the area */
static int atHitModel(SCE_AT_DATA* at, cModel* model)
{
    for (u32 i = 0; i < 16; i++) {
        if (at->model[i] == NULL) {
            at->model[i] = model;
            break;
        }
    }
    return 0;
}

/* The player reads that the door is locked, or unlocks it */
static void doorLockTask(SCE_AT_DATA* at)
{
    switch (at->door.lock_type) {
    case 1:
        SndCall(6, (s8)at->door.se_no, &pPL->pos, 0, 0, NULL);
        if (pG->pl_type == 2) {
            SceMesSet(0xB2, 0x11, 1, 100, mesBottom());
        } else {
            SceMesSet(10, 0x11, 1, 100, mesBottom());
        }
        while (mesIsOn()) {
            TaskSleep(1);
        }
        break;
    case 2:
        SndCall(6, (s8)at->door.se_no, &pPL->pos, 0, 0, NULL);
        if (pG->pl_type == 2) {
            SceMesSet(0xB3, 0x11, 1, 100, mesBottom());
        } else {
            SceMesSet(11, 0x11, 1, 100, mesBottom());
        }
        while (mesIsOn()) {
            TaskSleep(1);
        }
        Flg_on(pG->door_flag, at->door.flag_no);
        break;
    }
    SceAtStopSemiautoCheck();
    pG->stop_flag[0] = pSceAtSys->stop_flag;
    at->flag |= 1;
    TaskExit();
}

int CheckAshleyActive()
{
    if (pSUB == NULL) {
        return 0;
    }
    if (RouteCkPosToPosDis(&pPL->pos, &pSUB->pos) > 5000.0f || ashleyHideCk() == 1 ||
        (pG->status_flag[2] & 0x20000000) || (SubCharGetStatus() & 0x2000000)) {
        return 0;
    }
    return 1;
}

int CheckDoorJumpWithAshley()
{
    if (pG->system_flag[0] & 0x1000) {
        return 1;
    }
    if (pSUB && !Flg_ck(pG->scenario_flag, 24)) {
        if (!CheckAshleyActive()) {
            return 0;
        }
    }
    return 1;
}

static int atDoor(SCE_AT_DATA* at, cModel* model)
{
    if (!CheckDoorJumpWithAshley()) {
        cMes.MesSet(0x76, 100, mesBottom(), 1, 0, 0, 4);
        Cckpt.lifeMeterDisp(false);
        return 1;
    }
    pSceAtSys->stop_flag = pG->stop_flag[0];
    KeyStop(0x540EFCF1000ULL);
    pG->stop_flag[0] = 0xFFFFFFFF;
    if (at->door.lock_type && !Flg_ck(pG->door_flag, at->door.flag_no)) {
        switch (at->door.lock_type) {
        case 1:
        case 2:
            TaskExec(1, (void*)doorLockTask, at);
            at->flag &= ~1;
            return 1;
        }
    }
    if (at->door.func) {
        SceSys.jump_func2 = (void (*)(void*))at->door.func;
        SceSys.jump_arg2 = at->door.arg;
        at->door.func = NULL;
    }
    SceSys.door_eff_type = at->door.eff_type;
    pG->next_pos.x = at->door.pos.x;
    pG->next_pos.y = at->door.pos.y;
    pG->next_pos.z = at->door.pos.z;
    pG->next_ang = at->door.pos.w;
    pG->room_no_old = pG->room_no;
    pG->part_old = pG->part;
    pG->next_stage = at->door.room[0];
    pG->next_room = at->door.room[1];
    pG->next_part = at->door.part;
    pG->dse_no = at->door.dse_no;
    pG->r_no = 4;
    pG->r_no_1 = 0;
    pG->r_no_2 = 0;
    pG->r_no_3 = 0;
    pG->continue_cnt_room = 0;
    Flg_off(pG->system_flag, 25);
    return 1;
}

static int atExec(SCE_AT_DATA* at, cModel* model)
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

static void modelFreeInit()
{
    memset(model_free, 0, sizeof(model_free));
}

/* The memory of a model is freed two frames later */
static void modelFreeSet(void* bin, void* tpl)
{
    for (u32 i = 0; i < 8; i++) {
        SCE_AT_MODEL_FREE* p = &model_free[i];
        if (p->time == 0) {
            p->bin = bin;
            p->tpl = tpl;
            p->time = 3;
            break;
        }
    }
}

static void modelFreeMove()
{
    for (u32 i = 0; i < 8; i++) {
        SCE_AT_MODEL_FREE* p = &model_free[i];
        if (p->time > 0) {
            p->time--;
            if (p->time <= 0) {
                if (p->bin) {
                    Mem_free(p->bin);
                }
                if (p->tpl) {
                    Mem_free(p->tpl);
                }
                p->bin = NULL;
                p->tpl = NULL;
                p->time = 0;
            }
        }
    }
}

/* Makes the model of the item from its files */
static int itemModelRead(SCE_AT_DATA* at)
{
    SCE_AT_DATA_ITEM* item = &at->item;

    if ((item->id == ITEM_BLACK_BASS || item->id == ITEM_BLACK_BASS_L) && item->model) {
        pShotItem = item->model;
        item->model = NULL;
        at->item.model_flag |= 8;
    }
    if (item->model == NULL) {
        char bin_name[32];
        char tpl_name[32];
        u32 bin;
        u32 tpl;
        int id;
        cObj* obj;

        sprintf(bin_name, "SS/cmn/itm%02x.bin", item->id);
        sprintf(tpl_name, "SS/cmn/itm%02x.tpl", item->id);
        bin = 0;
        tpl = 0;
        id = DvdReadN(bin_name, 0, 0, 0, 0, 5, SOURCE_FILE, 1071);
        if (Dvd.ReadCheck(id, NULL, NULL, &bin) < 0) {
            return 0;
        }
        id = DvdReadN(tpl_name, 0, 0, 0, 0, 5, SOURCE_FILE, 1081);
        if (Dvd.ReadCheck(id, NULL, NULL, &tpl) < 0) {
            if (bin) {
                Mem_free((void*)bin);
            }
            return 0;
        }
        obj = setItemObj(bin, tpl, vecZero, vecZero);
        if (obj == NULL) {
            if (bin) {
                Mem_free((void*)bin);
            }
            if (tpl) {
                Mem_free((void*)tpl);
            }
            return 0;
        }
        SceAtSetItemModel((SCE_AT_ITEM*)at, obj);
        at->item.model_flag |= 2;
    }
    return 1;
}

static void itemModelFree(SCE_AT_DATA* at, int keep)
{
    if ((at->item.model_flag & 2) && at->item.model) {
        void* bin = at->item.model->model_info->model_data;
        void* tpl = at->item.model->model_info->tex_palette;
        ObjMgr.destroy((cObj*)at->item.model);
        modelFreeSet(bin, tpl);
        at->item.model = NULL;
        at->item.model_flag &= ~2;
    }
    if (at->item.model_flag & 8) {
        at->item.model = pShotItem;
        pShotItem = NULL;
        at->item.model_flag &= ~8;
        if (!keep) {
            EmMgr.destroy((cEm*)at->item.model);
            at->item.model = NULL;
        }
    }
}

/* Leaves the item where it was */
static inline void itemGetCancel(SCE_AT_DATA* at, SCE_AT_DATA_ITEM* item)
{
    itemExam.reset();
    item->model->setNoSuspend(0);
    if (item->model_flag & 4) {
        item->model->setTrans(false);
        item->model_flag &= ~4;
    }
    itemModelFree(at, 1);
    Flg_off(pG->status_flag, 62);
    Flg_on(pG->status_flag, 67);
    SceSys.item_get = 0;
    SceUpCutEnd();
    PS2VIF1::VIF1Vu1SetMpg(MPGTYPE_SSCRN, MPGSETTING_BACK);
    SceExit();
}

/* Shows an item that was found, with its model, until it is taken or left */
static void itemGetTask(SCE_AT_DATA* at)
{
    static u32 disp_flag;
    static int sscrn;
    static int reload;
    static u8 alpha;
    SCE_AT_DATA_ITEM* item = &at->item;
    cModel* model = at->item.model;
    int select = 0;
    int ret = 1;
    int y = 336 - cMes.getMes(0)->getLineSpace() - cMes.getMes(0)->getHeight() - 39;

    PS2VIF1::VIF1Vu1SetMpg(MPGTYPE_SSCRN, MPGSETTING_KEEP);
    SceUpCutStart();
    reload = 0;
    Flg_on(pG->stop_flag, 1);

    switch (itemKind(item->id)) {
    case ITEM_TYPE_0:
    case ITEM_TYPE_4:
    case ITEM_TYPE_TREASURE:
    case ITEM_TYPE_KEY:
    case ITEM_TYPE_JEWEL:
        ret = ItemMgr.get(item->id, item->num);
        switch (itemKind(item->id)) {
        case ITEM_TYPE_KEY:
            SndCall(0, 0, NULL, 0, 0, NULL);
            break;
        case ITEM_TYPE_TREASURE:
        case ITEM_TYPE_JEWEL:
            SndCall(0, 0x13, NULL, 0, 0, NULL);
            break;
        }
        cMes.MesSet(0x15, 100, y, 0x11, 0, 0, 4);
        cMes.mes[0].item_no = item->id;
        if (itemKind(item->id) == ITEM_TYPE_KEY) {
            cMes.mes[0].key_wait = 30;
        }
        select = 0;
        break;
    case ITEM_TYPE_MONEY: {
        int money = pG->money;
        ret = ItemMgr.get(item->id, item->num);
        if (item->id == ITEM_BONUS_TIME) {
            cMes.getMes(0)->setNumber(ItemMgr.add_time, 0, 0);
            cMes.MesSet(0xA3, 100, y, 0x11, 0, 0, 4);
            SndCall(0, 0x40, NULL, 0, 0, NULL);
        } else if (item->id == ITEM_BONUS_POINTS) {
            cMes.getMes(0)->setNumber(ItemMgr.bonus_time, 0, 0);
            cMes.MesSet(0xA4, 100, y, 0x11, 0, 0, 4);
            SndCall(0, 0, NULL, 0, 0, NULL);
        } else {
            SndCall(0, 0x10, NULL, 0, 0, NULL);
            if (pG->money > money) {
                cMes.getMes(0)->setNumber(pG->money - money, 0, 0);
            }
            cMes.MesSet(0x14, 100, y, 0x10000011, 0, 0, 4);
        }
        select = 0;
        break;
    }
    case 3:
        if (itemKind(ItemMgr.weapon_id) == ITEM_TYPE_GRENADE) {
            reload = 1;
        }
        /* fall through */
    case 1:
    case 9:
        cMes.MesSet(0x11, 100, y, 0x111, 0, 0, 4);
        cMes.mes[0].item_no = item->id;
        select = 1;
        break;
    case 2:
        cMes.MesSet(0x13, 100, y, 0x211, 0, 0, 4);
        cMes.mes[0].item_no = item->id;
        if (item->num) {
            cMes.getMes(0)->setNumber(item->num, 0, 0);
        } else {
            int num = itemFindNum(item->id);
            cMes.getMes(0)->setNumber(num, 0, 0);
        }
        select = 1;
        break;
    case 14:
        cMes.MesSet(0x11, 100, y, 0x2011, 0, 0, 4);
        cMes.mes[0].item_no = item->id;
        select = 1;
        break;
    case 6:
        if (itemKind(ItemMgr.weapon_id) == ITEM_TYPE_RECOVER) {
            reload = 1;
        }
        switch (item->id) {
        case ITEM_FIRST_AID_SPRAY:
        case ITEM_GREEN_HERB:
        case ITEM_CHICKEN_EGG:
        case ITEM_BROWN_CHICKEN_EGG:
        case ITEM_GOLD_CHICKEN_EGG:
        case ITEM_GREEN_HERB_X2:
        case ITEM_GREEN_HERB_X3:
        case ITEM_MIXED_HERBS_GR:
        case ITEM_MIXED_HERBS_GRY:
        case ITEM_BLACK_BASS:
        case ITEM_BLACK_BASS_L:
            if (pG->pl_life >= pG->pl_life_max) {
                cMes.MesSet(0x11, 100, y, 0x411, 0, 0, 4);
            } else {
                cMes.MesSet(0x12, 100, y, 0x411, 0, 0, 4);
            }
            break;
        default:
            cMes.MesSet(0x11, 100, y, 0x411, 0, 0, 4);
            break;
        }
        cMes.mes[0].item_no = item->id;
        select = 1;
        break;
    case 10:
        if (!SubScreenOpen(SS_OPEN_FILE, SS_ATTR_NONE)) {
            SceSleep(1);
        }
        SubScreenWk.get_id = item->id;
        SubScreenWk.get_num = 1;
        sscrn = 1;
        break;
    case 11:
    case 13:
        break;
    }

    itemExam.setup();
    SceSleep(1);
    if (!item->model->isTrans()) {
        item->model->setTrans(true);
        item->model_flag |= 4;
    }
    Flg_on(pG->status_flag, 62);
    disp_flag = pG->disp_flag[0];
    pG->disp_flag[0] = 0xFFFFFFFF;
    Flg_off(pG->disp_flag, 15);
    Flg_off(pG->disp_flag, 5);
    Flg_off(pG->disp_flag, 18);
    Flg_off(pG->disp_flag, 20);
    Flg_off(pG->disp_flag, 11);
    int cancel = 0;
    Filter00SetAlpha(alpha);
    itemExam.init(at->item.id, model, 0);
    LightMgr.offScr(0x20);
    LightMgr.create(cLightMgr::LIT_TYPE_0, 9, -2, 0);
    sscrn = 0;
    if (select) {
        while (cMes.getMes(0)->result == 0 && !cancel) {
            itemExam.move();
            itemExam.trans();
            if (Key.trg & 0x40000000) {
                cMes.DeleteAll();
                ret = 0;
                cancel = 1;
            }
            SceSleep(1);
        }
        if (!cancel) {
            if (cMes.mes[0].result == 1) {
                ret = PutInCase(item->id, item->num, SubScreenWk.case_size);
                if (ret != 1) {
                    if (!SubScreenOpen(SS_OPEN_CASE_GET, SS_ATTR_NONE)) {
                        SceSleep(1);
                    }
                    SubScreenWk.get_id = item->id;
                    SubScreenWk.get_num = item->num;
                    sscrn = 1;
                }
            } else if (cMes.mes[0].result == 2) {
                ret = 0;
            } else {
                cItem use;
                use.id = item->id;
                if (item->num) {
                    use.num = item->num;
                } else {
                    use.num = itemFindNum(item->id);
                }
                ItemMgr.target = 0;
                ItemMgr.use(&use);
                ret = 1;
                PlMotionReset();
            }
        }
    } else {
        while (mesIsOn()) {
            itemExam.move();
            itemExam.trans();
            SceSleep(1);
        }
    }

    itemExam.quit();
    pG->disp_flag[0] = disp_flag;
    if (CamCtrl.area_no != -1) {
        LightMgr.update(CamCtrl.area_no, 0);
    } else {
        LightMgr.update(0, 0);
    }
    EffectEspDelete(1, 0x3B, model, NULL);
    EffectEspgenDelete(1, 0x3B, model);
    EffectEfmDelete(1, 0x3B, model);
    if (sscrn) {
        while (SubScreenWk.exit_flag == 0) {
            SceSleep(1);
        }
        if (SubScreenWk.is_got == 0) {
            itemGetCancel(at, item);
            return;
        }
    } else if (ret == 0) {
        itemGetCancel(at, item);
        return;
    }
    itemFlgOn(item);
    if (reload) {
        PlReloadBullet();
    }
    SceAtSetEnable(at->id, false);
    itemModelFree(at, 0);
    if (at->item.model) {
        switch (at->item.model->model_type) {
        case 0:
            EmMgr.destroy((cEm*)at->item.model);
            at->item.model = NULL;
            break;
        case 1:
            ObjMgr.destroy((cObj*)at->item.model);
            at->item.model = NULL;
            break;
        }
    }
    if (at->item.flag & 8) {
        if (at->item.save_no >= 0) {
            memset(&pG->save_item[at->item.save_no], 0, sizeof(SAVE_ITEM));
        }
    }
    if (at->flag & 4) {
        Mem_free(at);
        DelPrim(&pSceAtSys->ot[15], &at->tag);
    }
    SceSys.item_get = 0;
    SceUpCutEnd();
    Flg_off(pG->status_flag, 62);
    Flg_on(pG->status_flag, 67);
    PS2VIF1::VIF1Vu1SetMpg(MPGTYPE_SSCRN, MPGSETTING_BACK);
    SceExit();
}

static inline void itemFullEnd()
{
    SceSys.item_get = 0;
    Flg_on(pG->status_flag, 67);
    SceUpCutEnd();
    SceExit();
}

/* The same for an item without a model */
static void itemFullTask(SCE_AT_DATA* at)
{
    static int sscrn;
    static int reload;
    SCE_AT_DATA_ITEM* item = &at->item;
    int select = 0;
    int ret = 1;
    int y = 336 - cMes.getMes(0)->getLineSpace() - cMes.getMes(0)->getHeight() - 39;

    SceUpCutStart();
    pPL->setNoSuspend(1);
    Flg_off(pG->disp_flag, 1);
    reload = 0;

    switch (itemKind(item->id)) {
    case ITEM_TYPE_0:
    case ITEM_TYPE_4:
    case ITEM_TYPE_TREASURE:
    case ITEM_TYPE_KEY:
    case ITEM_TYPE_JEWEL:
        ret = ItemMgr.get(item->id, item->num);
        switch (itemKind(item->id)) {
        case ITEM_TYPE_KEY:
            SndCall(0, 0, NULL, 0, 0, NULL);
            break;
        case ITEM_TYPE_TREASURE:
        case ITEM_TYPE_JEWEL:
            SndCall(0, 0x13, NULL, 0, 0, NULL);
            break;
        }
        cMes.MesSet(0x15, 100, y, 0x11, 0, 0, 4);
        cMes.mes[0].item_no = item->id;
        if (itemKind(item->id) == ITEM_TYPE_KEY) {
            cMes.mes[0].key_wait = 30;
        }
        select = 0;
        break;
    case ITEM_TYPE_MONEY: {
        int money = pG->money;
        ret = ItemMgr.get(item->id, item->num);
        if (item->id == ITEM_BONUS_TIME) {
            cMes.getMes(0)->setNumber(ItemMgr.add_time, 0, 0);
            cMes.MesSet(0xA3, 100, y, 0x11, 0, 0, 4);
            SndCall(0, 0x40, NULL, 0, 0, NULL);
        } else if (item->id == ITEM_BONUS_POINTS) {
            cMes.getMes(0)->setNumber(ItemMgr.bonus_time, 0, 0);
            cMes.MesSet(0xA4, 100, y, 0x11, 0, 0, 4);
            SndCall(0, 0, NULL, 0, 0, NULL);
        } else {
            if (pG->money > money) {
                cMes.getMes(0)->setNumber(pG->money - money, 0, 0);
            }
            cMes.MesSet(0x14, 100, y, 0x10000011, 0, 0, 4);
            SndCall(0, 0x10, NULL, 0, 0, NULL);
        }
        select = 0;
        break;
    }
    case 3:
        if (itemKind(ItemMgr.weapon_id) == ITEM_TYPE_GRENADE) {
            reload = 1;
        }
        /* fall through */
    case 1:
    case 9:
        cMes.MesSet(0x11, 100, y, 0x111, 0, 0, 4);
        cMes.mes[0].item_no = item->id;
        select = 1;
        break;
    case 2:
        cMes.MesSet(0x13, 100, y, 0x211, 0, 0, 4);
        cMes.mes[0].item_no = item->id;
        if (item->num) {
            cMes.getMes(0)->setNumber(item->num, 0, 0);
        } else {
            int num = itemFindNum(item->id);
            cMes.getMes(0)->setNumber(num, 0, 0);
        }
        select = 1;
        break;
    case 14:
        cMes.MesSet(0x11, 100, y, 0x2011, 0, 0, 4);
        cMes.mes[0].item_no = item->id;
        select = 1;
        break;
    case 6:
        if (itemKind(ItemMgr.weapon_id) == ITEM_TYPE_RECOVER) {
            reload = 1;
        }
        switch (item->id) {
        case ITEM_FIRST_AID_SPRAY:
        case ITEM_GREEN_HERB:
        case ITEM_CHICKEN_EGG:
        case ITEM_BROWN_CHICKEN_EGG:
        case ITEM_GOLD_CHICKEN_EGG:
        case ITEM_GREEN_HERB_X2:
        case ITEM_GREEN_HERB_X3:
        case ITEM_MIXED_HERBS_GR:
        case ITEM_MIXED_HERBS_GRY:
        case ITEM_BLACK_BASS:
        case ITEM_BLACK_BASS_L:
            if (pG->pl_life >= pG->pl_life_max) {
                cMes.MesSet(0x11, 100, y, 0x411, 0, 0, 4);
            } else {
                cMes.MesSet(0x12, 100, y, 0x411, 0, 0, 4);
            }
            break;
        default:
            cMes.MesSet(0x11, 100, y, 0x411, 0, 0, 4);
            break;
        }
        cMes.mes[0].item_no = item->id;
        select = 1;
        break;
    case 10:
        if (!SubScreenOpen(SS_OPEN_FILE, SS_ATTR_NONE)) {
            SceSleep(1);
        }
        SubScreenWk.get_id = item->id;
        SubScreenWk.get_num = 1;
        sscrn = 1;
        break;
    case 11:
    case 13:
        break;
    }

    int cancel = 0;
    sscrn = 0;
    if (select) {
        while (cMes.getMes(0)->result == 0 && !cancel) {
            if (Key.trg & 0x40000000) {
                cMes.DeleteAll();
                ret = 0;
                cancel = 1;
            }
            SceSleep(1);
        }
        if (!cancel) {
            if (cMes.mes[0].result == 1) {
                ret = PutInCase(item->id, item->num, SubScreenWk.case_size);
                if (ret != 1) {
                    if (!SubScreenOpen(SS_OPEN_CASE_GET, SS_ATTR_NONE)) {
                        SceSleep(1);
                    }
                    SubScreenWk.get_id = item->id;
                    SubScreenWk.get_num = item->num;
                    sscrn = 1;
                }
            } else if (cMes.mes[0].result == 2) {
                itemFullEnd();
                return;
            } else {
                cItem use;
                use.id = item->id;
                if (item->num) {
                    use.num = item->num;
                } else {
                    use.num = itemFindNum(item->id);
                }
                ItemMgr.target = 0;
                ItemMgr.use(&use);
                ret = 1;
                PlMotionReset();
            }
        }
    } else {
        while (mesIsOn()) {
            SceSleep(1);
        }
    }

    if (sscrn) {
        while (SubScreenWk.exit_flag == 0) {
            SceSleep(1);
        }
        if (SubScreenWk.is_got == 0) {
            itemFullEnd();
            return;
        }
    } else if (ret == 0) {
        itemFullEnd();
        return;
    }
    itemFlgOn(item);
    if (reload) {
        PlReloadBullet();
    }
    SceAtSetEnable(at->id, false);
    if (at->item.flag & 8) {
        if (at->item.save_no >= 0) {
            memset(&pG->save_item[at->item.save_no], 0, sizeof(SAVE_ITEM));
        }
    }
    if (at->flag & 4) {
        Mem_free(at);
        DelPrim(&pSceAtSys->ot[15], &at->tag);
    }
    pPL->setNoSuspend(0);
    itemFullEnd();
}

static int atItem(SCE_AT_DATA* at, cModel* model)
{
    SCE_AT_DATA_ITEM* item = &at->item;
    SCE_TASK* task;

    KeyClear(0x540EFCF1000ULL);
    if (itemModelRead(at) == 1) {
        task = SceExec(7, (void*)itemGetTask, at, 0, SCE_PRIORITY_15, NULL);
        if (task) {
            SceSys.item_get = 1;
            task->task->attr |= 2;
            item->model->setNoSuspend(1);
        }
        return 1;
    } else {
        task = SceExec(7, (void*)itemFullTask, at, 0, SCE_PRIORITY_15, NULL);
        if (task) {
            SceSys.item_get = 1;
            task->task->attr |= 2;
        }
    }
    return 1;
}

#include "flag_rsf.h"

static int atFlag(SCE_AT_DATA* at, cModel* model)
{
    SCE_AT_DATA_FLAG* flg = &at->flg;

    switch (flg->kind) {
    case 0:
        if (flg->off == 0) {
            Flg_on(pG->room_flag, flg->no);
        } else {
            Flg_off(pG->room_flag, flg->no);
        }
        break;
    case 1:
        if (flg->off == 0) {
            RSF_ON(pG->room_no, flg->no);
        } else {
            RSF_OFF(pG->room_no, flg->no);
        }
        break;
    case 2:
        if (flg->off == 0) {
            Flg_on(pG->scenario_flag, flg->no);
        } else {
            Flg_off(pG->scenario_flag, flg->no);
        }
        break;
    }
    return 0;
}

static int atMes(SCE_AT_DATA* at, cModel* model)
{
    SCE_AT_DATA_MES* mes = &at->mes;

    if (mes->cut_no) {
        SceExec(7, (void*)SceAtSetMesThred, mes, 0, SCE_PRIORITY_2, NULL);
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

void SceAtSetMes(SCE_AT_DATA_MES* mes)
{
    u32 flag = 0x10;

    if (mes->cut_no) {
        SceUpCutStart();
        CamCtrl.CutCall(mes->cut_no - 1);
        flag = 0x30;
    }
    if (mes->mes_no >= 0) {
        if (mes->room_mes == 0) {
            SceMesSet(mes->mes_no, flag, 1, 100, mesBottom());
        } else {
            SceMesSet(mes->mes_no, flag | 1, 1, 100, mesBottom());
        }
    }
    if (mes->se_no) {
        if (mes->se_bank == 0) {
            SndCall(6, mes->se_no - 1, NULL, 0, 0, NULL);
        } else {
            SndCall(0, mes->se_no - 1, NULL, 0, 0, NULL);
        }
    }
    if (mes->cut_no) {
        if (mes->mes_no >= 0) {
            SceMesWait();
        }
        if (!(mes->flag & UP_CUT_ATTR_CAMERA_STAYS)) {
            CamCtrl.Comeback(0);
        }
        SceUpCutEnd();
    }
}

static int atSave(SCE_AT_DATA* at, cModel* model)
{
    if (pSUB && pG->status_flag[2] & 0x20000000) {
        cMes.MesSet(0xA6, 100, mesBottom(), 1, 0, 0, 4);
        return 1;
    } else {
        CardSave(*(u32*)at->work, 1);
        return 1;
    }
}

static int atNone(SCE_AT_DATA* at, cModel* model)
{
    return 0;
}

static void atNoHit(SCE_AT_DATA* at)
{
}

static int atDamage(SCE_AT_DATA* at, cModel* model)
{
    u32 time = at->damage.time;

    if (time == 0) {
        time = 1;
    }
    if (at->who & 1) {
        if (!pPL->dmg_info.isDamage() && pG->pl_life > 0) {
            u8 no_hit = 0xFF;
                        u32 kind = 0;
                        if (at->damage.flag & 1) {
                            kind = 1;
                        }
            if (at->damage.time) {
                no_hit = at->damage.time;
            }
            if (at->damage.flag & 2) {
                pPL->setDamage(at->damage.type, at->damage.point, kind, no_hit, at->damage.ang);
            } else {
                pPL->setDamage(at->damage.type, at->damage.point, kind, no_hit, 123.0f);
            }
        }
    }
    if (at->who & 8) {
        if (pSUB && pSUB->id != 2 && !pSUB->dmg_info.isDamage() && pG->sub_life > 0 && pG->sub_costume != 2) {
            u8 no_hit = 0xFF;
            u32 kind = at->damage.flag & 1;
            if (at->damage.time) {
                no_hit = at->damage.time;
            }
            if (at->damage.flag & 2) {
                ((cSubChar*)pSUB)->setDamage(at->damage.type, at->damage.point, kind, no_hit, at->damage.ang);
            } else {
                ((cSubChar*)pSUB)->setDamage(at->damage.type, at->damage.point, kind, no_hit, 123.0f);
            }
        }
    }
    if (at->who & 2) {
        Vec point[4];
        Vec pos;
        switch (at->area.type) {
        case AREA_TYPE_SQUARE:
            point[0].x = at->area.square.corner[0][0];
            point[0].y = at->area.square.y;
            point[0].z = at->area.square.corner[0][1];
            point[1].x = at->area.square.corner[3][0];
            point[1].y = at->area.square.y;
            point[1].z = at->area.square.corner[3][1];
            point[2].x = at->area.square.corner[2][0];
            point[2].y = at->area.square.y;
            point[2].z = at->area.square.corner[2][1];
            point[3].x = at->area.square.corner[1][0];
            point[3].y = at->area.square.y;
            point[3].z = at->area.square.corner[1][1];
            DmgMgr.set((DMG_TYPE)at->damage.type, time, point, at->area.square.height);
            return 0;
        case AREA_TYPE_CIRCLE:
            pos.x = at->area.square.corner[0][0];
            pos.y = at->area.square.y;
            pos.z = at->area.square.corner[0][1];
            DmgMgr.set((DMG_TYPE)at->damage.type, time, &pos, at->area.square.r, at->area.square.height);
            return 0;
        }
    }
    return 0;
}

static int atScrAt(SCE_AT_DATA* at, cModel* model)
{
    return 0;
}

static int atField(SCE_AT_DATA* at, cModel* model)
{
    if (*(int*)at->work == 0) {
        model->state.at_flag |= 1;
    }
    return 0;
}

static int atCrouch(SCE_AT_DATA* at, cModel* model)
{
    PlSetCrouch();
    return 0;
}

static int atKeyExec(SCE_AT_DATA* at, cModel* model)
{
    pSceAtSys->stop_flag = pG->stop_flag[0];
    KeyStop(0x540EFCF1000ULL);
    pG->stop_flag[0] = 0xFFFFFFFF;
    TaskExec(1, (void*)keyExecTask, at);
    return 0;
}

static void keyExecTask(SCE_AT_DATA* at)
{
    cMes.MesSet(12, 100, mesBottom(), 1, 0, 0, 4);
    while (mesIsOn()) {
        TaskSleep(1);
    }
    pG->stop_flag[0] = pSceAtSys->stop_flag;
    TaskExit();
}

/* The camera while the player climbs */
static void ladderCamTask(SCE_AT_DATA* at)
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
    SceSys.ladder_task = 0;
    SceExit();
}

static int atLadder(SCE_AT_DATA* at, cModel* model)
{
    Vec pos;
    float ang;

    ladderPos(&at->ladder, pos, ang);
    PlSetLadder(pos, ang, at->ladder.step);
    if (at->ladder.cut_no[0]) {
        SceSys.ladder_task = (s32)SceExec(7, (void*)ladderCamTask, at, 0, SCE_PRIORITY_2, NULL);
    }
    return 0;
}

/* Where one stands before the ladder */
static void ladderPos(SCE_AT_DATA_LADDER* ladder, tagVec& pos, float& ang)
{
    Vec ofs = { 0.0f, 0.0f, 300.0f };
    Vec rot = (Vec){ 0.0f, ladder->ang, 0.0f };
    Mtx mat;

    low_RotMatrix(mat, rot);
    TransMatrix(mat, ladder->pos);
    PSMTXMultVec(mat, &ofs, &pos);
    ang = ladder->ang + 3.1415927f;
    ang = LIMIT_ANGLE(ang);
}

/* No other enemy stands before the ladder */
static int ladderFreeCk(SCE_AT_DATA_LADDER* ladder, cEm* em)
{
    AREA_HIT_DATA area;
    Vec pos;
    float ang;

    ladderPos(ladder, pos, ang);
    AreaDataInit(&area, &pos, 500.0f, 2000.0f, 2);
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* other = EmMgr.fastAt(i);
        if (!other->isAlive()) {
            continue;
        }
        if (other->hp <= 0) {
            continue;
        }
        if (other->id > 0x20) {
            continue;
        }
        if (em == other) {
            continue;
        }
        if (AreaHitCheck(&area, &other->pos) == 1) {
            return 0;
        }
    }
    return 1;
}

static int atItemUse(SCE_AT_DATA* at, cModel* model)
{
    ItemMgr.available(*(u16*)at->work);
    return 0;
}

static int atHide(SCE_AT_DATA* at, cModel* model)
{
    SubCharCtrlHide(at->hide.pos, at->hide.field_0x10[0]);
    at->hide.step = 1;
    SndCall(6, 0x5E, NULL, 0, 0, NULL);
    return 0;
}

void SceAtDataSet_hide(u32 id, void* data)
{
    SCE_AT_DATA* at = SceAtPtr(id);

    if (at && at->type == 0x12) {
        at->hide.func = data;
    }
}

static int ashleyHideCk()
{
    if ((SubCharGetStatus() & 0x4000000) || (SubCharGetStatus() & 0x8000000) || (SubCharGetStatus() & 0x10000000) ||
        pSceAtSys->hide_on) {
        return 1;
    }
    return 0;
}

/* Ashley comes out of the place where she hides, when the player whistles */
static void ashleyHideMove()
{
    static int hide_time;
    SCE_AT_DATA* at = sceAtSetOtStart();

    while ((at = sceAtGetOtAddr(at)) != NULL) {
        if (!(at->flag & 1)) {
            continue;
        }
        if (at->type != 18) {
            continue;
        }
        if (at->hide.step != 0) {
            goto found; /* FAKE: with `break` and a test for NULL the loop comes out in another form */
        }
    }
    return;
found:
    switch (at->hide.step) {
    case 0:
        break;
    case 1:
        if (SubCharGetStatus() & 0x8000000) {
            if (at->hide.func) {
                SceKill((void* (*)(void*))at->hide.func);
                SceExec(SCE_TASK_ANY, at->hide.func, NULL, 0, SCE_PRIORITY_2, NULL);
            }
            at->hide.step++;
            pSceAtSys->hide_on = 1;
        }
        break;
    case 2:
        if (PlSetWhistle()) {
            at->hide.step++;
            KeyStop(0x540EFCF1000ULL);
            hide_time = 25;
        }
        break;
    case 3:
        if (hide_time == 0) {
            SCE_TASK* task = NULL;
            if (at->hide.func) {
                SceKill((void* (*)(void*))at->hide.func);
                task = SceExec(SCE_TASK_ANY, at->hide.func, (void*)1, 0, SCE_PRIORITY_2, NULL);
            }
            Flg_off(pG->stop_flag, 0);
            SubCharCtrlHide(pPL->pos, 0);
            if (at->hide.cut_no) {
                SceUpCutStart();
                Flg_off(pG->disp_flag, 2);
                pSUB->setNoSuspend(1);
                Flg_off(pG->stop_flag, 19);
                if (task) {
                    task->task->attr |= 2;
                }
                CamCtrl.CutCall(at->hide.cut_no - 1);
                at->hide.step++;
            } else {
                at->hide.step = 0;
                pSceAtSys->hide_on = 0;
            }
        }
        hide_time--;
        break;
    case 4:
        if (CamCtrl.IsMotionEnd() == 1) {
            pSUB->setNoSuspend(0);
            SceUpCutEnd();
            CamCtrl.Comeback(0);
            at->hide.step = 0;
            pSceAtSys->hide_on = 0;
        }
        break;
    }
}

static int atPlMove(SCE_AT_DATA* at, cModel* model)
{
    Vec ang;

    pPL->setPos(at->pl_move.pos);
    ang.x = 0.0f;
    ang.y = at->pl_move.ang;
    ang.z = 0.0f;
    pPL->setAng(ang);
    CamCtrl.qfps.setPlayerLocation(pPL->mat, pPL->floor_normal);
    return 0;
}

static int atWire(SCE_AT_DATA* at, cModel* model)
{
    SceExec(SCE_TASK_ANY, (void*)SceAdaHookShot, at, 0, SCE_PRIORITY_2, NULL);
    return 0;
}

void SceAtStopSemiautoCheck()
{
    pSceAtSys->flag |= 0x80000000;
}

void SceAtRoomSet()
{
    SCE_AT_DATA* at = sceAtSetOtStart();

    while ((at = sceAtGetOtAddr(at)) != NULL) {
        switch (at->type) {
        case 11:
            if (at->flag & 1) {
                scrAtCreate(at);
            }
            break;
        case 1:
            if (!(at->hit_type & 1) && !(at->hit_type & 8)) {
                at->hit_type = (at->hit_type & 0x80) | 8;
                at->act_type = ACTION_TYPE_OPEN;
                at->priority = 2;
                at->act_color = SCEAT_ACT_COL_GREEN;
            }
            break;
        case 5:
            if (!(at->hit_type & 8)) {
                at->hit_type = (at->hit_type & 0x80) | 8;
                at->act_type = ACTION_TYPE_CHECK;
                at->priority = 2;
            }
            break;
        case 14:
            if (!(at->hit_type & 8)) {
                at->hit_type = (at->hit_type & 0x80) | 8;
                at->act_type = ACTION_TYPE_CROUCH;
                at->priority = 5;
            }
            break;
        case 8:
            if (!(at->hit_type & 8)) {
                at->hit_type = (at->hit_type & 0x80) | 8;
                at->act_type = ACTION_TYPE_SAVE;
                at->priority = 5;
            }
            break;
        case 16:
            if (!(at->hit_type & 8)) {
                at->hit_type = (at->hit_type & 0x80) | 8;
                if (at->ladder.step > 0) {
                                    at->act_type = ACTION_TYPE_CLIMB_UP;
                                } else {
                                    at->act_type = ACTION_TYPE_CLIMB_DOWN;
                                }
                at->priority = 5;
            }
            break;
        case 18:
            if (!(at->hit_type & 8)) {
                at->hit_type = (at->hit_type & 0x80) | 8;
                at->act_type = ACTION_TYPE_HIDE;
                at->priority = 5;
            }
            break;
        case 17:
            at->hit_type = 1;
            break;
        case 21:
            if (!(at->hit_type & 8)) {
                at->hit_type = (at->hit_type & 0x80) | 8;
                at->act_type = ACTION_TYPE_GRAPPLE_GUN;
            }
            break;
        }
    }

    at = sceAtSetOtStart();
    while ((at = sceAtGetOtAddr(at)) != NULL) {
        if (!(at->flag & 1)) {
            continue;
        }
        if (at->type == 3) {
            if (at->item.id == 0x1000) {
                EmReadSearch(0x24, NULL, 0);
            }
            itemCreate(at);
        }
        if (isEasy() == true) {
                    if (at->mode_off & 2) {
                        SceAtSetEnable(at->id, false);
                    }
                } else {
                    if (at->mode_off & 1) {
                        SceAtSetEnable(at->id, false);
                    }
                }
    }
}

static void scrAtCreate(SCE_AT_DATA* at)
{
    if (at->area.type != AREA_TYPE_SQUARE || at->scr_at.made) {
        return;
    }
    Vec pos;
    Vec ang = { 0.0f, 0.0f, 0.0f };
    Vec point[4];
    float height;

    if (at->parent) {
        pos = at->parent->pos;
        point[0].x = at->parent->sca.x * at->area.square.corner[0][0];
        point[0].y = at->parent->sca.y * at->area.square.y;
        point[0].z = at->parent->sca.z * at->area.square.corner[0][1];
        point[1].x = at->parent->sca.x * at->area.square.corner[1][0];
        point[1].y = at->parent->sca.y * at->area.square.y;
        point[1].z = at->parent->sca.z * at->area.square.corner[1][1];
        point[2].x = at->parent->sca.x * at->area.square.corner[2][0];
        point[2].y = at->parent->sca.y * at->area.square.y;
        point[2].z = at->parent->sca.z * at->area.square.corner[2][1];
        point[3].x = at->parent->sca.x * at->area.square.corner[3][0];
        point[3].y = at->parent->sca.y * at->area.square.y;
        point[3].z = at->parent->sca.z * at->area.square.corner[3][1];
    } else {
        pos.x = at->area.square.corner[0][0];
        pos.y = at->area.square.y;
        pos.z = at->area.square.corner[0][1];
        point[0].x = 0.0f;
        point[0].y = 0.0f;
        point[0].z = 0.0f;
        point[1].x = at->area.square.corner[1][0] - at->area.square.corner[0][0];
        point[1].y = 0.0f;
        point[1].z = at->area.square.corner[1][1] - at->area.square.corner[0][1];
        point[2].x = at->area.square.corner[2][0] - at->area.square.corner[0][0];
        point[2].y = 0.0f;
        point[2].z = at->area.square.corner[2][1] - at->area.square.corner[0][1];
        point[3].x = at->area.square.corner[3][0] - at->area.square.corner[0][0];
        point[3].y = 0.0f;
        point[3].z = at->area.square.corner[3][1] - at->area.square.corner[0][1];
    }
    height = at->area.square.height;
    if (!(at->scr_at.flag & 2)) {
        if (!(at->scr_at.flag & 4)) {
            at->scr_at.sat_attr |= 0x40;
        }
        at->scr_at.sat = SatMgr.create(&pos, &ang, point, height, at->scr_at.sat_attr, at->scr_at.shape);
    }
    if (!(at->scr_at.flag & 1)) {
        at->scr_at.eat = EatMgr.create(&pos, &ang, point, height, at->scr_at.eat_attr, at->scr_at.shape);
    }
    at->scr_at.made = 1;
}

static void scrAtDelete(SCE_AT_DATA* at)
{
    if (at->scr_at.made == 1) {
        if (!(at->scr_at.flag & 2)) {
            SatMgr.destroy(at->scr_at.sat);
        }
        if (!(at->scr_at.flag & 1)) {
            EatMgr.cSatMgr::destroy(at->scr_at.eat);
        }
        at->scr_at.sat = NULL;
        at->scr_at.eat = NULL;
        at->scr_at.made = 0;
    }
}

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
static int newId(u8* id)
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

void SceAtSetDoorFunc(u32 id, void* func, void* arg)
{
    SCE_AT_DATA* at = SceAtPtr(id);

    if (at) {
        at->door.func = func;
        at->door.arg = arg;
    }
}

void SceAtDataSet_exec(u32 id, SCE_LEVEL level, u32 hit_type, void* func, void* arg, u8 priority)
{
    SCE_AT_DATA* at = SceAtPtr(id);

    if (at == NULL) {
        return;
    }
    if (at->type == 15) {
        at->exec.arg = arg;
        at->exec.func = func;
        at->exec.priority = priority;
        if (at->level > 20) {
            at->exec.level = 20;
        } else {
            at->exec.level = level;
        }
    } else {
        if (hit_type) {
            if (at->hit_type_old == 0) {
                at->hit_type_old = at->hit_type;
            }
            at->hit_type = hit_type;
        }
        if (at->level > 20) {
            at->level = 20;
        } else {
            at->level = level;
        }
        at->func = (void (*)(void*))func;
        at->arg = arg;
        at->task_priority = priority;
    }
}

void SceAtDataReset(u32 id)
{
    SCE_AT_DATA* at = SceAtPtr(id);

    if (at) {
        if (at->hit_type_old) {
            at->hit_type = at->hit_type_old;
            at->hit_type_old = 0;
        }
        at->level = 0;
        at->func = NULL;
    }
}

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

/* The area moves with the model from now on */
int SceAtSetParent(SCE_AT_DATA* at, cModel* model, u32 flag)
{
    if (model == NULL) {
        return 0;
    }
    if (at->parent == model) {
        return 0;
    }
    Vec inv = { 0.0f, 0.0f, 0.0f };
    if (model->sca.x != 0.0f) {
        inv.x = 1.0f / model->sca.x;
    }
    if (model->sca.y != 0.0f) {
        inv.y = 1.0f / model->sca.y;
    }
    if (model->sca.z != 0.0f) {
        inv.z = 1.0f / model->sca.z;
    }
    at->parent = model;
    at->parts = -1;
    at->flag |= flag;
    switch (at->area.type) {
    case AREA_TYPE_SQUARE:
        at->area.square.y -= model->pos.y;
        at->area.square.corner[0][0] -= model->pos.x;
        at->area.square.corner[0][1] -= model->pos.z;
        at->area.square.corner[1][0] -= model->pos.x;
        at->area.square.corner[1][1] -= model->pos.z;
        at->area.square.corner[2][0] -= model->pos.x;
        at->area.square.corner[2][1] -= model->pos.z;
        at->area.square.corner[3][0] -= model->pos.x;
        at->area.square.corner[3][1] -= model->pos.z;
        at->area.square.y *= inv.y;
        at->area.square.corner[0][0] *= inv.x;
        at->area.square.corner[0][1] *= inv.z;
        at->area.square.corner[1][0] *= inv.x;
        at->area.square.corner[1][1] *= inv.z;
        at->area.square.corner[2][0] *= inv.x;
        at->area.square.corner[2][1] *= inv.z;
        at->area.square.corner[3][0] *= inv.x;
        at->area.square.corner[3][1] *= inv.z;
        break;
    case AREA_TYPE_CIRCLE:
    case AREA_TYPE_CONE:
        at->area.square.corner[0][0] -= model->pos.x;
        at->area.square.y -= model->pos.y;
        at->area.square.corner[0][1] -= model->pos.z;
        at->area.square.corner[0][0] *= inv.x;
        at->area.square.y *= inv.y;
        at->area.square.corner[0][1] *= inv.z;
        break;
    default:
        return 0;
    }
    if (at->type == 3) {
        at->item.pos.x -= model->pos.x;
        at->item.pos.y -= model->pos.y;
        at->item.pos.z -= model->pos.z;
        at->item.pos.x *= inv.x;
        at->item.pos.y *= inv.y;
        at->item.pos.z *= inv.z;
        at->item.eff_ofs.x *= inv.x;
        at->item.eff_ofs.y *= inv.y;
        at->item.eff_ofs.z *= inv.z;
        if (at->item.eff_core_kind) {
            itemEffDelete(&at->item);
            itemEffSet(at, NULL);
        }
        if (at->item.model) {
            at->item.model->pos.x -= at->parent->pos.x;
            at->item.model->pos.y -= at->parent->pos.y;
            at->item.model->pos.z -= at->parent->pos.z;
            at->item.model->pos.x *= inv.x;
            at->item.model->pos.y *= inv.y;
            at->item.model->pos.z *= inv.z;
            itemModelParent(at);
        }
    }
    return 1;
}

int SceAtSetParent(u32 id, cModel* model, u32 flag)
{
    SCE_AT_DATA* at = SceAtPtr(id);
    int ret;

    if (at) {
        ret = SceAtSetParent(at, model, flag);
    } else {
        ret = 0;
    }
    return ret;
}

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

    at.mode_off = 0;
    memset(&at, 0, sizeof(at));
    at.door.pos.x = pos.x;
    at.door.pos.y = pos.y;
    at.door.pos.z = pos.z;
    at.door.pos.w = ang.y;
    at.door.room[0] = room_no >> 8;
    at.door.room[1] = room_no;
    at.door.part = kind;
    at.door.func = NULL;
    at.door.lock_type = 0;
    at.door.flag_no = 0;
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

/* The nearest ladder within 2 m */
int SceAtSearchLadder(cEm* em, tagVec& pos, float& ang, s8& step)
{
    SCE_AT_DATA* at;
    SCE_AT_DATA_LADDER* ladder;
    float min;

    if (pSceAtSys == NULL) {
        return 0;
    }
    if (em == NULL) {
        return 0;
    }
    ladder = NULL;
    min = 4000000.0f;
    at = sceAtSetOtStart();
    while ((at = sceAtGetOtAddr(at)) != NULL) {
        if (!(at->flag & 1)) {
            continue;
        }
        if (at->type != 16) {
            continue;
        }
        if (ladderFreeCk(&at->ladder, em) == 1) {
            float dist = PSVECSquareDistance(&em->pos, &at->ladder.pos);
            if (dist < min) {
                min = dist;
                ladder = &at->ladder;
            }
        }
    }
    if (ladder) {
        ladderPos(ladder, pos, ang);
        step = ladder->step;
        return 1;
    }
    return 0;
}

/* The camera looks around the corner where the player stands */
static void cornerMove()
{
    SCE_AT_DATA_CORNER* found = NULL;
    float min = 100000000.0f;
    float dist;
    float ang;
    SCE_AT_DATA* at = sceAtSetOtStart();

    while ((at = sceAtGetOtAddr(at)) != NULL) {
        if (!(at->flag & 1)) {
            continue;
        }
        if (at->type != 12) {
            continue;
        }
        SCE_AT_DATA_CORNER* corner = &at->corner;
        float r;
        if (pSceAtSys->corner == corner) {
            r = pSceAtSys->corner->r + pSceAtSys->corner->r_add;
            r = r * r;
        } else {
            r = corner->r;
            r = r * r;
        }
        dist = PSVECSquareDistance(&pPL->pos, &corner->pos);
        if (!(dist < r)) {
            continue;
        }
        if (!(dist < min)) {
            continue;
        }
        float y = pPL->pos.y - corner->pos.y;
        if (y * y > 250000.0f) {
            continue;
        }
        switch (corner->type) {
        case 0:
            ang = corner->ang - pPL->ang.y;
            ang = LIMIT_ANGLE(ang);
            if (pSceAtSys->corner == corner) {
                if (ang < -80.0f * DEG_TO_RAD || ang > 80.0f * DEG_TO_RAD) {
                    continue;
                }
            } else {
                if (ang < -60.0f * DEG_TO_RAD || ang > 60.0f * DEG_TO_RAD) {
                    continue;
                }
            }
            break;
        case 1:
            ang = GetXZAngleLocal(&pPL->pos, &corner->pos, pPL->ang.y);
            if (pSceAtSys->corner == corner) {
                if (ang < -135.0f * DEG_TO_RAD || ang > 10.0f * DEG_TO_RAD) {
                    continue;
                }
            } else {
                if (ang < -90.0f * DEG_TO_RAD || ang > -10.0f * DEG_TO_RAD) {
                    continue;
                }
            }
            break;
        }
        min = dist;
        found = corner;
    }
    if (found) {
        pSceAtSys->corner = found;
        CamCtrl.qfps.LRinfo(found);
        return;
    }
    switch (PlCornerCheck()) {
    case 2:
        pSceAtSys->corner = &pl_corner;
        pl_corner.pos = pPL->pos;
        pl_corner.ang = pPL->ang.y;
        CamCtrl.qfps.LRinfo(&pl_corner);
        break;
    case 0:
    case 1:
        if (pSceAtSys->corner) {
            dist = PSVECSquareDistance(&pPL->pos, &pSceAtSys->corner->pos);
            if (dist > 250000.0f) {
                pSceAtSys->corner = NULL;
            } else {
                ang = pSceAtSys->corner->ang - pPL->ang.y;
                ang = LIMIT_ANGLE(ang);
                if (!(ang < -70.0f * DEG_TO_RAD || ang > 70.0f * DEG_TO_RAD)) {
                    found = pSceAtSys->corner; /* FAKE: nothing reads it; something stood in this branch */
                } else {
                    pSceAtSys->corner = NULL;
                }
            }
        }
        CamCtrl.qfps.LRinfo(pSceAtSys->corner);
        break;
    }
}

/* The items that hang, fall, or are gone after a time */
static void itemMove()
{
    SCE_AT_DATA* at = sceAtSetOtStart();

    while ((at = sceAtGetOtAddr(at)) != NULL) {
        if (!(at->flag & 1)) {
            continue;
        }
        if (at->type != 3) {
            continue;
        }
        SCE_AT_DATA_ITEM_EX* item = (SCE_AT_DATA_ITEM_EX*)&at->item;
        itemFindFlgCk(item);
        if (item->flag & 0x10 && item->model) {
            cEmItem* em = (cEmItem*)item->model;
            if (em->ckStatus() == 3 && item->se_no_fall) {
                Vec pos = item->model->pos;
                pos.y -= 300.0f;
                SndCall(6, item->se_no_fall, &pos, 0, 0, NULL);
                item->se_no_fall = 0;
            }
            if (em->ckStatus() == 1) {
                item->flag &= ~0x10;
                item->pos = item->model->pos;
                item->pos.y += 100.0f;
                itemFindFlgOn(item);
                if (item->se_no) {
                    Vec pos = item->model->pos;
                    pos.y += 300.0f;
                    SndCall(6, item->se_no, &pos, 0, 0, NULL);
                }
                if (!(item->flag & 2)) {
                    SceAtItemAutoArea(at->area, em->pos, item->area_r);
                }
                cModel* model = item->model;
                if (model) {
                    Vec ang;
                    ang.x = 0.0f;
                    ang.y = 0.0f;
                    ang.z = 0.0f;
                    model->setAng(ang);
                }
                itemEffDelete(item);
                item->eff_type = 2;
                itemEffSet(at, item->model);
                itemParentSet(at);
            }
        }
        if (item->flag & 0x40) {
            if (item->model) {
                cItemObj* obj = (cItemObj*)at->item.model;
                float floor = EatMgr.getFloor(&obj->pos, NULL, 0.0f, 100000.0f, 0);
                obj->pos.y -= obj->speed;
                obj->speed += 10.0f;
                if (obj->pos.y < floor) {
                    obj->pos.y = floor;
                    item->flag &= ~0x40;
                    itemFindFlgOn(item);
                    if (item->se_no) {
                        Vec pos = item->model->pos;
                        pos.y += 300.0f;
                        SndCall(6, item->se_no, &pos, 0, 0, NULL);
                    }
                    if (!(item->flag & 2)) {
                        SceAtItemAutoArea(at->area, obj->pos, item->area_r);
                    }
                    if (item->model) {
                        item->model->ang.x = 0.0f;
                        item->model->ang.y = 0.0f;
                        item->model->ang.z = 0.0f;
                    }
                    itemEffDelete(item);
                    item->eff_type = 2;
                    itemEffSet(at, item->model);
                    itemParentSet(at);
                }
            }
        }
        if (item->flag & 0x20) {
            if (item->time) {
                if (pG->frame_cnt[0] % 30 == 0) {
                    item->time--;
                    if (item->time == 6) {
                        itemEffDelete(item);
                        itemEffSetEnd(at, NULL);
                    }
                }
            } else {
                at->item.flag &= ~0x20;
                SceAtSetEnable(at->id, false);
                if (at->item.model) {
                    switch (at->item.model->model_type) {
                    case 0:
                        EmMgr.destroy((cEm*)at->item.model);
                        at->item.model = NULL;
                        break;
                    case 1:
                        ObjMgr.destroy((cObj*)at->item.model);
                        at->item.model = NULL;
                        break;
                    }
                }
                if (at->flag & 4) {
                    Mem_free(at);
                    DelPrim(&pSceAtSys->ot[15], &at->tag);
                }
            }
        }
    }
}

void SceAtItemEmItemDelete()
{
    SCE_AT_DATA* at = sceAtSetOtStart();

    while ((at = sceAtGetOtAddr(at)) != NULL) {
        if (!(at->flag & 1)) {
            continue;
        }
        if (at->type != 3) {
            continue;
        }
        SCE_AT_DATA_ITEM* item = &at->item;
        if (item->flag & 0x20) {
            itemEffDelete(item);
            at->item.flag &= ~0x20;
            SceAtSetEnable(at->id, false);
            if (at->item.model) {
                switch (at->item.model->model_type) {
                case 0:
                    EmMgr.destroy((cEm*)at->item.model);
                    at->item.model = NULL;
                    break;
                case 1:
                    ObjMgr.destroy((cObj*)at->item.model);
                    at->item.model = NULL;
                    break;
                }
            }
            if (at->flag & 4) {
                Mem_free(at);
                DelPrim(&pSceAtSys->ot[15], &at->tag);
            }
        }
    }
}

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

static void itemFlgOn(SCE_AT_DATA_ITEM* item)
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

static void itemFindFlgOn(SCE_AT_DATA_ITEM* item)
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

int SceAtCreateExecAt(cModel* model, tagVec* point, float height, u8 hit_ck_flag, u8 hit_type, u8 who, u8 priority,
                      float ang, float width, u8 act_type, SCE_LEVEL level, void* func, void* arg, u8 task_priority)
{
    SCE_AT_DATA* at = (SCE_AT_DATA*)mem_calloc(sizeof(SCE_AT_DATA), NULL, 0, true, 13, 16);

    if (at && newId(&at->id)) {
        at->hit_ck_flag = hit_ck_flag;
        at->hit_type = hit_type;
        at->who = who;
        at->act_type = act_type;
        at->priority = priority;
        at->level = level;
        at->func = (void (*)(void*))func;
        at->arg = arg;
        at->task_priority = task_priority;
        at->parent = model;
        at->flag = 7;
        at->type = 2;
        at->parts = -1;
        at->hit_ang = (int)(ang * 0.5f * RAD_TO_DEG);
        at->hit_ang_width = (int)(width * 0.5f * RAD_TO_DEG);
        AreaDataInit(&at->area, &model->pos, 1500.0f, height, AREA_TYPE_SQUARE);
        at->area.square.y = (point[0].y + point[1].y + point[2].y + point[3].y) * 0.25f;
        at->area.square.corner[0][0] = point[0].x;
        at->area.square.corner[0][1] = point[0].z;
        at->area.square.corner[1][0] = point[1].x;
        at->area.square.corner[1][1] = point[1].z;
        at->area.square.corner[2][0] = point[2].x;
        at->area.square.corner[2][1] = point[2].z;
        at->area.square.corner[3][0] = point[3].x;
        at->area.square.corner[3][1] = point[3].z;
        AddPrim(&pSceAtSys->ot[at->priority], &at->tag);
        return at->id;
    }
    return -1;
}

int SceAtCreateFieldAt(cModel* model, tagVec* point, float height, u8 hit_ck_flag, u8 hit_type, u8 who, u8 priority,
                       float ang, float width, u8 act_type, FIELD_ID id, SCE_AT_DATA_FIELD_INFO** info)
{
    SCE_AT_DATA* at = (SCE_AT_DATA*)mem_calloc(sizeof(SCE_AT_DATA), NULL, 0, true, 13, 16);

    *info = NULL;
    if (at && newId(&at->id)) {
        at->hit_ck_flag = hit_ck_flag;
        at->hit_type = hit_type;
        at->who = who;
        at->act_type = act_type;
        at->level = 0;
        at->func = NULL;
        at->arg = NULL;
        at->priority = priority;
        at->task_priority = 0;
        at->parent = model;
        at->flag = 7;
        at->type = 13;
        at->parts = -1;
        at->hit_ang = (int)(ang * 0.5f * RAD_TO_DEG);
        at->hit_ang_width = (int)(width * 0.5f * RAD_TO_DEG);
        AreaDataInit(&at->area, &model->pos, 1500.0f, height, AREA_TYPE_SQUARE);
        at->area.square.y = (point[0].y + point[1].y + point[2].y + point[3].y) * 0.25f;
        at->area.square.corner[0][0] = point[0].x;
        at->area.square.corner[0][1] = point[0].z;
        at->area.square.corner[1][0] = point[1].x;
        at->area.square.corner[1][1] = point[1].z;
        at->area.square.corner[2][0] = point[2].x;
        at->area.square.corner[2][1] = point[2].z;
        at->area.square.corner[3][0] = point[3].x;
        at->area.square.corner[3][1] = point[3].z;
        at->field.id = id;
        at->field.model = model;
        AddPrim(&pSceAtSys->ot[at->priority], &at->tag);
        *info = &at->field;
        return at->id;
    }
    return -1;
}

int SceAtCreateItemAt(const tagVec& pos, u16 id, u32 num, s8 eff_type, int save_no, cModel* parent, short parts)
{
    SCE_AT_DATA* at = (SCE_AT_DATA*)mem_calloc(sizeof(SCE_AT_DATA), NULL, 0, true, 13, 16);
    u32 bin;
    u32 tpl;

    if (at == NULL) {
        return -1;
    }
    if (!newId(&at->id)) {
        return -1;
    }
    if (save_no < 0) {
        if (itemSaveCk(id, eff_type) == 1) {
            save_no = saveItemFree();
            if (save_no >= 0) {
                saveItemSet(save_no, pos, id, num, eff_type);
                at->item.flag |= 8;
            }
        } else if (save_no == -1) {
            at->item.time = 0x3D;
            at->item.flag |= 0x20;
        }
    } else {
        at->item.flag |= 8;
    }
    at->flag = 7;
    at->parent = parent;
    at->parts = parts;
    at->type = 3;
    at->hit_ck_flag |= 1;
    at->who = 1;
    at->hit_type = 8;
    at->priority = 8;
    at->act_type = ACTION_TYPE_TAKE;
    SceAtItemAutoArea(at->area, pos, 0.0f);
    at->item.id = id;
    at->item.flag_no = 0;
    at->item.num = num;
    at->item.room_flag_no = 0;
    if (eff_type >= -1 && (eff_type <= 0 || eff_type == 6)) {
        at->item.eff_type = itemEffType(id);
    } else {
        at->item.eff_type = eff_type;
    }
    at->item.save_no = save_no;
    at->item.model = NULL;
    if (at->item.eff_type == 8) {
        at->item.pos.x = pos.x;
        at->item.pos.y = pos.y + 1000.0f;
        at->item.pos.z = pos.z;
    } else {
        at->item.pos.x = pos.x;
        at->item.pos.y = pos.y + 100.0f;
        at->item.pos.z = pos.z;
    }
    if (ItemGetBinTplAddr(id, &bin, &tpl)) {
        SceAtSetItemModel((SCE_AT_ITEM*)at, setItemObj(bin, tpl, vecZero, vecZero));
    }
    if (at->item.eff_type != 7 && at->item.eff_type != 8) {
        if (at->item.model) {
            at->item.model->be_flag &= ~BE_TRANS;
        }
    }
    itemParentSet(at);
    itemEffSet(at, NULL);
    AddPrim(&pSceAtSys->ot[at->priority], &at->tag);
    return at->id;
}

void SceAtReserveItemAt(cEm* em, const tagVec& pos, u16 id, u32 num, s8 eff_type, int save_no)
{
    int i;
    int no;

    if (save_no >= 0) {
        return;
    }
    if (itemSaveCk(id, eff_type) != 1) {
        return;
    }
    for (i = 0; i < 16; i++) {
        if (SceAtSys.reserve[i].em == em) {
            return;
        }
    }
    for (i = 0; i < 16; i++) {
        if (SceAtSys.reserve[i].em == NULL) {
            break;
        }
    }
    if (i == 16) {
        return;
    }
    no = saveItemFree();
    SceAtSys.reserve[i].save_no = no;
    SceAtSys.reserve[i].em = em;
    if (no >= 0) {
        saveItemSet(no, pos, id, num, eff_type);
    }
}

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

static int itemEffType(u16 id)
{
    if (id == ITEM_CAMP_KEY) {
        return 8;
    }
    switch (itemKind(id)) {
    case ITEM_TYPE_WEAPON:
    case ITEM_TYPE_BULLET:
    case ITEM_TYPE_GRENADE:
    case ITEM_TYPE_4:
        return 5;
    case ITEM_TYPE_RECOVER:
        return 4;
    case ITEM_TYPE_0:
    case ITEM_TYPE_TREASURE:
    case ITEM_TYPE_KEY:
        return 2;
    case ITEM_TYPE_MONEY:
    case ITEM_TYPE_PARTS:
    case ITEM_TYPE_FILE:
    case ITEM_TYPE_OUTFIT:
    case ITEM_TYPE_JEWEL:
    default:
        return 3;
    }
}

/* The item stays where it is when the player leaves the room */
static int itemSaveCk(u16 id, s8 eff_type)
{
    if (eff_type == 7) {
        return 1;
    }
    if (eff_type == 8) {
        return 1;
    }
    switch (itemKind(id)) {
    case ITEM_TYPE_TREASURE:
        return 1;
    case ITEM_TYPE_KEY:
        return 1;
    case ITEM_TYPE_SAMPLE:
        return 1;
    }
    return 0;
}

void SceAtLinkEtcDead(u32 id, u32 etc_no, u32 mode)
{
    SCE_AT_DATA* at = SceAtPtr(id);
    cEm* em[4];

    if (at == NULL) {
        return;
    }
    if (getRoomEtcBreak(etc_no, em, 1) != 1) {
        return;
    }
    if (!(*GetEtcFlgPtr(etc_no, pG->room_no) & 1)) {
        at->link_no = etc_no;
        at->link_type = 2;
        if (mode == 1) {
            SceAtSetEnable(id, false);
        } else {
            SceAtSetEnable(id, true);
        }
    } else {
        at->link_type = 0;
        at->link_no = 0;
        if (mode == 1) {
            SceAtSetEnable(id, true);
        } else {
            SceAtSetEnable(id, false);
        }
    }
}

/* Whether the enemy that an area waits for is dead; for an item, whether it lets go of it */
static inline int emGone(SCE_AT_DATA* at, cEm* em)
{
    if (em) {
        if (at->type == 3) {
            if (em->checkStatus(EM_STATUS_8) == 1) {
                return 1;
            }
            return 0;
        }
        {
        if (!em->checkStatus(EM_STATUS_5)) {
            return 1;
        }
        return 0;
        }
    }
    if (CkEmDie(at->link_no)) {
        return 1;
    }
    return 0;
}
/* The areas that wait for an enemy to die or for something in the room to break */
static void itemLinkMove()
{
    SCE_AT_DATA* at = sceAtSetOtStart();

    while ((at = sceAtGetOtAddr(at)) != NULL) {
        switch (at->link_type) {
        case 0:
            break;
        case 1: {
            cEm* em = GetEmPtrFromList(at->link_no);
            if (emGone(at, em) == 1) {
                if (at->flag & 1) {
                    SceAtSetEnable(at->id, false);
                } else if (at->type == 3) {
                    if (at->item.eff_type == 0 || at->item.eff_type == 6) {
                        at->item.eff_type = itemEffType(at->item.id);
                    }
                    if (!itemSaveCk(at->item.id, at->item.eff_type)) {
                        SceAtSetEnable(at->id, true);
                        itemFlgOn(&at->item);
                        at->item.time = 0x3D;
                        at->item.flag |= 0x20;
                    } else {
                        SceAtSetEnable(at->id, true);
                    }
                } else {
                    SceAtSetEnable(at->id, true);
                }
                at->link_type = 0;
                at->link_no = 0;
            }
            if (at->type == 3 && !(at->item.flag & 1)) {
                em = GetEmPtrFromList(at->link_no);
                if (em && !(at->item.flag & 1)) {
                    SceAtSetEmItem(em, (SCE_AT_ITEM*)at);
                }
            }
            break;
        }
        case 2: {
            cEm* em;
            if (getRoomEtcBreak(at->link_no, &em, 0) == 1 && *GetEtcFlgPtr(at->link_no, pG->room_no) & 1) {
                if (at->flag & 1) {
                    SceAtSetEnable(at->id, false);
                } else {
                    SceAtSetEnable(at->id, true);
                }
                at->link_type = 0;
                at->link_no = 0;
            }
            break;
        }
        }
    }
}

int SceAtSetEmItem(cEm* em, u32 id)
{
    SCE_AT_DATA* at = SceAtPtr(id);
    int ret;

    if (at) {
        ret = SceAtSetEmItem(em, (SCE_AT_ITEM*)at);
    } else {
        ret = 0;
    }
    return ret;
}

int SceAtSetEmItem(cEm* em, SCE_AT_ITEM* at)
{
    if (em == NULL) {
        return 0;
    }
    em->setItem(at->item.id, at->item.num, at->item.flag_no, at->item.room_flag_no, at->item.eff_type);
    at->link_type = 0;
    return 1;
}

void SceAtSetSaveItem()
{
    for (int i = 0; i < 256; i++) {
        if (pG->save_item[i].room_no == 0 || pG->save_item[i].room_no != pG->room_no) {
            continue;
        }
        switch (pG->save_item[i].type) {
        case 0: {
            Vec pos;
            pos.x = pG->save_item[i].x * 10.0f;
            pos.y = pG->save_item[i].y * 10.0f;
            pos.z = pG->save_item[i].z * 10.0f;
            SceAtCreateItemAt(pos, pG->save_item[i].id, pG->save_item[i].num, pG->save_item[i].eff_type, i, NULL, -1);
            break;
        }
        case 1: {
            SCE_AT_DATA* at = SceAtPtr(pG->save_item[i].at_id);
            at->item.id = pG->save_item[i].id;
            at->item.num = pG->save_item[i].num;
            at->item.flag |= 8;
            at->item.save_no = i;
            break;
        }
        }
    }
}

static int saveItemFree()
{
    for (int i = 0; i < 256; i++) {
        if (pG->save_item[i].room_no == 0) {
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
        if (pG->save_item[i].room_no == 0) {
            continue;
        }
        if (pG->save_item[i].id != id) {
            continue;
        }
        if (room_no == 0xFFFF) {
            return 1;
        }
        if (room_no == pG->save_item[i].room_no) {
            return 1;
        }
    }
    return 0;
}

/* An item that lies in an area of type 20 belongs to its model */
static void itemParentSet(SCE_AT_DATA* item)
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

int SceAtSetItemModel(u32 id, cObj* obj)
{
    SCE_AT_DATA* at = SceAtPtr(id);
    int ret;

    if (at) {
        SceAtSetItemModel((SCE_AT_ITEM*)at, obj);
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}

int SceAtSetItemModel(SCE_AT_ITEM* at, cObj* obj)
{
    if (at == NULL || obj == NULL) {
        return 0;
    }
    at->item.model = obj;
    if (at->item.id == ITEM_FILE_ALERT_ORDER) {
        obj->ot_kind = 1;
    }
    obj->pos.x = at->item.pos.x;
    obj->pos.y = at->item.pos.y;
    obj->pos.z = at->item.pos.z;
    if (at->ang_on > 0.0f) {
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

    if (at->ang_on > 0.0f) {
        ang.x = at->item.ang_x;
        ang.y = at->item.ang_y;
    }
    cEmItem* em = SetEmItem(bin, tpl, &at->item.pos, &ang, 0, 0);
    if (em == NULL) {
        at->item.model = NULL;
        return 0;
    }
    switch (at->item.id) {
    case ITEM_PEARL_PENDANT:
    case ITEM_BRASS_POCKET_WATCH:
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

/* No wall is between the player and the item */
int SceAtItemHitCheck(SCE_AT_ITEM* at, tagVec* item_pos)
{
    Vec pos;
    u8 flag = at->item.flag;

    if (flag & 0x10) {
        return 0;
    }
    if (flag & 4) {
        return 1;
    }
    if (item_pos == NULL) {
        pos = at->item.pos;
        if (at->parent) {
            Mtx mat;
            Mtx parent;

            if (at->parts >= 0) {
                cParts* parts = at->parent->getPartsPtr(at->parts);
                parent = parts->mat;
            } else {
                parent = at->parent->mat;
            }
            if (at->flag & 8) {
                low_RotMatrix(mat, (Vec){ 0.0f, 0.0f, 0.0f });
                mat[3][0] = parent[3][0];
                mat[3][1] = parent[3][1];
                mat[3][2] = parent[3][2];
            } else {
                mat = parent;
            }
            PSMTXMultVec(mat, &pos, &pos);
        }
    } else {
        pos = *item_pos;
    }
    Vec from;
    Vec to;
    from = pPL->pos;
    to = pos;
    to.y += 200.0f;
    from.y = to.y;
    if (!EatMgr.hitCheck(to, from, NULL, NULL, 0, 0)) {
        return 1;
    }
    from = pPL->pos;
    to = pos;
    to.y += 600.0f;
    from.y = to.y;
    if (!EatMgr.hitCheck(to, from, NULL, NULL, 0, 0)) {
        return 1;
    }
    from = pPL->pos;
    to = pos;
    to.y += 200.0f;
    from.y += 1800.0f;
    return !EatMgr.hitCheck(to, from, NULL, NULL, 0, 0);
}

int SceAtCheckSystemItemSet(u32 id, u32& item_id, u32& num, const tagVec& pos, const tagVec& ang)
{
    switch (id) {
    case 0x1000: {
        EM_LIST list;
        int one;

        /* FAKE: one variable for the number 1, set twice, gives the registers of the game */
        one = 1;
        list.id = 0x24;
        list.type = 0;
        list.set_no = 0;
        list.em_flag = one;
        list.pos_x = (s16)(pos.x / 10.0f);
        list.pos_y = (s16)(pos.y / 10.0f);
        list.pos_z = (s16)(pos.z / 10.0f);
        if (ang.z > 0.0f) {
            list.ang_x = (s16)(ang.x * RAD_TO_DEG) * 0x8000 / 360;
            list.ang_y = (s16)(ang.y * RAD_TO_DEG) * 0x8000 / 360;
            list.ang_z = 0;
        } else {
            list.ang_x = 0;
            list.ang_y = 0;
            list.ang_z = 0;
        }
        one = 1;
        list.guard_r = one;
        list.hp = 1000;
        list.character = 0;
        EmSetEvent(&list);
        break;
    }
    case 0x1001:
        if (RandomItemCk(0x10, item_id, num, 0) == 1) {
            return 1;
        }
        item_id = 0xFFFF;
        num = 0;
        return 0;
    case 0x1002:
        if (RandomItemCk(0x10, item_id, num, 1) == 1) {
            return 1;
        }
        item_id = 0xFFFF;
        num = 0;
        return 0;
    case 0x1003:
        switch (pG->pl_type) {
        case 0:
        case 1:
        default:
            item_id = ITEM_SHOTGUN_SHELLS;
            num = 15;
            break;
        case 2:
            item_id = ITEM_TMP_AMMO;
            num = 100;
            break;
        case 4:
            item_id = ITEM_ARROWS;
            num = 20;
            break;
        case 3:
        case 5:
            item_id = ITEM_HAND_GRENADE;
            num = 1;
            break;
        }
        return 1;
    case 0x1004:
        switch (pG->pl_type) {
        case 0:
        case 1:
        default:
            item_id = ITEM_SHOTGUN_SHELLS;
            num = 10;
            break;
        case 2:
            item_id = ITEM_RIFLE_AMMO;
            num = 10;
            break;
        case 4:
            item_id = ITEM_ARROWS;
            num = 10;
            break;
        case 3:
            item_id = ITEM_TMP_AMMO;
            num = 50;
            break;
        case 5:
            item_id = ITEM_MAGNUM_AMMO;
            num = 5;
            break;
        }
        return 1;
    case 0x1005:
        switch (pG->pl_type) {
        case 4:
            item_id = ITEM_FLASH_GRENADE;
            num = 1;
            break;
        case 3:
            item_id = ITEM_TMP_AMMO;
            num = 25;
            break;
        case 0:
        case 1:
        case 2:
        case 5:
        default:
            item_id = ITEM_HANDGUN_AMMO;
            num = 20;
            break;
        }
        return 1;
    default:
        if (id < 0x1000) {
            item_id = id;
            num = 0;
            return 1;
        }
        break;
    }
    item_id = 0xFFFF;
    num = 0;
    return 0;
}

/* Is the item not for the easy mode, or not for the others? */
static inline int modeOff(SCE_AT_DATA* at)
{
    if (pG->not_easy == 0) {
        return at->mode_off & 2;
    } else {
        return at->mode_off & 1;
    }
}

/* Puts the item in its place, if it is there already and was not taken */
static void itemCreate(SCE_AT_DATA* at)
{
    SCE_AT_DATA_ITEM_EX* item;
    cEm* em = NULL;
    int on = 1;
    int player;

    if (modeOff(at)) {
        SceAtSetEnable(at->id, false);
        return;
    }

    item = (SCE_AT_DATA_ITEM_EX*)&at->item;
    if (pG->pl_type == 0) {
        player = 1;
    } else {
        player = 2;
    }

    switch (at->link_type) {
    case 1: {
        cEm* list_em = GetEmPtrFromList(at->link_no);
        if (CkEmDie(at->link_no)) {
            if (!(item->flag & 1)) {
                if (list_em) {
                    item->pos = list_em->pos;
                } else {
                    on = 0;
                }
            }
        } else {
            on = 0;
        }
        break;
    }
    case 2:
        if (!getRoomEtcBreak(at->link_no, &em, 1)) {
            on = 0;
            break;
        }
        if (SYS_CK(SYSTEM_FLAG_13)) {
            if (item->eff_type >= 3 && item->eff_type <= 6) {
                item->eff_type = 2;
            }
        }
        if (!(*GetEtcFlgPtr(at->link_no, pG->room_no) & 1)) {
            on = 0;
            break;
        }
        if (!(item->flag & 1) && em) {
            item->pos = em->pos;
            item->pos.y += 50.0f;
            if (item->ang_on == 0.0f) {
                item->ang_x = 0.0f;
                item->ang_on = 1.0f;
                item->ang_y = GetXZAngle(&em->pos, &pPL->pos);
            }
        }
        break;
    }

    on++; /* FAKE: does nothing; the variable needs one more use for the registers of the game */
    on--;
    if (!itemFlgCk(item) && (item->pl_bit & player || item->pl_bit == 0) && on == 1) {
        u32 id;
        u32 num;
        Vec ang;
        ang.x = item->ang_x;
        ang.y = item->ang_y;
        ang.z = item->ang_on;
        int ret_id = SceAtCheckSystemItemSet(item->id, id, num, item->pos, ang);
        if (ret_id != 1) {
            at->flag &= ~1;
            itemFlgOn(item);
            return;
        }
        if (item->id != id) {
            item->id = id;
            item->num = num;
            int no = saveItemFree();
            if (no >= 0) {
                pG->save_item[no].room_no = pG->room_no;
                pG->save_item[no].type = ret_id;
                pG->save_item[no].at_id = at->id;
                pG->save_item[no].id = id;
                pG->save_item[no].num = num;
                pG->save_item[no].eff_type = 0xFF;
            }
        }
        at->link_type = 0;
        at->link_no = 0;
        if (!(item->flag & 0x80)) {
            if (!(at->hit_type & 8)) {
                at->hit_type = 8;
                at->act_type = ACTION_TYPE_TAKE;
            } else {
                at->hit_type &= 0x7F;
            }
        } else {
            at->hit_type = 2;
        }
        if (!(item->flag & 1)) {
            if (item->flag & 0x10) {
                if (item->model) {
                    item->pos = item->model->pos;
                }
                if (itemFindFlgCk(item) == 1) {
                    item->flag &= ~0x10;
                    item->pos.y = EatMgr.getFloor(&item->pos, NULL, 0.0f, 100000.0f, 0);
                    item->ang_on = 0.0f;
                    item->eff_type = 2;
                }
            }
            if (item->flag & 0x40) {
                if (itemFindFlgCk(item) == 1) {
                    item->flag &= ~0x40;
                    item->pos.y = EatMgr.getFloor(&item->pos, NULL, 0.0f, 100000.0f, 0);
                    item->eff_type = 2;
                }
            }
        }
        if (!(item->flag & 2)) {
            SceAtItemAutoArea(at->area, item->pos, item->area_r);
        }
        if (item->eff_type == 6) {
            item->eff_type = itemEffType(item->id);
        }
        if (item->model == NULL) {
            u32 bin;
            u32 tpl;
            int ret;

            switch (item->id) {
            case ITEM_FILE_MISSION_DIRECTIVES_1:
            case ITEM_FILE_MISSION_DIRECTIVES_2:
            case ITEM_FILE_MISSION_DIRECTIVES_3:
            case ITEM_FILE_MISSION_DIRECTIVES_4:
            case ITEM_FILE_MISSION_DIRECTIVES_5:
                ret = 1;
                bin = pG->core_data[8] + (u32)pG->core_data;
                tpl = pG->core_data[9] + (u32)pG->core_data;
                break;
            default:
                ret = ItemGetBinTplAddr(item->id, &bin, &tpl) != 0;
                if (!ret) {
                    bin = pG->core_data[8] + (u32)pG->core_data;
                    tpl = pG->core_data[9] + (u32)pG->core_data;
                }
                break;
            }
            if (item->flag & 0x10) {
                SceAtSetShootDownItem((SCE_AT_ITEM*)at, bin, tpl);
                if (item->eff_core_kind == 0) {
                    itemEffSet(at, at->item.model);
                }
            } else if (item->flag & 0x40) {
                SceAtSetItemModel((SCE_AT_ITEM*)at, setItemObj(bin, tpl, vecZero, vecZero));
                if (!ret && item->eff_type == 0) {
                    item->eff_type = 1;
                }
                ((cItemObj*)at->item.model)->speed = 0.0f;
                if (item->eff_core_kind == 0) {
                    itemEffSet(at, at->item.model);
                }
            } else {
                if (ret == 1) {
                    SceAtSetItemModel((SCE_AT_ITEM*)at, setItemObj(bin, tpl, vecZero, vecZero));
                } else if (item->eff_type == 0) {
                    item->eff_type = 1;
                }
                if (item->eff_core_kind == 0) {
                    itemEffSet(at, NULL);
                }
            }
        } else {
            item->model->be_flag |= BE_TRANS;
            if (item->eff_core_kind == 0) {
                itemEffSet(at, NULL);
            }
        }
        itemParentSet(at);
    } else {
        at->flag &= ~1;
        if (item->model) {
            item->model->be_flag &= ~BE_TRANS;
        }
    }
}

void SceAtItemAutoArea(AREA_HIT_DATA& area, const tagVec& item_pos, float r)
{
    Vec pos = item_pos;

    pos.y -= 2000.0f;
    if (r == 0.0f) {
        r = 1500.0f;
    }
    AreaDataInit(&area, &pos, r * 2.0f, 3000.0f, AREA_TYPE_CIRCLE);
}

static void itemDelete(SCE_AT_DATA* at)
{
    SCE_AT_DATA_ITEM* item = &at->item;

    itemEffDelete(item);
    if (item->model) {
        item->model->be_flag &= ~BE_TRANS;
    }
}

static void itemEffDelete(SCE_AT_DATA_ITEM* item)
{
    if (item->eff_type && item->eff_core_kind) {
        EffectEspDelete(0, item->eff_core_kind, NULL, NULL);
        EffectEspgenDelete(0, item->eff_core_kind, NULL);
        EffectEfmDelete(0, item->eff_core_kind, NULL);
        EspPushCoreKind(item->eff_core_kind);
        item->eff_core_kind = 0;
    }
}

/* The effect of an item, and one below it */
static inline void itemEffSetLow(SCE_AT_DATA_ITEM* item, tagVec* pos)
{
    Vec low = *pos;

    low.y -= 800.0f;
    EstSet(NULL, -1, &low, NULL, 0, 0x33, 0xC00, item->eff_core_kind, NULL, NULL);
    EstSet(NULL, -1, pos, NULL, 0, 0x21, 0xC00, item->eff_core_kind, NULL, NULL);
}
/* The light of an item. It depends on the kind of item, and on the part of the model that holds it. */
static void itemEffSet(SCE_AT_DATA* at, cModel* model)
{
    SCE_AT_DATA_ITEM* item = &at->item;
    Vec pos;

    if (pG->field_0x04) {
        return;
    }
    item->eff_core_kind = 0;
    if (item->eff_type == 0) {
        return;
    }
    item->eff_core_kind = EspPullCoreKind();
    if (item->eff_core_kind == 0) {
        return;
    }
    if (at->parent == NULL) {
        if (model == NULL) {
            pos.x = item->pos.x + item->eff_ofs.x;
            pos.y = item->pos.y + item->eff_ofs.y;
            pos.z = item->pos.z + item->eff_ofs.z;
            switch (item->eff_type) {
            case 1:
                EstSet(NULL, -1, &pos, NULL, 0, 0x21, 0xC00, item->eff_core_kind, NULL, NULL);
                break;
            case 3:
                EstSet(NULL, -1, &pos, NULL, 0, 0x2C, 0xC00, item->eff_core_kind, NULL, NULL);
                break;
            case 5:
                EstSet(NULL, -1, &pos, NULL, 0, 0x2F, 0xC00, item->eff_core_kind, NULL, NULL);
                break;
            case 4:
                EstSet(NULL, -1, &pos, NULL, 0, 0x31, 0xC00, item->eff_core_kind, NULL, NULL);
                break;
            case 2:
                EstSet(NULL, -1, &pos, NULL, 0, 0x33, 0xC00, item->eff_core_kind, NULL, NULL);
                EstSet(NULL, -1, &pos, NULL, 0, 0x21, 0xC00, item->eff_core_kind, NULL, NULL);
                break;
            case 7:
                EstSet(NULL, -1, &pos, NULL, 0, 0x46, 0xC00, item->eff_core_kind, NULL, NULL);
                EstSet(NULL, -1, &pos, NULL, 0, 0x21, 0xC00, item->eff_core_kind, NULL, NULL);
                break;
            case 8:
                itemEffSetLow(item, &pos);
                break;
            case 9:
                EstSet(NULL, -1, &pos, NULL, 0, 0x4D, 0xC00, item->eff_core_kind, NULL, NULL);
                break;
            }
        } else {
            if (item->eff_type == 1) {
                pos.x = item->eff_ofs.x;
                pos.y = item->eff_ofs.y;
                pos.z = item->eff_ofs.z;
            } else {
                pos.x = model->pos.x + item->eff_ofs.x;
                pos.y = model->pos.y + item->eff_ofs.y;
                pos.z = model->pos.z + item->eff_ofs.z;
            }
            switch (item->eff_type) {
            case 1:
                EstSet(model, -1, &pos, NULL, 0, 0x2D, 0xC00, item->eff_core_kind, NULL, NULL);
                break;
            case 3:
                EstSet(NULL, -1, &pos, NULL, 0, 0x2C, 0xC00, item->eff_core_kind, NULL, NULL);
                break;
            case 5:
                EstSet(NULL, -1, &pos, NULL, 0, 0x2F, 0xC00, item->eff_core_kind, NULL, NULL);
                break;
            case 4:
                EstSet(NULL, -1, &pos, NULL, 0, 0x31, 0xC00, item->eff_core_kind, NULL, NULL);
                break;
            case 2:
                EstSet(NULL, -1, &pos, NULL, 0, 0x33, 0xC00, item->eff_core_kind, NULL, NULL);
                EstSet(NULL, -1, &pos, NULL, 0, 0x21, 0xC00, item->eff_core_kind, NULL, NULL);
                break;
            case 7:
                EstSet(NULL, -1, &pos, NULL, 0, 0x46, 0xC00, item->eff_core_kind, NULL, NULL);
                EstSet(NULL, -1, &pos, NULL, 0, 0x21, 0xC00, item->eff_core_kind, NULL, NULL);
                break;
            case 8:
                itemEffSetLow(item, &pos);
                break;
            case 9:
                EstSet(NULL, -1, &pos, NULL, 0, 0x4D, 0xC00, item->eff_core_kind, NULL, NULL);
                break;
            }
        }
    } else {
        switch (at->parts) {
        case -1:
        case 0:
            break;
        case 2:
            if (pG->room_no != 0x30F && pG->room_no != 0x334) {
                return;
            }
            break;
        case 4:
        case 8:
            if (pG->room_no != 0x21B) {
                return;
            }
            break;
        default:
            return;
        }
        u8 no = 0;
        u32 group = 0;
        model = at->parent;
        pos.x = item->pos.x + item->eff_ofs.x;
        pos.y = item->pos.y + item->eff_ofs.y;
        pos.z = item->pos.z + item->eff_ofs.z;
        switch (item->eff_type) {
        case 3:
            switch (at->parts) {
            case -1:
            case 0:
                group = 0;
                no = 0x48;
                break;
            case 2:
                group = 1;
                no = 0x1C;
                break;
            case 4:
                group = 1;
                no = 6;
                break;
            case 8:
                group = 1;
                no = 0xC;
                break;
            }
            EstSet(model, -1, &pos, NULL, group, no, 0xC00, item->eff_core_kind, NULL, NULL);
            break;
        case 5:
            switch (at->parts) {
            case -1:
            case 0:
                group = 0;
                no = 0x49;
                break;
            case 2:
                group = 1;
                no = 0x1D;
                break;
            case 4:
                group = 1;
                no = 8;
                break;
            case 8:
                group = 1;
                no = 0xE;
                break;
            }
            EstSet(model, -1, &pos, NULL, group, no, 0xC00, item->eff_core_kind, NULL, NULL);
            break;
        case 4:
            switch (at->parts) {
            case -1:
            case 0:
                group = 0;
                no = 0x4A;
                break;
            case 2:
                group = 1;
                no = 0x1E;
                break;
            case 4:
                group = 1;
                no = 0xA;
                break;
            case 8:
                group = 1;
                no = 0x10;
                break;
            }
            EstSet(model, -1, &pos, NULL, group, no, 0xC00, item->eff_core_kind, NULL, NULL);
            break;
        case 2:
            switch (at->parts) {
            case -1:
            case 0:
                group = 0;
                no = 0x4B;
                break;
            case 2:
                group = 1;
                no = 0x1F;
                break;
            case 4:
            case 8:
                return;
            }
            EstSet(model, -1, &pos, NULL, group, no, 0xC00, item->eff_core_kind, NULL, NULL);
        case 1:
        case 7:
        case 8:
        case 9:
            EstSet(model, -1, &pos, NULL, 0, 0x2D, 0xC00, item->eff_core_kind, NULL, NULL);
            break;
        }
    }
}

/* The light of an item that will soon be gone */
static void itemEffSetEnd(SCE_AT_DATA* at, cModel* model)
{
    SCE_AT_DATA_ITEM* item = &at->item;
    Vec pos;

    if (pG->field_0x04) {
        return;
    }
    item->eff_core_kind = 0;
    if (item->eff_type == 0) {
        return;
    }
    item->eff_core_kind = EspPullCoreKind();
    if (item->eff_core_kind == 0) {
        return;
    }
    if (at->parent == NULL) {
        if (model == NULL) {
            pos.x = item->pos.x + item->eff_ofs.x;
            pos.y = item->pos.y + item->eff_ofs.y;
            pos.z = item->pos.z + item->eff_ofs.z;
            switch (item->eff_type) {
            case 1:
            case 9:
                break;
            case 3:
                EstSet(NULL, -1, &pos, NULL, 0, 0x2E, 0xC00, item->eff_core_kind, NULL, NULL);
                break;
            case 5:
                EstSet(NULL, -1, &pos, NULL, 0, 0x30, 0xC00, item->eff_core_kind, NULL, NULL);
                break;
            case 4:
                EstSet(NULL, -1, &pos, NULL, 0, 0x32, 0xC00, item->eff_core_kind, NULL, NULL);
                break;
            case 2:
                EstSet(NULL, -1, &pos, NULL, 0, 0x34, 0xC00, item->eff_core_kind, NULL, NULL);
                break;
            case 7:
                EstSet(NULL, -1, &pos, NULL, 0, 0x47, 0xC00, item->eff_core_kind, NULL, NULL);
                break;
            case 8:
                pos.y -= 800.0f;
                EstSet(NULL, -1, &pos, NULL, 0, 0x34, 0xC00, item->eff_core_kind, NULL, NULL);
                break;
            }
        } else {
            pos.x = model->pos.x + item->eff_ofs.x;
            pos.y = model->pos.x + item->eff_ofs.y;
            pos.z = model->pos.x + item->eff_ofs.z;
            switch (item->eff_type) {
            case 1:
            case 9:
                break;
            case 3:
                EstSet(NULL, -1, &pos, NULL, 0, 0x2E, 0xC00, item->eff_core_kind, NULL, NULL);
                break;
            case 5:
                EstSet(NULL, -1, &pos, NULL, 0, 0x30, 0xC00, item->eff_core_kind, NULL, NULL);
                break;
            case 4:
                EstSet(NULL, -1, &pos, NULL, 0, 0x32, 0xC00, item->eff_core_kind, NULL, NULL);
                break;
            case 2:
                EstSet(NULL, -1, &pos, NULL, 0, 0x34, 0xC00, item->eff_core_kind, NULL, NULL);
                break;
            case 7:
                EstSet(NULL, -1, &pos, NULL, 0, 0x47, 0xC00, item->eff_core_kind, NULL, NULL);
                break;
            case 8:
                pos.y -= 800.0f;
                EstSet(NULL, -1, &pos, NULL, 0, 0x34, 0xC00, item->eff_core_kind, NULL, NULL);
                break;
            }
        }
    } else {
        switch (at->parts) {
        case -1:
        case 0:
            break;
        case 2:
            if (pG->room_no != 0x30F && pG->room_no != 0x334) {
                return;
            }
            break;
        case 4:
        case 8:
            if (pG->room_no != 0x21B) {
                return;
            }
            break;
        default:
            return;
        }
        u8 no = 0;
        u32 group = 0;
        pos.x = item->pos.x + item->eff_ofs.x;
        pos.y = item->pos.y + item->eff_ofs.y;
        pos.z = item->pos.z + item->eff_ofs.z;
        model = at->parent;
        switch (item->eff_type) {
        case 1:
        case 7:
        case 8:
        case 9:
            break;
        case 3:
            switch (at->parts) {
            case -1:
            case 0:
                group = 0;
                no = 0x53;
                break;
            case 2:
                group = 1;
                no = 0x20;
                break;
            case 4:
                group = 1;
                no = 7;
                break;
            case 8:
                group = 1;
                no = 0xD;
                break;
            }
            EstSet(model, -1, &pos, NULL, group, no, 0xC00, item->eff_core_kind, NULL, NULL);
            break;
        case 5:
            switch (at->parts) {
            case -1:
            case 0:
                group = 0;
                no = 0x54;
                break;
            case 2:
                group = 1;
                no = 0x21;
                break;
            case 4:
                group = 1;
                no = 9;
                break;
            case 8:
                group = 1;
                no = 0xF;
                break;
            }
            EstSet(model, -1, &pos, NULL, group, no, 0xC00, item->eff_core_kind, NULL, NULL);
            break;
        case 4:
            switch (at->parts) {
            case -1:
            case 0:
                group = 0;
                no = 0x55;
                break;
            case 2:
                group = 1;
                no = 0x22;
                break;
            case 4:
                group = 1;
                no = 0xB;
                break;
            case 8:
                group = 1;
                no = 0x11;
                break;
            }
            EstSet(model, -1, &pos, NULL, group, no, 0xC00, item->eff_core_kind, NULL, NULL);
            break;
        case 2:
            switch (at->parts) {
            case -1:
            case 0:
                group = 0;
                no = 0x56;
                break;
            case 2:
                group = 1;
                no = 0x23;
                break;
            default:
                return;
            }
            EstSet(model, -1, &pos, NULL, group, no, 0xC00, item->eff_core_kind, NULL, NULL);
            break;
        }
    }
}

#define WIRE_NUM 12

struct WIRE_DATA {
    int type;          /* 0x00: 1 = one motion only, she stays where she is */
    int stream;        /* 0x04 */
    u8 est[4][2];      /* 0x08: effects of each step, on the player and on the hook */
    u8 se_frame[2];    /* 0x10 */
    u8 se_no[2];       /* 0x12 */
};

struct WIRE_MOTION {
    u32 pl;
    u32 obj;
};

struct WIRE_MOT {
    WIRE_MOTION step[4];
};

struct WIRE_MOD {
    u32 bin;
    u32 tpl;
};

WIRE_DATA WireDataTbl[WIRE_NUM] = {
    { 0, 0x106, { { 0x0, 0x1a }, { 0x0, 0x1b }, { 0x1c, 0x0 }, { 0x1d, 0x0 } }, { 26, 28 }, { 0xe, 0xd } },
    { 1, 0x107, { { 0x21, 0x20 }, { 0x0, 0x0 }, { 0x0, 0x0 }, { 0x0, 0x0 } }, { 77, 79 }, { 0xe, 0xd } },
    { 0, 0x106, { { 0x0, 0x1a }, { 0x0, 0x1b }, { 0x1c, 0x0 }, { 0x26, 0x0 } }, { 33, 35 }, { 0xe, 0xd } },
    { 0, 0x106, { { 0x0, 0x1a }, { 0x0, 0x1b }, { 0x1c, 0x0 }, { 0x26, 0x0 } }, { 33, 35 }, { 0xe, 0xd } },
    { 0, 0x106, { { 0x0, 0x1a }, { 0x0, 0x1b }, { 0x1c, 0x0 }, { 0x26, 0x0 } }, { 33, 35 }, { 0xe, 0xd } },
    { 1, 0x107, { { 0x2a, 0x29 }, { 0x0, 0x0 }, { 0x0, 0x0 }, { 0x0, 0x0 } }, { 77, 79 }, { 0xe, 0xd } },
    { 0, 0x106, { { 0x0, 0x22 }, { 0x0, 0x23 }, { 0x24, 0x0 }, { 0x25, 0x0 } }, { 33, 0 }, { 0x14, 0x0 } },
    { 0, 0x106, { { 0x0, 0x22 }, { 0x0, 0x23 }, { 0x24, 0x0 }, { 0x25, 0x0 } }, { 33, 0 }, { 0x14, 0x0 } },
    { 1, 0x108, { { 0x28, 0x27 }, { 0x0, 0x0 }, { 0x0, 0x0 }, { 0x0, 0x0 } }, { 113, 0 }, { 0x14, 0x0 } },
    { 1, 0x107, { { 0x2a, 0x29 }, { 0x0, 0x0 }, { 0x0, 0x0 }, { 0x0, 0x0 } }, { 77, 79 }, { 0xe, 0xd } },
    { 1, 0x107, { { 0x2b, 0x29 }, { 0x0, 0x0 }, { 0x0, 0x0 }, { 0x0, 0x0 } }, { 77, 79 }, { 0xe, 0xd } },
    { 1, 0x107, { { 0x2c, 0x29 }, { 0x0, 0x0 }, { 0x0, 0x0 }, { 0x0, 0x0 } }, { 77, 79 }, { 0xe, 0xd } },
};

WIRE_MOT WireMotTbl[WIRE_NUM];
WIRE_MOD WireModTbl;

void WireSetMod(u32 bin, u32 tpl)
{
    WireModTbl.bin = bin;
    WireModTbl.tpl = tpl;
}

void WireSetMot(WireIdEnum id, u32 pl0, u32 obj0, u32 pl1, u32 obj1, u32 pl2, u32 obj2, u32 pl3, u32 obj3)
{
    if (pl0) {
        WireMotTbl[id].step[0].pl = pl0;
    }
    if (obj0) {
        WireMotTbl[id].step[0].obj = obj0;
    }
    if (pl1) {
        WireMotTbl[id].step[1].pl = pl1;
    }
    if (obj1) {
        WireMotTbl[id].step[1].obj = obj1;
    }
    if (pl2) {
        WireMotTbl[id].step[2].pl = pl2;
    }
    if (obj2) {
        WireMotTbl[id].step[2].obj = obj2;
    }
    if (pl3) {
        WireMotTbl[id].step[3].pl = pl3;
    }
    if (obj3) {
        WireMotTbl[id].step[3].obj = obj3;
    }
}

/* All places get the motions of the first. */
void WireSetMotInit()
{
    for (int i = 1; i < WIRE_NUM; i++) {
        WireMotTbl[i].step[0].pl = WireMotTbl[0].step[0].pl;
        WireMotTbl[i].step[0].obj = WireMotTbl[0].step[0].obj;
        WireMotTbl[i].step[1].pl = WireMotTbl[0].step[1].pl;
        WireMotTbl[i].step[1].obj = WireMotTbl[0].step[1].obj;
        WireMotTbl[i].step[2].pl = WireMotTbl[0].step[2].pl;
        WireMotTbl[i].step[2].obj = WireMotTbl[0].step[2].obj;
        WireMotTbl[i].step[3].pl = WireMotTbl[0].step[3].pl;
        WireMotTbl[i].step[3].obj = WireMotTbl[0].step[3].obj;
    }
}

/* Ada shoots her hook and is pulled up, or swings over and back. */
void SceAdaHookShot(SCE_AT_DATA* data)
{
    cPlayer* pl = pPL;
    SCE_AT_DATA_WIRE* wire = &data->wire;
    cObjWep* obj;
    tagVec ang;

    ang.x = 0.0f;
    ang.y = wire->ang_y;
    ang.z = 0.0f;
    if (pG->pl_type != 2 || pl->r_no[0] == 4) {
        SceExit();
        return;
    }
    KeyStop(0x540EFCF1000);
    SubScreenWait(20);
    pPL->dmg_info.set(0, 0x80);
    SceSleep(1);
    SndStrPlayBlock(1, WireDataTbl[wire->id].stream, 0.0f);
    pPL->beginEvent(0);
    MotionClear(pPL, 1);
    pPL->setPos(wire->from);
    pPL->setAng(ang);
    pl->setLeftHand(7);
    pPL->dmg_info.set(0, 0x80);
    pPL->be_flag &= ~BE_FOOT_SHADOW;
    pPL->be_flag |= BE_CLOTH_RESET;
    pPL->matUpdate();

    obj = (cObjWep*)ObjMgr.createBack(cObjMgr::ID_WEP);
    if (obj == NULL) {
        SceExit();
    }
    if (!obj->modelInit(WireModTbl.bin, WireModTbl.tpl)) {
        ObjMgr.destroy(obj);
        SceExit();
    }
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec rot = { 0.0f, 0.0f, 0.0f };
    obj->parentSet(pPL, 0x10, &pos, &rot);
    obj->setNoSuspend(1);
    obj->be_flag |= BE_NO_CLIP;
    obj->setPos(pos);

    if (WireDataTbl[wire->id].type == 1) {
        MotionSetCore(pPL, &pPL->motion, (void*)WireMotTbl[wire->id].step[0].pl, NULL, 0, 0x201, 0);
        MotionSetCore(obj, &obj->motion, (void*)WireMotTbl[wire->id].step[0].obj, NULL, 0, 0x201, 0);
        if (WireDataTbl[wire->id].est[0][0]) {
            EstSet(pl, -1, NULL, NULL, 3, WireDataTbl[wire->id].est[0][0], 0, 0, pl, NULL);
        }
        if (WireDataTbl[wire->id].est[0][1]) {
            EstSet(obj, -1, NULL, NULL, 3, WireDataTbl[wire->id].est[0][1], 0, 0, obj, NULL);
        }
        pPL->setPos(wire->from);
        while (!MotionGetState(pPL)) {
            if (WireDataTbl[wire->id].se_frame[0] && MotionCheckCrossFrame(&pPL->motion, WireDataTbl[wire->id].se_frame[0])) {
                SndCall(5, WireDataTbl[wire->id].se_no[0], &pPL->parts->world, 0, 0, pPL);
            }
            if (WireDataTbl[wire->id].se_frame[1] && MotionCheckCrossFrame(&pPL->motion, WireDataTbl[wire->id].se_frame[1])) {
                SndCall(5, WireDataTbl[wire->id].se_no[1], &pPL->parts->world, 0, 0, pPL);
            }
            SubScreenWait(20);
            SceSleep(1);
        }
    } else {
        MotionClear(pPL, 1);
        MotionSetCore(pPL, &pPL->motion, (void*)WireMotTbl[wire->id].step[0].pl, NULL, 0, 0x201, 0);
        MotionSetCore(obj, &obj->motion, (void*)WireMotTbl[wire->id].step[0].obj, NULL, 0, 0x201, 0);
        if (WireDataTbl[wire->id].est[0][0]) {
            EstSet(pl, -1, NULL, NULL, 3, WireDataTbl[wire->id].est[0][0], 0, 0, pl, NULL);
        }
        if (WireDataTbl[wire->id].est[0][1]) {
            EstSet(obj, -1, NULL, NULL, 3, WireDataTbl[wire->id].est[0][1], 0, 0, obj, NULL);
        }
        pPL->setPos(wire->from);
        while (!MotionGetState(pPL)) {
            SubScreenWait(20);
            SceSleep(1);
        }
        MotionClear(pPL, 1);
        MotionSetCore(pPL, &pPL->motion, (void*)WireMotTbl[wire->id].step[1].pl, NULL, 0, 0x201, 0);
        MotionSetCore(obj, &obj->motion, (void*)WireMotTbl[wire->id].step[1].obj, NULL, 0, 0x201, 0);
        if (WireDataTbl[wire->id].est[1][0]) {
            EstSet(pl, -1, NULL, NULL, 3, WireDataTbl[wire->id].est[1][0], 0, 0, pl, NULL);
        }
        if (WireDataTbl[wire->id].est[1][1]) {
            EstSet(obj, -1, NULL, NULL, 3, WireDataTbl[wire->id].est[1][1], 0, 0, obj, NULL);
        }
        pPL->setPos(wire->to);
        while (!MotionGetState(pPL)) {
            SubScreenWait(20);
            SceSleep(1);
        }
        MotionSetCore(pPL, &pPL->motion, (void*)WireMotTbl[wire->id].step[2].pl, NULL, 0, 0x201, 0);
        MotionSetCore(obj, &obj->motion, (void*)WireMotTbl[wire->id].step[2].obj, NULL, 0, 0x201, 0);
        if (WireDataTbl[wire->id].est[2][0]) {
            EstSet(pl, -1, NULL, NULL, 3, WireDataTbl[wire->id].est[2][0], 0, 0, pl, NULL);
        }
        if (WireDataTbl[wire->id].est[2][1]) {
            EstSet(obj, -1, NULL, NULL, 3, WireDataTbl[wire->id].est[2][1], 0, 0, obj, NULL);
        }
        pPL->setPos(wire->from);
        while (!MotionGetState(pPL)) {
            SubScreenWait(20);
            SceSleep(1);
        }
        MotionSetCore(pPL, &pPL->motion, (void*)WireMotTbl[wire->id].step[3].pl, NULL, 0, 0x201, 0);
        MotionSetCore(obj, &obj->motion, (void*)WireMotTbl[wire->id].step[3].obj, NULL, 0, 0x201, 0);
        if (WireDataTbl[wire->id].est[3][0]) {
            EstSet(pl, -1, NULL, NULL, 3, WireDataTbl[wire->id].est[3][0], 0, 0, pl, NULL);
        }
        if (WireDataTbl[wire->id].est[3][1]) {
            EstSet(obj, -1, NULL, NULL, 3, WireDataTbl[wire->id].est[3][1], 0, 0, obj, NULL);
        }
        pPL->setPos(wire->to);
        while (!MotionGetState(pPL)) {
            if (WireDataTbl[wire->id].se_frame[0] && MotionCheckCrossFrame(&pPL->motion, WireDataTbl[wire->id].se_frame[0])) {
                SndCall(5, WireDataTbl[wire->id].se_no[0], &pPL->parts->world, 0, 0, pPL);
            }
            if (WireDataTbl[wire->id].se_frame[1] && MotionCheckCrossFrame(&pPL->motion, WireDataTbl[wire->id].se_frame[1])) {
                SndCall(5, WireDataTbl[wire->id].se_no[1], &pPL->parts->world, 0, 0, pPL);
            }
            SubScreenWait(20);
            SceSleep(1);
        }
    }

    SPF_OFF(STOP_FLAG_00);
    pPL->be_flag |= BE_FOOT_SHADOW;
    pl->dmg_info.clear();
    pPL->endEvent(2);
    pPL->setNoSuspend(0);
    if (obj) {
        ObjMgr.destroy(obj);
        pl->setLeftHand(0x63);
    }
    SubScreenWait(20);
    SceExit();
}

/* The texts for the use of the planter, before there were any others.
   GUESS: the game removed this function; known are only the texts and the four numbers in front of them. */
void ScePlanterMes(int step, int yes)
{
    static const int no_answer[4] __attribute__((aligned(16))) = { -1, 0, 0, 0 };

    if (yes == no_answer[step]) {
        return;
    }
    if (step == 0) {
        eprintf(100, 100, 0, 0, "Do you use the PLANTER?");
    } else if (step == 1) {
        eprintf(100, 100, 0, 0, "You used the PLANTER.");
    } else if (step == 2) {
        eprintf(100, 100, 0, 0, "You cannot use a PLANTER.");
    }
    if (step == 0) {
        if (yes) {
            eprintf(100, 116, 0, 0, "              >YES  NO");
        } else {
            eprintf(100, 116, 0, 0, "               YES >NO");
        }
    }
}
