/* Room 507: the barn; the scene begins when nobody fights and the barn is empty */
#include "fade_white.h"
#include "flag_rsf.h"
#include "noname.h"
#include "EtcModel.h"
#include "em.h"
#include "em_door.h"
#include "em_hit.h"
#include "em_rack.h"
#include "em_set.h"
#include "em_wrap.h"
#include "event.h"
#include "fade.h"
#include "game.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "math.h"
#include "model.h"
#include "player.h"
#include "ps2snd.h"
#include "read.h"
#include "rnd.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"

/* What the game remembers of this room. */
enum R507_SAVE_FLAG {
    RSF_EVENT_DONE = 0,
    RSF_DOOR0_OPEN = 1,
    RSF_DOOR1_OPEN = 2,
    RSF_SAVED = 3,
    RSF_EVENT_EM_SET = 4,
    RSF_PL_FOUND = 5,
};

/* What holds until the player leaves. */
enum R507_ROOM_FLAG {
    RMF_WAS_IN_AREA1 = 2,
    RMF_BARN_EMPTY = 3,
};

struct R507_WORK {
    int bgm;                         /* 0x00: the music plays */
    cEmWrap em[6];                   /* 0x04: the first four stand there, the others come later */
    cEmWrap old_em[4];               /* 0x4C: whose place in em another one took */
    cEmWrap event_em[9];             /* 0x7C: after the scene */
    u16 em_flag;                     /* 0xE8: these of em were there */
    u16 again_flag;                  /* 0xEA: for these another one has come */
    u16 old_flag;                    /* 0xEC: these of old_em are used */
    s16 time;                        /* 0xEE */
    s16 again_num;                   /* 0xF0 */
};

static R507_WORK* pWork;

static void initPlaces();
static void checkEm();
static void checkEmAgain();
static void setEnemy(int no, int list, u32 dis);
static void deleteOldEm();
static void checkBarnEm();
static void moveDoor(int no, int opened);
static void doorOpened(int no);
static void doorOpen(int no);
static void placeTask();
static void eventTask();
static void enemyTask();
static void eventStartTask();
static void bgmTask(int on);
static void eventEmTask();
static void findTask();
static void setAnimal();

