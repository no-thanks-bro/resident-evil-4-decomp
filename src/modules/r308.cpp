/* Room 308: the machine with the switch; the enemy who comes when the player takes the item */
#include "new.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "cam_ctrl.h"
#include "em_barred.h"
#include "em_set.h"
#include "em_wrap.h"
#include "est.h"
#include "global.h"
#include "item.h"
#include "light.h"
#include "main_mem.h"
#include "mes.h"
#include "obj.h"
#include "player.h"
#include "ps2snd.h"
#include "read.h"
#include "room_sub.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_obj.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"

/* What the game remembers of this room. */
enum R308_SAVE_FLAG {
    RSF_SWITCH_ON = 0,
    RSF_BOX_OPEN = 1,
    RSF_EM_CAME = 2,
    RSF_LOCK_OPEN = 3,
};

struct R308_WORK {
    cEmWrap em;                      /* 0x00 */
    int time;                        /* 0x0C: how long the enemy has been there */
    u32 se_id;                       /* 0x10: the sound of the running machine */
};

static R308_WORK* pWork;

static void setOpenedBox(int no);
static void openBox(int no);
static void lookLock();
static void lockTask();
static void waitItem();
static void emTask();
static void endEm();
static void openDoor();
static void timeTask();
static void talkTask();
static void endTalk();
static void switchTask();
static void endSwitch();
static void lookDoor();
static void bgmTask();

void R308Init()
{
    cEmBarred* barred;

    pWork = (R308_WORK*)mem_calloc(sizeof(R308_WORK), NULL, 0, true, 13, 16);
    SceSetItemEvent(3, 0x80, RSF_BOX_OPEN, 3, (void*)openBox, (void*)setOpenedBox, (void*)0x80, true);
    pWork->se_id = 0xFFFFFFFF;
    if (!RSF_CK(pG->room_no, RSF_SWITCH_ON)) {
        SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)switchTask, NULL, 1);
        SceAtSetEnable(3, false);
        SceAtSetEnable(2, true);
        EstSet(NULL, -1, NULL, NULL, 1, 0, 0x2001, 2, NULL, NULL);
    } else {
        SceAtSetEnable(3, true);
        SceAtSetEnable(2, false);
        EstSet(NULL, -1, NULL, NULL, 1, 1, 0x2001, 3, NULL, NULL);
    }
    EmReadSearch(GetEmIdFromList(0x58), NULL, 0);
    if (!RSF_CK(pG->room_no, RSF_EM_CAME)) {
        SceExec(SCE_TASK_ANY, (void*)waitItem, NULL, 0, SCE_PRIORITY_2, NULL);
    } else {
        openDoor();
        pWork->em.setEm(0x58, -1, false, true, true);
        pWork->em.setFlag(1);
    }
    if (!RSF_CK(pG->room_no, RSF_LOCK_OPEN)) {
        SceAtDataSet_exec(4, SCE_LEVEL_ANY, 0, (void*)lookLock, NULL, 1);
        SceExec(SCE_TASK_ANY, (void*)lockTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SceAtSetEnable(0x83, false);
    }
    if (getRoomEtcBarred(0, &barred, 1)) {
        barred->setNoClose();
    }
    SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    if (!RSF_CK(pG->room_no, RSF_SWITCH_ON)) {
        pWork->se_id = SndCall(6, 2, NULL, 0, 0, NULL);
    }
}

void R308Main()
{
}

/* A box with a lock: before it opens, the lock (obj_no2) turns by itself, with its own sound. */
static void openLockBox(OpenBoxType type, bool opened, short se_no, int obj_no, int obj_no2, int item_at, short lock_se)
{
    cModel* obj = NULL;
    cModel* obj2 = NULL;

    if (obj_no != -1) {
        obj = SmdGetObjPtr(obj_no);
    }
    if (obj_no2 != -1) {
        obj2 = SmdGetObjPtr(obj_no2);
    }
    if (obj) {
        obj->be_flag |= BE_MOVE;
    }
    if (obj2) {
        obj2->be_flag |= BE_MOVE;
    }
    switch (type) {
    case 19:
    case 20:
        if (obj && obj2) {
            Vec d;
            Vec ang = { 0.0f, 0.0f, 0.0f };
            PSVECSubtract(&obj2->pos, &obj->pos, &d);
            obj2->setParent(obj, d, ang);
        }
        break;
    }
    if (!opened) {
        if (lock_se != -1) {
            SndCall(6, lock_se, NULL, 0, 0, NULL);
        }
        switch (type) {
        case 19:
        case 20:
            if (obj && obj2) {
                cSceObj lock;
                Vec ang = { 0.0f, 0.0f, -PI };
                lock.initMove1_ang(obj2, 40, ang, 20.0f, 20.0f, SCE_OBJ_PARTS_ANG);
                while (lock.move() == 1) {
                    SceSleep(1);
                }
                SceSleep(15);
            }
            break;
        }
        OpenBoxMain(type, opened, se_no, obj_no, obj_no2, item_at);
    } else {
        OpenBoxMain(type, opened, se_no, obj_no, obj_no2, item_at);
    }
}

