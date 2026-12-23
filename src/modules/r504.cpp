/* Room 504: the villagers, on the way back the soldiers; three ladders */
#include "noname.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "cam_ctrl.h"
#include "em.h"
#include "em10.h"
#include "em_set.h"
#include "em_window.h"
#include "em_wrap.h"
#include "event.h"
#include "global.h"
#include "main_mem.h"
#include "mes.h"
#include "model.h"
#include "obj13.h"
#include "player.h"
#include "ps2snd.h"
#include "read.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"

/* What the game remembers of this room. */
enum R504_SAVE_FLAG {
    RSF_VILLAGER_SET = 0,
    RSF_PL_FOUND = 1,                /* one has seen the player and called the others */
    RSF_BOSS_DEAD = 2,
    RSF_EVENT_DONE = 3,              /* the soldiers have come */
    RSF_VILLAGERS_SET = 4,
    RSF_SOLDIERS_SET = 5,
    RSF_LADDER0_DOWN = 6,
    RSF_LADDER1_DOWN = 7,
    RSF_LADDER2_DOWN = 8,
    RSF_EM_SET = 9,
};

struct R504_WORK {
    cEmWrap boss;                    /* 0x00: his body can be looked at */
    cEmWrap em[13];                  /* 0x0C */
    cObjLadder* ladder[3];           /* 0xA8 */
};

static R504_WORK* pWork;

static cObjLadder* initLadder(u32 no);
static void initPlaces();
static void setVillagers();
static void setSoldiers();
static void villagerTask();
static void findTask();
static void lockedTask();
static void upCut();
static void bgmTask();
static void eventTask();
static void soldierTask();
static void bossDeadTask(cEm* em);
static void bossMesTask();
static void enemyTask();

void R504Init()
{
    pWork = (R504_WORK*)mem_calloc(sizeof(R504_WORK), NULL, 0, true, 13, 16);
    initPlaces();
    if (!SCF_CK(SCENARIO_FLAG_C1)) {
        EmReadSearch(0x15, NULL, 0);
        if (!RSF_CK(pG->room_no, RSF_VILLAGER_SET)) {
            SceAtDataSet_exec(28, SCE_LEVEL_ANY, 0, (void*)villagerTask, NULL, 1);
        }
        if (!RSF_CK(pG->room_no, RSF_PL_FOUND)) {
            SceExec(SCE_TASK_ANY, (void*)findTask, NULL, 0, SCE_PRIORITY_2, NULL);
        }
        setVillagers();
    } else {
        EmReadSearch(0x44, NULL, 0);
        if (!RSF_CK(pG->room_no, RSF_EVENT_DONE)) {
            SceAtDataSet_exec(33, SCE_LEVEL_ANY, 0, (void*)eventTask, NULL, 1);
        } else {
            SceExec(SCE_TASK_ANY, (void*)soldierTask, NULL, 0, SCE_PRIORITY_2, NULL);
        }
        if (!RSF_CK(pG->room_no, RSF_EM_SET)) {
            SceAtDataSet_exec(29, SCE_LEVEL_ANY, 0, (void*)enemyTask, NULL, 1);
        }
        setSoldiers();
    }
    SceAtDataSet_exec(0, SCE_LEVEL_ANY, 0, (void*)lockedTask, NULL, 1);
    SceAtDataSet_exec(25, SCE_LEVEL_ANY, 0, (void*)upCut, NULL, 1);
    Vec pos = { -2880.0f, 1550.0f, 2810.0f };
    SndCall(6, 0x58, &pos, 0, 0, NULL);
    SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    pWork->ladder[0] = initLadder(5);
    pWork->ladder[1] = initLadder(6);
    pWork->ladder[2] = initLadder(7);
    EvtMgr.SetEmWindowFcv(DataAdr(pG->room_data, 48), DataAdr(pG->room_data, 49), DataAdr(pG->room_data, 50));
    if (pWork->ladder[0] && RSF_CK(pG->room_no, RSF_LADDER0_DOWN)) {
        pWork->ladder[0]->setDowned();
    }
    if (pWork->ladder[1] && RSF_CK(pG->room_no, RSF_LADDER1_DOWN)) {
        pWork->ladder[1]->setDowned();
    }
    if (pWork->ladder[2] && RSF_CK(pG->room_no, RSF_LADDER2_DOWN)) {
        pWork->ladder[2]->setDowned();
    }
}

