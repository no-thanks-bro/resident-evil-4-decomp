/* Room 505: the pit whose cover the player closes before the item falls into it */
#include "fade_white.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "atari.h"
#include "em10.h"
#include "em_hit.h"
#include "em_item.h"
#include "em_rack.h"
#include "em_wrap.h"
#include "est.h"
#include "global.h"
#include "main_mem.h"
#include "math.h"
#include "model.h"
#include "obj13.h"
#include "ps2snd.h"
#include "read.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"

/* What the game remembers of this room. */
enum R505_SAVE_FLAG {
    RSF_COVER_CLOSED = 0,            /* by the player, once it had fallen */
    RSF_COVER_OPEN = 1,              /* the stick is shot */
    RSF_ITEM_DIRTY = 2,              /* it has fallen into the pit */
    RSF_SHELF0_OPEN = 3,
    RSF_SHELF1_OPEN = 4,
    RSF_SHELF2_OPEN = 5,
    RSF_PL_FOUND = 6,
    RSF_BACK_EM_SET = 7,
};

/* What holds until the player leaves. */
enum R505_ROOM_FLAG {
    RMF_ITEM_DOWN = 0,               /* the item is shot down */
    RMF_ITEM_GOT = 1,
};

struct R505_WORK {
};

static R505_WORK* pWork;

static const AtEffInfo eff_info = {
    1, 1, 0x2C, 1, 0x2F, 1, 0x2E, 1, 0x2D, 1, 0x20, 1, 0x20, 1, 0x2B, 1, 0x2F
};

static void setLadderMotion(u32 no);
static void initPlaces();
static void setOpenedShelf(int at);
static void openShelf(int at);
static void setDirtyItem(SCE_AT_DATA* item);
static void closeCoverTask();
static void fallTask();
void r505_checkCesspit0();
void r505_checkCesspit1();
void r505_checkCesspit2();
static void initCesspit();
static void findTask();
static void setEnemy();
static void bgmTask();

void R505Init()
{
    cEmRack* rack;

    pWork = (R505_WORK*)mem_calloc(sizeof(R505_WORK), NULL, 0, true, 13, 16);
    initPlaces();
    if (!SCF_CK(SCENARIO_FLAG_C1)) {
        if (!RSF_CK(pG->room_no, RSF_PL_FOUND)) {
            SceExec(SCE_TASK_ANY, (void*)findTask, NULL, 0, SCE_PRIORITY_2, NULL);
        }
    } else if (!RSF_CK(pG->room_no, RSF_BACK_EM_SET)) {
        setEnemy();
    }
    SceExec(SCE_TASK_ANY, (void*)initCesspit, NULL, 0, SCE_PRIORITY_2, NULL);
    EatMgr.registEffInfo(EAT_EFFECT_TYPE_4, &eff_info);
    if (getRoomEtcRack(6, &rack, 1)) {
        rack->setRange(0.0f, 3000.0f, 0.0f, 3000.0f);
    }
    SceSetItemEvent(7, 0x92, RSF_SHELF0_OPEN, 10, (void*)openShelf, (void*)setOpenedShelf, (void*)7, false);
    SceSetItemEvent(8, 0x81, RSF_SHELF1_OPEN, 11, (void*)openShelf, (void*)setOpenedShelf, (void*)8, false);
    SceSetItemEvent(9, 0x83, RSF_SHELF2_OPEN, 9, (void*)openShelf, (void*)setOpenedShelf, (void*)9, false);
    SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    setLadderMotion(0);
    setLadderMotion(1);
}

void R505Main()
{
    if (RSF_CK(pG->room_no, RSF_ITEM_DIRTY) && SceAtCheckEnable(3) == 1) {
        SceAtSetEnable(15, true);
        SceAtSetEnable(3, false);
    }
}

/* The player of this stage climbs the ladder with motions of his own. */
static void setLadderMotion(u32 no)
{
    cObjLadder* ladder;
    u32 das;

    if (getRoomEtcLadder(no, &ladder, 1) && pG->pl_type == 2 && EtcGetDasAddr(6, &das)) {
        u32 motion[20];

        motion[0] = DataAdr(pG->room_data, 41);
        motion[1] = DataAdr(pG->room_data, 42);
        motion[2] = DataAdr(pG->room_data, 43);
        motion[3] = DataAdr(pG->room_data, 44);
        motion[4] = DataAdr(pG->room_data, 45);
        motion[5] = DataAdr(pG->room_data, 46);
        motion[6] = GetEtcAddr(das, "et06000.fcv");
        motion[7] = GetEtcAddr(das, "et06001.fcv");
        motion[8] = GetEtcAddr(das, "et06002.fcv");
        motion[9] = DataAdr(pG->room_data, 47);
        motion[10] = GetEtcAddr(das, "et06003.fcv");
        motion[11] = GetEtcAddr(das, "et060000.seq");
        motion[12] = GetEtcAddr(das, "et060010.seq");
        motion[13] = GetEtcAddr(das, "et060020.seq");
        motion[14] = GetEtcAddr(das, "et060030.seq");
        motion[15] = GetEtcAddr(das, "et060031.seq");
        motion[16] = GetEtcAddr(das, "pl01106.fcv");
        motion[17] = GetEtcAddr(das, "pl01107.fcv");
        motion[18] = GetEtcAddr(das, "pl01108.fcv");
        motion[19] = GetEtcAddr(das, "pl01118.fcv");
        ladder->setMotion(motion);
    }
}

