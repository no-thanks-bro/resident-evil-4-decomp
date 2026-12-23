/* Room 214: the catapults in front of the gate, the lever that turns the bridge and opens the gate, and the hall behind
   it */
#include "flag_rsf.h"
#include "noname.h"
#include "EtcModel.h"
#include "area.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em.h"
#include "em_barred.h"
#include "em_ctrl.h"
#include "em_rock.h"
#include "em_wrap.h"
#include "est.h"
#include "event.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "main_sub.h"
#include "mes.h"
#include "model.h"
#include "obj.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "ps2sofdec.h"
#include "read.h"
#include "rnd.h"
#include "room.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_obj.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"
#include "st2.h"
#include "sub.h"
#include "vu0math.h"

#define CATAPULT_NUM 3
#define CATAPULT_AREA_MAX 4

/* What the game remembers of this room. */
enum R214_SAVE_FLAG {
    RSF_CATAPULTS_ON = 0,
    RSF_HALL_ENTERED = 1,
    RSF_BACK_EM_SET = 2,
    RSF_WATCH_DONE = 3,
    RSF_HALL_EM_DONE = 4,
    RSF_START_DONE = 5,
    RSF_HALL_SCENE_SEEN = 7          /* to the place where the two in front are gone */
};

/* What holds until the player leaves. */
enum R214_ROOM_FLAG {
    RMF_GATE_CUT_DONE = 0,
    RMF_CATAPULTS_READY = 1,
    RMF_SMD_HIDDEN = 2,
    RMF_DEBUG_GATE = 33
};

/* A catapult and the one who serves it. */
class cCatapult214 {
public:
    u32 em_no;                       /* 0x00: his line in the list of the stage */
    cEmWrap em;                      /* 0x04 */
    cEmRock* rock;                   /* 0x10 */
    cObj* obj;                       /* 0x14 */
    u32 step;                        /* 0x18 */
    int timer;                       /* 0x1C */
    u8 thrown;                       /* 0x20 */
    u8 ready;                        /* 0x21: the rock lies on it */
    u8 is_target;                    /* 0x22: it throws at `target`, not at the player */
    Vec target;                      /* 0x30 */
    u8 on;                           /* 0x40 */
    u8 field_0x41;                   /* 0x41 */
    s8 area[CATAPULT_AREA_MAX];      /* 0x42: where the player must be */
    s8 hit_area[CATAPULT_AREA_MAX];  /* 0x46: where the rock comes down then, -1 = near him */
    s8 area_num;                     /* 0x4A */
    u8 area_no;                      /* 0x4B: the one in which he is */
    u8 is_near;                      /* 0x4C: the player is where this one throws first */
    u8 is_next;                      /* 0x4D: it may throw as well */
    float speed;                     /* 0x50 */
    u8 is_eff;                       /* 0x54: the rock burns */

    void setNewArea(int area_, int hit_area_);
    void move();
    int checkHitArea();
    void setRock();
    void throwRock();
};

struct R214_WORK {
    int is_gate_event;               /* 0x00: the player comes to see how the gate opens */
    cCatapult214 catapult[CATAPULT_NUM]; /* 0x10 */
    int wait;                        /* 0x130: until the next rock */
    SCE_TASK* catapult_task;         /* 0x134 */
    cEmBarred* barred[2];            /* 0x138 */
    cEmPatrol patrol[2];             /* 0x140 */
    u8 field_0x580[0x4cc];           /* 0x580 */
    cEmWrap watch;                   /* 0xA4C: the one who sees the player first */
    cEmWrap catapult_em[3];          /* 0xA58 */
    Vec catapult_ang[3];             /* 0xA80 */
    Vec pos[5];                      /* 0xAB0: where they stand when the scene is over */
    float ang_y[5];                  /* 0xB00 */
    cEmWrap hall_em[5];              /* 0xB14 */
    cEmWrap hall_em2[3];             /* 0xB50 */
    cEmWrap scene_em[2];             /* 0xB74: only in the scene */
    cSat* gate_eat;                  /* 0xB8C */
    cSceObj lever;                   /* 0xB90 */
};

struct CATAPULT_DATA {
    int smd_no;
    float ang;
    u32 em_no;
};

static R214_WORK* pWork;

static void setEmLeon();
static void leverTask();
static void setLight();
static void lookDoor();
static void setLightObj(int on);
static void setGate(int open);
static void startEvent();
static void songTask();
static void hallEmTask();
static void hallEventEnd();
static void hallEvent();
static void watchEventEnd();
static void watchEvent();
static void setNextCatapult();
static void setCatapult(const CATAPULT_DATA* data);
static void catapultTask();
static void setRockTask(cCatapult214* catapult);
static void throwRockTask(cCatapult214* catapult);
static void getPosNearPlayer(Vec* pos);
static void gateEvent();
static void gateEventEnd();
static void gateCutTask();
void Evt_R214S00_Func(Event* evt, u32 arg);