/* The ladders lie on the ground when the player comes again. */
void R504Main()
{
    if (pWork->ladder[0]) {
        if (pWork->ladder[0]->getStatus()) {
            RSF_ON(pG->room_no, RSF_LADDER0_DOWN);
        } else {
            RSF_OFF(pG->room_no, RSF_LADDER0_DOWN);
        }
    }
    if (pWork->ladder[1]) {
        if (pWork->ladder[1]->getStatus()) {
            RSF_ON(pG->room_no, RSF_LADDER1_DOWN);
        } else {
            RSF_OFF(pG->room_no, RSF_LADDER1_DOWN);
        }
    }
    if (pWork->ladder[2]) {
        if (pWork->ladder[2]->getStatus()) {
            RSF_ON(pG->room_no, RSF_LADDER2_DOWN);
        } else {
            RSF_OFF(pG->room_no, RSF_LADDER2_DOWN);
        }
    }
}

/* The player of this stage climbs the ladder with motions of his own. */
static cObjLadder* initLadder(u32 no)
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
    return ladder;
}

static void initPlaces()
{
    cEmWindow* window;

    SceAtSetEnable(4, false);
    SceAtSetEnable(21, false);
    SceAtSetEnable(24, false);
    SceAtSetEnable(23, false);
    SceAtSetEnable(26, false);
    SceAtSetEnable(7, false);
    SceAtSetEnable(8, false);
    SceAtSetEnable(15, false);
    SceAtSetEnable(19, false);
    if (getRoomEtcWindow(0, &window, 1)) {
        window->SetBreakModel();
    }
    if (getRoomEtcWindow(10, &window, 1)) {
        window->SetBreakModel();
    }
    if (!SCF_CK(SCENARIO_FLAG_C1)) {
        SceAtSetEnable(33, false);
        SceAtSetEnable(29, false);
    } else {
        SceAtSetEnable(28, false);
    }
}

static void setVillagers()
{
    RSF_ON(pG->room_no, RSF_VILLAGERS_SET);
    setEm(0x14, -1, true, true, true);
    setEm(0x15, -1, true, true, true);
    setEm(0x16, -1, true, true, true);
    setEm(0x17, -1, true, true, true);
    setEm(0x1C, -1, true, true, true);
    setEm(0x1F, -1, true, true, true);
    setEm(0x34, -1, true, true, true);
    setEm(0x43, -1, true, true, true);
    setEm(0x4A, -1, true, true, true);
    setEm(0x4F, -1, true, true, true);
}