void R507Init()
{
    cEmDoor* door;
    cEmRack* rack;

    pWork = (R507_WORK*)mem_calloc(sizeof(R507_WORK), NULL, 0, true, 13, 16);
    initPlaces();
    EmReadSearch(0x12, NULL, 0);
    if (!RSF_CK(pG->room_no, RSF_EVENT_DONE)) {
        SceExec(SCE_TASK_ANY, (void*)placeTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SceAtDataSet_exec(20, SCE_LEVEL_ANY, 0, (void*)eventTask, NULL, 1);
        SceAtDataSet_exec(24, SCE_LEVEL_ANY, 0, (void*)eventTask, NULL, 1);
        SceAtDataSet_exec(25, SCE_LEVEL_ANY, 0, (void*)eventStartTask, NULL, 1);
        SceExec(SCE_TASK_ANY, (void*)enemyTask, NULL, 0, SCE_PRIORITY_2, NULL);
        if (getRoomEtcDoor(8, &door, 1)) {
            door->setCloseLock();
        }
    } else {
        SceAtSetEnable(26, false);
        SceAtSetEnable(17, false);
        SceDestroyEm(0x10, 0x20);
        if (!RSF_CK(pG->room_no, RSF_EVENT_EM_SET)) {
            EmSetSub((EM_WRAP_NO)0, (EM_LIST_NO)0x96, 0, pWork->event_em);
            EmSetSub((EM_WRAP_NO)1, (EM_LIST_NO)0x97, 0, pWork->event_em);
            SceAtDataSet_exec(27, SCE_LEVEL_ANY, 0, (void*)eventEmTask, NULL, 1);
        } else {
            EmSetSub((EM_WRAP_NO)2, (EM_LIST_NO)0x84, 0, pWork->event_em);
            EmSetSub((EM_WRAP_NO)3, (EM_LIST_NO)0x86, 0, pWork->event_em);
            EmSetSub((EM_WRAP_NO)4, (EM_LIST_NO)0x87, 0, pWork->event_em);
            EmSetSub((EM_WRAP_NO)5, (EM_LIST_NO)0x88, 0, pWork->event_em);
            EmSetSub((EM_WRAP_NO)6, (EM_LIST_NO)0x98, 0, pWork->event_em);
            EmSetSub((EM_WRAP_NO)7, (EM_LIST_NO)0x89, 0, pWork->event_em);
            EmSetSub((EM_WRAP_NO)8, (EM_LIST_NO)0x8B, 0, pWork->event_em);
        }
        if (!RSF_CK(pG->room_no, RSF_PL_FOUND)) {
            SceAtDataSet_exec(28, SCE_LEVEL_ANY, 0, (void*)findTask, NULL, 1);
        } else {
            pWork->event_em[2].setFindPL();
            pWork->event_em[3].setFindPL();
            pWork->event_em[6].setFindPL();
            pWork->event_em[7].setFindPL();
            pWork->event_em[8].setFindPL();
        }
    }
    SceAtSetEnable(20, false);
    SceAtSetEnable(24, false);
    SceAtSetEnable(25, false);
    SceSetItemEvent(6, 0x85, RSF_DOOR0_OPEN, 6, (void*)doorOpen, (void*)doorOpened, (void*)0, false);
    SceSetItemEvent(7, 0x86, RSF_DOOR1_OPEN, 7, (void*)doorOpen, (void*)doorOpened, (void*)1, false);
    setAnimal();
    if (getRoomEtcRack(0, &rack, 1)) {
        rack->pos.x += 1800.0f;
        rack->setRange(0.0f, 0.0f, 0.0f, 0.0f);
    }
    Vec pos = { 33528.0f, -7745.0f, -10770.0f };
    Vec ang = { 0.0f, 2.75f, 0.0f };
    cEmHit* em = SetEmHit(DataAdr(pG->room_data, 36), DataAdr(pG->room_data, 37), &pos, &ang, 2);
    if (em) {
        em->setBeetle(DataAdr(pG->room_data, 38), DataAdr(pG->room_data, 40), DataAdr(pG->room_data, 39));
    }
    SceAtDataSet_exec(4, SCE_LEVEL_ANY, 0, (void*)bgmTask, (void*)1, 1);
    SceAtDataSet_exec(5, SCE_LEVEL_ANY, 0, (void*)bgmTask, (void*)0, 1);
}

void R507Main()
{
    if (!RSF_CK(pG->room_no, RSF_EVENT_DONE)) {
        pWork->time++;
        if (pWork->time > 60) {
            pWork->time = 1;
            deleteOldEm();
        }
    }
}

static void initPlaces()
{
    SceAtSetEnable(11, false);
    SceAtSetEnable(13, false);
    SceAtSetEnable(3, false);
    SceAtSetEnable(2, false);
    SceAtSetEnable(14, false);
    SceAtSetEnable(21, false);
    if (!RSF_CK(pG->room_no, RSF_EVENT_DONE)) {
        SceAtSetEnable(27, false);
        SceAtSetEnable(28, false);
    }
}

/* One of the first four is dead: another one comes for him. */
static void checkEm()
{
    int i;

    if ((pWork->em_flag & 0xF) != 0xF) {
        for (i = 0; i < 4; i++) {
            if ((pWork->em_flag & (1 << i)) == 0) {
                cEm* em = GetEmPtrFromList(i + 0x8D);
                if (em) {
                    pWork->em[i].setPtr(em, true);
                    pWork->em_flag |= 1 << i;
                }
            }
        }
        if ((pWork->em_flag & 0xF) != 0xF) {
            return;
        }
    }
    if ((pWork->em_flag & 0x30) != 0x30) {
        for (i = 0; i < 4; i++) {
            if ((pWork->again_flag & (1 << i)) == 0 && pWork->em[i].isActive() != true) {
                int no;
                if (!(pWork->em_flag & 0x30)) {
                    no = Rnd() & 1;
                } else if (pWork->em_flag & 0x10) {
                    no = 1;
                } else {
                    no = 0;
                }
                setEnemy(no + 4, no + 0x91, 15);
                pWork->em_flag |= 1 << (no + 4);
                pWork->again_flag |= 1 << i;
                break;
            }
        }
    }
}

/* One of the later two is dead: he comes again. */
static void checkEmAgain()
{
    if (pWork->em_flag & 0x30) {
        for (int i = 0; i < 2; i++) {
            if ((pWork->em_flag & (1 << (i + 4))) && pWork->em[i + 4].isActive() != true) {
                setEnemy(i + 4, i + 0x91, 15);
                pWork->again_num++;
                break;
            }
        }
    }
}

static void setEnemy(int no, int list, u32 dis)
{
    if (no >= 4) {
        int i;
        for (i = 0; i < 4; i++) {
            if ((pWork->old_flag & (1 << i)) == 0) {
                pWork->old_em[i] = pWork->em[no];
                pWork->old_flag |= 1 << i;
                break;
            }
        }
        if (i >= 4) {
            return;
        }
    }
    cEm* em = EmSetEvent(&pG->em_list[list]);
    if (em != errEm) {
        em->list_no = list;
        pWork->em[no].setPtr(em, true);
        pWork->em[no].setFlag(1);
        if (dis) {
            pWork->em[no].setGoto(&pPL->pos, dis);
        } else {
            pWork->em[no].setFindPL();
        }
    }
}

/* The dead ones whom nobody sees go away. */
static void deleteOldEm()
{
    for (int i = 0; i < 4; i++) {
        if (pWork->old_flag & (1 << i)) {
            if (pWork->old_em[i].isAlive() == true && pWork->old_em[i].isActive() == false && pWork->old_em[i].ckResetEnable()) {
                pWork->old_em[i].destroy();
                pWork->old_flag &= ~(1 << i);
            }
        }
    }
}

/* Is an enemy inside the barn? */
static void checkBarnEm()
{
    int num = 0;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* em = EmMgr.fastAt(i);
        if (em->id >= 0x10 && em->id <= 0x20) {
            if (em->isAlive()) {
                if (!em->checkStatus(EM_STATUS_5)) {
                    continue;
                }
                if (em->pos.x > 117527.0f && em->pos.x < 123447.0f && em->pos.z > -27359.0f && em->pos.z < -17213.0f) {
                    num++;
                }
            }
        }
    }
    if (num == 0) {
        RMF_ON(RMF_BARN_EMPTY);
    } else {
        RMF_OFF(RMF_BARN_EMPTY);
    }
}

