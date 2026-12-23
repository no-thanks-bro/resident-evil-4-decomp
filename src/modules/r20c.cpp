/* Room 20c: the target that turns when the bell is shot, and the grating that falls behind the player */
#include "flag_rsf.h"
#include "new.h"
#include "light.h"
#include "EtcModel.h"
#include "angle.h"
#include "at_check.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "em_barred.h"
#include "em_door.h"
#include "em_hit.h"
#include "em_set.h"
#include "em_wrap.h"
#include "est.h"
#include "game.h"
#include "global.h"
#include "main_mem.h"
#include "motion.h"
#include "obj.h"
#include "player.h"
#include "ps2snd.h"
#include "read.h"
#include "room.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "stage.h"

/* What the game remembers of this room. */
enum R20C_SAVE_FLAG {
    RSF_TARGET_HIT = 0,              /* the way is open */
    RSF_AMBUSH_DONE = 3,
    RSF_BOX_OPEN = 4,
    RSF_FEW_EM = 6                   /* only one at a time is sent, for the easier games */
};

/* What holds until the player leaves. */
enum R20C_ROOM_FLAG {
    RMF_GRATING_DOWN = 0,
    RMF_TARGET_FRONT = 7,
    RMF_BELL_RUNG = 8
};

enum { R20C_EM_MAX = 11, R20C_ACTIVE_MAX = 2, R20C_SAT_MAX = 1 };

struct R20C_WORK {
    cEmWrap em[R20C_EM_MAX];         /* 0x00 */
    s32 active[R20C_ACTIVE_MAX];     /* 0x84: the numbers of those who attack */
    s32 active_num;                  /* 0x8C: how many have been sent */
    u8 field_0x90[0x4];              /* 0x90 */
    cSat* sat[R20C_SAT_MAX];         /* 0x94: of the grating */
    cSat* eat[R20C_SAT_MAX];         /* 0x98 */
    cEmHit* target[2];               /* 0x9C: the target on the way back: its board, its post */
    cEmHit* bell;                    /* 0xA4: what turns the target over */
    float grating_y;                 /* 0xA8: where the grating and the two doors stand when they are down */
    float door_y[2];                 /* 0xAC */
};

static R20C_WORK* pWork;

static void enemyBack();
static void gratingUp();
static void gratingDown(int is_lock);
static void ambush();
static void ambushEnd();
static cEmWrap* sendEnemy(int no);
static void sendTask();
static void targetSet(int is_front);
static void targetTurn(int is_front);
static void bellRing();
static void bellRingEnd();
static void targetInit();
static void targetTask();
static void targetHit();
static void barredOpened(u8 is_event);
static void barredEnd(u8 is_event);
static void setOpenedBox();
static void openBox();
static void strTask();

Vec pos203 = { 35700.0f, 3500.0f, 17000.0f };
Vec pos204 = { 34000.0f, 3500.0f, 10250.0f };
Vec pos210 = { 26700.0f, 3500.0f, 14400.0f };
Vec pos213 = { 30300.0f, 3500.0f, 18100.0f };
Vec pos217 = { 31890.0f, 3500.0f, 16622.0f };
Vec pos_plst = { 32000.0f, 3500.0f, 16100.0f };
Vec pos_pled = { 30380.0f, 3500.0f, 15900.0f };
Vec ang_plst = { 0.0f, 1.27f, 0.0f };
Vec ang_pled = { 0.0f, 1.27f, 0.0f };

/* In this order the enemies are sent */
static int send_order[6] = { 4, 9, 7, 5, 8, 6 };

#define GRATING_HEIGHT 4000.0f

