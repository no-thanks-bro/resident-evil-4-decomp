/* Room 316: a house in the rain, and the way out of the room */
#include "new.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "eff_sys.h"
#include "em.h"
#include "em_door.h"
#include "em_set.h"
#include "em_window.h"
#include "em_wrap.h"
#include "est.h"
#include "event.h"
#include "fade.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "model.h"
#include "obj19.h"
#include "player.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"

/* What the game remembers of this room. */
enum R316_SAVE_FLAG {
    RSF_START_DONE = 0,
    RSF_EXIT_SEEN = 1,
    RSF_ROOM_LEFT = 2,
    RSF_BOX_OPEN = 3,
};

struct R316_WORK {
};

static R316_WORK* pWork;

static void moveBox(int no, bool now);
static void setBoxOpen(int no);
static void openBox(int no);
static void itemTask();
static void insideTask();
static void leaveRoom();
static void ambushTask();
static void startEvent();
static void exitTask();
void Evt_R316S00_Func(Event* evt, u32 arg);

void R316Init()
{
    SYS_OFF(SYSTEM_FLAG_15);
    pWork = (R316_WORK*)mem_calloc(sizeof(R316_WORK), NULL, 0, true, 13, 16);
    STA_OFF(STATUS_FLAG_65);
    EvtMgr.SetFunc("evt_r316s00_func", (u32)Evt_R316S00_Func);
    if (!RSF_CK(pG->room_no, RSF_START_DONE)) {
        EvtMgr.EvtReadMram("event/evd/r316s00.evd", 0, NULL, (EventMgr::EvtReadBlockType)1, 0);
        SceExec(SCE_TASK_ANY, (void*)startEvent, NULL, 2, SCE_PRIORITY_2, NULL);
    } else if (!RSF_CK(pG->room_no, RSF_ROOM_LEFT)) {
        SceExec(SCE_TASK_ANY, (void*)ambushTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SceAtSetDoorFunc(1, (void*)leaveRoom, NULL);
    }
    if (!RSF_CK(pG->room_no, RSF_EXIT_SEEN)) {
        SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)exitTask, NULL, 1);
        cEmDoor* door;
        if (getRoomEtcDoor(0xD, &door, 1)) {
            door->setCloseLock();
        }
    }
    SceExec(SCE_TASK_ANY, (void*)insideTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExec(SCE_TASK_ANY, (void*)itemTask, NULL, 0, SCE_PRIORITY_2, NULL);
    cEmWindow* window;
    if (getRoomEtcWindow(0x10, &window, 1)) {
        window->light_info.mask &= ~0x10;
    }
    if (getRoomEtcWindow(0x11, &window, 1)) {
        window->light_info.mask &= ~0x10;
    }
    if (getRoomEtcWindow(0x12, &window, 1)) {
        window->light_info.mask &= ~0x10;
    }
    if (getRoomEtcWindow(0x18, &window, 1)) {
        window->light_info.mask &= ~0x10;
    }
    if (getRoomEtcWindow(0x19, &window, 1)) {
        window->light_info.mask &= ~0x10;
    }
    if (getRoomEtcWindow(0x1A, &window, 1)) {
        window->light_info.mask &= ~0x10;
    }
    SmdSetTrans(0x3D, 1);
    SmdSetTrans(0x3E, 0);
    SceSetItemEvent(7, 0x84, RSF_BOX_OPEN, 2, (void*)openBox, (void*)setBoxOpen, NULL, false);
    EstSet(NULL, -1, NULL, NULL, 1, 2, 0xA01, 0, NULL, NULL);
}

void R316Main()
{
}

/* `now` = without the movement. */
static void moveBox(int no, bool now)
{
    switch (no) {
    case 0:
        OpenBoxMain(OPEN_BOX_DOOR_Y_PLUS, now, 0x1C, 0x3F, -1, -1);
        break;
    }
}

static void setBoxOpen(int no)
{
    moveBox(no, true);
    SceExit();
}

static void openBox(int no)
{
    moveBox(no, false);
}

