/* Room 510: Leon fights in the distance */
#include "flag_rsf.h"
#include "EtcModel.h"
#include "atari.h"
#include "em.h"
#include "em_door.h"
#include "em_set.h"
#include "em_wrap.h"
#include "event.h"
#include "global.h"
#include "main_mem.h"
#include "math.h"
#include "model.h"
#include "pl_subleon.h"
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

/* What the game remembers of this room. */
enum R510_SAVE_FLAG {
    RSF_EVENT_S00_DONE = 0,
    RSF_EM_SET_0 = 1,
    RSF_EM_SET_1 = 2,
    RSF_EM_SET_2 = 3,
};

/* What holds until the player leaves. */
enum R510_ROOM_FLAG {
    RMF_DOOR_MES_DONE = 0,
    RMF_EVENT_END = 1,
    RMF_LEON_ON_TOP = 2,             /* he shoots from the second place */
};

struct R510_WORK {
    cEmWrap em[11];                  /* 0x00 */
    cSat* sat[3];                    /* 0x84 */
    cSat* eat[3];                    /* 0x90 */
    u8 field_0x9c[4];                /* 0x9C */
    cSubSubLeon* leon;                  /* 0xA0 */
    u8 field_0xa4[4];                /* 0xA4 */
};

static R510_WORK* pWork;

static void enemyTask();
static void doorMesTask();
static void shotTask(int no);
static void leonTask();
static void leonShotTask();
static void eventS00();

void R510Init()
{
    pWork = (R510_WORK*)mem_calloc(sizeof(R510_WORK), NULL, 0, true, 13, 16);
    EmReadSearch(GetEmIdFromList(225), NULL, 0);

    Vec sat_pos = { 0.0f, 0.0f, 0.0f };
    Vec sat_ang = { 0.0f, 0.0f, 0.0f };
    for (int i = 0; i < 3; i++) {
        pWork->sat[i] = NULL;
        pWork->eat[i] = NULL;
    }
    pWork->sat[0] = SatMgr.create(DataAdr(pG->room_data, 5), 0, &sat_pos, &sat_ang, 1);
    pWork->sat[1] = SatMgr.create(DataAdr(pG->room_data, 5), 0, &sat_pos, &sat_ang, 2);
    pWork->sat[2] = SatMgr.create(DataAdr(pG->room_data, 5), 0, &sat_pos, &sat_ang, 3);
    pWork->eat[1] = EatMgr.create(DataAdr(pG->room_data, 18), 0, &sat_pos, &sat_ang, 1);
    pWork->eat[2] = EatMgr.create(DataAdr(pG->room_data, 18), 0, &sat_pos, &sat_ang, 2);
    cObj* obj = SmdGetObjPtr(24);
    cObj* obj2 = SmdGetObjPtr(25);
    if (obj) {
        obj->setPos(obj->pos.x, 3500.0f, obj->pos.z);
    }
    if (obj2) {
        obj2->setAng(obj2->ang.x, obj2->ang.y, PI / 2);
    }
    if (pWork->sat[0]) {
        pWork->sat[0]->flag &= ~4;
    }
    if (pWork->sat[1]) {
        pWork->sat[1]->flag |= 4;
    }
    if (pWork->sat[2]) {
        pWork->sat[2]->flag |= 4;
    }
    if (pWork->eat[1]) {
        pWork->eat[1]->flag |= 4;
    }
    if (pWork->eat[2]) {
        pWork->eat[2]->flag |= 4;
    }
    if (!RSF_CK(pG->room_no, RSF_EVENT_S00_DONE)) {
        EmReadSearch(2, NULL, 0);
        SceExec(SCE_TASK_ANY, (void*)leonTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)eventS00, NULL, 1);
    } else {
        SceExec(SCE_TASK_ANY, (void*)leonShotTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    SceExec(SCE_TASK_ANY, (void*)enemyTask, NULL, 0, SCE_PRIORITY_2, NULL);

    cEmDoor* door;
    getRoomEtcDoor(15, &door, 1);
    if (door) {
        door->setLock(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), 0, 0);
    }
    SceExec(SCE_TASK_ANY, (void*)doorMesTask, NULL, 0, SCE_PRIORITY_2, NULL);
}

void R510Main()
{
}

static void enemyTask()
{
    for (;;) {
        if (Flg_ck(pG->loop_flag, 0)) {
            if (!RSF_CK(pG->room_no, RSF_EM_SET_0)) {
                RSF_ON(pG->room_no, RSF_EM_SET_0);
                EmSetSub((EM_WRAP_NO)3, (EM_LIST_NO)225, 0, pWork->em);
                SceSleep(1);
                EmSetSub((EM_WRAP_NO)6, (EM_LIST_NO)233, 0, pWork->em);
                SceSleep(1);
                EmSetSub((EM_WRAP_NO)7, (EM_LIST_NO)234, 0, pWork->em);
                SceSleep(1);
                EmSetSub((EM_WRAP_NO)8, (EM_LIST_NO)245, 0, pWork->em);
                SceSleep(1);
            }
            if (!RSF_CK(pG->room_no, RSF_EM_SET_1) && pPL->ang.y > 0.0f && pPL->ang.y < 3.14) {
                RSF_ON(pG->room_no, RSF_EM_SET_1);
                EmSetSub((EM_WRAP_NO)4, (EM_LIST_NO)229, 0, pWork->em);
                SceSleep(1);
                EmSetSub((EM_WRAP_NO)5, (EM_LIST_NO)230, 0, pWork->em);
                SceSleep(1);
            }
        }
        if (Flg_ck(pG->loop_flag, 1) && !RSF_CK(pG->room_no, RSF_EM_SET_2)) {
            RSF_ON(pG->room_no, RSF_EM_SET_2);
            EmSetSub((EM_WRAP_NO)9, (EM_LIST_NO)237, 0, pWork->em);
            SceSleep(1);
            EmSetSub((EM_WRAP_NO)10, (EM_LIST_NO)246, 0, pWork->em);
            SceSleep(1);
        }
        SceSleep(1);
    }
}