static u32 em_no_first[5] = { 0xE4, 0xEC, 0xED, 0xEE, 0xEF };
static u32 em_no_catapult[3] = { 0xE9, 0xEA, 0xEB };
static u32 em_no_back[3] = { 0xCB, 0xCC, 0xCD };
static u32 em_no_more[3] = { 0xCF, 0xD0, 0xD1 };
static u32 em_no_hall[7] = { 0xF0, 0xF1, 0xF2, 0xF5, 0xF6, 0xF8, 0xF9 };

static const CATAPULT_DATA catapult_data[CATAPULT_NUM] = {
    { 0x4E, 255.0f * (PI / 180.0f), 0xE9 },
    { 0x4F, 255.0f * (PI / 180.0f), 0xEB },
    { 0x50, 255.0f * (PI / 180.0f), 0xEA },
};
static const Vec rock_pos = { 0.0f, 800.0f, -2400.0f };

void R214Init()
{
    pWork = (R214_WORK*)mem_calloc(sizeof(R214_WORK), NULL, 0, true, 13, 16);
    EvtMgr.SetFunc("evt_r214s00_func", (u32)Evt_R214S00_Func);
    if (getRoomEtcBarred(0x11, &pWork->barred[0], 1)) {
        pWork->barred[0]->setClosed();
    }
    if (getRoomEtcBarred(0x12, &pWork->barred[1], 1)) {
        pWork->barred[1]->setClosed();
    }
    if (pG->part == 2) {
        pWork->is_gate_event = 1;
        SceExec(SCE_TASK_ANY, (void*)gateEvent, NULL, 0, SCE_PRIORITY_2, NULL);
    } else {
        if (!RSF_CK(pG->room_no, RSF_START_DONE)) {
            SceAtDataSet_exec(0x12, SCE_LEVEL_ANY, 0, (void*)startEvent, NULL, 1);
        }
        if (isEasy() == true) {
            setLight();
        } else {
            setEmLeon();
        }
    }
    cEmBarred* barred;
    if (getRoomEtcBarred(0x11, &barred, 1)) {
        barred->light_info.mask &= ~0x40;
    }
    if (getRoomEtcBarred(0x12, &barred, 1)) {
        barred->light_info.mask &= ~0x40;
    }
    SceExec(SCE_TASK_ANY, (void*)songTask, NULL, 0, SCE_PRIORITY_2, NULL);
}