void R20cInit()
{
    pWork = (R20C_WORK*)mem_calloc(sizeof(R20C_WORK), NULL, 0, true, 13, 16);
    cObj* obj = SmdGetObjPtr(8);
    if (obj) {
        pWork->bell = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &obj->pos, NULL, 1);
        if (pWork->bell) {
            YarareInitCube(pWork->bell, 0.0f, -100.0f, 0.0f, 100.0f, 200.0f, 100.0f, 0, 1);
        }
    }
    targetInit();
    if (checkEmListNo(pG->room_no) == 3 && !STA_CK(STATUS_FLAG_65)) {
        EmReadSearch(GetEmIdFromList(0xCB), NULL, 0);
    }
    obj = SmdGetObjPtr(6);
    if (obj) {
        Vec pos = { 0.0f, 0.0f, 0.0f };
        Vec ang = { 0.0f, 0.0f, 0.0f };

        for (int i = 0; i < R20C_SAT_MAX; i++) {
            pWork->sat[i] = NULL;
            pWork->eat[i] = NULL;
        }
        pWork->sat[0] = SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 1);
        pWork->eat[0] = EatMgr.create(DataAdr(pG->room_data, 18), 0, &pos, &ang, 1);
        gratingUp();
        if (RSF_CK(pG->room_no, RSF_AMBUSH_DONE)) {
            gratingDown(false);
            SndBgmTblSet(0x20C, 2);
            SceExec(SCE_TASK_ANY, (void*)strTask, NULL, 0, SCE_PRIORITY_2, NULL);
            if (checkEmListNo(pG->room_no) == 3 && !STA_CK(STATUS_FLAG_65)) {
                SceExec(SCE_TASK_ANY, (void*)enemyBack, NULL, 0, SCE_PRIORITY_2, NULL);
            }
        } else {
            SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)ambush, NULL, 1);
            SndBgmTblSet(0x20C, 0);
            SndRoomStrStart(1, 0, true);
        }
        obj->matUpdate();
    }
    SceSetItemEvent(10, 0x85, RSF_BOX_OPEN, 0xD, (void*)openBox, (void*)setOpenedBox, NULL, false);
}

void R20cMain()
{
    if (!RSF_CK(pG->room_no, RSF_TARGET_HIT) && !RMF_CK(RMF_BELL_RUNG) && pWork->bell && pWork->bell->ckStatus() == 1) {
        SceExec(SCE_TASK_ANY, (void*)bellRing, NULL, 0, SCE_PRIORITY_2, NULL);
    }
}

/* One enemy is there again when the player comes back later. */
static void enemyBack()
{
    cEmDoor* door0;
    cEmDoor* door1;

    SceSleep(1);
    if (RSF_CK(pG->room_no, 5)) {
        pWork->em[10].setEm(0xEF, -1, false, true, true);
    } else {
        pWork->em[4].setEm(0xD6, -1, false, true, true);
    }
    sendEnemy(0);
    getRoomEtcDoor(13, &door0, 1);
    getRoomEtcDoor(14, &door1, 1);
    if (door0) {
        door0->setDowned(0);
    }
    if (door1) {
        door1->setDowned(0);
    }
    SceExit();
}

/* The grating and the two doors in it hang above the passage. */
static void gratingUp()
{
    cEmDoor* door0;
    cEmDoor* door1;
    cObj* grating = SmdGetObjPtr(6);

    getRoomEtcDoor(13, &door0, 1);
    getRoomEtcDoor(14, &door1, 1);
    if (grating) {
        pWork->grating_y = grating->pos.y;
        grating->setPos(grating->pos.x, grating->pos.y + GRATING_HEIGHT, grating->pos.z);
    }
    if (door0) {
        pWork->door_y[0] = door0->pos.y;
        door0->setPos(door0->pos.x, door0->pos.y + GRATING_HEIGHT, door0->pos.z);
        door0->motion.calc_pos = door0->pos;
    }
    if (door1) {
        pWork->door_y[1] = door1->pos.y;
        door1->setPos(door1->pos.x, door1->pos.y + GRATING_HEIGHT, door1->pos.z);
        door1->motion.calc_pos = door1->pos;
    }
    if (pWork->sat[0]) {
        pWork->sat[0]->flag &= ~0x4;
    }
    if (pWork->eat[0]) {
        pWork->eat[0]->flag &= ~0x4;
    }
}

