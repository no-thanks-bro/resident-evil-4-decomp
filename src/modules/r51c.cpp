/* Room 51c: three fights one after the other against the same man */
#include "noname.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "cam_ctrl.h"
#include "em.h"
#include "em39.h"
#include "em_set.h"
#include "em_wrap.h"
#include "esp_call.h"
#include "est.h"
#include "event.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "player.h"
#include "ps2snd.h"
#include "read.h"
#include "rnd.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"

/* What holds until the player leaves. */
enum R51C_ROOM_FLAG {
    RMF_FIGHT_END = 0,
    RMF_CANCEL_FIGHT = 1,
};

struct R51C_WORK {
    cEmWrap em[10];                  /* 0x00 */
    u32 step;                        /* 0x78: which of the three fights */
};

struct EXTRA_EM {
    int no;                          /* 0x0 */
    int list_no;                     /* 0x4 */
    int field_0x8;                   /* 0x8 */
};

EXTRA_EM ExtraEmList[7] = {
    { 3, 9, 1 },
    { 4, 10, 1 },
    { 5, 11, 2 },
    { 6, 12, 2 },
    { 7, 13, 2 },
    { 8, 14, 1 },
    { 9, 15, 1 },
};

/* Three places in the room; nothing reads them. */
Vec goalPos[3] = {
    { -14050.0f, 6078.0f, 29145.0f },
    { -27300.0f, 6078.0f, 45013.0f },
    { -18852.0f, 9074.0f, 30960.0f },
};

static R51C_WORK* pWork;

static void doorTask();
static void battleTask();
static void battleEnd();
static void effectTask();
static void voiceTask();
static void battleSeTask();
static void farSeTask();
void r51cSeFunc00(Vec* pos);
void r51cSeFunc01(Vec* pos);

void R51cInit()
{
    pWork = (R51C_WORK*)mem_calloc(sizeof(R51C_WORK), NULL, 0, true, 13, 16);
    EmReadSearch(0x39, NULL, 0);
    EmReadSearch(0x18, NULL, 0);
    SceAtDataSet_exec(0x21, SCE_LEVEL_ANY, 0, (void*)doorTask, NULL, 1);
    SceAtDataSet_exec(0x1F, SCE_LEVEL_ANY, 0, (void*)battleTask, NULL, 1);
    WireSetMot((WireIdEnum)6, DataAdr(pG->room_data, 35), DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 36), DataAdr(pG->room_data, 32), DataAdr(pG->room_data, 37), DataAdr(pG->room_data, 33), DataAdr(pG->room_data, 38), DataAdr(pG->room_data, 34));
    SceAtSetActColor(0x21, SCEAT_ACT_COL_GREEN);
    EffSetRoomSeFunc(r51cSeFunc00, 0);
    EffSetRoomSeFunc(r51cSeFunc01, 1);
}

void R51cMain()
{
}

static void doorTask()
{
    SceAtExecute(0x20);
    SceSleep(83);
    SceAtExecute(1);
    SceExit();
}

