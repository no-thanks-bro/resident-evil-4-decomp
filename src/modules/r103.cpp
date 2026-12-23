/* Room 103: the farm: ten dead villagers, three shelves, and the cesspits whose covers the player can close */
#include "flag_rsf.h"
#include "EtcModel.h"
#include "atari.h"
#include "eff_sys.h"
#include "em.h"
#include "em_hit.h"
#include "em_item.h"
#include "em_rack.h"
#include "est.h"
#include "global.h"
#include "main_mem.h"
#include "math.h"
#include "model.h"
#include "ps2snd.h"
#include "r103.h"
#include "read.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "vu0math.h"

/* What the game remembers of this room. */
enum R103_SAVE_FLAG {
    RSF_SHELF_OPEN_0 = 0,
    RSF_SHELF_OPEN_1 = 1,
    RSF_SHELF_OPEN_2 = 2
};

/* What holds until the player leaves. */
enum R103_ROOM_FLAG {
    RMF_ITEM_FOUND = 0,
    RMF_ITEM_TAKEN = 1
};

struct R103_WORK {
    u32 core_kind;                   /* 0x00: the number of the effect at the treasure */
};

static R103_WORK* pWork;

static const AtEffInfo eff_info = {
    1, 1, 0x2C, 1, 0x2F, 1, 0x2E, 1, 0x2D, 1, 0x20, 1, 0x20, 1, 0x2B, 1, 0x2F
};

static _DATA_WORK cesspit = { 0x52, 0x53, 0x8A, 0x9E, 6, 3, 10 };
static _SHELF_SMD shelf[3] = { { 0x57, 0x58 }, { 0x59, 0x5A }, { 0x5B, 0x5C } };

/* What a dead villager is made of */
enum CORPSE_DATA {
    CORPSE_BODY, CORPSE_HEAD, CORPSE_ARM, CORPSE_LEG,
    CORPSE_TEX,
    CORPSE_MOTION,
    CORPSE_DATA_NUM
};

static void treasureTask();
void r103_openShelf_main(_SHELF_SMD* smd, bool opened);
void r103_openedShelf(_SHELF_SMD* smd);
void r103_openShelf(_SHELF_SMD* smd);
void r103_setCorpse(u32 mot0, u32 mot1, u32 mot2, u32 mot3, u32 mot4, u32 mot5, u32 mot6, u32 mot7, u32 mot8, u32 mot9);
static void closeCoverTask(_DATA_WORK* work);
static void fallTask(_DATA_WORK* work);
void r103_checkCesspit0(_DATA_WORK* work);
void r103_checkCesspit1(_DATA_WORK* work);
void r103_checkCesspit2(_DATA_WORK* work);
static void bgmTask();

void R103Init()
{
    cEmRack* rack;

    pWork = (R103_WORK*)mem_calloc(sizeof(R103_WORK), NULL, 0, true, 13, 16);
    SCF_ON(SCENARIO_FLAG_13);
    SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExec(SCE_TASK_ANY, (void*)r103_initCesspit, &cesspit, 0, SCE_PRIORITY_2, NULL);
    r103_setSubMissionTarget(8);
    EatMgr.registEffInfo(EAT_EFFECT_TYPE_4, &eff_info);
    if (getRoomEtcRack(6, &rack, 1)) {
        rack->setRange(0.0f, 3000.0f, 0.0f, 3000.0f);
    }
    SceSetItemEvent(7, 0x92, RSF_SHELF_OPEN_0, 10, (void*)r103_openShelf, (void*)r103_openedShelf, &shelf[0], false);
    SceSetItemEvent(8, 0x81, RSF_SHELF_OPEN_1, 11, (void*)r103_openShelf, (void*)r103_openedShelf, &shelf[1], false);
    SceSetItemEvent(9, 0x83, RSF_SHELF_OPEN_2, 9, (void*)r103_openShelf, (void*)r103_openedShelf, &shelf[2], false);
    if (!Flg_ck(pG->item_flag, 20)) {
        pWork->core_kind = EspPullCoreKind();
        EstSet(NULL, -1, NULL, NULL, 1, 6, 1, pWork->core_kind, NULL, NULL);
        SceAtDataSet_exec(0x80, SCE_LEVEL_ANY, 0, (void*)treasureTask, NULL, 1);
    }
    SceAtSetActColor(2, SCEAT_ACT_COL_GREEN);
}

