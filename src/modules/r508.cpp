/* Room 508: the gondolas, which start with a key */
#include "noname.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "act_btn.h"
#include "cam_ctrl.h"
#include "em.h"
#include "em_window.h"
#include "em_wrap.h"
#include "est.h"
#include "event.h"
#include "fade.h"
#include "game.h"
#include "global.h"
#include "item.h"
#include "light.h"
#include "main_mem.h"
#include "mes.h"
#include "model.h"
#include "motion.h"
#include "obj.h"
#include "obj00.h"
#include "obj_gondola.h"
#include "player.h"
#include "ps2snd.h"
#include "r50b.h"
#include "rnd.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "se_at.h"
#include "sscrn.h"

/* What the game remembers of this room. */
enum R508_SAVE_FLAG {
    RSF_GONDOLA_USED = 0,
    RSF_BOX0_OPEN = 1,
    RSF_BOX1_OPEN = 2,
    RSF_BOX2_OPEN = 3,
    RSF_LOCKER_OPEN = 4,
    RSF_SAVED = 5,
    RSF_START_DONE = 7,
    RSF_GONDOLA_ON = 8,
    RSF_DOOR_OPEN = 9,
    RSF_BGM_STOP = 10,               /* no music of a fight: the player has left the place */
};

/* What holds until the player leaves. */
enum R508_ROOM_FLAG {
    RMF_BUTTON_PRESSED = 0,
    RMF_OTHER_BUTTON = 5,            /* by chance: which button it is */
    RMF_CANCEL_START = 8,
};

#define GONDOLA_NUM 10

struct R508_WORK {
    int stop_count;                  /* 0x00 */
    cObjGondola* gondola[GONDOLA_NUM]; /* 0x04 */
    int ride_no;                     /* 0x2C: the one the player sits in */
    u8 field_0x30[8];                /* 0x30 */
};

static R508_WORK* pWork;

/* The wheels and ropes that turn with the gondolas. */
int gondra_parts[] = { 9, 24, 37, 40, 43, 44, 46, -1 };
int gondra_gparts[] = { 10, 41, 42, 45, -1 };

static void rideTask(int no);
static void getOff(int no);
static void startEvent();
static void actBtnFunc();
static void Evt_R608S00_Func(Event* evt, u32 arg);
static void Evt_R608S01_Func(Event* evt, u32 arg);
static void moveGondola();
static void keyTask();
static void keyTaskEnd(int end);
static void doorKeyTask();
static void askGondolaKey();
static void askDoorKey();
static void openBox(int obj);
static void setOpenedBox(int obj);
static void openLocker(int obj);
static void setOpenedLocker(int obj);
static void stopTask();
static void atWaitTask();
static void mesTask(int no);
static void musicTask();
static void setEnemy();
static void itemTask();