static void initPlaces()
{
    SceAtSetActColor(2, SCEAT_ACT_COL_GREEN);
    if (!SCF_CK(SCENARIO_FLAG_C1)) {
        SceAtSetEnable(0xA8, false);
        SceAtSetEnable(0xA9, false);
        SceAtSetEnable(0xAA, false);
        SceAtSetEnable(0xAB, false);
    } else {
        SceAtSetEnable(13, false);
        SceAtSetEnable(0x80, false);
    }
}

static void setOpenedShelf(int at)
{
    if (at == 7) {
        OpenBoxMain(OPEN_BOX_DOORS, true, 0x1A, 0x57, 0x58, -1);
    } else if (at == 8) {
        OpenBoxMain(OPEN_BOX_DOORS, true, 0x1A, 0x59, 0x5A, -1);
    } else if (at == 9) {
        OpenBoxMain(OPEN_BOX_DOORS, true, 0x1A, 0x5B, 0x5C, -1);
    }
    SceExit();
}

static void openShelf(int at)
{
    if (at == 7) {
        OpenBoxMain(OPEN_BOX_DOORS, false, 0x1A, 0x57, 0x58, -1);
    } else if (at == 8) {
        OpenBoxMain(OPEN_BOX_DOORS, false, 0x1A, 0x59, 0x5A, -1);
    } else if (at == 9) {
        OpenBoxMain(OPEN_BOX_DOORS, false, 0x1A, 0x5B, 0x5C, -1);
    }
}

/* The item has fallen into the pit: the dirty one lies there from now on. */
static void setDirtyItem(SCE_AT_DATA* item)
{
    RSF_ON(pG->room_no, RSF_ITEM_DIRTY);
    item->item.id = 0x89;
    SCE_AT_DATA* dirty = SceAtPtr(0x9E);
    if (dirty->item.model && item->item.model) {
        dirty->item.model->pos = item->item.model->pos;
        dirty->item.model->ang = item->item.model->ang;
        item->item.model->be_flag &= ~BE_TRANS;
        item->item.model = dirty->item.model;
    }
    item->item.area_r = 1.0f;
    SceAtSetEnable(0x8A, false);
    SceAtSetEnable(0x8A, true);
}

static void closeCoverTask()
{
    RSF_ON(pG->room_no, RSF_COVER_CLOSED);
    cObj* cover = SmdGetObjPtr(0x53);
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
    if (!RSF_CK(pG->room_no, RSF_ITEM_DIRTY)) {
        SceAtSetEnable(3, true);
    }
    SceExit();
}