void R103Main()
{
}

/* The treasure is taken: its light goes out. */
static void treasureTask()
{
    SceAtExecute(0x80);
    EffectEspDelete(0, pWork->core_kind, NULL, NULL);
    EffectEspgenDelete(0, pWork->core_kind, NULL);
    EffectEfmDelete(0, pWork->core_kind, NULL);
    SceExit();
}

void r103_openShelf_main(_SHELF_SMD* smd, bool opened)
{
    cObj* left = SmdGetObjPtr(smd->left);
    cObj* right = SmdGetObjPtr(smd->right);

    if (left && right) {
        left->be_flag |= BE_MOVE;
        right->be_flag |= BE_MOVE;
        if (opened == true) {
            left->parts->ang.y = RAD(-110.0f);
            right->parts->ang.y = RAD(110.0f);
        } else {
            SndCall(6, 0x1A, NULL, 0, 0, NULL);
            for (int i = 0; i < 30; i++) {
                if (left) {
                    left->parts->ang.y += RAD(-110.0f) / 30.0f;
                }
                if (right) {
                    right->parts->ang.y += RAD(110.0f) / 30.0f;
                }
                SceSleep(1);
            }
        }
    }
}

void r103_openedShelf(_SHELF_SMD* smd)
{
    r103_openShelf_main(smd, true);
    SceExit();
}

void r103_openShelf(_SHELF_SMD* smd)
{
    r103_openShelf_main(smd, false);
}

/* Ten dead villagers, always the same; the motions are how each of them lies. */
void r103_setCorpse(u32 mot0, u32 mot1, u32 mot2, u32 mot3, u32 mot4, u32 mot5, u32 mot6, u32 mot7, u32 mot8, u32 mot9)
{
    cEm em;
    em.motion_data = (u32*)EmReadSearch(0x12, NULL, 0);
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };
    u32 corpse[10][CORPSE_DATA_NUM] = {
#define CORPSE(body, head, tex, mot) \
    { (u32)EmMotion(&em, body), (u32)EmMotion(&em, head), \
      (u32)EmMotion(&em, 448), (u32)EmMotion(&em, 453), (u32)EmMotion(&em, tex), mot }
        CORPSE(444, 446, 445, mot0),
        CORPSE(472, 474, 473, mot1),
        CORPSE(480, 483, 481, mot2),
        CORPSE(444, 446, 477, mot3),
        CORPSE(472, 474, 445, mot4),
        CORPSE(480, 483, 473, mot5),
        CORPSE(444, 446, 481, mot6),
        CORPSE(472, 474, 477, mot7),
        CORPSE(480, 483, 445, mot8),
        CORPSE(444, 446, 473, mot9),
    };

    for (int i = 0; i < 10; i++) {
        cObj* obj = SetObjSmd(corpse[i][CORPSE_BODY], corpse[i][CORPSE_TEX], pos, ang, 2, true);
        cModelInfo* head = ModInfoMgr.create(corpse[i][CORPSE_HEAD], corpse[i][CORPSE_TEX]);
        if (head) {
            obj->addModel(head);
        }
        cModelInfo* arm = ModInfoMgr.create(corpse[i][CORPSE_ARM], corpse[i][CORPSE_TEX]);
        if (arm) {
            obj->addModel(arm);
        }
        cModelInfo* leg = ModInfoMgr.create(corpse[i][CORPSE_LEG], corpse[i][CORPSE_TEX]);
        if (leg) {
            obj->addModel(leg);
        }
        obj->motionSet(corpse[i][CORPSE_MOTION], 0, 0, 1, 0);
        for (cModelInfo* info = obj->model_info; info; info = info->next_info) {
            info->color.r = info->color.r * 2 / 3;
            info->color.g = info->color.g * 2 / 3;
            info->color.b = info->color.b * 2 / 3;
        }
    }
}

/* A blue medallion hangs at this object. */
void r103_setSubMissionTarget(u32 smd_no)
{
    cEmItem* item;

    if (!(*GetEtcFlgPtr(0x13, pG->room_no) & 1) && getRoomEtcItem(0x13, &item, 1)) {
        cObj* obj = SmdGetObjPtr(smd_no);
        PSVECSubtract(&item->pos, &obj->pos, &item->pos);
        item->pos.x = -120.0f;
        item->pos.z = 0.0f;
        item->setParent((cEm*)obj, 0, 0);
        item->setRotType(2);
    }
}

