/* Room 506: the first room of a mission with Ada: the house with the crystal ball at the door, and another pit with a
   cover */
#include "fade_white.h"
#include "flag_rsf.h"
#include "noname.h"
#include "EtcModel.h"
#include "atari.h"
#include "em.h"
#include "em_door.h"
#include "em_hit.h"
#include "em_item.h"
#include "em_window.h"
#include "em_wrap.h"
#include "est.h"
#include "event.h"
#include "eye_of_ada.h"
#include "fade.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "math.h"
#include "model.h"
#include "ps2snd.h"
#include "read.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"

/* What the game remembers of this room. */
enum R506_SAVE_FLAG {
    RSF_COVER_CLOSED = 0,            /* by the player, once it had fallen */
    RSF_COVER_OPEN = 1,              /* the stick is shot */
    RSF_ITEM_DIRTY = 2,              /* it has fallen into the pit */
    RSF_BOX0_OPEN = 3,
    RSF_BOX1_OPEN = 4,
    RSF_BOX2_OPEN = 5,
    RSF_BOX3_OPEN = 6,
    RSF_BOX4_OPEN = 7,
    RSF_START_DONE = 10,
    RSF_EM_SET = 11,
    RSF_EVENT_S10_DONE = 13,
    RSF_EVENT_S11_DONE = 14,
    RSF_BOX_EM_SET = 15,
    RSF_FIRST_EM_GONE = 16,
};

/* What holds until the player leaves. */
enum R506_ROOM_FLAG {
    RMF_FIGHT = 3,
    RMF_BGM_ON = 4,
    RMF_ITEM_DOWN = 5,               /* the item is shot down */
    RMF_ITEM_GOT = 6,
};

struct R506_WORK {
    cEmWrap em[6];                   /* 0x00 */
    AdaMissionStart* start;          /* 0x48 */
};

static R506_WORK* pWork;

static const AtEffInfo eff_info = {
    1, 1, 0x2C, 1, 0x2F, 1, 0x2E, 1, 0x2D, 1, 0x20, 1, 0x20, 1, 0x2B, 1, 0x2F
};

static void initPlaces();
static void setOpenedBox(int item);
static void openBox(int item);
static void setDirtyItem(SCE_AT_DATA* item);
static void closeCoverTask();
static void fallTask();
void r506_checkCesspit0();
void r506_checkCesspit1();
void r506_checkCesspit2();
static void initCesspit();
static void enemyTask();
static void boxEnemyTask();
static void startTask();
static void eventTask0();
static void eventTask1();
static void bgmTask();
static void setDeadEm();

void R506Init()
{
    pWork = (R506_WORK*)mem_calloc(sizeof(R506_WORK), NULL, 0, true, 13, 16);
    if (!RSF_CK(pG->room_no, RSF_START_DONE)) {
        pWork->start = new AdaMissionStart;
        pWork->start->read();
    }
    STA_ON(STATUS_FLAG_53);
    initPlaces();
    if (RSF_CK(pG->room_no, RSF_START_DONE)) {
        SndBgmTblSet(0x506, 1);
        SndRoomBgmStart(0, 0);
    }
    if (!SCF_CK(SCENARIO_FLAG_C1)) {
        EmReadSearch(0x28, NULL, 0);
        if (!RSF_CK(pG->room_no, RSF_START_DONE)) {
            SceExec(SCE_TASK_ANY, (void*)startTask, NULL, 0, SCE_PRIORITY_2, NULL);
        }
        if (!RSF_CK(pG->room_no, RSF_EM_SET)) {
            SceAtDataSet_exec(29, SCE_LEVEL_ANY, 0, (void*)enemyTask, NULL, 1);
        }
        if (!CkEmDie(0x72)) {
            setEm(0x72, -1, true, true, true);
        }
        SceAtSetEnable(35, false);
        SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
        EmSetSub((EM_WRAP_NO)0, (EM_LIST_NO)0x65, 0, pWork->em);
        EmSetSub((EM_WRAP_NO)1, (EM_LIST_NO)0x66, 0, pWork->em);
        EmSetSub((EM_WRAP_NO)2, (EM_LIST_NO)0x68, 0, pWork->em);
        EmSetSub((EM_WRAP_NO)3, (EM_LIST_NO)0x69, 0, pWork->em);
        if (!RSF_CK(pG->room_no, RSF_EM_SET)) {
            EmSetSub((EM_WRAP_NO)4, (EM_LIST_NO)0x59, 0, pWork->em);
            EmSetSub((EM_WRAP_NO)5, (EM_LIST_NO)0x5E, 0, pWork->em);
        }
    } else {
        if (!RSF_CK(pG->room_no, RSF_FIRST_EM_GONE)) {
            setDeadEm();
        }
        if (!RSF_CK(pG->room_no, RSF_EVENT_S10_DONE)) {
            SceAtDataSet_exec(33, SCE_LEVEL_ANY, 0, (void*)eventTask0, NULL, 1);
        }
        if (!RSF_CK(pG->room_no, RSF_EVENT_S11_DONE)) {
            SceAtDataSet_exec(28, SCE_LEVEL_ANY, 0, (void*)eventTask1, NULL, 1);
        }
    }
    SceSetItemEvent(10, 0x92, RSF_BOX0_OPEN, 8, (void*)openBox, (void*)setOpenedBox, (void*)0x92, false);
    SceSetItemEvent(11, 0x93, RSF_BOX1_OPEN, 6, (void*)openBox, (void*)setOpenedBox, (void*)0x93, false);
    SceSetItemEvent(13, 0x94, RSF_BOX2_OPEN, 9, (void*)openBox, (void*)setOpenedBox, (void*)0x94, false);
    SceSetItemEvent(14, 0x88, RSF_BOX3_OPEN, 11, (void*)openBox, (void*)setOpenedBox, (void*)0x88, false);
    SceSetItemEvent(15, 0x8B, RSF_BOX4_OPEN, 10, (void*)openBox, (void*)setOpenedBox, (void*)0x8B, false);
    SceExec(SCE_TASK_ANY, (void*)initCesspit, NULL, 0, SCE_PRIORITY_2, NULL);
    EatMgr.registEffInfo(EAT_EFFECT_TYPE_4, &eff_info);
}

