/* Room 30c: the prison of Ashley */
#include "noname.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "cam_ctrl.h"
#include "em_door.h"
#include "em_set.h"
#include "em_wrap.h"
#include "event.h"
#include "global.h"
#include "item.h"
#include "light.h"
#include "main_mem.h"
#include "motion.h"
#include "obj.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2scheduler.h"
#include "ps2snd.h"
#include "read.h"
#include "rnd.h"
#include "room_sub.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"

/* What the game remembers of this room. */
enum R30C_SAVE_FLAG {
    RSF_ASHLEY_MET = 0,
    RSF_ASHLEY_SHOWN = 1,            /* the camera has shown her through the window */
    RSF_SHELF_OPEN = 2,
    RSF_ITEM_FALLEN = 3,
    RSF_ASHLEY_WAITS = 4,            /* she has heard Leon and hammers no more */
};

/* What holds until the player leaves. */
enum R30C_ROOM_FLAG {
    RMF_CANCEL_ITEM = 0,
};

struct R30C_WORK {
    cEmDoor* door;                   /* 0x00 */
    cEmWrap em[2];                   /* 0x04: the guards */
    cPlayer* ashley;                 /* 0x1C: as long as she is a prisoner */
    u32 voice_id;                    /* 0x20 */
    u32 foot_id;                     /* 0x24 */
    u32 str_id;                      /* 0x28 */
    SCE_TASK* ashley_task;           /* 0x2C */
};

static R30C_WORK* pWork;

static void keyTask();
static void lookLock();
static void meetEvent();
void Evt_R30CS00_Func(Event* evt, u32 arg);
static void showAshley();
static void endShowAshley();
static void ashleyTask();
static void itemEvent();
static void endItemEvent(cObj* obj);
static void setItemModel(u32 no, cModel* model);
static void openShelf();
static void setShelfOpen();
static void startBgm();
static void bgmTask();

void R30cInit()
{
    pWork = (R30C_WORK*)mem_calloc(sizeof(R30C_WORK), NULL, 0, true, 13, 16);
    if (getRoomEtcDoor(1, &pWork->door, 1)) {
        pWork->door->setKey((KEY_FLAG)0x13);
    }
    if (!Flg_ck(pG->door_flag, 19)) {
        SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)lookLock, NULL, 1);
        SceExec(SCE_TASK_ANY, (void*)keyTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    EvtMgr.SetFunc("evt_r30cs00_func", (u32)Evt_R30CS00_Func);
    EmReadSearch(GetEmIdFromList(0x53), NULL, 0);
    if (!RSF_CK(pG->room_no, RSF_ASHLEY_MET)) {
        SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)meetEvent, NULL, 1);
        SubCharInit(1, pPL->pos, pPL->ang.y);
        SubCharCtrl(SCC_MODE_EVENT, 0);
        if (ItemMgr.num(ITEM_STORAGE_ROOM_CARD_KEY) || Flg_ck(pG->door_flag, 19)) {
            Vec pos = { 3725.0f, 0.0f, -2625.0f };
            setPosAng(pSUB, pos, 0.0f);
            pSUB->atari_info.offSca();
            pSUB->cModel::motionSet(DataAdr(pG->room_data, 31), 0, 0, 9, 0);
            pSUB->dmg_info.time = 0x80;
        } else {
            Vec pos = { 5250.0f, 0.0f, -7150.0f };
            setPosAng(pSUB, pos, -1.6f);
            pSUB->atari_info.offSca();
            pSUB->atari_info.offOba();
            pSUB->cModel::motionSet(DataAdr(pG->room_data, 35), 0, 0, 0, 0);
            pWork->ashley_task = SceExec(SCE_TASK_ANY, (void*)ashleyTask, NULL, 0, SCE_PRIORITY_2, NULL);
            if (!RSF_CK(pG->room_no, RSF_ASHLEY_SHOWN)) {
                SceAtDataSet_exec(5, SCE_LEVEL_ANY, 0, (void*)showAshley, NULL, 1);
            }
        }
        pWork->ashley = pSUB;
        pSUB2 = pSUB;
        pSUB = NULL;
        pWork->em[0].setEm(0x40, 6, false, true, false);
        pWork->em[1].setEm(0x50, 6, false, true, false);
    } else {
        if (!RSF_CK(pG->room_no, RSF_ITEM_FALLEN)) {
            SceAtDataSet_exec(6, SCE_LEVEL_ANY, 0, (void*)itemEvent, NULL, 1);
            pWork->str_id = SndStrReq(1, 0xEF, 0x80000001, 0, 0, 0.0f);
        }
        SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    SceSetItemEvent(7, 0x80, RSF_SHELF_OPEN, 3, (void*)openShelf, (void*)setShelfOpen, (void*)15, false);
    if (!RSF_CK(pG->room_no, RSF_ITEM_FALLEN)) {
        SceAtSetEnable(0x82, false);
    } else {
        Vec zero = { 0.0f, 0.0f, 0.0f };
        cObj* obj = SetObjSmd(DataAdr(pG->room_data, 32), DataAdr(pG->room_data, 33), zero, zero, 4, true);
        u32 mot = DataAdr(pG->room_data, 34);
        obj->motionSet(mot, 0, FcvGetMaxFrame((void*)mot), 1, 0);
        setItemModel(ITEM_STONE_OF_SACRIFICE, obj);
    }
}