static void gratingDown(int is_lock)
{
    cEmDoor* door0;
    cEmDoor* door1;

    if (RMF_CK(RMF_GRATING_DOWN)) {
        return;
    }
    RMF_ON(RMF_GRATING_DOWN);
    cObj* grating = SmdGetObjPtr(6);
    getRoomEtcDoor(13, &door0, 1);
    getRoomEtcDoor(14, &door1, 1);
    if (grating) {
        grating->setPos(grating->pos.x, pWork->grating_y, grating->pos.z);
    }
    if (door0) {
        door0->setPos(door0->pos.x, pWork->door_y[0], door0->pos.z);
        door0->motion.calc_pos = door0->pos;
    }
    if (door1) {
        door1->setPos(door1->pos.x, pWork->door_y[1], door1->pos.z);
        door1->motion.calc_pos = door1->pos;
    }
    if (is_lock == true) {
        if (door0) {
            door0->setLock(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), 0, 1);
        }
        if (door1) {
            door1->setLock(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), 0, 1);
        }
    }
    if (pWork->sat[0]) {
        pWork->sat[0]->flag |= 0x4;
    }
    if (pWork->eat[0]) {
        pWork->eat[0]->flag |= 0x4;
    }
}

/* The grating falls behind the player, and the enemies come out. */
static void ambush()
{
    cEmDoor* door0;
    cEmDoor* door1;
    cObj* grating = SmdGetObjPtr(6);
    int i;

    getRoomEtcDoor(13, &door0, 1);
    getRoomEtcDoor(14, &door1, 1);
    if (RSF_CK(pG->room_no, RSF_AMBUSH_DONE)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_AMBUSH_DONE);
    SceAtSetEnable(3, false);
    if (pG->rank < 4 || isEasy() == true) {
        RSF_ON(pG->room_no, RSF_FEW_EM);
    }
    pWork->em[1].setEm(0xCC, -1, false, true, true);
    pWork->em[0].setEm(0xCB, -1, false, true, true);
    pWork->em[3].setEm(0xD5, -1, false, true, true);
    pWork->em[2].setEm(0xD2, -1, false, true, true);
    pWork->em[4].setEm(0xD6, -1, false, true, true);
    pWork->em[5].setEm(0xD7, -1, false, true, true);
    pWork->em[6].setEm(0xD8, -1, false, true, true);
    pWork->em[7].setEm(0xD9, -1, false, true, true);
    pWork->em[8].setEm(0xDA, -1, false, true, true);
    pWork->em[9].setEm(0xEE, -1, false, true, true);
    pWork->em[10].setEm(0xEF, -1, false, true, true);
    SndRoomStrStop(3);
    SndBgmTblSet(0x20C, 1);
    SndRoomStrStart(1, 0, true);
    SceExec(SCE_TASK_ANY, (void*)strTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceEventStart(false);
    SceSetEventCancel(true, (void*)ambushEnd, NULL, -1, true);
    CamCtrl.CutCall(6);
    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 0, 1, 0, NULL, NULL);
    pPL->beginEvent(0);
    pPL->setNoSuspend(1);
    pPL->setPos(pos_plst);
    pPL->setAng(ang_plst);
    MotionSetCore(pPL, &pPL->motion, (void*)DataAdr(pG->room_data, 33), NULL, 0, 1, 0);
    SndCall(6, 0, &pPL->pos, 0, 0, NULL);
    for (i = 0; i < 20; i++) {
        if (grating) {
            grating->setPos(grating->pos.x, pWork->grating_y + GRATING_HEIGHT - i * GRATING_HEIGHT / 20.0f, grating->pos.z);
        }
        if (door0) {
            door0->setPos(door0->pos.x, pWork->door_y[0] + GRATING_HEIGHT - i * GRATING_HEIGHT / 20.0f, door0->pos.z);
            door0->motion.calc_pos = door0->pos;
        }
        if (door1) {
            door1->setPos(door1->pos.x, pWork->door_y[1] + GRATING_HEIGHT - i * GRATING_HEIGHT / 20.0f, door1->pos.z);
            door1->motion.calc_pos = door1->pos;
        }
        SceSleep(1);
    }
    SndCall(6, 1, &pPL->pos, 0, 0, NULL);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    pPL->setPos(pos_pled);
    pPL->setAng(ang_pled);
    MotionSetCore(pPL, &pPL->motion, (void*)PlData(50), NULL, 0, 4, 0);
    gratingDown(true);
    CamCtrl.CutCall(7);
    pWork->em[1].setGoto(&pos204, 1);
    pWork->em[1].setNoSuspend(true);
    pWork->em[0].setGoto(&pos203, 1);
    pWork->em[0].setNoSuspend(true);
    SceSleep(50);
    CamCtrl.CutCall(8);
    pWork->em[2].setGoto(&pos210, 1);
    pWork->em[2].setNoSuspend(true);
    pWork->em[3].setGoto(&pos213, 1);
    pWork->em[3].setNoSuspend(true);
    SceSleep(50);
    CamCtrl.CutCall(9);
    pWork->active_num = 0;
    int num = R20C_ACTIVE_MAX;
    if (RSF_CK(pG->room_no, RSF_FEW_EM)) {
        num = 1;
    }
    for (i = 0; i < num; i++) {
        sendEnemy(i)->setNoSuspend(true);
    }
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    ambushEnd();
}