/* The stick that holds the cover open can be shot; the cover falls and the medallion with it. */
static void fallTask()
{
    cObj* stick = SmdGetObjPtr(0x52);
    cObj* cover = SmdGetObjPtr(0x53);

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
    SceAtSetEnable(6, true);
    RSF_ON(pG->room_no, RSF_COVER_OPEN);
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
    RSF_ON(pG->room_no, RSF_COVER_OPEN);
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

/* Until the cover is open */
void r505_checkCesspit0()
{
    SCE_AT_DATA* item = SceAtPtr(0x8A);

    while (!RSF_CK(pG->room_no, RSF_COVER_OPEN)) {
        if (!RSF_CK(pG->room_no, RSF_ITEM_DIRTY) && SceAtItemFindFlgCk(0x8A) == 1) {
            setDirtyItem(item);
        }
        SceSleep(1);
    }
    ((SCE_AT_ITEM*)item)->se_no = 5;
    SceAtSetEnable(6, true);
    if (RSF_CK(pG->room_no, RSF_ITEM_DIRTY)) {
        SceAtSetEnable(0x8A, false);
    }
    SceAtDataSet_exec(10, SCE_LEVEL_ANY, 0, (void*)closeCoverTask, NULL, 1);
    SceAtSetEnable(3, false);
    r505_checkCesspit1();
}

/* Until the player has closed the cover */
void r505_checkCesspit1()
{
    SCE_AT_DATA* item = SceAtPtr(0x8A);

    while (!RSF_CK(pG->room_no, RSF_COVER_CLOSED)) {
        if (!RSF_CK(pG->room_no, RSF_ITEM_DIRTY)) {
            if (!RMF_CK(RMF_ITEM_DOWN)) {
                cEmItem* em = (cEmItem*)SceAtPtr(0x8A)->item.model;
                if (em && em->ckStatus() == 3) {
                    SceAtSetEnable(10, false);
                }
                if (SceAtItemFindFlgCk(0x8A) == 1) {
                    SceAtSetEnable(10, false);
                    RMF_ON(RMF_ITEM_DOWN);
                }
            } else if (!RMF_CK(RMF_ITEM_GOT)) {
                if (SceAtItemFlgCk(0x8A) == 1) {
                    SceAtSetEnable(10, true);
                    RMF_ON(RMF_ITEM_GOT);
                }
            }
        }
        SceSleep(1);
    }
    ((SCE_AT_ITEM*)item)->se_no = 4;
    SceAtSetEnable(6, false);
    SceAtSetEnable(10, false);
    if (SceAtItemFlgCk(0x8A) == 1) {
        SceExit();
    }
    if (RSF_CK(pG->room_no, RSF_ITEM_DIRTY)) {
        item->item.flag |= 0x10;
        item->item.model->pos.y += 10.0f;
        SceAtSetEnable(0x8A, true);
    }
    r505_checkCesspit2();
}

/* The cover is closed; the item can still fall on it. */
void r505_checkCesspit2()
{
    SCE_AT_DATA* item = SceAtPtr(0x8A);

    for (;;) {
        if (!RSF_CK(pG->room_no, RSF_ITEM_DIRTY) && SceAtItemFindFlgCk(0x8A) == 1) {
            setDirtyItem(item);
            break;
        }
        SceSleep(1);
    }
    SceExit();
}

static void initCesspit()
{
    SCE_AT_DATA* item = SceAtPtr(0x8A);

    SceAtSetEnable(0x9E, true);
    SmdGetObjPtr(0x53)->be_flag |= BE_MOVE;
    if (!RSF_CK(pG->room_no, RSF_COVER_OPEN)) {
        SceExec(SCE_TASK_ANY, (void*)fallTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SceExec(SCE_TASK_ANY, (void*)r505_checkCesspit0, NULL, 0, SCE_PRIORITY_2, NULL);
        SceAtSetEnable(6, false);
        SceAtSetEnable(0x8A, true);
    } else {
        SmdGetObjPtr(0x52)->be_flag &= ~BE_TRANS;
        if (!RSF_CK(pG->room_no, RSF_COVER_CLOSED)) {
            SmdGetObjPtr(0x53)->parts->ang.x = 1.12f;
            SceAtDataSet_exec(10, SCE_LEVEL_ANY, 0, (void*)closeCoverTask, NULL, 1);
            SceAtSetEnable(3, false);
            if (RSF_CK(pG->room_no, RSF_ITEM_DIRTY)) {
                SceAtSetEnable(0x8A, true);
                SceAtSetEnable(0x8A, false);
                SceAtSetEnable(6, true);
            } else if (SceAtItemFindFlgCk(0x8A) == 1) {
                SceAtSetEnable(6, true);
                SceAtSetEnable(0x8A, true);
            } else {
                SceAtSetEnable(6, true);
            }
            SceExec(SCE_TASK_ANY, (void*)r505_checkCesspit1, NULL, 0, SCE_PRIORITY_2, NULL);
        } else {
            SmdGetObjPtr(0x53)->parts->ang.x = -1.83f;
            SceAtSetEnable(6, false);
            if (!SceAtItemFlgCk(0x8A)) {
                SceExec(SCE_TASK_ANY, (void*)r505_checkCesspit2, NULL, 0, SCE_PRIORITY_2, NULL);
            }
        }
    }
    SceSleep(1);
    if (RSF_CK(pG->room_no, RSF_ITEM_DIRTY)) {
        setDirtyItem(item);
    } else {
        SceAtSetEnable(15, false);
    }
    SceExit();
}

/* When one of these six sees the player, all of them do. */
static void findTask()
{
    int i;
    cEm10* em;

    SceSleep(1);
    u32 em_no[6] = { 0x5F, 0x60, 0x61, 0x63, 0x7A, 0x7B };
    for (;;) {
        for (i = 0; i < 6; i++) {
            em = (cEm10*)GetEmPtrFromList(em_no[i]);
            if (em && em->ckFindPL()) {
                break;
            }
        }
        if (i < 6) {
            break;
        }
        SceSleep(1);
    }
    RSF_ON(pG->room_no, RSF_PL_FOUND);
    for (i = 0; i < 6; i++) {
        em = (cEm10*)GetEmPtrFromList(em_no[i]);
        if (em) {
            em->setFindPL();
        }
    }
    SceExit();
}

/* On the way back these are gone, and another one waits. */
static void setEnemy()
{
    RSF_ON(pG->room_no, RSF_BACK_EM_SET);
    SetEmDie(0x62);
    SetEmDie(0x5F);
    SetEmDie(0x60);
    SetEmDie(0x61);
    SetEmDie(0x63);
    SetEmDie(0x7A);
    SetEmDie(0x7B);
    SetEmDie(0x73);
    SetEmDie(0x74);
    SetEmDie(0x75);
    SetEmDie(0x76);
    SetEmDie(0x77);
    setEm(0x56, -1, true, true, true);
}

static void bgmTask()
{
    u32 time = 0;

    for (;;) {
        time++;
        if (time >= 150) {
            SndRoomStrStart(1, 15, true);
            SceExit();
        }
        SceSleep(1);
    }
}