void R508Init()
{
    pWork = (R508_WORK*)mem_calloc(sizeof(R508_WORK), NULL, 0, true, 13, 16);
    Vec pos;
    Vec ang;
    pos.x = 0.0f;
    pos.y = -1000.0f;
    pos.z = 0.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    WireSetMot((WireIdEnum)2, 0, 0, 0, 0, 0, 0, DataAdr(pG->room_data, 54), DataAdr(pG->pl_data, 146));
    MOTION_INFO* sub_mot = (MOTION_INFO*)mem_calloc(sizeof(MOTION_INFO) * GONDOLA_NUM, NULL, 0, true, 13, 16);
    for (u32 i = 0; i < GONDOLA_NUM; i++) {
        pWork->gondola[i] = SetGondola(DataAdr(pG->room_data, 35), DataAdr(pG->room_data, 36), &pos, &ang);
        if (pWork->gondola[i]) {
            pWork->gondola[i]->setMoveMotion(DataAdr(pG->room_data, 38), i * 450);
            if (sub_mot) {
                pWork->gondola[i]->setSubMotion(sub_mot, DataAdr(pG->room_data, 50), DataAdr(pG->room_data, 51));
                sub_mot++;
            }
        }
    }
    SceExec(SCE_TASK_ANY, (void*)itemTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceAtSetActColor(20, SCEAT_ACT_COL_GREEN);
    SceAtSetEnable(25, false);
    SceAtDataSet_exec(24, SCE_LEVEL_ANY, 0, (void*)atWaitTask, NULL, 1);
    SceAtDataSet_exec(0, SCE_LEVEL_ANY, 0, (void*)mesTask, NULL, 1);
    SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)mesTask, (void*)1, 1);
    SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)mesTask, (void*)2, 1);
    SceAtSetEnable(7, true);
    SceAtSetEnable(8, true);
    SceAtDataSet_exec(7, SCE_LEVEL_ANY, 0, (void*)rideTask, NULL, 1);
    SceAtDataSet_exec(8, SCE_LEVEL_ANY, 0, (void*)rideTask, (void*)1, 1);
    if (RSF_CK(pG->room_no, RSF_GONDOLA_ON)) {
        moveGondola();
        SceAtSetEnable(15, false);
        SceAtSetEnable(16, false);
        EstSet(NULL, -1, NULL, NULL, 1, 3, 1, 2, NULL, NULL);
    } else {
        SceExec(SCE_TASK_ANY, (void*)stopTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SceAtDataSet_exec(15, SCE_LEVEL_ANY, 0, (void*)askGondolaKey, NULL, 1);
        SceAtDataSet_exec(16, SCE_LEVEL_ANY, 0, (void*)askGondolaKey, NULL, 1);
        SceExec(SCE_TASK_ANY, (void*)keyTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SceExec(SCE_TASK_ANY, (void*)doorKeyTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SeAtSetOnOff(0, 0);
        SeAtSetOnOff(1, 0);
        SeAtSetOnOff(2, 0);
        SeAtSetOnOff(3, 0);
        SeAtSetOnOff(4, 0);
    }
    SceAtSetEnable(22, false);
    if (RSF_CK(pG->room_no, RSF_DOOR_OPEN)) {
        SceAtSetEnable(1, true);
        if (ItemMgr.num(ITEM_LIFT_ACTIVATION_KEY) == 1) {
            SceExec(SCE_TASK_ANY, (void*)setEnemy, NULL, 0, SCE_PRIORITY_2, NULL);
        }
    } else {
        SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)askDoorKey, NULL, 1);
    }
    if (DebugTrg(1) == 1) {
        RSF_ON(pG->room_no, RSF_START_DONE);
    }
    EvtMgr.SetFunc("evt_r608s00_func", (u32)Evt_R608S00_Func);
    EvtMgr.SetFunc("evt_r608s01_func", (u32)Evt_R608S01_Func);
    SceExec(SCE_TASK_ANY, (void*)startEvent, NULL, 0, SCE_PRIORITY_2, NULL);
    SceSetItemEvent(10, 0x81, RSF_BOX0_OPEN, 13, (void*)openBox, (void*)setOpenedBox, (void*)0x35, false);
    SceSetItemEvent(11, 0x8E, RSF_BOX1_OPEN, 15, (void*)openBox, (void*)setOpenedBox, (void*)0x36, false);
    SceSetItemEvent(12, 0x8D, RSF_BOX2_OPEN, 14, (void*)openBox, (void*)setOpenedBox, (void*)0x38, false);
    cEmWindow* window;
    if (getRoomEtcWindow(12, &window, 1)) {
        window->SetBreakModel();
    }
    SceSetItemEvent(14, 0x87, RSF_LOCKER_OPEN, 16, (void*)openLocker, (void*)setOpenedLocker, (void*)0x5E, false);
}

void R508Main()
{
}