/* Three fights one after the other against the same man */
static void battleTask()
{
    u32 frame = 0;
    bool dead = false;

    SceSleep(1);
    SndSeStopDoor();
    SndBlkStop(0);
    SndBlkStop(1);
    pPL->pos.x = -13175.0f;
    pPL->pos.y = 14685.0f;
    pPL->pos.z = 29350.0f;
    pPL->ang.y = -1.82f;
    EvtMgr.EvtReadExec("event/evd/r51cs00.evd", 0, 0);
    pWork->em[0].setEm(1, -1, false, true, true);
    SndRoomStrStart(1, 0, true);
    SPF_ON(STOP_FLAG_00);
    CamCtrl.CutCall(26);
    for (;;) {
        switch (pWork->step) {
        case 0:
            if (pWork->em[0].isAlive()) {
                if (!pWork->em[0].isActive()) {
                    pWork->step++;
                    pWork->em[0].destroy();
                    SPF_ON(STOP_FLAG_09);
                    SPF_ON(STOP_FLAG_00);
                    SceSleep(60);
                    pWork->em[1].setEm(2, -1, false, true, true);
                    CamCtrl.CutCall(27);
                    frame = 0;
                    SceSleep(15);
                    RoomSeCall(0, &pWork->em[1].getPtr()->pos, 0, 0, NULL);
                    while (pWork->em[1].getPtr()->r_no[1] == 0x2F && pWork->em[1].getPtr()->r_no[3] == 0) {
                        SceSleep(1);
                    }
                    SPF_OFF(STOP_FLAG_09);
                    SceAtExecute(0x1C);
                    SPF_OFF(STOP_FLAG_00);
                    SceSleep(2);
                    CamCtrl.Comeback(0);
                } else {
                    if (frame == 120) {
                        pWork->em[0].getPtr()->em_flag |= 1;
                        SPF_OFF(STOP_FLAG_00);
                        frame++;
                    }
                    if (frame == 0 && CamCtrl.IsMotionEnd() == true) {
                        frame = 120;
                        CamCtrl.Comeback(0);
                    }
                }
            }
            break;
        case 1:
            if (pWork->em[1].isAlive()) {
                if (!pWork->em[1].isActive()) {
                    pWork->step++;
                    pWork->em[1].destroy();
                    SPF_ON(STOP_FLAG_00);
                    SPF_ON(STOP_FLAG_09);
                    SceSleep(60);
                    pWork->em[2].setEm(3, -1, false, true, true);
                    CamCtrl.CutCall(28);
                    frame = 0;
                    SceSleep(15);
                    RoomSeCall(0, &pWork->em[2].getPtr()->pos, 0, 0, NULL);
                    while (pWork->em[2].getPtr()->r_no[1] == 0x2F && pWork->em[2].getPtr()->r_no[3] == 0) {
                        SceSleep(1);
                    }
                    RMF_ON(RMF_FIGHT_END);
                    SPF_OFF(STOP_FLAG_09);
                    SceAtExecute(0x1D);
                    SPF_OFF(STOP_FLAG_00);
                    SceSleep(2);
                    CamCtrl.Comeback(0);
                } else {
                    if (frame == 150) {
                        pWork->em[1].getPtr()->em_flag |= 1;
                        SceExec(SCE_TASK_ANY, (void*)voiceTask, NULL, 0, SCE_PRIORITY_2, NULL);
                        SceExec(SCE_TASK_ANY, (void*)battleSeTask, NULL, 0, SCE_PRIORITY_2, NULL);
                        SceExec(SCE_TASK_ANY, (void*)farSeTask, NULL, 0, SCE_PRIORITY_2, NULL);
                        SceExec(SCE_TASK_ANY, (void*)effectTask, NULL, 0, SCE_PRIORITY_2, NULL);
                    }
                    if (frame <= 150) {
                        frame++;
                    }
                }
            }
            break;
        case 2:
            if (pWork->em[2].isAlive()) {
                if (pWork->em[2].getPtr()->hp == 0 && !dead) {
                    SndRoomStrStop(1);
                    STA_ON(STATUS_FLAG_46);
                    pWork->em[2].setNoSuspend(true);
                    SceEventStart(false);
                    pWork->em[2].getPtr()->setNoSuspend(1);
                    CamCtrl.clearAttachCamera();
                    ((cEm39*)pWork->em[2].getPtr())->setDie();
                    dead = true;
                    SceSetEventCancel(true, (void*)battleEnd, NULL, RMF_CANCEL_FIGHT, true);
                }
                if (!pWork->em[2].isActive()) {
                    SceSetEventCancel(false, NULL, NULL, -1, true);
                    battleEnd();
                    SceExit();
                } else {
                    if (frame == 150) {
                        pWork->em[2].getPtr()->em_flag |= 1;
                    }
                    if (frame <= 150) {
                        frame++;
                    }
                }
            }
            break;
        }
        SceSleep(1);
    }
}