void R30cMain()
{
}

/* Waits until the player uses the key at the door. */
static void keyTask()
{
    while (ItemMgr.check(ITEM_STORAGE_ROOM_CARD_KEY) != 1) {
        SceSleep(1);
    }
    Flg_on(pG->door_flag, 19);
    SceAtSetEnable(3, false);
    SceUpCut(1, -1, 1, UP_CUT_ATTR_NONE);
    SceExit();
}

static void lookLock()
{
    if (ItemMgr.num(ITEM_STORAGE_ROOM_CARD_KEY) == 0) {
        SceUpCut(0, -1, 0, UP_CUT_ATTR_CAMERA_STAYS);
        CamCtrl.Comeback(0);
    } else {
        SceUpCut(3, -1, 0, UP_CUT_ATTR_CAMERA_STAYS);
        SubScreenOpen(SS_OPEN_ITEM, SS_ATTR_EVENT);
    }
    SceExit();
}

/* Leon finds Ashley: from then on she goes with him. */
static void meetEvent()
{
    if (RSF_CK(pG->room_no, RSF_ASHLEY_MET)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_ASHLEY_MET);
    SceAtSetEnable(2, false);
    SndRoomStrStop(1);
    EvtMgr.EvtReadExec("event/evd/r30cs00.evd", 0, 0x200);
    EvtMgr.EvtPosSet(8137.39f, -0.0017f, -2169.75f, -3.10954f);
    pPL->setAng(0.0f, PI / 2, 0.0f);
    STA_ON(STATUS_FLAG_65);
    pSUB = pWork->ashley;
    pSUB->atari_info.onSca();
    MotionClear(pSUB, 1);
    pSUB->be_flag |= BE_CLOTH_RESET;
    pSUB->dmg_info.time = 0;
    SubCharCtrl(SCC_MODE_WARP, 0);
    SndBgmTblSet(0x30C, 1);
    SCF_ON(SCENARIO_FLAG_4E);
    SceSetChapterEnd(CHAPTER_5_1, -1);
    if (pWork->em[0].isActive()) {
        pWork->em[0].destroy();
        setEm(0x56, 6, true, true, true);
    }
    if (pWork->em[1].isActive()) {
        pWork->em[1].destroy();
        setEm(0x57, 6, true, true, true);
    }
    SceAtDataSet_exec(6, SCE_LEVEL_ANY, 0, (void*)itemEvent, NULL, 1);
    pWork->str_id = SndStrReq(1, 0xEF, 0x80000001, 0, 0, 0.0f);
    SceExit();
}

void Evt_R30CS00_Func(Event* evt, u32 arg)
{
}

/* The camera shows Ashley through the window. */
static void showAshley()
{
    RSF_ON(pG->room_no, RSF_ASHLEY_SHOWN);
    SceEventStart(true);
    pWork->ashley->setNoSuspend(1);
    pWork->em[0].setNoSuspend(true);
    pWork->em[1].setNoSuspend(true);
    pWork->ashley_task->task->attr |= 2;
    SceSetEventCancel(true, (void*)endShowAshley, NULL, -1, true);
    CamCtrl.CutCall(1);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.CutCall(2);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    endShowAshley();
}

static void endShowAshley()
{
    CamCtrl.Comeback(0);
    pWork->ashley->setNoSuspend(0);
    pWork->em[0].setNoSuspend(false);
    pWork->em[1].setNoSuspend(false);
    SceEventEnd(0);
    pWork->ashley_task->task->attr &= ~2;
    SCF_ON(SCENARIO_FLAG_4C);
    SceExit();
}