/* The two wings of a door */
static void moveDoor(int no, int opened)
{
    cObj* right = NULL;
    cObj* left = NULL;

    switch (no) {
    case 0:
        left = SmdGetObjPtr(0x29);
        right = SmdGetObjPtr(0x2A);
        break;
    case 1:
        left = SmdGetObjPtr(0x2B);
        right = SmdGetObjPtr(0x2C);
        break;
    }
    if (left && right) {
        left->be_flag |= BE_MOVE;
        right->be_flag |= BE_MOVE;
        if (opened == 1) {
            left->parts->ang.y = RAD(-110.0f);
            right->parts->ang.y = RAD(110.0f);
        } else {
            SndCall(6, 0x1A, NULL, 0, 0, NULL);
            for (int i = 0; i < 30; i++) {
                if (left) {
                    left->parts->ang.y += RAD(-110.0f) / 30.0f;
                }
                if (right) {
                    right->parts->ang.y += RAD(110.0f) / 30.0f;
                }
                SceSleep(1);
            }
        }
    }
}

static void doorOpened(int no)
{
    moveDoor(no, 1);
    SceExit();
}

static void doorOpen(int no)
{
    moveDoor(no, 0);
}

/* The scene begins only while nobody fights and the barn is empty. */
static void placeTask()
{
    for (;;) {
        if (RSF_CK(pG->room_no, RSF_EVENT_DONE)) {
            SceAtSetEnable(20, false);
            SceAtSetEnable(24, false);
            SceAtSetEnable(25, false);
            break;
        }
        if (Flg_ck(pG->loop_flag, 1)) {
            if (!RMF_CK(RMF_WAS_IN_AREA1)) {
                if (RMF_CK(RMF_BARN_EMPTY)) {
                    SceAtSetEnable(20, true);
                } else {
                    SceAtSetEnable(20, false);
                }
            } else if (RMF_CK(RMF_WAS_IN_AREA1)) {
                if (RMF_CK(RMF_BARN_EMPTY)) {
                    SceAtSetEnable(24, true);
                    SceAtSetEnable(25, true);
                } else {
                    SceAtSetEnable(24, false);
                    SceAtSetEnable(25, false);
                }
            }
        }
        if (Flg_ck(pG->loop_flag, 1)) {
            RMF_ON(RMF_WAS_IN_AREA1);
        } else {
            RMF_OFF(RMF_WAS_IN_AREA1);
        }
        SceSleep(1);
    }
    SceExit();
}

