/* Room 211: the door that opens when both grails are in their places */
#include "flag_rsf.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em_wrap.h"
#include "est.h"
#include "global.h"
#include "item.h"
#include "light.h"
#include "main_mem.h"
#include "ps2snd.h"
#include "room.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"

/* What the game remembers of this room. */
enum R211_SAVE_FLAG {
    RSF_GRAIL_SET_0 = 0,
    RSF_GRAIL_SET_1 = 1,
    RSF_DOOR_OPEN = 2,
    RSF_BOX_OPEN_0 = 3,
    RSF_BOX_OPEN_1 = 4
};

/* What holds until the player leaves. */
enum R211_ROOM_FLAG {
    RMF_GRAIL_FOUND_0 = 0,           /* the player has it, or it is in its place */
    RMF_GRAIL_FOUND_1 = 1,
    RMF_CANCEL_DOOR = 10             /* the player has skipped the scene */
};

struct R211_WORK {
    int se_id;                       /* 0x00 */
};

static R211_WORK* pWork;

static void doorLook();
static void grailLook(int no);
static void grailTask(int no);
static void doorEvent();
static void doorEventEnd();
static void openBox(int no);
static void setOpenedBox(int no);

/* The two grails, when they stand in their places. */
Vec seihai_pos[2] = { { 12229.0f, 1469.0f, -20709.0f }, { 6244.0f, 1403.0f, -20920.0f } };
Vec seihai_ang = { 0.0f, 0.0f, 0.0f };

void R211Init()
{
    pWork = (R211_WORK*)mem_calloc(sizeof(R211_WORK), NULL, 0, true, 13, 16);
    if (isEasy() == true) {
        RSF_ON(pG->room_no, RSF_GRAIL_SET_0);
        Vec zero = { 0.0f, 0.0f, 0.0f };
        SmdSetTrans(0x20, 1);
        SatMgr.create(DataAdr(pG->room_data, 5), 0, &zero, &zero, 1);
    } else {
        SmdSetTrans(0x20, 0);
    }
    if (RSF_CK(pG->room_no, RSF_GRAIL_SET_0)) {
        RMF_ON(RMF_GRAIL_FOUND_0);
        SceAtSetEnable(4, false);
        cObj* obj = SetObjSmd(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), seihai_pos[0], seihai_ang, 0x10, true);
        if (obj) {
            obj->be_flag |= 0x4000;
            obj->setNoSuspend(1);
        }
    } else {
        SceAtDataSet_exec(4, SCE_LEVEL_ANY, 0, (void*)grailLook, NULL, 1);
        SceExec(SCE_TASK_ANY, (void*)grailTask, NULL, 0, SCE_PRIORITY_2, NULL);
        if (ItemMgr.num(ITEM_KINGS_GRAIL)) {
            RMF_ON(RMF_GRAIL_FOUND_0);
        }
    }
    if (RSF_CK(pG->room_no, RSF_GRAIL_SET_1)) {
        RMF_ON(RMF_GRAIL_FOUND_1);
        SceAtSetEnable(5, false);
        cObj* obj = SetObjSmd(DataAdr(pG->room_data, 33), DataAdr(pG->room_data, 34), seihai_pos[1], seihai_ang, 0x10, true);
        if (obj) {
            obj->be_flag |= 0x4000;
            obj->setNoSuspend(1);
        }
    } else {
        SceAtDataSet_exec(5, SCE_LEVEL_ANY, 0, (void*)grailLook, (void*)1, 1);
        SceExec(SCE_TASK_ANY, (void*)grailTask, (void*)1, 0, SCE_PRIORITY_2, NULL);
        if (ItemMgr.num(ITEM_QUEENS_GRAIL)) {
            RMF_ON(RMF_GRAIL_FOUND_1);
        }
    }
    if (RSF_CK(pG->room_no, RSF_DOOR_OPEN)) {
        SmdGetObjPtr(0x1B)->be_flag &= ~BE_TRANS;
    } else {
        SceAtDataSet_exec(0, SCE_LEVEL_ANY, 0, (void*)doorLook, NULL, 1);
    }
    if (RMF_CK(RMF_GRAIL_FOUND_0) && RMF_CK(RMF_GRAIL_FOUND_1)) {
        setEm(0xAA, -1, false, true, false);
        setEm(0xAB, -1, false, true, false);
        setEm(0xAC, -1, false, true, false);
        setEm(0xAD, -1, false, true, false);
        setEm(0xAE, -1, false, true, false);
        setEm(0xAF, -1, false, true, false);
    }
    SceSetItemEvent(7, 0x80, RSF_BOX_OPEN_0, 6, (void*)openBox, (void*)setOpenedBox, NULL, false);
    SceSetItemEvent(8, 0x84, RSF_BOX_OPEN_1, 5, (void*)openBox, (void*)setOpenedBox, (void*)1, false);
}