static void doorMesTask()
{
    for (;;) {
        if (!RMF_CK(RMF_DOOR_MES_DONE)) {
            if (SceCheckEventStart() == true && Flg_ck(pG->loop_flag, 3)) {
                RMF_ON(RMF_DOOR_MES_DONE);
                SceMesSet(0, 0, 1, 100, mesBottom());
            }
            SceSleep(1);
            continue;
        }
        if (!Flg_ck(pG->loop_flag, 2)) {
            RMF_OFF(RMF_DOOR_MES_DONE);
        }
        SceSleep(1);
    }
}

/* Some shots one after the other, from one of two places */
static void shotTask(int no)
{
    int wait = 0;
    int count = 0;
    int num = (u8)(Rnd() % 3) + 5;
    Vec pos = { 63880.0f, 0.0f, 16750.0f };
    Vec pos2 = { 52460.0f, 3500.0f, 10250.0f };

    for (;;) {
        wait--;
        if (wait <= 0) {
            if (no == 0) {
                SndCall(6, 6, &pos, 0, 0, NULL);
            }
            if (no == 1) {
                SndCall(6, 6, &pos2, 0, 0, NULL);
            }
            wait = 3;
            count++;
        }
        if (count >= num) {
            break;
        }
        SceSleep(1);
    }
    SceExit();
}

/* Leon fights in the distance. */
static void leonTask()
{
    int wait;

    if (pG->pl_type != 2) {
        SceExit();
    }
    SceSleep(10);
    wait = 0;
    for (;;) {
        wait--;
        if (wait <= 0) {
            SceExec(SCE_TASK_ANY, (void*)shotTask, NULL, 0, SCE_PRIORITY_2, NULL);
            wait = (u8)(Rnd() % 30) + 50;
        }
        if (RMF_CK(RMF_EVENT_END)) {
            break;
        }
        SceSleep(1);
    }
    EmReadSearch(2, NULL, 0);
    pWork->leon = (cSubSubLeon*)EmMgr.create(2);
    Vec pos = { 63955.0f, 0.0f, 16521.0f };
    setPosAng(pWork->leon, pos, -2.41f);
    pWork->em[0].setPtr(220, -1, false);
    pWork->em[1].setPtr(221, -1, false);
    pWork->em[2].setPtr(222, -1, false);
    cEm* em = pWork->em[0].getPtr();
    if (em) {
        em->em_flag |= 0x40;
    }
    em = pWork->em[1].getPtr();
    if (em) {
        em->em_flag |= 0x40;
    }
    em = pWork->em[2].getPtr();
    if (em) {
        em->em_flag |= 0x40;
    }
    while (!pWork->leon->flag.check(4)) {
        SceSleep(1);
    }
    RMF_ON(RMF_LEON_ON_TOP);
    wait = 0;
    for (;;) {
        wait--;
        if (wait <= 0) {
            SceExec(SCE_TASK_ANY, (void*)shotTask, (void*)1, 0, SCE_PRIORITY_2, NULL);
            wait = (u8)(Rnd() % 30) + 50;
        }
        pWork->leon->setPos(53360.0f, 3500.0f, 10540.0f);
        SceSleep(1);
    }
}

static void leonShotTask()
{
    int wait;

    pWork->em[0].setPtr(220, -1, false);
    pWork->em[1].setPtr(221, -1, false);
    pWork->em[2].setPtr(222, -1, false);
    pWork->em[0].destroy();
    pWork->em[1].destroy();
    pWork->em[2].destroy();
    SceSleep(10);
    wait = 0;
    for (;;) {
        wait--;
        if (wait <= 0) {
            SceExec(SCE_TASK_ANY, (void*)shotTask, (void*)1, 0, SCE_PRIORITY_2, NULL);
            wait = (u8)(Rnd() % 30) + 50;
        }
        SceSleep(1);
    }
}

static void eventS00()
{
    if (RSF_CK(pG->room_no, RSF_EVENT_S00_DONE)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_EVENT_S00_DONE);
    SceAtSetEnable(3, false);
    EvtMgr.EvtReadExec("event/evd/r510s00.evd", 0, 0);
    EvtMgr.EvtPosSet(57134.0f, 3500.0f, 24884.0f, 2.46f);
    RMF_ON(RMF_EVENT_END);
    SndRoomStrStart(1, 0, true);
    SceExit();
}
