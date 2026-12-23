/* Room 50e: the first room of a mission: a locked door, and nine enemies */
#include "fade_white.h"
#include "flag_rsf.h"
#include "noname.h"
#include "EtcModel.h"
#include "cam_ctrl.h"
#include "em.h"
#include "em10.h"
#include "em_door.h"
#include "em_set.h"
#include "em_wrap.h"
#include "est.h"
#include "event.h"
#include "eye_of_ada.h"
#include "fade.h"
#include "game.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "mes.h"
#include "ps2snd.h"
#include "read.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "se_at.h"
#include "sscrn.h"

/* What the game remembers of this room. */
enum R50E_SAVE_FLAG {
    RSF_START_DONE = 0,
    RSF_DOOR_OPEN = 1,
    RSF_CANCEL_START = 2,
    RSF_EM_SET = 3,
    RSF_SAVED = 5,
    RSF_BOX0_OPEN = 13,
    RSF_BOX1_OPEN = 14,
    RSF_BOX2_OPEN = 15,
    RSF_BOX3_OPEN = 16,
    RSF_BOX4_OPEN = 19,
};

/* What holds until the player leaves. */
enum R50E_ROOM_FLAG {
    RMF_DOOR_EM_SET = 1,             /* those who follow the first one through the door */
};

struct R50E_WORK {
    cEmWrap em[15];                  /* 0x00 */
    u8 field_0xb4[0x1dac];           /* 0xB4 */
    AdaMissionStart* start;          /* 0x1E60 */
    u8 field_0x1e64[0xc];            /* 0x1E64 */
};

static R50E_WORK* pWork;

static void initPlaces();
static void setTrans(int on);
static void startTask();
static void setOpenedBox(int item);
static void openBox(int item);
static void enemyTask();
static void enemyEnd();
static void lockedTask();
static void saveTask();
static void waitTask();
static void doorTask();
static void doorEnd();
static void bgmTask();
static void evtR60es00(Event* evt, u32 arg);
static void evtR60es01(Event* evt, u32 arg);