void R214Main()
{
    if (DebugTrg(0) == 1 && !RMF_CK(RMF_DEBUG_GATE)) {
        RMF_ON(RMF_DEBUG_GATE);
        SmdGetObjPtr(0x15)->ang.y = 0.0f;
        SmdGetObjPtr(0x15)->matUpdate();
        SmdGetObjPtr(0x16)->ang.y = 0.0f;
        SmdGetObjPtr(0x16)->matUpdate();
        SceExec(SCE_TASK_ANY, (void*)gateEvent, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    if (!Flg_ck(pG->loop_flag, 0)) {
        if (!RMF_CK(RMF_SMD_HIDDEN)) {
            RMF_ON(RMF_SMD_HIDDEN);
            SmdSetTrans(4, 0);
            SmdSetTrans(0x10, 0);
            SmdSetTrans(0x19, 0);
            SmdSetTrans(0x21, 0);
        }
    } else {
        if (RMF_CK(RMF_SMD_HIDDEN)) {
            RMF_OFF(RMF_SMD_HIDDEN);
            SmdSetTrans(4, 1);
            SmdSetTrans(0x10, 1);
            SmdSetTrans(0x19, 1);
            SmdSetTrans(0x21, 1);
        }
    }
}

/* The enemies: before the gate is open, and after that. */
static void setEmLeon()
{
    u32 num = 0;

    setLightObj(0);
    if (!SCF_CK(SCENARIO_FLAG_21)) {
        setGate(0);
        if (!RSF_CK(pG->room_no, RSF_WATCH_DONE)) {
            setEm(0xE4, 4, false, true, false);
            setEm(0xEC, 4, true, true, false);
            setEm(0xED, 4, true, true, false);
            setEm(0xEE, 4, true, true, false);
            setEm(0xEF, 4, true, true, false);
        } else {
            for (u32 i = 0; i < 5; i++) {
                setEm(em_no_first[i], 4, false, true, false);
            }
            if (RSF_CK(pG->room_no, RSF_CATAPULTS_ON)) {
                for (u32 i = 0; i < 3; i++) {
                    setEm(em_no_catapult[i], 4, false, true, false);
                }
            }
        }
        cEmWrap em;
        Vec pos[3];
        AreaGetCenterPos(pos[0], SceAtPtr(0xF)->area);
        AreaGetCenterPos(pos[1], SceAtPtr(0x10)->area);
        AreaGetCenterPos(pos[2], SceAtPtr(0x11)->area);
        pWork->patrol[0].SetPatrol(0xEC, pos, 3, 0, false);
        em.setPtr(0xEC, -1, false);
        em.setPos(pos[0]);
        AreaGetCenterPos(pos[0], SceAtPtr(0x10)->area);
        AreaGetCenterPos(pos[1], SceAtPtr(0x11)->area);
        AreaGetCenterPos(pos[2], SceAtPtr(0xF)->area);
        pWork->patrol[1].SetPatrol(0xED, pos, 3, 0, false);
        em.setPtr(0xED, -1, false);
        em.setPos(pos[0]);
        if (!RSF_CK(pG->room_no, RSF_CATAPULTS_ON)) {
            SceAtDataSet_exec(9, SCE_LEVEL_ANY, 0, (void*)watchEvent, NULL, 1);
        } else {
            setCatapult(catapult_data);
        }
    } else {
        setGate(1);
        EmReadSearch(0x1A, NULL, 0);
        EmReadSearch(0x25, NULL, 0);
        if (RSF_CK(pG->room_no, RSF_BACK_EM_SET) || pG->part == 1) {
            RSF_ON(pG->room_no, RSF_BACK_EM_SET);
            for (u32 i = 0; i < 3; i++) {
                if (setEm(em_no_back[i], 4, false, true, false)) {
                    num++;
                }
            }
        }
        if (!RSF_CK(pG->room_no, RSF_HALL_ENTERED)) {
            SceAtDataSet_exec(0xD, SCE_LEVEL_ANY, 0, (void*)hallEvent, NULL, 1);
            num += 7;
        } else {
            for (u32 i = 0; i < 7; i++) {
                if (setEm(em_no_hall[i], 4, false, true, false)) {
                    num++;
                }
            }
            if (!RSF_CK(pG->room_no, RSF_HALL_EM_DONE)) {
                SceExec(SCE_TASK_ANY, (void*)hallEmTask, NULL, 0, SCE_PRIORITY_2, NULL);
            }
        }
        if (num < 4) {
            for (u32 i = 0; i < 3; i++) {
                setEm(em_no_more[i], 4, false, true, false);
            }
        }
    }
}

/* The player is asked whether he pulls the lever; it opens the gate. */
static void leverTask()
{
    SceMesSet(3, 0, 1, 100, mesBottom());
    switch (SceMesGetSelection()) {
    case 1:
        break;
    case -1:
    case 0:
    case 2:
        SceExit();
        break;
    }
    SCF_ON(SCENARIO_FLAG_21);
    SceAtSetEnable(0x1B, false);
    SceEventStart(false);
    SndCall(6, 1, NULL, 0, 0, NULL);
    while (pWork->lever.move()) {
        SceSleep(1);
    }
    SceSleep(15);
    systemVISetBlack(1);
    Sofdec.Initialize("movie/r214_ev_jp.sfd", 0);
    SceSleep(1);
    SceEventEnd(0);
    setGate(1);
    SndRoomBgmStart(0, 0);
    SndRoomBgmStart(1, 0);
    SceExit();
}

static void setLight()
{
    setLightObj(1);
    setEm(0xE4, 4, false, true, false);

    Vec ang = { 0.0f, 0.0f, 1.6f };
    cObj* obj = SmdGetObjPtr(0x30);
    pWork->lever.initMove1_ang(obj, 20, ang, 20.0f, 0.0f, SCE_OBJ_PARTS_ANG);
    pWork->lever.setVibration(3, 3, 2.0f, 0.0f, 2.0f);
    if (!SCF_CK(SCENARIO_FLAG_21)) {
        setGate(0);
        SceAtDataSet_exec(0x1B, SCE_LEVEL_ANY, 0, (void*)leverTask, NULL, 1);
    } else {
        setGate(1);
        pWork->lever.setEndPos();
    }
}

static void lookDoor()
{
    SceUpCut(1, -1, 0, UP_CUT_ATTR_NONE);
    SceExit();
}

/* The way with the lever, or the one without it */
static void setLightObj(int on)
{
    SmdSetTrans(0x31, 1);
    SceAtSetEnable(0x1A, true);
    if (on == true) {
        SmdSetTrans(0x2B, 0);
        SmdSetTrans(0x2C, 1);
        SmdSetTrans(0x2D, 0);
        SmdSetTrans(0x30, 1);
        SmdSetTrans(0x2F, 1);
        SceAtSetEnable(0x17, false);
        SceAtSetEnable(0x18, true);
        SceAtSetEnable(0x19, false);
        SceAtSetEnable(0x1B, true);
        SceAtPtr(7)->mes.mes_no = 1;
        SceAtSetActColor(3, SCEAT_ACT_COL_NORMAL);
        SceAtPtr(3)->type = 2;
        SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)lookDoor, NULL, 1);
    } else {
        SmdSetTrans(0x2B, 1);
        SmdSetTrans(0x2C, 0);
        SmdSetTrans(0x2D, 1);
        SmdSetTrans(0x30, 0);
        SmdSetTrans(0x2F, 0);
        SceAtSetEnable(0x17, true);
        SceAtSetEnable(0x18, false);
        SceAtSetEnable(0x19, true);
        SceAtSetEnable(0x1B, false);
        SceAtPtr(7)->mes.mes_no = 0;
    }
}