/* The player gets into a gondola at one of the two stations and rides to the other. */
static void rideTask(int no)
{
    u32 mot[2][3] = {
        { DataAdr(pG->room_data, 41), DataAdr(pG->room_data, 40), DataAdr(pG->room_data, 42) },
        { DataAdr(pG->room_data, 41), DataAdr(pG->room_data, 40), DataAdr(pG->room_data, 46) },
    };
    Vec start_pos[2] = { { 22720.64f, 10254.28f, -35939.13f }, { 22720.64f, -18215.59f, -150858.22f } };
    Vec pos;
    Vec ang;

    if (!RSF_CK(pG->room_no, RSF_GONDOLA_ON)) {
        SceMesSet(5, 0, 1, 100, mesBottom());
        SceExit();
    }
    if (no) {
        RSF_ON(pG->room_no, RSF_BGM_STOP);
    }
    SPF_ON(STOP_FLAG_00);
    SceSleep(1);
    SPF_OFF(STOP_FLAG_00);
    SceEventStart(false);
    SndStrReq(1, 0xE1, 0x80000003, 0, 0, 0.0f);
    pPL->setNoSuspend(true);
    setPosAng(pPL, start_pos[no], PI / 2.0f);
    pPL->cModel::motionSet(DataAdr(pG->room_data, 41), 3, 0, 0x201, 0);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    cObj* obj = SetObj00(DataAdr(pG->room_data, 35), DataAdr(pG->room_data, 36), &pos, &ang);
    obj->setNoSuspend(true);
    MotSetObj00(obj, mot[no][2], 1, 0);
    while (!(MotionGetState(pPL) & 4)) {
        SceSleep(1);
    }
    u32 i;
    for (i = 0; i < GONDOLA_NUM; i++) {
        if (pWork->gondola[i]) {
            u32 frame;
            if (no == 0) {
                frame = (i * 450 + 150) % 4500;
            } else {
                frame = (i * 450 + 400) % 4500;
            }
            if (i == 0) {
                pWork->gondola[0]->setMoveMotion(DataAdr(pG->room_data, 37), frame);
            } else {
                pWork->gondola[i]->setMoveMotion(DataAdr(pG->room_data, 38), frame);
            }
            pWork->gondola[i]->setNoSuspend(true);
        }
    }
    s8 cut;
    if (no == 0) {
        cut = 6;
        pWork->ride_no = 1;
        ang.x = 0.0f;
        ang.y = PI / 2.0f;
        ang.z = 0.0f;
        SeAtSetOnOff(4, 1);
    } else {
        cut = 5;
        pWork->ride_no = 4;
        ang.x = 0.0f;
        ang.y = -PI / 2.0f;
        ang.z = 0.0f;
    }
    pWork->gondola[pWork->ride_no]->setRidePL();
    pPL->setAng(ang);
    CamCtrl.CutCall(cut);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    FadeOut(0, 10);
    while (FadeCheck(0)) {
        SceSleep(1);
    }
    for (i = 0; i < GONDOLA_NUM; i++) {
        if (pWork->gondola[i]) {
            pWork->gondola[i]->setNoSuspend(false);
        }
    }
    CamCtrl.Comeback(0);
    obj->setNoSuspend(false);
    ObjMgr.destroy(obj);
    SeAtSetOnOff(4, 0);
    pPL->setNoSuspend(false);
    SceEventEnd(0);
    getOff(no == 0);
    SceExit();
}