void R50eInit()
{
    cEmDoor* door;

    pWork = (R50E_WORK*)mem_calloc(sizeof(R50E_WORK), NULL, 0, true, 13, 16);
    if (!RSF_CK(pG->room_no, RSF_START_DONE)) {
        pWork->start = new AdaMissionStart;
        pWork->start->read();
    }
    EmReadSearch(GetEmIdFromList(0), NULL, 0);
    if (!RSF_CK(pG->room_no, RSF_EM_SET)) {
        SceAtDataSet_exec(30, SCE_LEVEL_ANY, 0, (void*)enemyTask, NULL, 1);
    }
    SceAtSetEnable(28, false);
    SmdSetTrans(0xA6, 0);
    RMF_OFF(0);
    setTrans(1);
    getRoomEtcDoor(6, &door, 1);
    Vec pos = { 17000.0f, 87.0f, -3600.0f };
    if (door) {
        door->setOpen(&pos, 0, 1, 1);
    }
    getRoomEtcDoor(7, &door, 1);
    pos.x = -1100.0f;
    pos.y = 0.0f;
    pos.z = -39000.0f;
    if (door) {
        door->setOpen(&pos, 0, 1, 1);
    }
    SmdSetTrans(0x51, 0);
    SmdSetTrans(0x52, 1);
    SmdSetTrans(0x53, 1);
    SceAtSetEnable(27, false);
    SceSetItemEvent(18, 0x86, RSF_BOX0_OPEN, 6, (void*)openBox, (void*)setOpenedBox, (void*)0x86, false);
    SceSetItemEvent(19, 0x89, RSF_BOX1_OPEN, 9, (void*)openBox, (void*)setOpenedBox, (void*)0x89, false);
    SceSetItemEvent(20, 0x84, RSF_BOX2_OPEN, 8, (void*)openBox, (void*)setOpenedBox, (void*)0x84, false);
    SceSetItemEvent(21, 0x87, RSF_BOX3_OPEN, 7, (void*)openBox, (void*)setOpenedBox, (void*)0x87, false);
    SceSetItemEvent(24, 0x90, RSF_BOX4_OPEN, 11, (void*)openBox, (void*)setOpenedBox, (void*)0x90, false);
    SmdSetTrans(0xA1, 0);
    SetSstAddAreaFlag(0x800);
    if (!RSF_CK(pG->room_no, RSF_START_DONE)) {
        SeAtSetOnOff(0, 0);
        SeAtSetOnOff(1, 0);
        EvtMgr.SetFunc("evt_r60es00_func", (u32)evtR60es00);
        EvtMgr.SetFunc("evt_r60es01_func", (u32)evtR60es01);
        SceExec(SCE_TASK_ANY, (void*)startTask, NULL, 0, SCE_PRIORITY_2, NULL);
    } else {
        SndBgmTblSet(0x50E, 1);
        SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    if (!RSF_CK(pG->room_no, RSF_DOOR_OPEN)) {
        cEmDoor* left;
        cEmDoor* right;
        getRoomEtcDoor(3, &left, 1);
        getRoomEtcDoor(8, &right, 1);
        left->setCloseLock();
        right->setCloseLock();
        SceAtDataSet_exec(31, SCE_LEVEL_ANY, 0, (void*)lockedTask, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_SAVED)) {
        SceAtDataSet_exec(32, SCE_LEVEL_ANY, 0, (void*)saveTask, NULL, 1);
    }
    cEmDoor* left;
    cEmDoor* right;
    if (getRoomEtcDoor(3, &left, 1) && getRoomEtcDoor(8, &right, 1)) {
        left->setDoor(right);
    }
    initPlaces();
}

void R50eMain()
{
}

static void initPlaces()
{
    SceAtSetEnable(4, false);
    SceAtSetEnable(5, false);
    SmdSetTrans(0x8F, 0);
    RSF_ON(pG->room_no, RSF_START_DONE);
    SceAtSetEnable(2, false);
}

/* The parts of the scenery that are there in this mission */
static void setTrans(int on)
{
    int i;

    SmdSetTrans(0x33, on);
    SmdSetTrans(0x34, on);
    SmdSetTrans(0x46, on);
    SmdSetTrans(0x4B, on);
    SmdSetTrans(0x50, on);
    SmdSetTrans(0x54, on);
    SmdSetTrans(0x55, on);
    SmdSetTrans(0x56, on);
    SmdSetTrans(0x59, on);
    SmdSetTrans(0x5A, on);
    for (i = 0x5C; i < 0x61; i++) {
        SmdSetTrans(i, on);
    }
    for (i = 0x63; i < 0x67; i++) {
        SmdSetTrans(i, on);
    }
    for (i = 0x68; i < 0x6B; i++) {
        SmdSetTrans(i, on);
    }
    for (i = 0x6D; i < 0x73; i++) {
        SmdSetTrans(i, on);
    }
    for (i = 0x76; i < 0x7F; i++) {
        SmdSetTrans(i, on);
    }
    for (i = 0x80; i < 0x83; i++) {
        SmdSetTrans(i, on);
    }
    for (i = 0x91; i < 0x94; i++) {
        SmdSetTrans(i, on);
    }
    for (i = 0x9C; i < 0xA1; i++) {
        SmdSetTrans(i, on);
    }
}

static void startTask()
{
    SceSleep(1);
    SceEventStart(false);
    pWork->start->init((CHAPTER_NO)22);
    while (pWork->start->move()) {
        SceSleep(1);
    }
    FadeOut(1, 0);
    SceSleep(2);
    pWork->start->quit();
    pWork->start->dump();
    delete pWork->start;
    FadeKill((FADE_NO)1);
    SceEventEnd(0);
    SceEventStart(false);
    EvtMgr.EvtReadExec("event/evd/r50es00.evd", 0, 0);
    if (!RSF_CK(pG->room_no, RSF_CANCEL_START)) {
        EvtMgr.EvtReadExec("event/evd/r50es01.evd", 0, 0);
    }
    EvtMgr.EvtPosSet(37424.0f, 0.0f, -37641.0f, -1.11f);
    SceEventEnd(0);
    FadeOut(1, 0);
    SceAtExecute(0x95);
    SceSleep(1);
    FadeOut(1, 0);
    SndBgmTblSet(0x50E, 1);
    SndRoomBgmStart(0, 0);
    SndRoomBgmStart(1, 0);
    SubScreenOpen((SS_OPEN_FLAG)2, (SS_ATTR_FLAG)1);
    SceSleep(1);
    while (!STA_CK(STATUS_FLAG_06)) {
        SceSleep(1);
    }
    SeAtSetOnOff(0, 1);
    SeAtSetOnOff(1, 1);
    SceExit();
}

static void setOpenedBox(int item)
{
    if (item == 0x86) {
        OpenBoxMain(OPEN_BOX_LID_X_PLUS, true, 0x5B, 0x87, -1, -1);
    }
    if (item == 0x89) {
        OpenBoxMain(OPEN_BOX_LID_X_PLUS, true, 0x5B, 0x88, -1, -1);
    }
    if (item == 0x84) {
        OpenBoxMain(OPEN_BOX_LID_Z_MINUS, true, 0x5B, 0x89, -1, -1);
    }
    if (item == 0x87) {
        OpenBoxMain(OPEN_BOX_LID_X_PLUS, true, 0x5B, 0x8A, -1, -1);
    }
    if (item == 0x90) {
        OpenBoxMain(OPEN_BOX_DOORS_WIDE, true, 0x19, 0x9E, 0x9F, -1);
    }
    SceExit();
}

static void openBox(int item)
{
    if (item == 0x86) {
        OpenBoxMain(OPEN_BOX_LID_X_PLUS, false, 0x5B, 0x87, -1, -1);
    }
    if (item == 0x89) {
        OpenBoxMain(OPEN_BOX_LID_X_PLUS, false, 0x5B, 0x88, -1, -1);
    }
    if (item == 0x84) {
        OpenBoxMain(OPEN_BOX_LID_Z_MINUS, false, 0x5B, 0x89, -1, -1);
    }
    if (item == 0x87) {
        OpenBoxMain(OPEN_BOX_LID_X_PLUS, false, 0x5B, 0x8A, -1, -1);
    }
    if (item == 0x90) {
        OpenBoxMain(OPEN_BOX_DOORS_WIDE, false, 0x19, 0x9E, 0x9F, -1);
    }
}

/* Nine enemies come; the camera shows them. */
static void enemyTask()
{
    SceEventStart(true);
    RSF_ON(pG->room_no, RSF_EM_SET);
    pWork->em[0].setEm(0, -1, true, true, true);
    pWork->em[0].setNoSuspend(true);
    pWork->em[1].setEm(1, -1, true, true, true);
    pWork->em[1].setNoSuspend(true);
    cEm10* em = (cEm10*)pWork->em[1].getPtr();
    Vec pos = { 27253.0f, 3215.0f, -24624.0f };
    em->setGoto(&pos, 1);
    pWork->em[2].setEm(2, -1, true, true, true);
    pWork->em[2].setNoSuspend(true);
    pWork->em[3].setEm(3, -1, true, true, true);
    pWork->em[3].setNoSuspend(true);
    pWork->em[4].setEm(4, -1, true, true, true);
    pWork->em[4].setNoSuspend(true);
    pWork->em[5].setEm(5, -1, true, true, true);
    pWork->em[5].setNoSuspend(true);
    pWork->em[6].setEm(6, -1, true, true, true);
    pWork->em[6].setNoSuspend(true);
    pWork->em[7].setEm(7, -1, true, true, true);
    pWork->em[7].setNoSuspend(true);
    pWork->em[8].setEm(8, -1, true, true, true);
    pWork->em[8].setNoSuspend(true);
    SndRoomStrStart(1, 0, true);
    SceSetEventCancel(true, (void*)enemyEnd, NULL, -1, true);
    CamCtrl.CutCall(13);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    enemyEnd();
    SceExit();
}

static void enemyEnd()
{
    pWork->em[0].setNoSuspend(false);
    pWork->em[1].setNoSuspend(false);
    pWork->em[2].setNoSuspend(false);
    pWork->em[3].setNoSuspend(false);
    pWork->em[4].setNoSuspend(false);
    pWork->em[5].setNoSuspend(false);
    pWork->em[6].setNoSuspend(false);
    pWork->em[7].setNoSuspend(false);
    pWork->em[8].setNoSuspend(false);
    SceExec(SCE_TASK_ANY, (void*)waitTask, NULL, 0, SCE_PRIORITY_2, NULL);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static void lockedTask()
{
    SndCall(6, 6, NULL, 0, 0, NULL);
    SceMesSet(1, 0, 1, 100, mesBottom());
    SceExit();
}

static void saveTask()
{
    if (RSF_CK(pG->room_no, RSF_SAVED)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_SAVED);
    GameSave.save(pSaveData, -1);
    SceExit();
}

/* The door opens when few enemies are left and the player has the four items, or after three minutes. */
static void waitTask()
{
    int time = 5400;

    for (;;) {
        if (time != 0) {
            time--;
        }
        if (!Flg_ck(pG->loop_flag, 6)) {
            u32 alive = SceCountEmAlive(0x10, 0x20);
            if (alive < 5) {
                if (time == 0) {
                    break;
                }
                if (Flg_ck(pG->item_flag, 118) && Flg_ck(pG->item_flag, 119) && Flg_ck(pG->item_flag, 120) && Flg_ck(pG->item_flag, 121)) {
                    break;
                }
            }
        }
        SceSleep(1);
    }
    SceExec(SCE_TASK_ANY, (void*)doorTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

/* An enemy opens the locked door, others follow him. */
static void doorTask()
{
    cEmDoor* left;
    cEmDoor* right;

    while (!SceCheckEventStart()) {
        SceSleep(1);
    }
    SceEventStart(true);
    getRoomEtcDoor(3, &left, 1);
    getRoomEtcDoor(8, &right, 1);
    left->setNormal();
    right->setNormal();
    SceAtSetEnable(31, false);
    RSF_ON(pG->room_no, RSF_DOOR_OPEN);
    pWork->em[10].setEm(10, -1, true, true, true);
    pWork->em[10].setNoSuspend(true);
    cEm10* em = (cEm10*)pWork->em[10].getPtr();
    Vec pos = { 35340.0f, 0.0f, -23422.0f };
    em->setGoto(&pos, 1);
    SceSetEventCancel(true, (void*)doorEnd, NULL, -1, true);
    CamCtrl.CutCall(14);
    SceSleep(15);
    RMF_ON(RMF_DOOR_EM_SET);
    pWork->em[11].setEm(11, -1, true, true, true);
    pWork->em[11].setNoSuspend(true);
    pWork->em[12].setEm(12, -1, true, true, true);
    pWork->em[12].setNoSuspend(true);
    pWork->em[13].setEm(13, -1, true, true, true);
    pWork->em[13].setNoSuspend(true);
    pWork->em[14].setEm(14, -1, true, true, true);
    pWork->em[14].setNoSuspend(true);
    while (em->ckGoto()) {
        SceSleep(1);
    }
    SndCall(6, 5, NULL, 0, 0, NULL);
    em->setFindPL();
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    doorEnd();
    SceExit();
}

static void doorEnd()
{
    ((cEm10*)pWork->em[10].getPtr())->setFindPL();
    if (!RMF_CK(RMF_DOOR_EM_SET)) {
        pWork->em[11].setEm(11, -1, true, true, true);
        pWork->em[12].setEm(12, -1, true, true, true);
        pWork->em[13].setEm(13, -1, true, true, true);
        pWork->em[14].setEm(14, -1, true, true, true);
    }
    pWork->em[10].setNoSuspend(false);
    pWork->em[11].setNoSuspend(false);
    pWork->em[12].setNoSuspend(false);
    pWork->em[13].setNoSuspend(false);
    pWork->em[14].setNoSuspend(false);
    CamCtrl.Comeback(0);
    SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceEventEnd(0);
    SceExit();
}

/* The music of the fight, as long as an enemy is alive */
static void bgmTask()
{
    bool play = false;

    SceSleep(1);
    for (;;) {
        bool alive = false;
        for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
            cEm* em = EmMgr.fastAt(i);
            if (em->id >= 0x10 && em->id <= 0x20) {
                if (!em->checkStatus(EM_STATUS_5)) {
                    continue;
                }
                if (em->hp <= 0) {
                    continue;
                }
                if (em->isAlive() == true) {
                    alive = true;
                }
            }
        }
        if (alive == true) {
            if (!play) {
                SndRoomStrStart(1, 0, true);
                play = true;
            }
        } else if (play == true) {
            SndRoomStrStop(3);
            play = false;
        }
        SceSleep(1);
    }
}

static void evtR60es00(Event* evt, u32 arg)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
    case EVT_FUNC_MOVE:
    case EVT_FUNC_END:
        break;
    case EVT_FUNC_CANCEL:
        RSF_ON(pG->room_no, RSF_CANCEL_START);
        break;
    }
}

static void evtR60es01(Event* evt, u32 arg)
{
    if (evt->func_no == EVT_FUNC_END) {
        FadeOut(1, 0);
    }
}