/* The hanging item stays in its place until it is shot down. */
static void itemTask()
{
    SceAtSetEnable(0x83, true);
    cModel* item = SceAtItemModelPtr(0x83);
    if (item == NULL) {
        SceExit();
    }
    Vec pos = item->pos;
    while ((*GetEtcFlgPtr(6, pG->room_no) & 1) == 0) {
        ((cItemObj*)item)->speed = 0.0f;
        item->setPos(pos);
        SceSleep(1);
    }
    SceExit();
}

/* The rain is not seen inside the house. */
static void insideTask()
{
    int inside = 0;
    int kind = EspPullCoreKind();

    for (;;) {
        if (inside == 0) {
            if (SceAtHitCheck(6) == 1) {
                inside = 1;
                EstSet(NULL, -1, NULL, NULL, 1, 0, 0x401, kind, NULL, NULL);
                STA_ON(STATUS_FLAG_55);
                SceSleep(30);
            }
        } else {
            if (SceAtHitCheck(6) == 0) {
                inside = 0;
                EffectEspDelete(0, kind, NULL, NULL);
                EffectEspgenDelete(0, kind, NULL);
                EffectEfmDelete(0, kind, NULL);
                EstSet(NULL, -1, NULL, NULL, 1, 1, 0x401, 0, NULL, NULL);
                STA_OFF(STATUS_FLAG_55);
                SceSleep(30);
            }
        }
        SceSleep(1);
    }
}

static void leaveRoom()
{
    RSF_ON(pG->room_no, RSF_ROOM_LEFT);
    SceDestroyEm(0x10, 0x20);
    EmListSetAlive(3, true);
    EmListSetAlive(8, true);
    EmListSetAlive(9, true);
}

/* More enemies come, from the side where the player is not. */
static void ambushTask()
{
    SceSleep(30);
    int first[] = { 0, 1, 2, 5 };
    int left[] = { 4, 6 };
    int right = 7;
    int left_on = 1;
    int right_on = 1;
    u32 left_num = 0;
    u32 right_num = 0;
    while (1) {
        if (SceAtHitCheck(3) == 1) {
            left_on = 0;
            right_on = 1;
        }
        if (SceAtHitCheck(4) == 1) {
            left_on = 1;
            right_on = 0;
        }
        if (SceAtHitCheck(5) == 1) {
            left_on = 1;
            right_on = 1;
        }
        if ((u32)SceCountEmAlive(0x10, 0x20) < 4) {
            if (left_on == 1 && left_num < 2) {
                setEm(left[left_num], -1, true, true, true);
                left_num++;
            }
            if (right_on == 1 && right_num < 1) {
                setEm(right, -1, true, true, true);
                right_num++;
            }
            if (left_num >= 2 && right_num >= 1) {
                break;
            }
        }
        SceSleep(1);
    }
    SceExit();
}

static void startEvent()
{
    if (RSF_CK(pG->room_no, RSF_START_DONE)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_START_DONE);
    SYS_ON(SYSTEM_FLAG_15);
    SceSleep(1);
    EvtMgr.EvtReadExec("event/evd/r316s00.evd", 0, 0);
    EvtMgr.EvtPosSet(764.56f, 34.8707f, -3105.97f, -0.86099f);
    SceSetChapterEnd((CHAPTER_NO)15, -1);
    SceExec(SCE_TASK_ANY, (void*)ambushTask, NULL, 0, SCE_PRIORITY_2, NULL);
    FadeOut(1, 0);
    SubScreenOpen((SS_OPEN_FLAG)2, (SS_ATTR_FLAG)0);
    SceExit();
}

static void exitTask()
{
    if (RSF_CK(pG->room_no, RSF_EXIT_SEEN)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_EXIT_SEEN);
    SceEventStart(false);
    pPL->setNoSuspend(1);
    FadeOut(2, 60);
    while (FadeCheck(2) == 1) {
        SceSleep(1);
    }
    SceEventEnd(0);
    SCF_ON(SCENARIO_FLAG_34);
    {
        Vec pos = { 0.0f, 0.0f, 0.0f };
        Vec ang = { 0.0f, 0.0f, 0.0f };
        SceAtExecRoomJump(0x30A, pos, ang, 1, (DOOR_EFF_TYPE)0);
    }
    SYS_ON(SYSTEM_FLAG_15);
    SceExit();
}

void Evt_R316S00_Func(Event* evt, u32 arg)
{
}