static void getOff(int no)
{
    u32 mot[2][3] = {
        { DataAdr(pG->room_data, 45), DataAdr(pG->room_data, 44), DataAdr(pG->room_data, 42) },
        { DataAdr(pG->room_data, 45), DataAdr(pG->room_data, 44), DataAdr(pG->room_data, 46) },
    };
    Vec start_pos[2] = { { 24750.64f, 10254.28f, -35129.55f }, { 24892.95f, -18215.59f, -149970.9f } };
    Vec pos;
    Vec ang;

    SceAtSetEnable(9, false);
    SceEventStart(false);
    SndStrReq(1, 0xE2, 0x80000003, 0, 0, 0.0f);
    pPL->setNoSuspend(true);
    setPosAng(pPL, start_pos[no], -PI / 2.0f);
    pPL->cModel::motionSet(DataAdr(pG->room_data, 45), 3, 0, 0x201, 0);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    cObj* obj = SetObj00(DataAdr(pG->room_data, 35), DataAdr(pG->room_data, 36), &pos, &ang);
    obj->setNoSuspend(true);
    MotSetObj00(obj, mot[no][2], 1, 0);
    FadeIn(0, 10);
    while (!(MotionGetState(pPL) & 4)) {
        SceSleep(1);
    }
    obj->setNoSuspend(false);
    ObjMgr.destroy(obj);
    pPL->setNoSuspend(false);
    if (no == 0) {
        pPL->setAng(0.0f, -0.35f, 0.0f);
    }
    SceEventEnd(0);
    pWork->gondola[pWork->ride_no]->setGetOffPL();
    RSF_ON(pG->room_no, RSF_GONDOLA_USED);
    if (!RSF_CK(pG->room_no, RSF_SAVED)) {
        RSF_ON(pG->room_no, RSF_SAVED);
        GameSave.save(pSaveData, -1);
    }
    if (no) {
        RSF_OFF(pG->room_no, RSF_BGM_STOP);
        SceExec(SCE_TASK_ANY, (void*)musicTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
}

static void startEvent()
{
    if (RSF_CK(pG->room_no, RSF_START_DONE)) {
        if (RSF_CK(0x50B, RSF_R50B_ITEM_GOT)) {
            SndBgmTblSet(0x508, 2);
        } else {
            SndBgmTblSet(0x508, 1);
        }
        if (pG->room_no_old != 0x50A) {
            SceExec(SCE_TASK_ANY, (void*)musicTask, NULL, 0, SCE_PRIORITY_2, NULL);
        } else {
            RSF_ON(pG->room_no, RSF_BGM_STOP);
        }
        SceExit();
    }
    SceSleep(1);
    RSF_ON(pG->room_no, RSF_START_DONE);
    Vec pos = { 4100.0f, -16741.0f, -109100.0f };
    setPosAng(pPL, pos, 2.07f);
    if (Rnd() & 0x80) {
        RMF_ON(RMF_OTHER_BUTTON);
    } else {
        RMF_OFF(RMF_OTHER_BUTTON);
    }
    if (!SYS_CK(SYSTEM_FLAG_19)) {
        SceEventStart(false);
        SYS_ON(SYSTEM_FLAG_15);
        EvtMgr.DivEvent(true);
        EvtMgr.EvtReadExec("event/evd/r508s00.evd", 0, 0x20);
        if (RMF_CK(RMF_CANCEL_START)) {
            EvtMgr.EvtReadExec("event/evd/r508s00c.evd", 0, 0x20);
        }
        SYS_ON(SYSTEM_FLAG_15);
        if (RMF_CK(RMF_BUTTON_PRESSED)) {
            EvtMgr.EvtReadExec("event/evd/r508s01.evd", 0, 0x20);
        } else {
            SYS_OFF(SYSTEM_FLAG_19);
            EvtMgr.EvtReadExec("event/evd/r508s02.evd", 0, 2);
            for (;;) {
                SceSleep(1);
            }
        }
        EvtMgr.DivEvent(false);
        FadeOut(1, 0);
        FadeIn(1, 15);
        SceEventEnd(0);
    }
    SndBgmTblSet(0x508, 1);
    if (pG->room_no_old != 0x50A) {
        SceExec(SCE_TASK_ANY, (void*)musicTask, NULL, 0, SCE_PRIORITY_2, NULL);
    } else {
        RSF_ON(pG->room_no, RSF_BGM_STOP);
    }
    SceExit();
}

static void actBtnFunc()
{
    RMF_ON(RMF_BUTTON_PRESSED);
}

static void Evt_R608S00_Func(Event* evt, u32 arg)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        if (RMF_CK(RMF_CANCEL_START)) {
            EvtCancelCut(evt, 2);
            evt->CancelNoSet();
        }
        break;
    case EVT_FUNC_MOVE:
        switch (evt->cut) {
        case 0:
            break;
        case 3:
            evt->CancelNoSet();
        case 4:
            SPF_OFF(STOP_FLAG_17);
            if (!RMF_CK(RMF_BUTTON_PRESSED)) {
                evt->ActBtnInit();
                if (!RMF_CK(RMF_OTHER_BUTTON)) {
                    ActBtn.set(ACTION_TYPE_DODGE, SCE_PRIORITY_5, (void*)actBtnFunc, NULL, 0x42, ActionButton::BTN_A_B, ACTION_FUNC_TYPE_CALL, NULL);
                } else {
                    ActBtn.set(ACTION_TYPE_DODGE, SCE_PRIORITY_5, (void*)actBtnFunc, NULL, 0x42, ActionButton::BTN_L_R, ACTION_FUNC_TYPE_CALL, NULL);
                }
            } else {
                evt->CancelSet();
            }
            break;
        }
        break;
    case EVT_FUNC_END:
        break;
    case EVT_FUNC_CANCEL:
        if (!evt->FlgCkStatus(Event::EVT_STATUS_17)) {
            RMF_ON(RMF_CANCEL_START);
        }
        break;
    }
}