static void ambushEnd()
{
    gratingDown(true);
    SndCall(6, 8, &pPL->pos, 0, 0, NULL);
    pPL->setPos(pos_pled);
    pPL->setAng(ang_pled);
    pWork->em[1].setNoSuspend(false);
    pWork->em[0].setNoSuspend(false);
    pWork->em[3].setNoSuspend(false);
    pWork->em[2].setNoSuspend(false);
    pWork->em[4].setNoSuspend(false);
    pWork->em[5].setNoSuspend(false);
    pWork->em[6].setNoSuspend(false);
    pWork->em[7].setNoSuspend(false);
    pWork->em[8].setNoSuspend(false);
    pWork->em[9].setNoSuspend(false);
    pWork->em[10].setNoSuspend(false);
    pWork->em[1].setGoto(&pos204, 1);
    pWork->em[0].setGoto(&pos203, 1);
    pWork->em[3].setGoto(&pos213, 1);
    pWork->em[2].setGoto(&pos210, 1);
    pWork->active_num = 0;
    int num = R20C_ACTIVE_MAX;
    if (RSF_CK(pG->room_no, RSF_FEW_EM)) {
        num = 1;
    }
    for (int i = 0; i < num; i++) {
        sendEnemy(i);
    }
    if (!RSF_CK(pG->room_no, RSF_FEW_EM)) {
        SceExec(SCE_TASK_ANY, (void*)sendTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    SceEventEnd(0);
    SceExit();
}

/* The next enemy goes for the player. */
static cEmWrap* sendEnemy(int no)
{
    int em_no = send_order[pWork->active_num];
    cEmWrap* em = &pWork->em[em_no];

    if (em) {
        em->setFlag(1);
    }
    pWork->active[no] = em_no;
    pWork->active_num++;
    return em;
}

/* Twelve seconds after one of the two has died, the next one is sent. */
static void sendTask()
{
    SceSleep(1);

    int num = R20C_ACTIVE_MAX;
    for (;;) {
        int is_all = true;
        int no = 0;
        int i;

        do {
            i = 0;
            do {
                if (!pWork->em[pWork->active[i]].isActive()) {
                    is_all = false;
                    no = i;
                    break;
                }
                i++;
            } while (i < num);
            SceSleep(1);
        } while (is_all);
        for (i = 0; i < 360; i++) {
            SceSleep(1);
        }
        sendEnemy(no);
        if (pWork->active_num >= 6) {
            SceExit();
        }
        SceSleep(1);
    }
}

static void targetSet(int is_front)
{
    cObj* board = SmdGetObjPtr(7);
    cObj* post = SmdGetObjPtr(9);

    if (!board || !post) {
        return;
    }
    if (is_front == true) {
        board->setAng(board->ang.x, board->ang.y, 0.0f);
        post->setAng(post->ang.x, post->ang.y, 0.0f);
        RMF_ON(RMF_TARGET_FRONT);
        if (pWork->target[0]) {
            pWork->target[0]->hp = 1;
        }
        if (pWork->target[1]) {
            pWork->target[1]->hp = 1;
        }
        SceAtSetEnable(9, false);
    } else {
        board->setAng(board->ang.x, board->ang.y, PI);
        post->setAng(post->ang.x, post->ang.y, PI);
        RMF_OFF(RMF_TARGET_FRONT);
        if (pWork->target[0]) {
            pWork->target[0]->hp = 0;
        }
        if (pWork->target[1]) {
            pWork->target[1]->hp = 0;
        }
        SceAtSetEnable(9, true);
    }
}

/* The target turns to the player or away from him. */
static void targetTurn(int is_front)
{
    cObj* board = SmdGetObjPtr(7);
    cObj* post = SmdGetObjPtr(9);

    if (!board || !post) {
        return;
    }
    if (is_front == true) {
        SndCall(6, 3, &board->pos, 0, 0, NULL);
        if (RMF_CK(RMF_TARGET_FRONT)) {
            board->setAng(board->ang.x, board->ang.y, 0.0f);
            post->setAng(post->ang.x, post->ang.y, 0.0f);
            return;
        }
        RMF_ON(RMF_TARGET_FRONT);
        while (board->ang.z >= 0.0f) {
            board->setAng(board->ang.x, board->ang.y, board->ang.z - 5.0f * PI / 180.0f);
            post->setAng(post->ang.x, post->ang.y, post->ang.z - 5.0f * PI / 180.0f);
            SceSleep(1);
        }
        targetSet(is_front);
    } else {
        SndCall(6, 4, &board->pos, 0, 0, NULL);
        if (!RMF_CK(RMF_TARGET_FRONT)) {
            board->setAng(board->ang.x, board->ang.y, PI);
            post->setAng(post->ang.x, post->ang.y, PI);
            return;
        }
        RMF_OFF(RMF_TARGET_FRONT);
        while (board->ang.z <= PI) {
            board->setAng(board->ang.x, board->ang.y, board->ang.z + 20.0f * PI / 180.0f);
            post->setAng(post->ang.x, post->ang.y, post->ang.z + 20.0f * PI / 180.0f);
            SceSleep(1);
        }
        targetSet(is_front);
    }
}

/* A shot at the bell turns the target to the front. */
static void bellRing()
{
    if (RSF_CK(pG->room_no, RSF_TARGET_HIT)) {
        SceExit();
    }
    if (RMF_CK(RMF_BELL_RUNG)) {
        SceExit();
    }
    RMF_ON(RMF_BELL_RUNG);
    cObj* obj = SmdGetObjPtr(8);
    if (obj) {
        SndCall(6, 2, &obj->pos, 0, 0, NULL);
    }
    SceEventStart(true);
    SceSetEventCancel(true, (void*)bellRingEnd, NULL, -1, true);
    CamCtrl.CutCall(11);
    targetTurn(true);
    SceSleep(10);
    SceSetEventCancel(false, NULL, NULL, -1, true);
    bellRingEnd();
}

static void bellRingEnd()
{
    targetSet(true);
    SceExec(SCE_TASK_ANY, (void*)targetTask, NULL, 0, SCE_PRIORITY_2, NULL);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static void targetInit()
{
    if (RSF_CK(pG->room_no, RSF_TARGET_HIT)) {
        barredOpened(false);
        targetSet(true);
        SmdSetTrans(9, 0);
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 2, 1, 0, NULL, NULL);
        return;
    }

    cEmBarred* barred;
    getRoomEtcBarred(0, &barred, 1);
    if (barred) {
        barred->setClosed();
    }
    SceAtDataSet_exec(9, SCE_LEVEL_ANY, 0, (void*)bellRing, NULL, 1);
    cObj* obj = SmdGetObjPtr(7);
    if (obj) {
        pWork->target[0] = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &obj->pos, NULL, 1);
        if (pWork->target[0]) {
            YarareInitCube(pWork->target[0], 0.0f, 0.0f, -300.0f, 150.0f, 450.0f, 200.0f, 0, 1);
        }
        pWork->target[1] = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &obj->pos, NULL, 1);
        if (pWork->target[1]) {
            YarareInitCube(pWork->target[1], 0.0f, -850.0f, 0.0f, 50.0f, 1700.0f, 1100.0f, 0, 1);
        }
    }
    obj = SmdGetObjPtr(9);
    if (obj) {
        obj->ot_kind = 4;
    }
    targetSet(false);
}