/* Ashley hammers at the door of her prison until Leon is near, then she waits. */
static void ashleyTask()
{
    Vec pos = { 5250.0f, 0.0f, -7150.0f };
    Vec ang = { 0.0f, -1.57f, 0.0f };
    int time = 0;
    u32 step = 0;

    if (pWork->ashley) {
        do {
            pSUB = pWork->ashley;
            SubCharCtrl(SCC_MODE_EVENT, 0);
            pSUB = NULL;
            pWork->ashley->setPos(pos);
            pWork->ashley->ang = ang;
            if (pG->sub_costume == 2) {
                pWork->ashley->dmg_info.time = 2;
            }
            if (MotionGetState(pWork->ashley) & 4) {
                pWork->ashley->cModel::motionSet(DataAdr(pG->room_data, 35), 10, 0, 0, 0);
            }
            switch ((u32)pWork->ashley->motion.seq_frame) {
            case 0x46:
                pWork->voice_id = RoomSeCall(2, &pWork->ashley->getPartsPtr(4)->world, 0, 0, NULL);
                break;
            case 0x09:
            case 0x12:
            case 0x1E:
            case 0x2B:
            case 0x3A:
            case 0x44:
            case 0x4F:
            case 0x5A:
            case 0x64:
            case 0x77:
            case 0x85:
            case 0x92:
                pWork->foot_id = RoomSeCall(5, &pWork->ashley->getPartsPtr(10)->world, 0, 0, NULL);
                break;
            }
            if (SceAtHitCheck(9)) {
                RSF_ON(pG->room_no, RSF_ASHLEY_WAITS);
                pWork->ashley->cModel::motionSet(DataAdr(pG->room_data, 36), 3, 0, 0, 0);
                while (!(MotionGetState(pWork->ashley) & 4)) {
                    SceSleep(1);
                }
                pWork->ashley->cModel::motionSet(DataAdr(pG->room_data, 37), 3, 0, 4, 0);
                break;
            }
            SceSleep(1);
        } while (1);
        for (;;) {
            pSUB = pWork->ashley;
            SubCharCtrl(SCC_MODE_EVENT, 0);
            pSUB = NULL;
            pWork->ashley->setPos(pos);
            pWork->ashley->setAng(ang);
            if (pG->sub_costume == 2) {
                pWork->ashley->dmg_info.time = 2;
            }
            switch (step) {
            case 0:
                time = (u8)(Rnd() % 10) * 30 + 150;
                step++;
            case 1:
                if (time) {
                    time--;
                } else {
                    if (pG->sub_costume == 2) {
                        pWork->ashley->cModel::motionSet(DataAdr(pG->room_data, 40), 3, 0, 0, 0);
                    } else {
                        pWork->ashley->cModel::motionSet(DataAdr(pG->room_data, 38), 3, 0, 0, 0);
                    }
                    step++;
                }
                break;
            case 2:
                if (MotionGetState(pWork->ashley) & 4) {
                    pWork->ashley->cModel::motionSet(DataAdr(pG->room_data, 37), 3, 0, 4, 0);
                    step = 0;
                }
                break;
            }
            SceSleep(1);
        }
    }
    SceExit();
}

/* Something falls down: an item that was not there before. */
static void itemEvent()
{
    Vec zero = { 0.0f, 0.0f, 0.0f };

    RSF_ON(pG->room_no, RSF_ITEM_FALLEN);
    SceEventStart(true);
    CamCtrl.clearAttachCamera();
    cObj* obj = SetObjSmd(DataAdr(pG->room_data, 32), DataAdr(pG->room_data, 33), zero, zero, 4, true);
    obj->setNoSuspend(1);
    obj->motion.attach_camera = (ATTACH_CAMERA*)mem_alloc(0xD0, NULL, 0, true, 13, 16);
    obj->motionSet(DataAdr(pG->room_data, 34), 0, 0, 0x201, 0);
    SndStrReq(pWork->str_id, 2, 0, 0);
    RMF_OFF(RMF_CANCEL_ITEM);
    SceSetEventCancel(true, (void*)endItemEvent, obj, RMF_CANCEL_ITEM, true);
    while (!(MotionGetState(obj) & 4)) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    endItemEvent(obj);
}

static void endItemEvent(cObj* obj)
{
    if (RMF_CK(RMF_CANCEL_ITEM)) {
        u32 mot = DataAdr(pG->room_data, 34);
        obj->motionSet(mot, 0, FcvGetMaxFrame((void*)mot), 1, 0);
    }
    CamCtrl.deleteAttachCamera(obj->motion.attach_camera, obj);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceAtSetEnable(0x82, true);
    setItemModel(ITEM_STONE_OF_SACRIFICE, obj);
    setEm(0x53, 6, true, true, true);
    setEm(0x54, 6, true, true, true);
    setEm(0x62, 6, true, true, true);
    setEm(0x67, 6, true, true, true);
    setEm(0x68, 6, true, true, true);
    SceAtDataSet_exec(8, SCE_LEVEL_ANY, 0, (void*)startBgm, NULL, 1);
    SceExit();
}

/* The item at this place is this model of the room. */
static void setItemModel(u32 no, cModel* model)
{
    SCE_AT_DATA* at = SceAtPtr(no);

    if (at && model) {
        at->item.model = model;
        model->light_info.flag |= 0x20;
        model->light_info.flag &= ~0x10;
    }
}

static void openShelf()
{
    OpenBoxMain(OPEN_BOX_DOORS, false, 6, 15, 16, -1);
}

static void setShelfOpen()
{
    OpenBoxMain(OPEN_BOX_DOORS, true, 6, 15, 16, -1);
    SceExit();
}

static void startBgm()
{
    SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

static void bgmTask()
{
    SceSleep(1);
    if (SceCountEmAlive(0x1F, -1)) {
        SndRoomStrStart(1, 0, true);
        while (SceCountEmAlive(0x1F, -1) || SceCountEmAlive(0x25, -1)) {
            SceSleep(1);
        }
        SndRoomStrStop(3);
    }
    SceExit();
}