static void Evt_R608S01_Func(Event* evt, u32 arg)
{
}

static void moveGondola()
{
    int i;

    RSF_ON(pG->room_no, RSF_GONDOLA_ON);
    for (int i = 0; i < GONDOLA_NUM; i++) {
        pWork->gondola[i]->be_flag |= BE_MOVE;
    }
    for (i = 0; gondra_parts[i] != -1; i++) {
        SmdGetObjPtr(gondra_parts[i])->be_flag |= BE_MOVE;
    }
    for (i = 0; gondra_gparts[i] != -1; i++) {
        for (cObj* obj = SmdGetGroupObjPtr(gondra_gparts[i]); obj; obj = SmdGetGroupNext(obj)) {
            obj->be_flag |= BE_MOVE;
        }
    }
    SmdGetObjPtr(9)->model_info->blend_flag = 1;
}

/* Waits for the key of the gondolas; then they start. */
static void keyTask()
{
    while (ItemMgr.check(ITEM_LIFT_ACTIVATION_KEY) != 1) {
        SceSleep(1);
    }
    SceAtSetEnable(15, false);
    SceAtSetEnable(16, false);
    SceAtSetEnable(7, true);
    SceAtSetEnable(8, true);
    SceAtDataSet_exec(7, SCE_LEVEL_ANY, 0, (void*)rideTask, NULL, 1);
    SceAtDataSet_exec(8, SCE_LEVEL_ANY, 0, (void*)rideTask, (void*)1, 1);
    SceSetEventCancel(true, (void*)keyTaskEnd, NULL, -1, true);
    SceEventStart(true);
    SCF_ON(SCENARIO_FLAG_C0);
    for (int i = 0; i < GONDOLA_NUM; i++) {
        pWork->gondola[i]->setNoSuspend(true);
    }
    CamCtrl.CutCall(19);
    SceSleep(20);
    EstSet(NULL, -1, NULL, NULL, 1, 3, 1, 2, NULL, NULL);
    SceSleep(1);
    RoomSeCall(16, NULL, 0, 0, NULL);
    SceMesSet(4, 0x20, 1, 100, mesBottom());
    SceMesWait();
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.CutCall(20);
    SceSleep(30);
    moveGondola();
    SeAtSetOnOff(0, 1);
    SeAtSetOnOff(1, 1);
    SeAtSetOnOff(2, 1);
    SeAtSetOnOff(3, 1);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    keyTaskEnd(true);
    SceExit();
}

static void keyTaskEnd(int end)
{
    if (!end) {
        EstSet(NULL, -1, NULL, NULL, 1, 3, 1, 2, NULL, NULL);
        moveGondola();
        SeAtSetOnOff(0, 1);
        SeAtSetOnOff(1, 1);
        SeAtSetOnOff(2, 1);
        SeAtSetOnOff(3, 1);
    }
    CamCtrl.Comeback(0);
    for (int i = 0; i < GONDOLA_NUM; i++) {
        pWork->gondola[i]->setNoSuspend(false);
    }
    SceEventEnd(0);
    SceExit();
}

static void doorKeyTask()
{
    while (ItemMgr.check(ITEM_IRON_KEY) != 1) {
        SceSleep(1);
    }
    Flg_on(pG->door_flag, 131);
    RSF_ON(pG->room_no, RSF_DOOR_OPEN);
    SceAtDataReset(1);
    RoomSeCall(1, NULL, 0, 0, NULL);
    SceMesSet(3, 0, 1, 100, mesBottom());
    SceExit();
}

static void askGondolaKey()
{
    SceMesSet(1, 0, 1, 100, mesBottom());
    if (ItemMgr.num(ITEM_LIFT_ACTIVATION_KEY) == 1) {
        FadeOut(1, 0);
        SubScreenOpen(SS_OPEN_ITEM, SS_ATTR_EVENT);
    }
    SceExit();
}

static void askDoorKey()
{
    RoomSeCall(0, NULL, 0, 0, NULL);
    SceMesSet(2, 0, 1, 100, mesBottom());
    if (ItemMgr.num(ITEM_IRON_KEY) == 1) {
        FadeOut(1, 0);
        SubScreenOpen(SS_OPEN_ITEM, SS_ATTR_EVENT);
    }
    SceExit();
}