/* Waits for a shot: on the board it opens the way, on the post it only turns the target away again. */
static void targetTask()
{
    while (1) {
        if (pWork->target[0] && pWork->target[0]->ckStatus() == 1) {
            SceExec(SCE_TASK_ANY, (void*)targetHit, NULL, 0, SCE_PRIORITY_2, NULL);
            SceExit();
        }
        if (pWork->target[1] && pWork->target[1]->ckStatus() == 1) {
            break;
        }
        SceSleep(1);
    }
    targetTurn(false);
    RMF_OFF(RMF_BELL_RUNG);
    SceExit();
}

static void targetHit()
{
    cEmBarred* barred;

    if (RSF_CK(pG->room_no, RSF_TARGET_HIT)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_TARGET_HIT);
    if (pWork->target[0]) {
        pWork->target[0]->hp = 0;
    }
    if (pWork->target[1]) {
        pWork->target[1]->hp = 0;
    }
    SceAtSetEnable(9, false);
    SceEventStart(false);
    SceSetEventCancel(true, (void*)barredOpened, (void*)true, -1, true);
    CamCtrl.CutCall(14);
    SmdSetTrans(9, 0);
    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 1, 1, 0, NULL, NULL);
    cObj* post = SmdGetObjPtr(9);
    if (post) {
        SndCall(6, 5, &post->pos, 0, 0, NULL);
    }
    for (int i = 0; i < 30; i++) {
        SceSleep(1);
    }
    CamCtrl.CutCall(12);
    getRoomEtcBarred(0, &barred, 1);
    if (barred) {
        barred->setOpen(0);
    }
    SceSleep(40);
    SceSetEventCancel(false, NULL, NULL, -1, true);
    barredEnd(true);
}

static void barredOpened(u8 is_event)
{
    cEmBarred* barred;

    getRoomEtcBarred(0, &barred, 1);
    if (barred) {
        barred->setOpened();
    }
    barredEnd(is_event);
}

/* The game is saved when the way is open. */
static void barredEnd(u8 is_event)
{
    if (is_event) {
        SceEventEnd(0);
        GameSave.save(pSaveData, -1);
        SceExit();
    }
}

static void setOpenedBox()
{
    OpenBoxMain(OPEN_BOX_LID_Z_MINUS, true, 0x5B, 0x11, -1, -1);
    SceExit();
}

static void openBox()
{
    OpenBoxMain(OPEN_BOX_LID_Z_MINUS, false, 0x5B, 0x11, -1, -1);
}

/* The music plays as long as an enemy sees the player. */
static void strTask()
{
    int is_play = 0;

    for (;;) {
        if (SceCkFindPL(NULL) == 1) {
            if (is_play == 0) {
                SndRoomStrStart(1, 0, true);
                is_play = 1;
            }
        } else if (is_play == 1) {
            SndRoomStrStop(3);
            is_play = 0;
        }
        SceSleep(1);
    }
}