static void closeCoverTask(_DATA_WORK* work)
{
    SCF_ON(SCENARIO_FLAG_25);
    cObj* cover = SmdGetObjPtr(work->cover_smd);
    SndCall(6, 9, &cover->pos, 0, 0, NULL);
    float speed = RAD(4.0f);
    for (;;) {
        cover->parts->ang.x -= speed;
        if (cover->parts->ang.x < -1.83f) {
            cover->parts->ang.x = -1.83f;
            break;
        }
        SceSleep(1);
    }
    SceAtSetEnable(work->closed_at, true);
    SceExit();
}

/* The stick that holds the cover open can be shot; the cover falls and the medallion with it. */
static void fallTask(_DATA_WORK* work)
{
    cObj* stick = SmdGetObjPtr(work->lid_smd);
    cObj* cover = SmdGetObjPtr(work->cover_smd);

    stick->be_flag |= BE_MOVE;
    cover->be_flag |= BE_MOVE;
    stick->ang.x = RAD(-30.0f);
    cEmHit* em = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &stick->pos, &stick->ang, 0);
    YarareInitCube(em, 0.0f, 0.0f, 50.0f, 100.0f, 1200.0f, 100.0f, 0, 1);
    do {
        if (em->ckStatus() == 1) {
            break;
        }
        SceSleep(1);
    } while (1);
    EstSet(NULL, -1, NULL, NULL, 1, 0x10, 0, 0, NULL, NULL);
    SndCall(6, 7, &stick->pos, 0, 0, NULL);
    stick->be_flag &= ~BE_TRANS;
    SceAtSetEnable(work->pit_at, true);
    SCF_ON(SCENARIO_FLAG_1A);
    float speed = 0.0f;
    do {
        cover->parts->ang.x += speed;
        if (cover->parts->ang.x > 1.12f) {
            break;
        }
        speed += RAD(1.0f);
        SceSleep(1);
    } while (1);
    cover->parts->ang.x = 1.12f;
    SndCall(6, 8, &cover->pos, 0, 0, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 0x11, 0, 0, NULL, NULL);
    SCF_ON(SCENARIO_FLAG_1A);
    cover->parts->ang.x -= RAD(4.0f);
    SceSleep(1);
    cover->parts->ang.x -= RAD(1.5f);
    SceSleep(1);
    cover->parts->ang.x += RAD(1.5f);
    SceSleep(1);
    cover->parts->ang.x += RAD(4.0f);
    SceSleep(1);
    SceExit();
}

/* The item has fallen into the pit: the dirty one lies there from now on. */
inline void setDirtyItem(_DATA_WORK* work, SCE_AT_DATA* item)
{
    item->item.id = 0x89;
    SCE_AT_DATA* dirty = SceAtPtr(work->dirty_item_at);
    if (dirty->item.model && item->item.model) {
        dirty->item.model->pos = item->item.model->pos;
        dirty->item.model->ang = item->item.model->ang;
        item->item.model->be_flag &= ~BE_TRANS;
        item->item.model = dirty->item.model;
    }
}

/* Until the cover is open */
void r103_checkCesspit0(_DATA_WORK* work)
{
    SCE_AT_DATA* item = SceAtPtr(work->item_at);

    while (!SCF_CK(SCENARIO_FLAG_1A)) {
        if (!SCF_CK(SCENARIO_FLAG_1B) && SceAtItemFindFlgCk(work->item_at) == 1) {
            SCF_ON(SCENARIO_FLAG_1B);
            setDirtyItem(work, item);
        }
        SceSleep(1);
    }
    ((SCE_AT_ITEM*)item)->se_no = 5;
    SceAtSetEnable(work->pit_at, true);
    if (SCF_CK(SCENARIO_FLAG_1B)) {
        SceAtSetEnable(work->item_at, false);
    }
    SceAtDataSet_exec(work->close_at, SCE_LEVEL_ANY, 0, (void*)closeCoverTask, work, 1);
    SceAtSetEnable(work->closed_at, false);
    r103_checkCesspit1(work);
}