/* On the way back soldiers are here instead of the villagers. */
static void setSoldiers()
{
    if (RSF_CK(pG->room_no, RSF_VILLAGERS_SET) && !RSF_CK(pG->room_no, RSF_SOLDIERS_SET)) {
        SetEmDie(0x14);
        SetEmDie(0x15);
        SetEmDie(0x16);
        SetEmDie(0x17);
        SetEmDie(0x18);
        SetEmDie(0x1C);
        SetEmDie(0x1F);
        SetEmDie(0x34);
        SetEmDie(0x43);
        SetEmDie(0x4A);
        SetEmDie(0x4F);
    }
    RSF_ON(pG->room_no, RSF_SOLDIERS_SET);
    setEm(0x36, -1, true, true, true);
    setEm(0x81, -1, true, true, true);
    if (!RSF_CK(pG->room_no, RSF_BOSS_DEAD)) {
        pWork->boss.setEm(0x19, -1, true, true, true);
        cEm* em = pWork->boss.getPtr();
        if (em && em != errEm) {
            em->setNoItem();
            SceExecLinkEmDead(em, 20, (void*)bossDeadTask, em, 0);
        }
    }
    if (!RSF_CK(pG->room_no, RSF_EVENT_DONE)) {
        EmSetSub((EM_WRAP_NO)0, (EM_LIST_NO)0x28, 0, pWork->em);
        EmSetSub((EM_WRAP_NO)1, (EM_LIST_NO)0x29, 0, pWork->em);
    } else if (RSF_CK(pG->room_no, RSF_EM_SET) && pG->room_no_old == 0x506) {
        EmSetSub((EM_WRAP_NO)10, (EM_LIST_NO)0x2A, 0, pWork->em);
        EmSetSub((EM_WRAP_NO)11, (EM_LIST_NO)0x2B, 0, pWork->em);
        EmSetSub((EM_WRAP_NO)12, (EM_LIST_NO)0x4D, 0, pWork->em);
        switch (SceCountEmAlive(0x44, -1)) {
        case 0:
        case 1:
            EmSetSub((EM_WRAP_NO)2, (EM_LIST_NO)0x1A, 0, pWork->em);
        case 2:
            EmSetSub((EM_WRAP_NO)3, (EM_LIST_NO)0x1B, 0, pWork->em);
        case 3:
            EmSetSub((EM_WRAP_NO)4, (EM_LIST_NO)0x1E, 0, pWork->em);
        case 4:
            EmSetSub((EM_WRAP_NO)5, (EM_LIST_NO)0x22, 0, pWork->em);
        case 5:
            EmSetSub((EM_WRAP_NO)6, (EM_LIST_NO)0x23, 0, pWork->em);
        case 6:
            EmSetSub((EM_WRAP_NO)7, (EM_LIST_NO)0x24, 0, pWork->em);
        case 7:
            EmSetSub((EM_WRAP_NO)8, (EM_LIST_NO)0x44, 0, pWork->em);
        case 8:
            EmSetSub((EM_WRAP_NO)9, (EM_LIST_NO)0x4C, 0, pWork->em);
            break;
        }
    } else {
        EmSetSub((EM_WRAP_NO)2, (EM_LIST_NO)0x1A, 0, pWork->em);
        EmSetSub((EM_WRAP_NO)3, (EM_LIST_NO)0x1B, 0, pWork->em);
        EmSetSub((EM_WRAP_NO)4, (EM_LIST_NO)0x1E, 0, pWork->em);
        EmSetSub((EM_WRAP_NO)5, (EM_LIST_NO)0x22, 0, pWork->em);
        EmSetSub((EM_WRAP_NO)6, (EM_LIST_NO)0x23, 0, pWork->em);
        EmSetSub((EM_WRAP_NO)7, (EM_LIST_NO)0x24, 0, pWork->em);
        EmSetSub((EM_WRAP_NO)8, (EM_LIST_NO)0x44, 0, pWork->em);
        EmSetSub((EM_WRAP_NO)9, (EM_LIST_NO)0x4C, 0, pWork->em);
        if (RSF_CK(pG->room_no, RSF_EM_SET)) {
            switch (SceCountEmAlive(0x44, -1)) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
                EmSetSub((EM_WRAP_NO)10, (EM_LIST_NO)0x2A, 0, pWork->em);
            case 7:
                EmSetSub((EM_WRAP_NO)11, (EM_LIST_NO)0x2B, 0, pWork->em);
            case 8:
                EmSetSub((EM_WRAP_NO)12, (EM_LIST_NO)0x4D, 0, pWork->em);
                break;
            }
        }
    }
}

static void villagerTask()
{
    RSF_ON(pG->room_no, RSF_VILLAGER_SET);
    cEm10* em = (cEm10*)setEm(0x18, -1, false, true, true);
    if (RSF_CK(pG->room_no, RSF_PL_FOUND) && em) {
        em->setFindPL();
    }
    SceExit();
}