static void setGate(int open)
{
    if (pWork->gate_eat) {
        EatMgr.destroy(pWork->gate_eat);
    }
    if (open == false) {
        SceAtSetEnable(5, false);
        SceAtSetEnable(6, true);

        Vec pos = { 0.0f, 0.0f, 0.0f };
        Vec ang = { 0.0f, 0.0f, 0.0f };
        pWork->gate_eat = EatMgr.create(DataAdr(pG->room_data, 18), 0, &pos, &ang, 1);
    } else {
        SmdGetObjPtr(0x15)->ang.y = PI / 2.0f;
        SmdGetObjPtr(0x15)->matUpdate();
        SmdGetObjPtr(0x16)->ang.y = PI / 2.0f;
        SmdGetObjPtr(0x16)->matUpdate();
        SceAtSetEnable(5, true);
        SceAtSetEnable(6, false);

        Vec pos = { 0.0f, 0.0f, 0.0f };
        Vec ang = { 0.0f, 0.0f, 0.0f };
        pWork->gate_eat = EatMgr.create(DataAdr(pG->room_data, 18), 0, &pos, &ang, 2);
    }
}

static void startEvent()
{
    RSF_ON(pG->room_no, RSF_START_DONE);
    OpeSetOpenTerm((OpeMdtNo)0x12, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    SceEventStart(false);
    EvtMgr.EvtReadExec("event/evd/r214s00.evd", 0, 0x20);
    SceEventEnd(0);
    SceExit();
}

/* The song of the enemies plays as long as one is there who has seen the player. */
static void songTask()
{
    for (;;) {
        while (SceCkFindPL(NULL) != true) {
            SceSleep(1);
        }
        SndRoomStrStart(1, 3, true);
        while (SceCountEmAlive(0x10, 0x20)) {
            SceSleep(1);
        }
        SndRoomStrStop(3);
        SceSleep(90);
    }
}

/* New ones come until there have been eight more. */
static void hallEmTask()
{
    if (pWork->barred[0]) {
        pWork->barred[0]->setOpened();
    }
    if (pWork->barred[1]) {
        pWork->barred[1]->setOpened();
    }

    const u32 em_no[4] = { 0xFB, 0xFC, 0xFD, 0xFE };
    int is_set[4];
    u32 count = 0;
    u32 i;

    for (i = 0; i < 4; i++) {
        is_set[i] = 0;
    }
    cEmWrap em[4];
    u32 max = SceCountEmAlive(0x10, 0x20);
    if (max < 5) {
        max = 5;
    }
    for (;;) {
        if ((u32)SceCountEmAlive(0x10, 0x20) < max) {
            for (i = 0; i < 4; i++) {
                if (!is_set[i]) {
                    if (em[i].setEm(em_no[i], 4, true, false, false) == true) {
                        count++;
                        em[i].setFlag(1);
                        is_set[i] = 1;
                    }
                    SceSleep(30);
                    break;
                } else if (em[i].ckResetEnable() == true) {
                    count++;
                    em[i].setReset();
                    em[i].setFlag(1);
                    SceSleep(30);
                    break;
                }
            }
        }
        if (count >= 8) {
            break;
        }
        SceSleep(1);
    }
    RSF_ON(pG->room_no, RSF_HALL_EM_DONE);
    SceExit();
}

static void hallEventEnd()
{
    if (!RSF_CK(pG->room_no, RSF_HALL_SCENE_SEEN)) {
        pWork->scene_em[0].destroy();
        pWork->scene_em[1].destroy();
    }
    pWork->hall_em[0].setNoSuspend(false);
    pWork->hall_em[1].setNoSuspend(false);
    pWork->hall_em[2].setNoSuspend(false);
    pWork->hall_em[3].setNoSuspend(false);
    pWork->hall_em[4].setNoSuspend(false);
    pWork->hall_em2[0].setNoSuspend(false);
    pWork->hall_em2[1].setNoSuspend(false);
    pPL->setNoSuspend(0);
    setPosAng(&pWork->hall_em[0], pWork->pos[0], pWork->ang_y[0]);
    setPosAng(&pWork->hall_em[1], pWork->pos[1], pWork->ang_y[1]);
    setPosAng(&pWork->hall_em[2], pWork->pos[2], pWork->ang_y[2]);
    setPosAng(&pWork->hall_em[3], pWork->pos[3], pWork->ang_y[3]);
    setPosAng(&pWork->hall_em[4], pWork->pos[4], pWork->ang_y[4]);
    SceEventEnd(0);
    SceExec(SCE_TASK_ANY, (void*)hallEmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

/* The bars of the hall go up, they run at the player from both sides. */
static void hallEvent()
{
    RSF_ON(pG->room_no, RSF_HALL_ENTERED);
    if (pWork->barred[0]) {
        pWork->barred[0]->setNoSuspend(1);
        pWork->barred[0]->setOpen(0);
    }
    if (pWork->barred[1]) {
        pWork->barred[1]->setNoSuspend(1);
        pWork->barred[1]->setOpen(0);
    }
    pWork->hall_em[0].setEm(0xF0, 4, true, true, false);
    pWork->hall_em[1].setEm(0xF1, 4, true, true, false);
    pWork->hall_em[2].setEm(0xF2, 4, true, true, false);
    pWork->hall_em[3].setEm(0xF8, 4, true, true, false);
    pWork->hall_em[4].setEm(0xF9, 4, true, true, false);
    pWork->hall_em[0].getPos(pWork->pos[0]);
    pWork->hall_em[1].getPos(pWork->pos[1]);
    pWork->hall_em[2].getPos(pWork->pos[2]);
    pWork->hall_em[3].getPos(pWork->pos[3]);
    pWork->hall_em[4].getPos(pWork->pos[4]);
    pWork->ang_y[0] = pWork->hall_em[0].getAngY();
    pWork->ang_y[1] = pWork->hall_em[1].getAngY();
    pWork->ang_y[2] = pWork->hall_em[2].getAngY();
    pWork->ang_y[3] = pWork->hall_em[3].getAngY();
    pWork->ang_y[4] = pWork->hall_em[4].getAngY();
    pWork->hall_em2[0].setEm(0xF5, 4, true, true, false);
    pWork->hall_em2[1].setEm(0xF6, 4, true, true, false);
    RSF_OFF(pG->room_no, RSF_HALL_SCENE_SEEN);
    SceSetEventCancel(true, (void*)hallEventEnd, NULL, -1, true);
    SndRoomStrStart(1, 3, true);
    SceEventStart(false);
    CamCtrl.CutCall(0xA);
    pWork->scene_em[0].setEm(0xF3, 4, true, true, false);
    pWork->scene_em[1].setEm(0xF4, 4, true, true, false);
    pWork->scene_em[0].setNoSuspend(true);
    pWork->scene_em[1].setNoSuspend(true);
    pWork->scene_em[0].setFlag(1);
    pWork->scene_em[1].setFlag(1);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    pWork->scene_em[0].setNoSuspend(false);
    pWork->scene_em[1].setNoSuspend(false);
    CamCtrl.CutCall(8);
    pWork->hall_em[0].setNoSuspend(true);
    pWork->hall_em[1].setNoSuspend(true);
    pWork->hall_em[2].setNoSuspend(true);
    pWork->hall_em[3].setNoSuspend(true);
    pWork->hall_em[4].setNoSuspend(true);
    setPosAng(&pWork->hall_em[0], 28427.0f, 0.0f, -30253.0f, -0.05f);
    setPosAng(&pWork->hall_em[1], 28320.0f, 0.0f, -31210.0f, -0.05f);
    setPosAng(&pWork->hall_em[2], 29250.0f, 0.0f, -15550.0f, -3.14f);
    setPosAng(&pWork->hall_em[3], 28427.0f, 0.0f, -30253.0f, -0.05f);
    setPosAng(&pWork->hall_em[4], 28590.0f, 0.0f, -13870.0f, -3.14f);
    pWork->hall_em[0].setGoto(&pWork->pos[0], 1);
    pWork->hall_em[1].setGoto(&pWork->pos[1], 1);
    pWork->hall_em[2].setGoto(&pWork->pos[2], 1);
    pWork->hall_em[3].setGoto(&pWork->pos[3], 1);
    pWork->hall_em[4].setGoto(&pWork->pos[4], 1);
    SceSleep(1);
    pWork->scene_em[0].destroy();
    pWork->scene_em[1].destroy();
    RSF_ON(pG->room_no, RSF_HALL_SCENE_SEEN);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    pWork->hall_em[0].setNoSuspend(false);
    pWork->hall_em[1].setNoSuspend(false);
    pWork->hall_em[2].setNoSuspend(false);
    pWork->hall_em[3].setNoSuspend(false);
    pWork->hall_em[4].setNoSuspend(false);
    setPosAng(&pWork->hall_em[0], pWork->pos[0], pWork->ang_y[0]);
    setPosAng(&pWork->hall_em[1], pWork->pos[1], pWork->ang_y[1]);
    setPosAng(&pWork->hall_em[2], pWork->pos[2], pWork->ang_y[2]);
    setPosAng(&pWork->hall_em[3], pWork->pos[3], pWork->ang_y[3]);
    setPosAng(&pWork->hall_em[4], pWork->pos[4], pWork->ang_y[4]);
    CamCtrl.CutCall(9);
    pWork->hall_em2[0].setNoSuspend(true);
    pWork->hall_em2[1].setNoSuspend(true);
    pPL->setNoSuspend(1);
    pPL->motionSet(pPL->mot_tbl[0], pPL->mot_tbl[1], pPL->mot_tbl[95], pPL->mot_tbl[96], 0, 0, 4);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    hallEventEnd();
}

static void watchEventEnd()
{
    Vec pos;

    pWork->catapult_em[0].setPos(pWork->pos[0]);
    pWork->catapult_em[1].setPos(pWork->pos[1]);
    pWork->catapult_em[2].setPos(pWork->pos[2]);
    pWork->catapult_em[0].setAng(pWork->catapult_ang[0]);
    pWork->catapult_em[1].setAng(pWork->catapult_ang[1]);
    pWork->catapult_em[2].setAng(pWork->catapult_ang[2]);
    pWork->catapult_em[0].setNoSuspend(false);
    pWork->catapult_em[1].setNoSuspend(false);
    pWork->catapult_em[2].setNoSuspend(false);
    SceEventEnd(0);
    setCatapult(catapult_data);
    SceSleep(10);
    AreaGetCenterPos(pos, SceAtPtr(0xF)->area);
    pWork->watch.setGoto(&pos, 1);
    pWork->watch.setNoSuspend(false);
    SceExit();
}

/* One of the two on the wall sees the player and runs off, the others go to the catapults. */
static void watchEvent()
{
    RSF_ON(pG->room_no, RSF_WATCH_DONE);

    cEmWrap em0;
    cEmWrap em1;
    em0.setPtr(0xEC, -1, true);
    em1.setPtr(0xED, -1, true);
    if (em0.getHp() > 0) {
        pWork->watch.setEm(0xE0, -1, true, true, false);
        pWork->watch.setPtr(0xE0, -1, true);
        pWork->patrol[0].EndControl();
    } else if (em1.getHp() > 0) {
        pWork->watch.setEm(0xE0, -1, true, true, false);
        pWork->watch.setPtr(0xE0, -1, true);
        pWork->patrol[1].EndControl();
    } else {
        for (u32 i = 0; i < 5; i++) {
            setEm(em_no_first[i], 4, true, true, false);
        }
        SceExit();
    }
    pWork->catapult_em[0].setEm(0xE9, 4, true, true, false);
    pWork->catapult_em[1].setEm(0xEA, 4, true, true, false);
    pWork->catapult_em[2].setEm(0xEB, 4, true, true, false);
    pWork->catapult_em[0].getPos(pWork->pos[0]);
    pWork->catapult_em[1].getPos(pWork->pos[1]);
    pWork->catapult_em[2].getPos(pWork->pos[2]);
    pWork->catapult_em[0].getAng(pWork->catapult_ang[0]);
    pWork->catapult_em[1].getAng(pWork->catapult_ang[1]);
    pWork->catapult_em[2].getAng(pWork->catapult_ang[2]);
    RSF_ON(pG->room_no, RSF_CATAPULTS_ON);
    SndRoomStrStart(1, 0, true);
    SceSetEventCancel(true, (void*)watchEventEnd, NULL, -1, true);
    SceEventStart(false);
    CamCtrl.CutCall(6);
    pWork->watch.setNoSuspend(true);
    setPosAng(&pWork->watch, -18813.0f, 8021.0f, -17090.0f, 0.44f);
    pWork->watch.setFindPL();
    SceSleep(1);
    Vec pos = { -15330.0f, 8021.0f, -12526.0f };
    pWork->watch.setGoto(&pos, 1);
    u32 time = 0;
    while (pWork->watch.ckGoto() && ++time < 120) {
        SceSleep(1);
    }
    pWork->watch.setGoto(&pPL->pos, 8);
    SceSleep(60);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    pWork->watch.setNoSuspend(false);
    CamCtrl.CutCall(7);
    pWork->catapult_em[0].setNoSuspend(true);
    pWork->catapult_em[1].setNoSuspend(true);
    pWork->catapult_em[2].setNoSuspend(true);
    pWork->catapult_em[1].setPos(51170.0f, 10500.0f, 6130.0f);
    pWork->catapult_em[2].setPos(51720.0f, 10500.0f, 2360.0f);
    pWork->catapult_em[0].setPos(52000.0f, 10500.0f, -1300.0f);
    pWork->catapult_em[0].setGoto(&pWork->pos[0], 1);
    pWork->catapult_em[1].setGoto(&pWork->pos[1], 1);
    pWork->catapult_em[2].setGoto(&pWork->pos[2], 1);
    SceSleep(80);
    SceSetEventCancel(false, NULL, NULL, -1, true);
    watchEventEnd();
}

/* All of them may throw once now. */
static void setNextCatapult()
{
    for (int i = 0; i < CATAPULT_NUM; i++) {
        pWork->catapult[i].is_next = 1;
    }
    RMF_ON(RMF_CATAPULTS_READY);
}

static void setCatapult(const CATAPULT_DATA* data)
{
    for (int i = 0; i < CATAPULT_NUM; i++) {
        pWork->catapult[i].on = 1;
        pWork->catapult[i].field_0x41 = 1;
        pWork->catapult[i].obj = SmdGetObjPtr(data[i].smd_no);
        pWork->catapult[i].obj->be_flag |= BE_MOVE;
        pWork->catapult[i].obj->ang.y = LIMIT_ANGLE(data[i].ang);
        pWork->catapult[i].step = 0;
        pWork->catapult[i].timer = 0;
        pWork->catapult[i].thrown = 0;
        pWork->catapult[i].area_num = 0;
        pWork->catapult[i].speed = 8000.0f;
        pWork->catapult[i].em_no = data[i].em_no;
        pWork->catapult[i].setNewArea(14, 10);
        pWork->catapult[i].setNewArea(11, 11);
        pWork->catapult[i].setNewArea(12, 12);
    }
    setNextCatapult();
    pWork->catapult_task = SceExec(SCE_TASK_ANY, (void*)catapultTask, NULL, 0, SCE_PRIORITY_2, NULL);
}

void cCatapult214::setNewArea(int area_, int hit_area_)
{
    if (area_num < CATAPULT_AREA_MAX) {
        area[area_num] = area_;
        hit_area[area_num] = hit_area_;
        area_num++;
    }
}

static void catapultTask()
{
    SceSleep(1);
    for (int i = 0; i < CATAPULT_NUM; i++) {
        pWork->catapult[i].em.setPtr(pWork->catapult[i].em_no, 4, false);
    }
    for (;;) {
        for (int i = 0; i < CATAPULT_NUM; i++) {
            pWork->catapult[i].is_near = 1;
            pWork->catapult[i].move();
        }
        pWork->wait--;
        SceSleep(1);
    }
}

void cCatapult214::move()
{
    if (!em.isActive() || !em.checkStatus(EM_STATUS_5)) {
        if (is_eff) {
            EffectEspgenDelete(0, rock->wk.esp_no, rock);
            EstSet(rock, -1, NULL, NULL, 1, 7, 0, 0, rock, NULL);
            is_eff = 0;
        }
        return;
    }
    if (!on) {
        return;
    }
    switch (step) {
    case 0:
        if (timer <= 0) {
            step = 1;
        }
        timer--;
        break;
    case 1:
        SceExec(SCE_TASK_ANY, (void*)setRockTask, this, 0, SCE_PRIORITY_2, NULL);
        ready = 0;
        step = 2;
        break;
    case 2:
        if (ready == true && RMF_CK(RMF_CATAPULTS_READY)) {
            step = 3;
        }
        break;
    case 3: {
        u8 eff_no = 1;

        rock->setEffAlways(eff_no, 0);
        step = 4;
        timer = 60;
        is_eff = eff_no;
        break;
    }
    case 4:
        if (timer <= 0) {
            if (pWork->wait <= 0) {
                if (checkHitArea() == true) {
                    if (is_near == true || is_next == true) {
                        is_next = 0;
                        pWork->wait = 15;
                        step = 5;
                    }
                }
            }
        }
        timer--;
        break;
    case 5:
        if (is_near == true) {
            setNextCatapult();
        }
        pWork->wait = 15;
        timer = 30;
        step = 6;
        break;
    case 6:
        if (timer <= 0) {
            step = 7;
        }
        timer--;
        break;
    case 7:
        SceExec(SCE_TASK_ANY, (void*)throwRockTask, this, 0, SCE_PRIORITY_2, NULL);
        step = 8;
        break;
    case 8:
        if (thrown == true) {
            thrown = true;
            timer = (u8)(Rnd() / 10);
            step = 0;
            is_eff = 0;
        }
        break;
    }
}

int cCatapult214::checkHitArea()
{
    for (int i = 0; i < area_num; i++) {
        if (SceAtHitCheck(area[i]) == true) {
            area_no = i;
            return true;
        }
    }
    return false;
}

/* He takes a rock and lays it on the catapult. */
static void setRockTask(cCatapult214* catapult)
{
    if (catapult->em.getHp() <= 0) {
        SceExit();
    }
    catapult->em.setFlag(1);
    catapult->em.motionSet(DataAdr(pG->room_data, 33), 10, 0, 1, 0);
    SceSleep(54);
    if (catapult->em.getHp() <= 0) {
        SceExit();
    }

    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };
    catapult->rock = SetRock(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), &pos, &ang, 0);
    if (catapult->em.getPtr()) {
        catapult->rock->setParent(catapult->em.getPtr(), 10, 0);
    }
    for (int i = 0; i < 50; i++) {
        if (catapult->em.getHp() <= 0) {
            catapult->rock->setTransMode(0);
            SceExit();
        }
        SceSleep(1);
    }
    catapult->setRock();
    catapult->obj->parts->ang.x = 0.0f;
    for (int i = 0; i < 10; i++) {
        catapult->obj->parts->ang.x += -0.024137001f;
        SceSleep(1);
    }
    catapult->ready = 1;
    SceExit();
}

void cCatapult214::setRock()
{
    Vec pos = (Vec){ rock_pos.x / obj->sca.x, rock_pos.y / obj->sca.y, rock_pos.z / obj->sca.z };

    rock->pos = pos;
    rock->setParent((cEm*)obj, 0, 0);
}

/* The arm goes up, the rock flies, the arm falls back and springs a few times. */
static void throwRockTask(cCatapult214* catapult)
{
    catapult->obj->parts->ang.x = -0.24137f;
    for (int i = 0; i < 10; i++) {
        catapult->obj->parts->ang.x += 0.13986999f;
        SceSleep(1);
    }
    catapult->throwRock();

    float speed = -PI / 45.0f;
    float end = -0.24137f;
    for (;;) {
        catapult->obj->parts->ang.x += speed;
        speed += -PI / 90.0f;
        if (catapult->obj->parts->ang.x < end) {
            catapult->obj->parts->ang.x = -0.24137f;
            break;
        }
        SceSleep(1);
    }
    for (int i = 0; i < 4; i++) {
        end *= 0.5f;
        speed *= -0.5f;
        for (;;) {
            catapult->obj->parts->ang.x += speed;
            speed += -PI / 90.0f;
            if (catapult->obj->parts->ang.x < end && speed < 0.0f) {
                catapult->obj->parts->ang.x = end;
                break;
            }
            SceSleep(1);
        }
    }
    SceExit();
}

void cCatapult214::throwRock()
{
    Vec start;
    Vec end;
    Vec dir;

    start.x = rock->parts->mat[3][0];
    start.y = rock->parts->mat[3][1];
    start.z = rock->parts->mat[3][2];
    if (is_target == true) {
        end = target;
    } else {
        int no = hit_area[area_no];

        if (no >= 0) {
            AreaGetInsidePos(end, SceAtPtr(no)->area);
        } else {
            getPosNearPlayer(&end);
        }
    }
    CalcParabolaVector(dir, start, end, speed);
    rock->setThrow2(&dir, NULL);
    thrown = 1;
}

/* A place in front of the player or behind him, not farther than the next wall */
static void getPosNearPlayer(Vec* pos)
{
    Vec front = { 0.0f, 0.0f, 1000.0f };
    Vec back = { 0.0f, 0.0f, -1000.0f };

    PSMTXMultVec(pPL->mat, &front, &front);
    PSMTXMultVec(pPL->mat, &back, &back);
    SatMgr.hitCheck(pPL->pos, front, &front, NULL, 0, 0);
    PSVECSubtract(&front, &back, &front);
    PSVECScale(&front, &front, fRand0_1());
    PSVECAdd(&front, &back, pos);
}

/* The gate goes up while the camera shows it from three sides. */
static void gateEvent()
{
    cObj* left = SmdGetObjPtr(0x15);
    cObj* right = SmdGetObjPtr(0x16);

    SceEventStart(false);
    SceExec(8, (void*)gateCutTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceSleep(30);
    SceSetEventCancel(true, (void*)gateEventEnd, NULL, -1, true);
    while (left->ang.y < PI / 2.0f) {
        left->ang.y += 0.01f;
        left->matUpdate();
        right->ang.y += 0.01f;
        right->matUpdate();
        SceSleep(1);
    }
    while (!RMF_CK(RMF_GATE_CUT_DONE)) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    gateEventEnd();
}

static void gateEventEnd()
{
    cObj* left = SmdGetObjPtr(0x15);
    cObj* right = SmdGetObjPtr(0x16);

    left->ang.y = PI / 2.0f;
    left->matUpdate();
    right->ang.y = PI / 2.0f;
    right->matUpdate();
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    RMF_OFF(RMF_DEBUG_GATE);
    if (pWork->is_gate_event == true) {
        SceAtExecute(8);
    }
    SceExit();
}

static void gateCutTask()
{
    for (u32 i = 3; i < 6; i++) {
        CamCtrl.CutCall(i);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
    }
    SceSleep(30);
    RMF_ON(RMF_GATE_CUT_DONE);
    SceExit();
}

void Evt_R214S00_Func(Event* evt, u32 arg)
{
}