void R506Main()
{
    if (RSF_CK(pG->room_no, RSF_ITEM_DIRTY) && SceAtCheckEnable(9) == 1) {
        SceAtSetEnable(30, true);
        SceAtSetEnable(9, false);
    }
}

static void initPlaces()
{
    cEmWindow* window;
    cEmDoor* door;
    cEm* em;

    SceAtSetEnable(7, false);
    SceAtSetEnable(6, false);
    SceAtSetEnable(0, false);
    SceAtSetEnable(8, false);
    SceAtSetEnable(26, false);
    SceAtSetEnable(23, false);
    SmdSetTrans(0x23, 0);
    SmdSetTrans(0x20, 0);
    SmdSetTrans(0x21, 0);
    SmdSetTrans(0x22, 0);
    SmdSetTrans(0x32, 0);
    if (getRoomEtcWindow(5, &window, 1)) {
        window->SetEnableDamage(false);
        window->SetEnableFence(false, cEmWindow::ENABLE_FENCE_ALL);
        window->SetAtariOff();
    }
    if (!SCF_CK(SCENARIO_FLAG_C1)) {
        SceAtSetEnable(33, false);
        SceAtSetEnable(28, false);
        return;
    }
    SceAtSetEnable(27, false);
    SceAtSetEnable(29, false);
    SceAtSetEnable(32, false);
    SceAtSetEnable(35, false);
    if (getRoomEtcDoor(0, &door, 1)) {
        door->setCloseLock();
    }
    if (getRoomEtc(6, ETCMODEL_BOX_1F, (void**)&em, 0)) {
        em->be_flag &= ~BE_TRANS;
        em->be_flag &= ~BE_MOVE;
        em->hp = 0;
    }
    if (getRoomEtc(7, ETCMODEL_BOX_1F, (void**)&em, 0)) {
        em->be_flag &= ~BE_TRANS;
        em->be_flag &= ~BE_MOVE;
        em->hp = 0;
    }
    SceAtSetEnable(0x89, false);
    SceAtSetEnable(0x8A, false);
    SceAtSetEnable(0x9D, false);
}

static void setOpenedBox(int item)
{
    if (item == 0x92) {
        OpenBoxMain(OPEN_BOX_DOORS, true, 0x19, 0x2B, 0x2C, -1);
    }
    if (item == 0x94) {
        OpenBoxMain(OPEN_BOX_DOORS, true, 0x1A, 0x35, 0x36, -1);
    }
    if (item == 0x8B) {
        OpenBoxMain(OPEN_BOX_DOORS, true, 0x1A, 0x37, 0x38, -1);
    }
    if (item == 0x88) {
        OpenBoxMain(OPEN_BOX_LID90_X_PLUS, true, 0x18, 0x39, -1, -1);
    }
    if (item == 0x93) {
        OpenBoxMain(OPEN_BOX_SLIDE_X_MINUS, true, 0x1B, 0x3B, -1, 0x93);
    }
    SceExit();
}

