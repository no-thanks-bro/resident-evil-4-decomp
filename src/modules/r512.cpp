/* Room 512: the first room of a mission: the lift of r30a in the film */
#include "noname.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "em_wrap.h"
#include "event.h"
#include "eye_of_ada.h"
#include "fade.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "pl_sub.h"
#include "ps2snd.h"
#include "read.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "se_at.h"
#include "sscrn.h"

/* What the game remembers of this room. */
enum R512_SAVE_FLAG {
    RSF_START_DONE = 0,
    RSF_CANCEL_START = 1,
};

struct R512_WORK {
    cEmWrap em[21];                  /* 0x00 */
    AdaMissionStart* start;          /* 0xFC */
};

static R512_WORK* pWork;

static void setEnemies();
static void enemyTask0();
static void enemyTask1();
static void enemyTask2();
static void enemyTask3();
static void enemyTask4();
static void enemyTask5();
static void startTask();
void Evt_R30AS00_Func(Event* evt, u32 arg);

void R512Init()
{
    pWork = (R512_WORK*)mem_calloc(sizeof(R512_WORK), NULL, 0, true, 13, 16);
    if (!RSF_CK(pG->room_no, RSF_START_DONE)) {
        pWork->start = new AdaMissionStart;
        pWork->start->read();
    }
    if (!RSF_CK(pG->room_no, RSF_START_DONE)) {
        EvtMgr.SetFunc("evt_r30as00_func", (u32)Evt_R30AS00_Func);
        SceExec(SCE_TASK_ANY, (void*)startTask, NULL, 0, SCE_PRIORITY_2, NULL);
    } else {
        SndBgmTblSet(0x512, 1);
        SndRoomStrStart(1, 0, true);
    }
    PlRegistMotion(0, 0, 0, 0, 0, 0, 0, 0, DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), DataAdr(pG->room_data, 33), DataAdr(pG->room_data, 34));
    EmReadSearch(0x1F, NULL, 0);
    setEnemies();
    SceAtDataSet_exec(11, SCE_LEVEL_ANY, 0, (void*)enemyTask0, NULL, 1);
    SceAtDataSet_exec(12, SCE_LEVEL_ANY, 0, (void*)enemyTask1, NULL, 1);
    SceAtDataSet_exec(13, SCE_LEVEL_ANY, 0, (void*)enemyTask2, NULL, 1);
    SceAtDataSet_exec(14, SCE_LEVEL_ANY, 0, (void*)enemyTask3, NULL, 1);
    SceAtDataSet_exec(15, SCE_LEVEL_ANY, 0, (void*)enemyTask4, NULL, 1);
    SceAtDataSet_exec(16, SCE_LEVEL_ANY, 0, (void*)enemyTask5, NULL, 1);
}

void R512Main()
{
}

static void setEnemies()
{
    EmSetSub((EM_WRAP_NO)6, (EM_LIST_NO)7, 0, pWork->em);
    EmSetSub((EM_WRAP_NO)7, (EM_LIST_NO)8, 0, pWork->em);
    EmSetSub((EM_WRAP_NO)8, (EM_LIST_NO)9, 0, pWork->em);
    EmSetSub((EM_WRAP_NO)9, (EM_LIST_NO)10, 0, pWork->em);
    EmSetSub((EM_WRAP_NO)12, (EM_LIST_NO)14, 0, pWork->em);
    if (pG->room_no_old == 0x513) {
        EmSetSub((EM_WRAP_NO)16, (EM_LIST_NO)18, 0, pWork->em);
        EmSetSub((EM_WRAP_NO)17, (EM_LIST_NO)19, 0, pWork->em);
        EmSetSub((EM_WRAP_NO)18, (EM_LIST_NO)20, 0, pWork->em);
        EmSetSub((EM_WRAP_NO)20, (EM_LIST_NO)22, 0, pWork->em);
        u32 alive = SceCountEmAlive(0x10, 0x20);
        if (alive < 9) {
            EmSetSub((EM_WRAP_NO)19, (EM_LIST_NO)21, 0, pWork->em);
        }
        SceAtSetEnable(15, false);
    }
}

static void enemyTask0()
{
    EmFarDelete(8, (EM_WRAP_NO)21, 1, pWork->em);
    u32 alive = SceCountEmAlive(0x10, 0x20);
    if (alive < 9) {
        EmSetSub((EM_WRAP_NO)10, (EM_LIST_NO)12, 0, pWork->em);
    }
    SceExit();
}