static void battleEnd()
{
    cEmWrap em;

    SceEventEnd(0);
    if (RMF_CK(RMF_CANCEL_FIGHT)) {
        ((cEm39*)pWork->em[2].getPtr())->setDieCancel();
    }
    STA_OFF(STATUS_FLAG_46);
    CamCtrl.Comeback(0);
    EvtMgr.EvtReadExec("event/evd/r51cs10.evd", 0, 0);
    STA_OFF(STATUS_FLAG_73);
    SceAtExecute(0x1E);
    SceSleep(2);
    STA_ON(STATUS_FLAG_73);
    em.setEm(7, -1, false, true, true);
    pWork->em[2].destroy();
    SceExit();
}

/* Dust falls while the second fight goes on. */
static void effectTask()
{
    SceSleep(400);
    if (!pWork->em[1].isActive()) {
        SceExit();
    }
    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 8, 1, 0, NULL, NULL);
    SceSleep(300);
    if (!pWork->em[1].isActive()) {
        SceExit();
    }
    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 9, 1, 0, NULL, NULL);
    SceSleep(300);
    if (!pWork->em[1].isActive()) {
        SceExit();
    }
    EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 10, 1, 0, NULL, NULL);
    SceExit();
}

static void voiceTask()
{
    Vec pos = { 0.0f, 0.0f, 0.0f };
    EM_LIST* em_list = pG->em_list;

    for (;;) {
        if (RMF_CK(RMF_FIGHT_END)) {
            SceExit();
        }
        int no = ExtraEmList[(u8)(Rnd() % 7)].list_no;
        pos.x = em_list[no].pos_x * 10.0f;
        pos.y = em_list[no].pos_y * 10.0f;
        pos.z = em_list[no].pos_z * 10.0f;
        RoomSeCall(8, &pos, 0, 0, NULL);
        SceSleep((u32)(fRand0_1() * 60.0f) + 120);
    }
}

static void battleSeTask()
{
    Vec pos;

    pos.y = 10348.0f;
    SceSleep(1);
    if (RMF_CK(RMF_FIGHT_END)) {
        SceExit();
    }
    for (;;) {
        int no = (u32)(fRand0_1() * 6.0f);

        switch (no) {
        default:
        case 0:
        case 1:
        case 2:
            no = 0;
            break;
        case 3:
        case 4:
            no = 1;
            break;
        case 5:
            no = 4;
            break;
        }
        pos.x = -12000.0f - fRand0_1() * 10000.0f;
        pos.z = fRand0_1() * 9000.0f + 24000.0f;
        RoomSeCall(no + 0x28, &pos, 0, 0, NULL);
        u32 wait = (u32)(fRand0_1() * 60.0f) + 30;
        for (u32 i = 0; i < wait; i++) {
            if (RMF_CK(RMF_FIGHT_END)) {
                SceExit();
            }
            SceSleep(1);
        }
    }
}

static void farSeTask()
{
    Vec pos;

    pos.y = 10348.0f;
    SceSleep(1);
    if (RMF_CK(RMF_FIGHT_END)) {
        SceExit();
    }
    for (;;) {
        pos.x = -12000.0f - fRand0_1() * 10000.0f;
        pos.z = fRand0_1() * 9000.0f + 24000.0f;
        RoomSeCall(0x2D, &pos, 0, 0, NULL);
        u32 wait = (u32)(fRand0_1() * 60.0f) + 30;
        wait *= 3;
        for (u32 i = 0; i < wait; i++) {
            if (RMF_CK(RMF_FIGHT_END)) {
                SceExit();
            }
            SceSleep(1);
        }
    }
}

void r51cSeFunc00(Vec* pos)
{
    SndCall(6, 5, pos, 0, 0, NULL);
}

void r51cSeFunc01(Vec* pos)
{
    SndCall(6, 6, pos, 0, 0, NULL);
}
