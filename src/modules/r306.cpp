/* Room 306: enemies, and a door that opens with a key */
#include "flag_rsf.h"
#include "EtcModel.h"
#include "em_door.h"
#include "em_wrap.h"
#include "est.h"
#include "global.h"
#include "item.h"
#include "light.h"
#include "main_mem.h"
#include "mes.h"
#include "ps2snd.h"
#include "room_sub.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "sscrn.h"

/* What the game remembers of this room. */
enum R306_SAVE_FLAG {
    RSF_LOCKER_OPEN = 0,
    RSF_SHELF0_OPEN = 1,
    RSF_SHELF1_OPEN = 2,
};

struct R306_WORK {
    cEmDoor* door[2];                /* 0x00: the two halves of a door */
    cEmWrap em[2];                   /* 0x08 */
};

static R306_WORK* pWork;

static void openLocker(int no);
static void setLockerOpen(int no);
static void openShelf(int no);
static void setShelfOpen(int no);
static void bgmTask();
static void keyTask();
static void keyLook();
static void cardTask();
static void cardLook();

void R306Init()
{
    pWork = (R306_WORK*)mem_calloc(sizeof(R306_WORK), NULL, 0, true, 13, 16);
    if (getRoomEtcDoor(0x14, &pWork->door[0], 1) && getRoomEtcDoor(0x15, &pWork->door[1], 1)) {
        pWork->door[0]->setDoor(pWork->door[1]);
    }
    if (!Flg_ck(pG->door_flag, 18)) {
        SceAtDataSet_exec(4, SCE_LEVEL_ANY, 0, (void*)keyLook, NULL, 1);
    } else {
        SceAtSetEnable(6, false);
    }
    SceExec(SCE_TASK_ANY, (void*)keyTask, NULL, 0, SCE_PRIORITY_2, NULL);
    if (!Flg_ck(pG->door_flag, 23)) {
        SceAtDataSet_exec(5, SCE_LEVEL_ANY, 0, (void*)cardLook, NULL, 1);
        SceExec(SCE_TASK_ANY, (void*)cardTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    if (Flg_ck(pG->item_flag, 26)) {
        EstSet(NULL, -1, NULL, NULL, 1, 1, 1, 0, NULL, NULL);
    } else {
        EstSet(NULL, -1, NULL, NULL, 1, 0, 1, 0, NULL, NULL);
    }
    if (SCF_CK(SCENARIO_FLAG_33)) {
        pWork->em[0].setEm(0x30, 6, false, true, true);
        pWork->em[1].setEm(0x31, 6, false, true, true);
        if (pG->room_no_old == 0x30B) {
            EM_LIST* list;
            Vec pos;
            float ang;

            list = &pG->em_list[0x2E];
            pos.x = list->pos_x * 10.0f;
            pos.y = list->pos_y * 10.0f;
            pos.z = list->pos_z * 10.0f;
            ang = list->ang_y * 360 / 32768;
            pWork->em[0].setPos(pos);
            pWork->em[0].setAng(0.0f, ang, 0.0f);
            list = &pG->em_list[0x2F];
            pos.x = list->pos_x * 10.0f;
            pos.y = list->pos_y * 10.0f;
            pos.z = list->pos_z * 10.0f;
            ang = list->ang_y * 360 / 32768;
            pWork->em[1].setPos(pos);
            pWork->em[0].setAng(0.0f, ang, 0.0f);
        }
        SndBgmTblSet(0x306, 1);
        SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    } else {
        SndRoomStrStart(1, 0, true);
    }
    SceSetItemEvent(11, 0x80, RSF_LOCKER_OPEN, 9, (void*)openLocker, (void*)setLockerOpen, (void*)0x17, false);
    SceSetItemEvent(12, 0x84, RSF_SHELF0_OPEN, 8, (void*)openShelf, (void*)setShelfOpen, (void*)0x19, false);
    SceSetItemEvent(13, 0x83, RSF_SHELF1_OPEN, 7, (void*)openShelf, (void*)setShelfOpen, (void*)0x1B, false);
}

static void openLocker(int no)
{
    OpenBoxMain(OPEN_BOX_PARTS_X_PLUS, false, 0x18, no, -1, -1);
}

static void setLockerOpen(int no)
{
    OpenBoxMain(OPEN_BOX_PARTS_X_PLUS, true, -1, no, -1, -1);
    SceExit();
}

static void openShelf(int no)
{
    if (no == 0x19) {
        OpenBoxMain(OPEN_BOX_DOORS, false, 3, 0x19, 0x1A, -1);
    } else {
        OpenBoxMain(OPEN_BOX_DOORS, false, 3, 0x1B, 0x1C, -1);
    }
}

static void setShelfOpen(int no)
{
    if (no == 0x19) {
        OpenBoxMain(OPEN_BOX_DOORS, true, -1, 0x19, 0x1A, -1);
    } else {
        OpenBoxMain(OPEN_BOX_DOORS, true, -1, 0x1B, 0x1C, -1);
    }
    SceExit();
}

void R306Main()
{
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

/* The key is used: a message, and the door is open; at another place it does not fit. */
static void keyTask()
{
    for (;;) {
        while (ItemMgr.check(ITEM_FREEZER_CARD_KEY) != 1) {
            SceSleep(1);
        }
        if (Flg_ck(pG->loop_flag, 0)) {
            SndCall(6, 4, NULL, 0, 0, NULL);
            SceMesSet(4, 0, 1, 100, mesBottom());
            Flg_on(pG->door_flag, 18);
            SceAtDataReset(4);
            SceAtSetEnable(6, false);
        } else {
            SceMesSet(2, 0, 1, 100, mesBottom());
        }
    }
}

static void keyLook()
{
    SndCall(6, 5, NULL, 0, 0, NULL);
    SceUpCut(3, 5, -1, UP_CUT_ATTR_NONE);
    if (ItemMgr.num(ITEM_FREEZER_CARD_KEY)) {
        SubScreenOpen(SS_OPEN_ITEM, SS_ATTR_EVENT);
    }
    SceExit();
}

static void cardTask()
{
    while (ItemMgr.check(ITEM_WASTE_DISPOSAL_CARD_KEY) != 1) {
        SceSleep(1);
    }
    ItemMgr.dump(ITEM_WASTE_DISPOSAL_CARD_KEY);
    SndCall(6, 4, NULL, 0, 0, NULL);
    SceMesSet(1, 0, 1, 100, mesBottom());
    Flg_on(pG->door_flag, 23);
    SceAtDataReset(5);
    SceExit();
}

static void cardLook()
{
    SndCall(6, 5, NULL, 0, 0, NULL);
    SceUpCut(0, 6, -1, UP_CUT_ATTR_NONE);
    if (ItemMgr.num(ITEM_FREEZER_CARD_KEY) || ItemMgr.num(ITEM_WASTE_DISPOSAL_CARD_KEY)) {
        SubScreenOpen(SS_OPEN_ITEM, SS_ATTR_EVENT);
    }
    SceExit();
}