/* The more enemies are left, the fewer new ones come. */
static void enemyTask1()
{
    EmFarDelete(6, (EM_WRAP_NO)21, 1, pWork->em);
    switch (SceCountEmAlive(0x10, 0x20)) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        EmSetSub((EM_WRAP_NO)0, (EM_LIST_NO)1, 0, pWork->em);
        SceSleep(1);
    case 7:
        EmSetSub((EM_WRAP_NO)1, (EM_LIST_NO)2, 0, pWork->em);
        SceSleep(1);
    case 8:
        EmSetSub((EM_WRAP_NO)11, (EM_LIST_NO)13, 0, pWork->em);
        break;
    }
    SceExit();
}

static void enemyTask2()
{
    EmFarDelete(7, (EM_WRAP_NO)21, 1, pWork->em);
    switch (SceCountEmAlive(0x10, 0x20)) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        EmSetSub((EM_WRAP_NO)4, (EM_LIST_NO)5, 0, pWork->em);
        SceSleep(1);
    case 8:
        EmSetSub((EM_WRAP_NO)5, (EM_LIST_NO)6, 0, pWork->em);
        break;
    }
    SceExit();
}

static void enemyTask3()
{
    EmFarDelete(6, (EM_WRAP_NO)21, 1, pWork->em);
    switch (SceCountEmAlive(0x10, 0x20)) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        EmSetSub((EM_WRAP_NO)13, (EM_LIST_NO)15, 0, pWork->em);
        SceSleep(1);
    case 7:
        EmSetSub((EM_WRAP_NO)14, (EM_LIST_NO)16, 0, pWork->em);
        SceSleep(1);
    case 8:
        EmSetSub((EM_WRAP_NO)15, (EM_LIST_NO)17, 0, pWork->em);
        break;
    }
    SceExit();
}

static void enemyTask4()
{
    EmFarDelete(4, (EM_WRAP_NO)21, 1, pWork->em);
    switch (SceCountEmAlive(0x10, 0x20)) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        EmSetSub((EM_WRAP_NO)16, (EM_LIST_NO)18, 0, pWork->em);
        SceSleep(1);
    case 5:
        EmSetSub((EM_WRAP_NO)17, (EM_LIST_NO)19, 0, pWork->em);
        SceSleep(1);
    case 6:
        EmSetSub((EM_WRAP_NO)18, (EM_LIST_NO)20, 0, pWork->em);
        SceSleep(1);
    case 7:
        EmSetSub((EM_WRAP_NO)19, (EM_LIST_NO)21, 0, pWork->em);
        SceSleep(1);
    case 8:
        EmSetSub((EM_WRAP_NO)20, (EM_LIST_NO)22, 0, pWork->em);
        break;
    }
    SceExit();
}

static void enemyTask5()
{
    EmFarDelete(7, (EM_WRAP_NO)21, 1, pWork->em);
    switch (SceCountEmAlive(0x10, 0x20)) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        EmSetSub((EM_WRAP_NO)2, (EM_LIST_NO)3, 0, pWork->em);
        SceSleep(1);
    case 8:
        EmSetSub((EM_WRAP_NO)3, (EM_LIST_NO)4, 0, pWork->em);
        break;
    }
    SceExit();
}

static void startTask()
{
    SeAtSetOnOff(0, 0);
    SeAtSetOnOff(1, 0);
    SceSleep(1);
    RSF_ON(pG->room_no, RSF_START_DONE);
    SceEventStart(false);
    pWork->start->init((CHAPTER_NO)23);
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
    EvtMgr.EvtReadExec("event/evd/r30as00.evd", 0, 0);
    if (!RSF_CK(pG->room_no, RSF_CANCEL_START)) {
        EvtMgr.EvtReadExec("event/evd/r511s00.evd", 0, 0);
    }
    SceEventEnd(0);
    SceAtExecute(0x9E);
    FadeOut(1, 0);
    SceSleep(1);
    FadeOut(1, 0);
    SubScreenOpen((SS_OPEN_FLAG)2, (SS_ATTR_FLAG)1);
    FadeOut(1, 0);
    SceSleep(1);
    while (!STA_CK(STATUS_FLAG_06)) {
        SceSleep(1);
    }
    SndBgmTblSet(0x512, 1);
    SndRoomStrStart(1, 0, true);
    SeAtSetOnOff(0, 1);
    SeAtSetOnOff(1, 1);
    SceExit();
}

void Evt_R30AS00_Func(Event* evt, u32 arg)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        break;
    case EVT_FUNC_MOVE:
        switch (evt->cut) {
        case 0:
            if (evt->frame == 0) {
                FadeIn(2, 60);
            }
            break;
        case 7:
            if (evt->frame == 50) {
                FadeOut(2, 30);
            }
            break;
        }
        break;
    case EVT_FUNC_END:
        FadeIn(2, 0);
        break;
    case EVT_FUNC_CANCEL:
        RSF_ON(pG->room_no, RSF_CANCEL_START);
        break;
    }
}