/* Until the player has closed the cover */
void r103_checkCesspit1(_DATA_WORK* work)
{
    SCE_AT_DATA* item = SceAtPtr(work->item_at);

    while (!SCF_CK(SCENARIO_FLAG_25)) {
        if (!SCF_CK(SCENARIO_FLAG_1B)) {
            if (!RMF_CK(RMF_ITEM_FOUND)) {
                cEmItem* em = (cEmItem*)SceAtPtr(work->item_at)->item.model;
                if (em && em->ckStatus() == 3) {
                    SceAtSetEnable(work->close_at, false);
                }
                if (SceAtItemFindFlgCk(work->item_at) == 1) {
                    SceAtSetEnable(work->close_at, false);
                    RMF_ON(RMF_ITEM_FOUND);
                }
            } else if (!RMF_CK(RMF_ITEM_TAKEN)) {
                if (SceAtItemFlgCk(work->item_at) == 1) {
                    SceAtSetEnable(work->close_at, true);
                    RMF_ON(RMF_ITEM_TAKEN);
                }
            }
        }
        SceSleep(1);
    }
    ((SCE_AT_ITEM*)item)->se_no = 4;
    SceAtSetEnable(work->pit_at, false);
    SceAtSetEnable(work->close_at, false);
    if (SceAtItemFlgCk(work->item_at) == 1) {
        SceExit();
    }
    if (SCF_CK(SCENARIO_FLAG_1B)) {
        item->item.flag |= 0x10;
        item->item.model->pos.y += 10.0f;
        SceAtSetEnable(work->item_at, true);
    }
    r103_checkCesspit2(work);
}

/* The cover is closed; the item can still fall on it. */
void r103_checkCesspit2(_DATA_WORK* work)
{
    SCE_AT_DATA* item = SceAtPtr(work->item_at);

    for (;;) {
        if (!SCF_CK(SCENARIO_FLAG_1B) && SceAtItemFindFlgCk(work->item_at) == 1) {
            SCF_ON(SCENARIO_FLAG_1B);
            setDirtyItem(work, item);
            break;
        }
        SceSleep(1);
    }
    SceExit();
}

void r103_initCesspit(_DATA_WORK* work)
{
    SCE_AT_DATA* item = SceAtPtr(work->item_at);

    SceAtSetEnable(work->dirty_item_at, true);
    SmdGetObjPtr(work->cover_smd)->be_flag |= BE_MOVE;
    if (!SCF_CK(SCENARIO_FLAG_1A)) {
        SceExec(SCE_TASK_ANY, (void*)fallTask, work, 0, SCE_PRIORITY_2, NULL);
        SceExec(SCE_TASK_ANY, (void*)r103_checkCesspit0, work, 0, SCE_PRIORITY_2, NULL);
        SceAtSetEnable(work->pit_at, false);
        SceAtSetEnable(work->item_at, true);
    } else {
        SmdGetObjPtr(work->lid_smd)->be_flag &= ~BE_TRANS;
        if (!SCF_CK(SCENARIO_FLAG_25)) {
            SmdGetObjPtr(work->cover_smd)->parts->ang.x = 1.12f;
            SceAtDataSet_exec(work->close_at, SCE_LEVEL_ANY, 0, (void*)closeCoverTask, work, 1);
            SceAtSetEnable(work->closed_at, false);
            if (SCF_CK(SCENARIO_FLAG_1B)) {
                SceAtSetEnable(work->item_at, true);
                SceAtSetEnable(work->item_at, false);
                SceAtSetEnable(work->pit_at, true);
            } else if (SceAtItemFindFlgCk(work->item_at) == 1) {
                SceAtSetEnable(work->pit_at, true);
                SceAtSetEnable(work->item_at, true);
            } else {
                SceAtSetEnable(work->pit_at, true);
            }
            SceExec(SCE_TASK_ANY, (void*)r103_checkCesspit1, work, 0, SCE_PRIORITY_2, NULL);
        } else {
            SmdGetObjPtr(work->cover_smd)->parts->ang.x = -1.83f;
            SceAtSetEnable(work->pit_at, false);
            if (!SceAtItemFlgCk(work->item_at)) {
                SceExec(SCE_TASK_ANY, (void*)r103_checkCesspit2, work, 0, SCE_PRIORITY_2, NULL);
            }
        }
    }
    SceSleep(1);
    if (SCF_CK(SCENARIO_FLAG_1B)) {
        setDirtyItem(work, item);
    }
    SceExit();
}

static void bgmTask()
{
    u32 time = 0;

    for (;;) {
        time++;
        if (time >= 900) {
            SndRoomStrStart(1, 15, true);
            SceExit();
        }
        SceSleep(1);
    }
}
