/* Room 218: the fences that lock the player in with two enemies, and two bells */
#include "flag_rsf.h"
#include "EtcModel.h"
#include "cam_ctrl.h"
#include "em_door.h"
#include "em_set.h"
#include "em_wrap.h"
#include "global.h"
#include "main_mem.h"
#include "math.h"
#include "obj14.h"
#include "ps2snd.h"
#include "read.h"
#include "room.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"

/* What the game remembers of this room. */
enum R218_SAVE_FLAG {
    RSF_FENCES_OPEN = 0,
    RSF_BELL_BROKEN_0 = 1,
    RSF_BELL_BROKEN_1 = 2,
    RSF_EM_SET = 3
};

/* What holds until the player leaves. */
enum R218_ROOM_FLAG {
    RMF_CANCEL = 0                   /* the player has skipped the scene */
};

struct R218_WORK {
    cObjBell* bell[2];               /* 0x00 */
    float fence_y[2];                /* 0x08: where the two fences stand when they are closed */
    u32 se_id;                       /* 0x10 */
    /* size 0x14 */
};

static R218_WORK* pWork;

static void setEmTask();
static void bellTask();
static void openEventEnd();
static void openTask();
static void closeEventEnd();
static void closeTask();

void R218Init()
{
    pWork = (R218_WORK*)mem_calloc(sizeof(R218_WORK), NULL, 0, true, 13, 16);
    cEmDoor* door;
    cEmDoor* door2;
    if (getRoomEtcDoor(3, &door, 1) && getRoomEtcDoor(4, &door2, 1)) {
        door->setDoor(door2);
    }
    SceAtSetEnable(2, false);
    if (!RSF_CK(pG->room_no, RSF_FENCES_OPEN)) {
        EmReadSearch(0x1C, NULL, 0);
        SceExec(SCE_TASK_ANY, (void*)closeTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SceAtSetEnable(2, true);
    } else {
        cObj* fence0 = SmdGetObjPtr(0x28);
        cObj* fence1 = SmdGetObjPtr(0x29);
        if (fence0) {
            fence0->be_flag &= ~BE_TRANS;
        }
        if (fence1) {
            fence1->be_flag &= ~BE_TRANS;
        }
    }
    if (isEasy() == true) {
        EmListSetAlive(0, false);
        pG->em_list[1].pos_x = -405;
        pG->em_list[1].pos_y = 1;
        pG->em_list[1].pos_z = 0;
    } else if (!RSF_CK(pG->room_no, RSF_EM_SET)) {
        SceExec(SCE_TASK_ANY, (void*)setEmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    Vec pos;
    Vec ang;
    if (!RSF_CK(pG->room_no, RSF_BELL_BROKEN_0)) {
        pos.x = -13650.0f;
        pos.y = 1060.0f;
        pos.z = 4367.0f;
        ang.x = 0.0f;
        ang.y = PI;
        ang.z = 0.0f;
        pWork->bell[0] = SetObjBell(DataAdr(pG->room_data, 32), DataAdr(pG->room_data, 33), &pos, &ang);
    }
    if (!RSF_CK(pG->room_no, RSF_BELL_BROKEN_1)) {
        pos.x = -5352.0f;
        pos.y = 2131.0f;
        pos.z = 4378.0f;
        ang.x = 0.0f;
        ang.y = PI;
        ang.z = 0.0f;
        pWork->bell[1] = SetObjBell(DataAdr(pG->room_data, 32), DataAdr(pG->room_data, 33), &pos, &ang);
    }
    SceExec(SCE_TASK_ANY, (void*)bellTask, NULL, 0, SCE_PRIORITY_2, NULL);
}

void R218Main()
{
}

/* More enemies come when the first ones are dead. */
static void setEmTask()
{
    while (!CkEmDie(3) || !CkEmDie(4)) {
        SceSleep(1);
    }
    while (!SceAtHitCheck(4)) {
        SceSleep(1);
    }
    RSF_ON(pG->room_no, RSF_EM_SET);
    setEm(0x11, -1, true, true, true);
    setEm(0x12, -1, true, true, true);
    setEm(0x13, -1, true, true, true);
    SceExit();
}

/* Remembers which bells the player has broken. */
static void bellTask()
{
    u32 broken0 = RSF_CK(pG->room_no, RSF_BELL_BROKEN_0);
    u32 broken1 = RSF_CK(pG->room_no, RSF_BELL_BROKEN_1);

    while (!RSF_CK(pG->room_no, RSF_BELL_BROKEN_0) || !RSF_CK(pG->room_no, RSF_BELL_BROKEN_1)) {
        if (!RSF_CK(pG->room_no, RSF_BELL_BROKEN_0) && pWork->bell[0] && pWork->bell[0]->ckBreak() == 1) {
            RSF_ON(pG->room_no, RSF_BELL_BROKEN_0);
        }
        if (!RSF_CK(pG->room_no, RSF_BELL_BROKEN_1) && pWork->bell[1] && pWork->bell[1]->ckBreak() == 1) {
            RSF_ON(pG->room_no, RSF_BELL_BROKEN_1);
        }
        SceSleep(1);
    }
    SceExit();
}

static void openEventEnd()
{
    cObj* fence0 = SmdGetObjPtr(0x28);
    cObj* fence1 = SmdGetObjPtr(0x29);

    if (RMF_CK(RMF_CANCEL)) {
        if (pWork->se_id) {
            SndStop(pWork->se_id, 0);
        }
        if (fence1) {
            fence1->pos.y = pWork->fence_y[1] + 2500.0f;
        }
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SndRoomStrStop(3);
    SndCall(6, 4, NULL, 0, 0, NULL);
    float speed = 40.0f;
    if (fence0) {
        for (;;) {
            fence0->pos.y += speed;
            if (fence0->pos.y >= pWork->fence_y[0] + 2500.0f) {
                fence0->pos.y = pWork->fence_y[0] + 2500.0f;
                SndCall(6, 5, NULL, 0, 0, NULL);
                break;
            }
            SceSleep(1);
        }
    }
    SceExit();
}

/* The fences go up when the two enemies are dead. */
static void openTask()
{
    cEmWrap em0;
    cEmWrap em1;

    if (!isEasy()) {
        em0.setPtr(0, -1, true);
    }
    em1.setPtr(1, -1, true);
    cObj* fence1 = SmdGetObjPtr(0x29);
    while (em0.isActive() == true || em1.isActive() == true) {
        SceSleep(1);
    }
    RSF_ON(pG->room_no, RSF_FENCES_OPEN);
    Flg_on(pG->door_flag, 60);
    Flg_on(pG->door_flag, 87);
    SceAtSetEnable(0, true);
    SceAtSetEnable(2, false);
    pWork->se_id = 0;
    SceSetEventCancel(true, (void*)openEventEnd, NULL, RMF_CANCEL, true);
    float speed = 40.0f;
    SceEventStart(true);
    CamCtrl.CutCall(1);
    pWork->se_id = SndCall(6, 0, NULL, 0, 0, NULL);
    if (fence1) {
        for (;;) {
            fence1->pos.y += speed;
            if (!(fence1->pos.y >= pWork->fence_y[1] + 2500.0f)) {
                SceSleep(1);
            } else {
                break;
            }
        }
        R218_WORK* wk = pWork;
        float height = 2500.0f;
        fence1->pos.y = wk->fence_y[1] + height;
        pWork->se_id = 0;
        SndCall(6, 1, NULL, 0, 0, NULL);
    }
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    openEventEnd();
}

static void closeEventEnd()
{
    if (RMF_CK(RMF_CANCEL)) {
        if (pWork->se_id) {
            SndStop(pWork->se_id, 0);
        }
        cObj* fence0 = SmdGetObjPtr(0x28);
        cObj* fence1 = SmdGetObjPtr(0x29);
        if (fence0) {
            fence0->pos.y = pWork->fence_y[0];
        }
        if (fence1) {
            fence1->pos.y = pWork->fence_y[1];
        }
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExec(SCE_TASK_ANY, (void*)openTask, NULL, 0, SCE_PRIORITY_2, NULL);
    Flg_off(pG->door_flag, 60);
    Flg_off(pG->door_flag, 87);
    SceExit();
}

/* The fences fall when the player goes on: he is locked in with two enemies. */
static void closeTask()
{
    cEmWrap em0;
    cEmWrap em1;

    if (!isEasy()) {
        em0.setEm(0, -1, true, true, true);
    }
    em1.setEm(1, -1, true, true, true);
    cObj* fence0 = SmdGetObjPtr(0x28);
    cObj* fence1 = SmdGetObjPtr(0x29);
    if (fence0) {
        fence0->be_flag |= BE_MOVE;
        fence0->setNoSuspend(1);
        pWork->fence_y[0] = fence0->pos.y;
        fence0->pos.y += 2500.0f;
    }
    if (fence1) {
        fence1->be_flag |= BE_MOVE;
        fence1->setNoSuspend(1);
        pWork->fence_y[1] = fence1->pos.y;
        fence1->pos.y += 2500.0f;
    }
    SndRoomStrStart(1, 0, true);
    SceSleep(1);
    while (SceAtHitCheck(3) == 1) {
        if (em0.isActive() == false && em1.isActive() == false) {
            SceAtSetEnable(2, false);
            RSF_ON(pG->room_no, RSF_FENCES_OPEN);
            SndRoomStrStop(3);
            SceExit();
        }
        SceSleep(1);
    }
    SceAtSetEnable(0, false);
    SceAtSetEnable(2, true);
    pWork->se_id = 0;
    SceSetEventCancel(true, (void*)closeEventEnd, NULL, RMF_CANCEL, true);
    SceEventStart(true);
    CamCtrl.CutCall(1);
    pWork->se_id = SndCall(6, 2, NULL, 0, 0, NULL);
    float speed = 0.0f;
    if (fence1) {
        for (;;) {
            speed += 18.0f;
            fence1->pos.y -= speed;
            if (fence1->pos.y < pWork->fence_y[1]) {
                pWork->se_id = 0;
                SndCall(6, 3, NULL, 0, 0, NULL);
                fence1->pos.y = pWork->fence_y[1];
                break;
            }
            SceSleep(1);
        }
    }
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.CutCall(2);
    pWork->se_id = SndCall(6, 6, NULL, 0, 0, NULL);
    speed = 0.0f;
    if (fence0) {
        for (;;) {
            speed += 18.0f;
            fence0->pos.y -= speed;
            if (fence0->pos.y < pWork->fence_y[0]) {
                pWork->se_id = 0;
                SndCall(6, 7, NULL, 0, 0, NULL);
                fence0->pos.y = pWork->fence_y[0];
                break;
            }
            SceSleep(1);
        }
    }
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    closeEventEnd();
}