void R211Main()
{
}

static void doorLook()
{
    SceUpCut(3, -1, 2, UP_CUT_ATTR_NONE);
    SceExit();
}

/* The place of a grail: opens the items when the player has it. */
static void grailLook(int no)
{
    switch (no) {
    case 0:
        SceUpCut(0, 8, -1, UP_CUT_ATTR_NONE);
        if (ItemMgr.num(ITEM_KINGS_GRAIL)) {
            SubScreenOpen(SS_OPEN_ITEM, SS_ATTR_EVENT);
        }
        break;
    case 1:
        SceUpCut(0, 7, -1, UP_CUT_ATTR_NONE);
        if (ItemMgr.num(ITEM_QUEENS_GRAIL)) {
            SubScreenOpen(SS_OPEN_ITEM, SS_ATTR_EVENT);
        }
        break;
    }
    SceExit();
}

/* Waits until the player uses a grail, and puts it into its place. */
static void grailTask(int no)
{
    u16 item = no ? 0x6F : 0x6E;
    cObj* obj;

    while (!ItemMgr.check(item)) {
        SceSleep(1);
    }
    switch (no) {
    case 0:
        SceAtSetEnable(4, false);
        RSF_ON(pG->room_no, RSF_GRAIL_SET_0);
        obj = SetObjSmd(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), seihai_pos[0], seihai_ang, 0x10, true);
        obj->be_flag |= 0x4000;
        obj->setNoSuspend(1);
        SceUpCut(1, 10, 7, UP_CUT_ATTR_NONE);
        break;
    case 1:
        SceAtSetEnable(5, false);
        RSF_ON(pG->room_no, RSF_GRAIL_SET_1);
        obj = SetObjSmd(DataAdr(pG->room_data, 33), DataAdr(pG->room_data, 34), seihai_pos[1], seihai_ang, 0x10, true);
        obj->be_flag |= 0x4000;
        obj->setNoSuspend(1);
        SceUpCut(2, 9, 7, UP_CUT_ATTR_NONE);
        break;
    }
    if (RSF_CK(pG->room_no, RSF_GRAIL_SET_0) && RSF_CK(pG->room_no, RSF_GRAIL_SET_1)) {
        SceSleep(30);
        doorEvent();
    }
    SceExit();
}

/* The door goes up. */
static void doorEvent()
{
    cObj* obj = SmdGetObjPtr(0x1B);

    SceEventStart(true);
    CamCtrl.CutCall(4);
    pWork->se_id = RoomSeCall(0, &obj->pos, 0, 0, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 0, 1, 2, NULL, NULL);
    RMF_OFF(RMF_CANCEL_DOOR);
    SceSetEventCancel(true, (void*)doorEventEnd, NULL, RMF_CANCEL_DOOR, true);
    while (obj->pos.y < 4600.0f) {
        obj->pos.y += 30.0f;
        obj->matUpdate();
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    RoomSeCall(1, &obj->pos, 0, 0, NULL);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    doorEventEnd();
}

static void doorEventEnd()
{
    cObj* obj = SmdGetObjPtr(0x1B);

    obj->be_flag &= ~BE_TRANS;
    if (RMF_CK(RMF_CANCEL_DOOR)) {
        RoomSeCall(1, &obj->pos, 0, 0, NULL);
        EffectEspDelete(1, 2, NULL, NULL);
        EffectEspgenDelete(1, 2, NULL);
        EffectEfmDelete(1, 2, NULL);
    }
    CamCtrl.Comeback(0);
    RSF_ON(pG->room_no, RSF_DOOR_OPEN);
    Flg_on(pG->door_flag, 61);
    SceAtDataReset(0);
    SceEventEnd(0);
    SceExit();
}

static void openBox(int no)
{
    switch (no) {
    case 0:
        OpenBoxMain(OPEN_BOX_DOORS, false, 0x1A, 0x7A, 0x79, -1);
        break;
    case 1:
        OpenBoxMain(OPEN_BOX_DOORS, false, 0x1A, 0x7B, 0x7C, -1);
        break;
    }
}

static void setOpenedBox(int no)
{
    switch (no) {
    case 0:
        OpenBoxMain(OPEN_BOX_DOORS, true, 0x1A, 0x7A, 0x79, -1);
        break;
    case 1:
        OpenBoxMain(OPEN_BOX_DOORS, true, 0x1A, 0x7B, 0x7C, -1);
        break;
    }
    SceExit();
}