static void openBox(int obj)
{
    OpenBoxMain(OPEN_BOX_DOORS, false, 28, -1, obj, -1);
}

static void setOpenedBox(int obj)
{
    OpenBoxMain(OPEN_BOX_DOORS, true, 28, -1, obj, -1);
    SceExit();
}

static void openLocker(int obj)
{
    OpenBoxMain(OPEN_BOX_LID_X_PLUS, false, 91, obj, -1, -1);
}

static void setOpenedLocker(int obj)
{
    OpenBoxMain(OPEN_BOX_LID_X_PLUS, true, 91, obj, -1, -1);
    SceExit();
}

/* The gondolas stand still until the key is used; they need some time to get to their places. */
static void stopTask()
{
    for (;;) {
        if (pWork->stop_count == 60) {
            for (int i = 0; i < GONDOLA_NUM; i++) {
                pWork->gondola[i]->be_flag &= ~BE_MOVE;
            }
            for (int i = 0; gondra_parts[i] != -1; i++) {
                SmdGetObjPtr(gondra_parts[i])->be_flag &= ~BE_MOVE;
            }
            for (int i = 0; gondra_gparts[i] != -1; i++) {
                for (cObj* obj = SmdGetGroupObjPtr(gondra_gparts[i]); obj; obj = SmdGetGroupNext(obj)) {
                    obj->be_flag &= ~BE_MOVE;
                }
            }
            SmdGetObjPtr(9)->model_info->blend_flag = 0;
            break;
        }
        pWork->stop_count++;
        SceSleep(1);
    }
    SceExit();
}

static void atWaitTask()
{
    for (int i = 0; i < 86; i++) {
        SceSleep(1);
    }
    SceAtSetEnable(25, true);
    SceExit();
}

static void mesTask(int no)
{
    if (no == 1) {
        RoomSeCall(7, NULL, 0, 0, NULL);
        SceMesSet(8, 0, 1, 100, mesBottom());
    } else if (no == 0) {
        RoomSeCall(17, NULL, 0, 0, NULL);
        SceMesSet(0, 0, 1, 100, mesBottom());
    } else if (no == 2) {
        RoomSeCall(17, NULL, 0, 0, NULL);
        SceMesSet(7, 0, 1, 100, mesBottom());
    }
    SceExit();
}

/* Music as long as there are enemies, until the player leaves. */
static void musicTask()
{
    for (;;) {
        while (!SceCkFindPL(NULL)) {
            if (RSF_CK(pG->room_no, RSF_BGM_STOP)) {
                SceExit();
            }
            SceSleep(1);
        }
        SndRoomStrStart(1, 3, true);
        while (SceCountEmAliveGanado() && !RSF_CK(pG->room_no, RSF_BGM_STOP)) {
            SceSleep(1);
        }
        SndRoomStrStop(3);
        for (int i = 0; i < 90; i++) {
            if (RSF_CK(pG->room_no, RSF_BGM_STOP)) {
                SceExit();
            }
            SceSleep(1);
        }
    }
}

/* New enemies on the way back; four of the old ones may stay. */
static void setEnemy()
{
    cEmWrap em;
    cEmWrap old[7];
    int num = 0;
    u32 list_no[7] = { 2, 0, 1, 29, 32, 33, 51 };
    u32 i;

    for (i = 0; i < 7; i++) {
        old[i].setEm(list_no[i], -1, true, true, true);
        if (old[i].isActive()) {
            num++;
        }
    }
    num -= 4;
    for (i = 0; i < 7 && num > 0; i++) {
        if (old[i].isActive()) {
            old[i].destroy();
            num--;
        }
    }
    em.setEm(53, -1, false, true, true);
    em.setEm(59, -1, false, true, true);
    em.setEm(39, -1, false, true, true);
    em.setEm(38, -1, false, true, true);
    em.setEm(37, -1, false, true, true);
    SceExit();
}

static void itemTask()
{
    int state = 0;

    for (;;) {
        if (state == 0) {
            if (Flg_ck(pG->item_flag, 122)) {
                SCF_ON(SCENARIO_FLAG_BF);
                state = 1;
            }
        } else {
            SceExit();
        }
        SceSleep(1);
    }
}