/* Behind one of them an enemy waits. */
static void openBox(int item)
{
    if (item == 0x88 && !RSF_CK(pG->room_no, RSF_BOX_EM_SET)) {
        SceExec(SCE_TASK_ANY, (void*)boxEnemyTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    if (item == 0x92) {
        OpenBoxMain(OPEN_BOX_DOORS, false, 0x19, 0x2B, 0x2C, -1);
    }
    if (item == 0x94) {
        OpenBoxMain(OPEN_BOX_DOORS, false, 0x1A, 0x35, 0x36, -1);
    }
    if (item == 0x8B) {
        OpenBoxMain(OPEN_BOX_DOORS, false, 0x1A, 0x37, 0x38, -1);
    }
    if (item == 0x88) {
        OpenBoxMain(OPEN_BOX_LID90_X_PLUS, false, 0x18, 0x39, -1, -1);
    }
    if (item == 0x93) {
        OpenBoxMain(OPEN_BOX_SLIDE_X_MINUS, false, 0x1B, 0x3B, -1, 0x93);
    }
}

/* The item has fallen into the pit: the dirty one lies there from now on. */
static void setDirtyItem(SCE_AT_DATA* item)
{
    RSF_ON(pG->room_no, RSF_ITEM_DIRTY);
    item->item.id = 0x8A;
    SCE_AT_DATA* dirty = SceAtPtr(0x9B);
    if (dirty->item.model && item->item.model) {
        dirty->item.model->pos = item->item.model->pos;
        dirty->item.model->ang = item->item.model->ang;
        item->item.model->be_flag &= ~BE_TRANS;
        item->item.model = dirty->item.model;
    }
    item->item.area_r = 1.0f;
    SceAtSetEnable(0x8D, false);
    SceAtSetEnable(0x8D, true);
}

static void closeCoverTask()
{
    RSF_ON(pG->room_no, RSF_COVER_CLOSED);
    cObj* cover = SmdGetObjPtr(0x30);
    SndCall(6, 0x5F, &cover->pos, 0, 0, NULL);
    float speed = RAD(4.0f);
    for (;;) {
        cover->parts->ang.z -= speed;
        if (cover->parts->ang.z < -0.72999996f) {
            cover->parts->ang.z = -0.72999996f;
            break;
        }
        SceSleep(1);
    }
    if (!RSF_CK(pG->room_no, RSF_ITEM_DIRTY)) {
        SceAtSetEnable(9, true);
    }
    SceExit();
}

/* The stick that holds the cover open can be shot; the cover falls and the medallion with it. */
static void fallTask()
{
    cObj* stick = SmdGetObjPtr(0x31);
    cObj* cover = SmdGetObjPtr(0x30);

    stick->be_flag |= BE_MOVE;
    cover->be_flag |= BE_MOVE;
    cEmHit* em = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &stick->pos, &stick->ang, 0);
    YarareInitCube(em, 0.0f, 0.0f, 50.0f, 100.0f, 2000.0f, 100.0f, 0, 1);
    do {
        if (em->ckStatus() == 1) {
            break;
        }
        SceSleep(1);
    } while (1);
    EstSet(NULL, -1, NULL, NULL, 1, 0x10, 0, 0, NULL, NULL);
    SndCall(6, 0x5D, &stick->pos, 0, 0, NULL);
    stick->be_flag &= ~BE_TRANS;
    SceAtSetEnable(17, true);
    RSF_ON(pG->room_no, RSF_COVER_OPEN);
    float speed = 0.0f;
    do {
        cover->parts->ang.z += speed;
        if (cover->parts->ang.z > 0.69f) {
            break;
        }
        speed += RAD(1.0f);
        SceSleep(1);
    } while (1);
    cover->parts->ang.z = 0.69f;
    SndCall(6, 0x5E, &cover->pos, 0, 0, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 0x11, 0, 0, NULL, NULL);
    RSF_ON(pG->room_no, RSF_COVER_OPEN);
    cover->parts->ang.z -= RAD(4.0f);
    SceSleep(1);
    cover->parts->ang.z -= RAD(1.5f);
    SceSleep(1);
    cover->parts->ang.z += RAD(1.5f);
    SceSleep(1);
    cover->parts->ang.z += RAD(4.0f);
    SceSleep(1);
    SceExit();
}

/* Until the cover is open */
void r506_checkCesspit0()
{
    SCE_AT_DATA* item = SceAtPtr(0x8D);

    while (!RSF_CK(pG->room_no, RSF_COVER_OPEN)) {
        if (!RSF_CK(pG->room_no, RSF_ITEM_DIRTY) && SceAtItemFindFlgCk(0x8D) == 1) {
            setDirtyItem(item);
        }
        SceSleep(1);
    }
    ((SCE_AT_ITEM*)item)->se_no = 0x5B;
    SceAtSetEnable(17, true);
    if (RSF_CK(pG->room_no, RSF_ITEM_DIRTY)) {
        SceAtSetEnable(0x8D, false);
    }
    SceAtDataSet_exec(12, SCE_LEVEL_ANY, 0, (void*)closeCoverTask, NULL, 1);
    SceAtSetEnable(9, false);
    r506_checkCesspit1();
}

/* Until the player has closed the cover */
void r506_checkCesspit1()
{
    SCE_AT_DATA* item = SceAtPtr(0x8D);

    while (!RSF_CK(pG->room_no, RSF_COVER_CLOSED)) {
        if (!RSF_CK(pG->room_no, RSF_ITEM_DIRTY)) {
            if (!RMF_CK(RMF_ITEM_DOWN)) {
                cEmItem* em = (cEmItem*)SceAtPtr(0x8D)->item.model;
                if (em && em->ckStatus() == 3) {
                    SceAtSetEnable(12, false);
                }
                if (SceAtItemFindFlgCk(0x8D) == 1) {
                    SceAtSetEnable(12, false);
                    RMF_ON(RMF_ITEM_DOWN);
                }
            } else if (!RMF_CK(RMF_ITEM_GOT)) {
                if (SceAtItemFlgCk(0x8D) == 1) {
                    SceAtSetEnable(12, true);
                    RMF_ON(RMF_ITEM_GOT);
                }
            }
        }
        SceSleep(1);
    }
    ((SCE_AT_ITEM*)item)->se_no = 0x5A;
    SceAtSetEnable(17, false);
    SceAtSetEnable(12, false);
    if (SceAtItemFlgCk(0x8D) == 1) {
        SceExit();
    }
    if (RSF_CK(pG->room_no, RSF_ITEM_DIRTY)) {
        item->item.flag |= 0x10;
        item->item.model->pos.y += 10.0f;
        SceAtSetEnable(0x8D, true);
    }
    r506_checkCesspit2();
}

/* The cover is closed; the item can still fall on it. */
void r506_checkCesspit2()
{
    SCE_AT_DATA* item = SceAtPtr(0x8D);

    for (;;) {
        if (!RSF_CK(pG->room_no, RSF_ITEM_DIRTY) && SceAtItemFindFlgCk(0x8D) == 1) {
            setDirtyItem(item);
            break;
        }
        SceSleep(1);
    }
    SceExit();
}

static void initCesspit()
{
    SCE_AT_DATA* item = SceAtPtr(0x8D);

    SceAtSetEnable(0x9B, true);
    SmdGetObjPtr(0x30)->be_flag |= BE_MOVE;
    if (!RSF_CK(pG->room_no, RSF_COVER_OPEN)) {
        SceExec(SCE_TASK_ANY, (void*)fallTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SceExec(SCE_TASK_ANY, (void*)r506_checkCesspit0, NULL, 0, SCE_PRIORITY_2, NULL);
        SceAtSetEnable(17, false);
        SceAtSetEnable(0x8D, true);
    } else {
        SmdGetObjPtr(0x31)->be_flag &= ~BE_TRANS;
        if (!RSF_CK(pG->room_no, RSF_COVER_CLOSED)) {
            SmdGetObjPtr(0x30)->parts->ang.z = 0.69f;
            SceAtDataSet_exec(12, SCE_LEVEL_ANY, 0, (void*)closeCoverTask, NULL, 1);
            SceAtSetEnable(9, false);
            if (RSF_CK(pG->room_no, RSF_ITEM_DIRTY)) {
                SceAtSetEnable(0x8D, true);
                SceAtSetEnable(0x8D, false);
                SceAtSetEnable(17, true);
            } else if (SceAtItemFindFlgCk(0x8D) == 1) {
                SceAtSetEnable(17, true);
                SceAtSetEnable(0x8D, true);
            } else {
                SceAtSetEnable(17, true);
            }
            SceExec(SCE_TASK_ANY, (void*)r506_checkCesspit1, NULL, 0, SCE_PRIORITY_2, NULL);
        } else {
            SmdGetObjPtr(0x30)->parts->ang.z = -0.72999996f;
            SceAtSetEnable(17, false);
            if (!SceAtItemFlgCk(0x8D)) {
                SceExec(SCE_TASK_ANY, (void*)r506_checkCesspit2, NULL, 0, SCE_PRIORITY_2, NULL);
            }
        }
    }
    SceSleep(1);
    if (RSF_CK(pG->room_no, RSF_ITEM_DIRTY)) {
        setDirtyItem(item);
    } else {
        SceAtSetEnable(30, false);
    }
    SceExit();
}

/* The more enemies are left, the fewer new ones come. */
static void enemyTask()
{
    RSF_ON(pG->room_no, RSF_EM_SET);
    EmFarDelete(5, (EM_WRAP_NO)6, 1, pWork->em);
    switch (SceCountEmAlive(0x10, 0x20)) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        setEm(0x6B, -1, true, true, true);
        SceSleep(1);
    case 6:
        setEm(0x6C, -1, true, true, true);
        SceSleep(1);
    case 7:
        setEm(0x6D, -1, true, true, true);
        SceSleep(1);
    case 8:
        setEm(0x6E, -1, true, true, true);
        break;
    }
    SceExit();
}

static void boxEnemyTask()
{
    RSF_ON(pG->room_no, RSF_BOX_EM_SET);
    cEm* em = setEm(0x85, -1, true, true, true);
    if (em == NULL) {
        SceExit();
    }
    em->setNoSuspend(1);
    SceEventStart(false);
    while (STA_CK(STATUS_FLAG_23)) {
        SceSleep(1);
    }
    SceEventEnd(0);
    em->setNoSuspend(0);
    SceExit();
}

static void startTask()
{
    SceSleep(1);
    RSF_ON(pG->room_no, RSF_START_DONE);
    SceEventStart(false);
    pWork->start->init(CHAPTER_ADA_2);
    while (pWork->start->move()) {
        SceSleep(1);
    }
    FadeOut(1, 0);
    SceSleep(2);
    pWork->start->quit();
    pWork->start->dump();
    delete pWork->start;
    FadeKill(FADE_NO_1);
    SceEventEnd(0);
    SceEventStart(false);
    EvtMgr.EvtReadExec("event/evd/r506s00.evd", 0, 0);
    SceEventEnd(0);
    SceAtExecute(0x9C);
    FadeOut(1, 0);
    SceSleep(1);
    FadeOut(1, 0);
    SndBgmTblSet(0x506, 1);
    SubScreenOpen(SS_OPEN_MAP, SS_ATTR_EVENT);
    SceExit();
}

static void eventTask0()
{
    RSF_ON(pG->room_no, RSF_EVENT_S10_DONE);
    SceEventStart(false);
    EvtMgr.EvtReadExec("event/evd/r506s10.evd", 0, 0);
    SceEventEnd(0);
    SceExit();
}

static void eventTask1()
{
    RSF_ON(pG->room_no, RSF_EVENT_S11_DONE);
    SceEventStart(false);
    EvtMgr.EvtReadExec("event/evd/r506s11.evd", 0, 0);
    SceEventEnd(0);
    FadeOut(1, 0);
    SCF_ON(SCENARIO_FLAG_BE);
    SceAtExecute(34);
    SceExit();
}

/* The music of the fight, as long as an enemy sees the player */
static void bgmTask()
{
    RMF_OFF(RMF_BGM_ON);
    for (;;) {
        if (SceCkFindPL(NULL) == true) {
            RMF_ON(RMF_FIGHT);
        } else {
            RMF_OFF(RMF_FIGHT);
        }
        if (RMF_CK(RMF_FIGHT)) {
            if (!RMF_CK(RMF_BGM_ON)) {
                RMF_ON(RMF_BGM_ON);
                SndStrReq(0, 0x45, 0x80000003, 0, 0, 0.0f);
                SceSleep(30);
            }
        } else {
            if (RMF_CK(RMF_BGM_ON)) {
                RMF_OFF(RMF_BGM_ON);
                SndStrReq(0, 0x45, 4, 600, 0, 0.0f);
                SceSleep(30);
            }
        }
        SceSleep(1);
    }
}

/* On the way back the enemies of the first time are gone. */
static void setDeadEm()
{
    RSF_ON(pG->room_no, RSF_FIRST_EM_GONE);
    SetEmDie(0x59);
    SetEmDie(0x5E);
    SetEmDie(0x72);
    SetEmDie(0x6B);
    SetEmDie(0x6C);
    SetEmDie(0x6D);
    SetEmDie(0x6E);
    SetEmDie(0x85);
    SetEmDie(0x65);
    SetEmDie(0x66);
    SetEmDie(0x68);
    SetEmDie(0x69);
    SetEmDie(0x6F);
    SetEmDie(0x70);
    SetEmDie(0x71);
    SetEmDie(0x7C);
}