static void setOpenedBox(int no)
{
    if (no == 0x80) {
        openLockBox(OPEN_BOX_DOOR_Y_MINUS_2, true, 10, 21, 20, -1, 9);
    }
    SceExit();
}

static void openBox(int no)
{
    if (no == 0x80) {
        openLockBox(OPEN_BOX_DOOR_Y_MINUS_2, false, 10, 21, 20, -1, 9);
    }
}

static void lookLock()
{
    if (RSF_CK(pG->room_no, RSF_LOCK_OPEN)) {
        SceExit();
    }
    SceUpCut(8, 8, -1, UP_CUT_ATTR_CAMERA_STAYS);
    if (ItemMgr.num(ITEM_FREEZER_CARD_KEY) == 0) {
        CamCtrl.Comeback(0);
        SceExit();
    } else {
        SubScreenOpen(SS_OPEN_ITEM, SS_ATTR_EVENT);
    }
    CamCtrl.Comeback(0);
    SceExit();
}

/* Waits until the player uses the key. */
static void lockTask()
{
    if (RSF_CK(pG->room_no, RSF_LOCK_OPEN)) {
        SceExit();
    }
    while (ItemMgr.check(ITEM_FREEZER_CARD_KEY) != 1) {
        SceSleep(1);
    }
    SceUpCut(9, 8, 11, UP_CUT_ATTR_CAMERA_STAYS);
    ItemMgr.dump(ITEM_FREEZER_CARD_KEY);
    RSF_ON(pG->room_no, RSF_LOCK_OPEN);
    SceAtSetEnable(4, false);
    SceAtSetEnable(5, false);
    SceAtSetEnable(0x83, true);
    SceAtExecute(0x83);
    CamCtrl.Comeback(0);
    SceExit();
}