/* When this one sees the player, he calls the others. */
static void findTask()
{
    cEm10* em;

    SceSleep(1);
    do {
        em = (cEm10*)GetEmPtrFromList(0x43);
        if (em && em->ckFindPL()) {
            break;
        }
        SceSleep(1);
    } while (1);
    RSF_ON(pG->room_no, RSF_PL_FOUND);
    em = (cEm10*)GetEmPtrFromList(0x15);
    if (em) {
        em->setFindPL();
    }
    em = (cEm10*)GetEmPtrFromList(0x16);
    if (em) {
        em->setFindPL();
    }
    em = (cEm10*)GetEmPtrFromList(0x17);
    if (em) {
        em->setFindPL();
    }
    em = (cEm10*)GetEmPtrFromList(0x18);
    if (em) {
        em->setFindPL();
    }
    SceExit();
}

static void lockedTask()
{
    SndCall(6, 0x26, NULL, 0, 0, NULL);
    SceMesSet(0, 0, 1, 100, mesBottom());
    SceExit();
}

static void upCut()
{
    SceUpCut(1, 14, 40, UP_CUT_ATTR_CAMERA_STAYS);
    CamCtrl.Comeback(0);
    SceExit();
}

static void bgmTask()
{
    while (SceCkFindPL(NULL) != true) {
        SceSleep(1);
    }
    SndRoomStrStart(1, 3, true);
    while (SceCountEmAliveGanado()) {
        SceSleep(1);
    }
    SndRoomStrStop(3);
    SceExit();
}

/* The soldiers come; one of them runs up to the player. */
static void eventTask()
{
    RSF_ON(pG->room_no, RSF_EVENT_DONE);
    pWork->em[0].destroy();
    pWork->em[1].destroy();
    EmSetSub((EM_WRAP_NO)2, (EM_LIST_NO)0x1A, 0, pWork->em);
    EmSetSub((EM_WRAP_NO)3, (EM_LIST_NO)0x1B, 0, pWork->em);
    EmSetSub((EM_WRAP_NO)4, (EM_LIST_NO)0x1E, 0, pWork->em);
    EmSetSub((EM_WRAP_NO)5, (EM_LIST_NO)0x22, 0, pWork->em);
    EmSetSub((EM_WRAP_NO)6, (EM_LIST_NO)0x23, 0, pWork->em);
    EmSetSub((EM_WRAP_NO)7, (EM_LIST_NO)0x24, 0, pWork->em);
    EmSetSub((EM_WRAP_NO)8, (EM_LIST_NO)0x44, 0, pWork->em);
    EmSetSub((EM_WRAP_NO)9, (EM_LIST_NO)0x4C, 0, pWork->em);
    pWork->boss.setNoSuspend(true);
    pWork->em[2].setNoSuspend(true);
    pWork->em[3].setNoSuspend(true);
    pWork->em[4].setNoSuspend(true);
    pWork->em[5].setNoSuspend(true);
    pWork->em[6].setNoSuspend(true);
    pWork->em[7].setNoSuspend(true);
    pWork->em[8].setNoSuspend(true);
    pWork->em[9].setNoSuspend(true);
    SceEventStart(false);
    SndStrReq(1, 0x116, 0x80000003, 0, 0, 0.0f);
    CamCtrl.CutCall(29);
    {
        Vec em_pos = { -8150.0f, 0.0f, 5330.0f };
        pWork->em[6].setGoto(&em_pos, 15);
        while (pWork->em[6].ckGoto()) {
            SceSleep(1);
        }
        pWork->em[6].setGoto(&pPL->pos, 8);
        while (pWork->em[6].ckGoto() == 8) {
            SceSleep(1);
        }
        Vec boss_pos = { -14177.0f, 2709.0f, 33600.0f };
        pWork->boss.setGoto(&boss_pos, 15);
    }
    pWork->em[2].setFindPL();
    pWork->em[3].setFindPL();
    pWork->em[4].setFindPL();
    pWork->em[5].setFindPL();
    pWork->em[7].setFindPL();
    pWork->em[8].setFindPL();
    pWork->em[9].setFindPL();
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    setPosAng(pPL, 12180.0f, 0.0f, -3295.0f, -1.25f);
    pWork->boss.setNoSuspend(false);
    pWork->em[2].setNoSuspend(false);
    pWork->em[3].setNoSuspend(false);
    pWork->em[4].setNoSuspend(false);
    pWork->em[5].setNoSuspend(false);
    pWork->em[6].setNoSuspend(false);
    pWork->em[7].setNoSuspend(false);
    pWork->em[8].setNoSuspend(false);
    pWork->em[9].setNoSuspend(false);
    setPosAng(&pWork->boss, -14177.0f, 2709.0f, 33600.0f, 2.91f);
    pWork->boss.setRno(1, 0, 0, 0);
    SceExit();
}