static void eventTask()
{
    cEmDoor* door;

    if (RSF_CK(pG->room_no, RSF_EVENT_DONE)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_EVENT_DONE);
    SndRoomStrStop(3);
    SceEventStart(false);
    EvtMgr.EvtReadExec("event/evd/r507s00.evd", 0, 0);
    SceEventEnd(0);
    FadeOut(1, 0);
    SCF_ON(SCENARIO_FLAG_C1);
    SubScreenOpen((SS_OPEN_FLAG)2, (SS_ATTR_FLAG)1);
    if (getRoomEtcDoor(8, &door, 1)) {
        door->setNormal();
    }
    SceAtSetEnable(26, false);
    SceDestroyEm(0x10, 0x20);
    SceSleep(1);
    setEm(0x94, -1, true, true, true);
    SceSleep(1);
    setEm(0x95, -1, true, true, true);
    SceSleep(1);
    EmSetSub((EM_WRAP_NO)0, (EM_LIST_NO)0x96, 0, pWork->event_em);
    SceSleep(1);
    EmSetSub((EM_WRAP_NO)1, (EM_LIST_NO)0x97, 0, pWork->event_em);
    SceAtSetEnable(17, false);
    setPosAng(pPL, 119682.0f, -7720.0f, -26880.0f, 2.0f);
    RSF_ON(pG->room_no, RSF_SAVED);
    GameSave.save(pSaveData, -1);
    SceAtDataSet_exec(27, SCE_LEVEL_ANY, 0, (void*)eventEmTask, NULL, 1);
    SceAtSetEnable(27, true);
    SceAtDataSet_exec(28, SCE_LEVEL_ANY, 0, (void*)findTask, NULL, 1);
    SceAtSetEnable(28, true);
    SceExit();
}

/* Until the scene the enemies come again, six times. */
static void enemyTask()
{
    SceSleep(1);
    while (!RSF_CK(pG->room_no, RSF_EVENT_DONE)) {
        if (!Flg_ck(pG->loop_flag, 0) && pWork->again_num < 6) {
            checkEm();
            checkEmAgain();
        }
        checkBarnEm();
        SceSleep(1);
    }
    SceExit();
}