/* As soon as the player has the item the enemy comes. */
static void waitItem()
{
    if (RSF_CK(pG->room_no, RSF_EM_CAME)) {
        SceExit();
    }
    while (ItemMgr.num(ITEM_PARTS_INFRARED_SCOPE) == 0) {
        SceSleep(1);
    }
    SceExec(SCE_TASK_ANY, (void*)emTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

static void emTask()
{
    if (RSF_CK(pG->room_no, RSF_EM_CAME)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_EM_CAME);
    SndRoomStrStart(1, 0, true);
    SceEventStart(false);
    STA_ON(STATUS_FLAG_46);
    pWork->time = 0;
    SceAtDataSet_exec(0, SCE_LEVEL_ANY, 0, (void*)lookDoor, NULL, 1);
    SceMesCamSndSet(5, 4, 6, UP_CUT_ATTR_NONE);
    SceSetEventCancel(true, (void*)endEm, NULL, -1, true);
    CamCtrl.CutCall(5);
    pWork->em.setEm(0x58, -1, false, true, true);
    pWork->em.setNoSuspend(true);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    openDoor();
    pWork->em.setFlag(1);
    CamCtrl.CutCall(7);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    STA_OFF(STATUS_FLAG_46);
    endEm();
}

static void endEm()
{
    pWork->em.setEm(0x58, -1, false, true, true);
    pWork->em.setFlag(1);
    pWork->em.setNoSuspend(false);

    EM_LIST* list = &pG->em_list[0x58];
    list->set_no = 0;
    SceExec(SCE_TASK_ANY, (void*)timeTask, NULL, 1, SCE_PRIORITY_2, NULL);
    openDoor();
    SceEventEnd(0);
    STA_OFF(STATUS_FLAG_46);
    SceExit();
}

static void openDoor()
{
    cObj* obj;

    obj = SmdGetObjPtr(10);
    if (obj) {
        obj->setAng(obj->ang.x, obj->ang.y, PI / 4);
    }
    obj = SmdGetObjPtr(11);
    if (obj) {
        obj->setAng(obj->ang.x, obj->ang.y, -PI / 4);
    }
}

/* A minute after the enemy came, or when he is dead, somebody speaks. */
static void timeTask()
{
    SceSleep(1);
    while (pWork->time < 1800 && pWork->em.getHp() > 0) {
        pWork->time++;
        SceSleep(1);
    }
    if (pWork->em.getHp() <= 0) {
        for (int i = 0; i < 270; i++) {
            SceSleep(1);
        }
    }
    SceExec(SCE_TASK_ANY, (void*)talkTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

static void talkTask()
{
    cPlayer* pl = pPL;

    while (pl->checkEvent() != 1) {
        SceSleep(1);
    }
    SceEventStart(true);
    if (pWork->time >= 1800) {
        SceMesCamSndSet(7, 4, 7, UP_CUT_ATTR_NONE);
    } else {
        SceMesCamSndSet(6, 4, 7, UP_CUT_ATTR_NONE);
    }
    endTalk();
}

static void endTalk()
{
    SceAtDataReset(0);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static inline void deleteEffect(u8 kind)
{
    EffectEspDelete(0x2001, kind, NULL, NULL);
    EffectEspgenDelete(0x2001, kind, NULL);
    EffectEfmDelete(0x2001, kind, NULL);
}

/* The switch of the machine */
static void switchTask()
{
    SceEventStart(true);
    deleteEffect(2);
    deleteEffect(3);
    deleteEffect(5);
    EstSet(NULL, -1, NULL, NULL, 1, 2, 0x2001, 4, NULL, NULL);
    CamCtrl.CutCall(2);
    SceMesSet(0, 0x20, 1, 100, mesBottom());
    if (SceMesGetSelection() != 1) {
        deleteEffect(3);
        deleteEffect(4);
        deleteEffect(5);
        EstSet(NULL, -1, NULL, NULL, 1, 0, 0x2001, 2, NULL, NULL);
        CamCtrl.Comeback(0);
        SceEventEnd(0);
        SceExit();
    } else {
        if (RSF_CK(pG->room_no, RSF_SWITCH_ON)) {
            SceExit();
        }
        RSF_ON(pG->room_no, RSF_SWITCH_ON);
        SceAtSetEnable(1, false);
        SceSetEventCancel(true, (void*)endSwitch, NULL, -1, true);

        cModel* item = SceAtItemModelPtr(0x80);
        if (item) {
            item->setNoSuspend(1);
        }
        cObj* obj = SmdGetObjPtr(22);
        if (obj) {
            SndCall(6, 0, &obj->pos, 0, 0, NULL);
        }
        if (pWork->se_id != 0xFFFFFFFF) {
            SndStop(pWork->se_id, 1);
            pWork->se_id = 0xFFFFFFFF;
        }
        SndCall(6, 4, NULL, 0, 0, NULL);
        SndCall(6, 5, NULL, 0, 0, NULL);
        CamCtrl.CutCall(6);
        deleteEffect(2);
        deleteEffect(3);
        deleteEffect(4);
        EstSet(NULL, -1, NULL, NULL, 1, 3, 0x2001, 5, NULL, NULL);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        SceSetEventCancel(false, NULL, NULL, -1, true);
        endSwitch();
    }
}

static void endSwitch()
{
    SceAtSetEnable(3, true);
    SceAtSetEnable(2, false);
    deleteEffect(2);
    deleteEffect(4);
    deleteEffect(5);
    EstSet(NULL, -1, NULL, NULL, 1, 1, 0x2001, 3, NULL, NULL);
    if (pWork->se_id != 0xFFFFFFFF) {
        SndStop(pWork->se_id, 0);
        pWork->se_id = 0xFFFFFFFF;
    }

    cModel* item = SceAtItemModelPtr(0x80);
    if (item) {
        item->setNoSuspend(0);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static void lookDoor()
{
    SceUpCut(4, 4, 8, UP_CUT_ATTR_NONE);
    SceExit();
}

/* Music while an enemy sees the player */
static void bgmTask()
{
    int play = 0;

    for (;;) {
        if (SceCkFindPL(NULL) == true) {
            if (play == 0) {
                SndRoomStrStart(1, 0, true);
                play = 1;
            }
        } else {
            if (play == 1) {
                SndRoomStrStop(3);
                play = 0;
            }
        }
        SceSleep(1);
    }
}