static void soldierTask()
{
    SceSleep(1);
    pWork->em[2].setFindPL();
    pWork->em[3].setFindPL();
    pWork->em[4].setFindPL();
    pWork->em[5].setFindPL();
    pWork->em[6].setFindPL();
    pWork->em[7].setFindPL();
    pWork->em[8].setFindPL();
    pWork->em[9].setFindPL();
    if (RSF_CK(pG->room_no, RSF_EM_SET)) {
        pWork->em[10].setFindPL();
        pWork->em[11].setFindPL();
        pWork->em[12].setFindPL();
    }
    if (!RSF_CK(pG->room_no, RSF_BOSS_DEAD)) {
        if (pG->room_no_old == 0x506) {
            setPosAng(&pWork->boss, -12484.0f, 676.0f, 14025.0f, -0.16f);
        } else {
            setPosAng(&pWork->boss, -14177.0f, 2709.0f, 33600.0f, 2.91f);
        }
        pWork->boss.setRno(1, 0, 0, 0);
    }
    SceExit();
}

/* His body stays, and the player can look at it. */
static void bossDeadTask(cEm* em)
{
    if (em && em != errEm) {
        em->setNoSuspend(0);
    }
    while (em->checkStatus(EM_STATUS_5)) {
        SceSleep(1);
    }
    RSF_ON(pG->room_no, RSF_BOSS_DEAD);
    Vec area[4];
    area[0].x = 750.0f;
    area[0].y = 0.0f;
    area[0].z = -750.0f;
    area[1].x = 750.0f;
    area[1].y = 0.0f;
    area[1].z = 750.0f;
    area[2].x = -750.0f;
    area[2].y = 0.0f;
    area[2].z = 750.0f;
    area[3].x = -750.0f;
    area[3].y = 0.0f;
    area[3].z = -750.0f;
    SceAtCreateExecAt(em, area, 1000.0f, 1, 8, 1, 1, area[0].y, area[0].y, 1, SCE_LEVEL_ANY, (void*)bossMesTask, NULL, 2);
    SceExit();
}

static void bossMesTask()
{
    cEm* em = pWork->boss.getPtr();
    if (em == NULL) {
        SceExit();
    }
    CamCtrl.StartLookDownEm(em);
    SceEventStart(true);
    em->setNoSuspend(1);
    SceMesSet(0x17, 0x20, 1, 100, mesBottom());
    SceEventEnd(0);
    CamCtrl.EndLookDownEm();
    SceExit();
}

static void enemyTask()
{
    RSF_ON(pG->room_no, RSF_EM_SET);
    EmFarDelete(6, (EM_WRAP_NO)13, 1, pWork->em);
    switch (SceCountEmAlive(0x44, -1)) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        EmSetSub((EM_WRAP_NO)10, (EM_LIST_NO)0x2A, 0, pWork->em);
        SceSleep(1);
    case 7:
        EmSetSub((EM_WRAP_NO)11, (EM_LIST_NO)0x2B, 0, pWork->em);
        SceSleep(1);
    case 8:
        EmSetSub((EM_WRAP_NO)12, (EM_LIST_NO)0x4D, 0, pWork->em);
        break;
    }
    SceExit();
}