static void eventStartTask()
{
    SceExec(SCE_TASK_ANY, (void*)eventTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceAtSetEnable(25, false);
    SceExit();
}

static void bgmTask(int on)
{
    if (on == 1) {
        if (pWork->bgm == 0) {
            pWork->bgm = 1;
            SndRoomStrStart(1, 3, true);
        }
    } else {
        if (pWork->bgm == 1) {
            pWork->bgm = 0;
            SndRoomStrStop(3);
        }
    }
    SceExit();
}

/* The more enemies are left, the fewer new ones come. */
static void eventEmTask()
{
    RSF_ON(pG->room_no, RSF_EVENT_EM_SET);
    EmFarDelete(2, (EM_WRAP_NO)9, 1, pWork->event_em);
    switch (SceCountEmAlive(0x10, 0x20)) {
    case 0:
    case 1:
    case 2:
        EmSetSub((EM_WRAP_NO)2, (EM_LIST_NO)0x84, 0, pWork->event_em);
        SceSleep(1);
    case 3:
        EmSetSub((EM_WRAP_NO)3, (EM_LIST_NO)0x86, 0, pWork->event_em);
        SceSleep(1);
    case 4:
        EmSetSub((EM_WRAP_NO)4, (EM_LIST_NO)0x87, 0, pWork->event_em);
        SceSleep(1);
    case 5:
        EmSetSub((EM_WRAP_NO)5, (EM_LIST_NO)0x88, 0, pWork->event_em);
        SceSleep(1);
    case 6:
        EmSetSub((EM_WRAP_NO)6, (EM_LIST_NO)0x98, 0, pWork->event_em);
        SceSleep(1);
    case 7:
        EmSetSub((EM_WRAP_NO)7, (EM_LIST_NO)0x89, 0, pWork->event_em);
        SceSleep(1);
    case 8:
        EmSetSub((EM_WRAP_NO)8, (EM_LIST_NO)0x8B, 0, pWork->event_em);
        break;
    }
    SceExit();
}

static void findTask()
{
    RSF_ON(pG->room_no, RSF_PL_FOUND);
    pWork->event_em[2].setFindPL();
    pWork->event_em[3].setFindPL();
    pWork->event_em[6].setFindPL();
    pWork->event_em[7].setFindPL();
    pWork->event_em[8].setFindPL();
    SceExit();
}

static void setAnimal()
{
    EM_LIST list;

    list.ang_x = 0;
    list.ang_z = 0;
    list.id = 0x29;
    list.pos_x = 7772;
    list.pos_y = -574;
    list.pos_z = -2608;
    list.ang_y = -7918;
    list.type = 0;
    list.set_no = 1;
    list.em_flag = 0;
    list.character = 0;
    list.hp = 10;
    list.guard_r = 11;
    EmSetEvent(&list);
    list.id = 0x29;
    list.pos_x = 7723;
    list.pos_y = -574;
    list.pos_z = -2608;
    list.ang_y = -7918;
    list.type = 0;
    list.set_no = 1;
    list.em_flag = 0;
    list.character = 0;
    list.hp = 10;
    list.guard_r = 10;
    EmSetEvent(&list);
    list.id = 0x29;
    list.pos_x = 7902;
    list.pos_y = -574;
    list.pos_z = -2611;
    list.ang_y = -7918;
    list.type = 0;
    list.set_no = 1;
    list.em_flag = 0;
    list.character = 0;
    list.hp = 10;
    list.guard_r = 11;
    EmSetEvent(&list);
    list.id = 0x2E;
    list.pos_x = 11412;
    list.pos_y = -825;
    list.pos_z = -3360;
    list.ang_y = -3549;
    list.type = 1;
    list.set_no = 0;
    list.em_flag = 0;
    list.character = 0;
    list.hp = 1000;
    list.guard_r = 0;
    EmSetEvent(&list);
    list.id = 0x2E;
    list.pos_x = 11111;
    list.pos_y = -658;
    list.pos_z = -3526;
    list.ang_y = 15291;
    list.type = 0;
    list.set_no = 1;
    list.em_flag = 0;
    list.character = 0;
    list.hp = 1000;
    list.guard_r = 0;
    EmSetEvent(&list);
    list.id = 0x2E;
    list.pos_x = 10919;
    list.pos_y = -656;
    list.pos_z = -3286;
    list.ang_y = -9648;
    list.type = 1;
    list.set_no = 1;
    list.em_flag = 0;
    list.character = 0;
    list.hp = 1000;
    list.guard_r = 0;
    EmSetEvent(&list);
}
