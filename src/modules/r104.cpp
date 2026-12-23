/* Room 104: groups of enemies that come again, those that patrol, and the event with the button at the first visit */
#include "new.h"
#include "noname.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "act_btn.h"
#include "cam_ctrl.h"
#include "em.h"
#include "em_door.h"
#include "em_wrap.h"
#include "event.h"
#include "global.h"
#include "item.h"
#include "light.h"
#include "main_mem.h"
#include "mes.h"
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
#include "st1.h"

/* What the game remembers of this room. */
enum R104_SAVE_FLAG {
    RSF_EVENT_S00_DONE = 1,
    RSF_SCENE_DONE = 14,
    RSF_RESERVE_SET = 15,
    RSF_DOOR_OPEN_0 = 16,
    RSF_DOOR_OPEN_1 = 17,
    RSF_DOOR_OPEN_2 = 18,
    RSF_LID_OPEN_0 = 19,
    RSF_LID_OPEN_1 = 20,
    RSF_EVENT_S10_DONE = 21,
    RSF_EVENT_S20_DONE = 22,
    RSF_LEFT = 23,
    RSF_RESET_END_0 = 24,            /* the first of the four groups does not come any more */
    RSF_RESET_END_1 = 25,
    RSF_RESET_END_2 = 26,
    RSF_RESET_END_3 = 27,
    RSF_EM_F8_SET = 29,
    RSF_EM_F2_SET = 30
};

/* What holds until the player leaves. */
enum R104_ROOM_FLAG {
    RMF_BUTTON_PRESSED = 0,
    RMF_RESET_SET_0 = 1,             /* the first of the four groups is there */
    RMF_RESET_SET_1 = 2,
    RMF_RESET_SET_2 = 3,
    RMF_RESET_SET_3 = 4,
    RMF_BUTTON_KIND = 5,             /* which of the two buttons has to be pressed */
    RMF_EVENT_S00_CANCELLED = 8      /* the player has skipped the scene */
};

/* Three enemies that come back when all of them are dead */
struct EM_RESET_DATA {
    u32 em_no[3];                    /* 0x00: lines in the list of enemies */
    int flag_no;                     /* 0x0C: flag of the room that is cleared at the start */
    int flag_no2;                    /* 0x10: the one instead of it when this one is on */
    int end_flag;                    /* 0x14: when it is on, nothing is cleared */
    u32 set_flag;                    /* 0x18: they are there (until the player leaves the room) */
    int stop_flag;                   /* 0x1C: they do not come any more */
    /* size 0x20 */
};

class EmReset {
public:
    EM_RESET_DATA data;              /* 0x00 */
    int count;                       /* 0x20: how often they came */
    int no;                          /* 0x24 */
    cEmWrap em[3];                   /* 0x28 */
    /* size 0x4C */

    void init(EM_RESET_DATA& d, int n);
    bool set();
};

struct EM_PATROL_DATA {
    u32 em_no;                       /* 0x00 */
    Vec pos;                         /* 0x10 */
    int mode;                        /* 0x20 */
    /* size 0x30 */
};

/* An enemy that walks to and fro between his place and another one. */
class cPatrol104 {
public:
    int on;                          /* 0x00 */
    cEmWrap em;                      /* 0x04 */
    u32 num;                         /* 0x10 */
    u32 now;                         /* 0x14 */
    Vec pos[2];                      /* 0x20 */
    int mode;                        /* 0x40: 1 = he goes away when the others come, 2 = he attacks */
    /* size 0x50 */

    void getNextTarget(tagVec& target);
    void init(EM_PATROL_DATA& data);
    void move();
};

struct R104_WORK {
    u8 field_0x00[4];                /* 0x000 */
    u32 em_num;                      /* 0x004 */
    u32 field_0x08;                  /* 0x008 */
    EmReset reset[4];                /* 0x00C */
    u32 str_id;                      /* 0x13C: the sound of the scene */
    cEmDoor* door[2];                /* 0x140 */
    cEmWrap em;                      /* 0x148 */
    SCE_TASK* bgm_task;              /* 0x154 */
};

static R104_WORK* pWork;

EM_RESET_DATA em_reset_data[4] = {
    { { 0xD9, 0xDA, 0xDB }, 2, 3, 4, RMF_RESET_SET_0, RSF_RESET_END_0 },
    { { 0xDC, 0xDD, 0xDE }, 5, 6, 7, RMF_RESET_SET_1, RSF_RESET_END_1 },
    { { 0xDF, 0xE0, 0xE1 }, 8, 9, 10, RMF_RESET_SET_2, RSF_RESET_END_2 },
    { { 0xE2, 0xE3, 0xE4 }, 11, 12, 13, RMF_RESET_SET_3, RSF_RESET_END_3 }
};
EM_PATROL_DATA em_patrol_data[6] = {
    { 0xF0, { 16350.0f, 70.0f, -4050.0f }, 0 },
    { 0xF1, { 31430.0f, 6740.0f, -16170.0f }, 2 },
    { 0xF3, { 28880.0f, 7900.0f, -29940.0f }, 1 },
    { 0xF4, { 4690.0f, -1950.0f, -4430.0f }, 0 },
    { 0xF6, { 11080.0f, -90.0f, -18990.0f }, 1 },
    { 0xF7, { 24710.0f, 3570.0f, -27760.0f }, 2 }
};

static void bgmTask();
static void reserveTask();
static void openLid(u32 no, int opened);
static void setOpenedLid(int no);
static void openLidTask(int no);
static void openDoor(u32 no, int opened);
static void setOpenedDoor(int no);
static void openDoorTask(int no);
static void patrolTask();
static void sceneEnd();
static void sceneTask();
static void keyTask();
static void lockTask();
static int getArea();
static void setReset(int area);
static void emTask();
static void event20Task();
static void event10Task();
static void event00Task();
static void actBtnFunc();
static void exitFunc();
static void Evt_R104S00_Func(Event* evt, u32 no);
static void Evt_R104S01_Func(Event* evt, u32 no);

void R104Init()
{
    pWork = (R104_WORK*)mem_calloc(sizeof(R104_WORK), NULL, 0, true, 13, 16);
    STA_ON(STATUS_FLAG_53);
    if (getRoomEtcDoor(1, &pWork->door[0], 1)) {
        if (getRoomEtcDoor(2, &pWork->door[1], 1)) {
            pWork->door[0]->setDoor(pWork->door[1]);
        }
        pWork->door[0]->setAddColor(0x28, 0x28, 0x28);
        pWork->door[1]->setAddColor(0x28, 0x28, 0x28);
    }
    EvtMgr.SetFunc("evt_r104s00_func", (u32)Evt_R104S00_Func);
    EvtMgr.SetFunc("evt_r104s01_func", (u32)Evt_R104S01_Func);
    if (DebugTrg(1) == 1) {
        RSF_ON(pG->room_no, RSF_EVENT_S00_DONE);
    }
    EmReadSearch(0x13, NULL, 0);
    if (!RSF_CK(pG->room_no, RSF_EVENT_S00_DONE)) {
        SceExec(SCE_TASK_ANY, (void*)event00Task, NULL, 0, SCE_PRIORITY_2, NULL);
    } else {
        SceExec(SCE_TASK_ANY, (void*)emTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SceExec(SCE_TASK_ANY, (void*)patrolTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    if (!RSF_CK(pG->room_no, RSF_EVENT_S10_DONE)) {
        SceAtDataSet_exec(0x11, SCE_LEVEL_ANY, 0, (void*)event10Task, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_EVENT_S20_DONE)) {
        if (RSF_CK(pG->room_no, RSF_EVENT_S00_DONE)) {
            EvtMgr.EvtReadMram("event/evd/r104s20.evd", 0, NULL, EventMgr::EvtReadBlockType_0, 0);
        }
        SceAtDataSet_exec(0x12, SCE_LEVEL_ANY, 0, (void*)event20Task, NULL, 1);
    }
    SceAtSetEnable(0x97, true);
    cModel* item = SceAtItemModelPtr(0x97);
    if (item) {
        item->light_info.flag = (item->light_info.flag & ~0x20) | 0x10;
        item->setNoSuspend(true);
    }
    if (!Flg_ck(pG->door_flag, 9)) {
        SceAtSetEnable(0x97, false);
        SceAtDataSet_exec(0, SCE_LEVEL_ANY, 0, (void*)lockTask, NULL, 1);
        SceExec(SCE_TASK_ANY, (void*)keyTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    if (!RSF_CK(pG->room_no, RSF_SCENE_DONE)) {
        SceAtDataSet_exec(10, SCE_LEVEL_ANY, 0, (void*)sceneTask, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_RESERVE_SET)) {
        SceAtDataSet_exec(14, SCE_LEVEL_ANY, 0, (void*)reserveTask, NULL, 1);
    }
    SceSetItemEvent(11, 0x84, RSF_DOOR_OPEN_0, 7, (void*)openDoorTask, (void*)setOpenedDoor, (void*)0, false);
    SceSetItemEvent(12, 0x8E, RSF_DOOR_OPEN_1, 8, (void*)openDoorTask, (void*)setOpenedDoor, (void*)1, false);
    SceSetItemEvent(13, 0x89, RSF_DOOR_OPEN_2, 9, (void*)openDoorTask, (void*)setOpenedDoor, (void*)2, false);
    SceSetItemEvent(15, 0x8F, RSF_LID_OPEN_0, 10, (void*)openLidTask, (void*)setOpenedLid, (void*)0, false);
    SceSetItemEvent(16, 0x90, RSF_LID_OPEN_1, 11, (void*)openLidTask, (void*)setOpenedLid, (void*)1, false);
    pWork->bgm_task = SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    if (!RSF_CK(pG->room_no, RSF_LEFT)) {
        SceAtSetDoorFunc(0, (void*)exitFunc, NULL);
    }
}

void R104Main()
{
    if (RSF_CK(pG->room_no, RSF_EVENT_S20_DONE)) {
        if (Flg_ck(pG->loop_flag, 0)) {
            pWork->em.setTrans(true);
            pWork->em.setMove(true);
        } else {
            pWork->em.setTrans(false);
            pWork->em.setMove(false);
        }
    }
}

/* The music plays from the first enemy that finds the player to the last one that is dead. */
static void bgmTask()
{
    while (SceCkFindPL(NULL) != 1) {
        SceSleep(1);
    }
    SndRoomStrStart(1, 3, true);
    for (;;) {
        if (RSF_CK(pG->room_no, RSF_RESET_END_0) && RSF_CK(pG->room_no, RSF_RESET_END_1) &&
            RSF_CK(pG->room_no, RSF_RESET_END_2) && RSF_CK(pG->room_no, RSF_RESET_END_3) &&
            RSF_CK(pG->room_no, RSF_RESERVE_SET) && RSF_CK(pG->room_no, RSF_EM_F8_SET) && RSF_CK(pG->room_no, RSF_EM_F2_SET)) {
            break;
        }
        SceSleep(1);
    }
    while (SceCountEmAlive(0x10, 0x20) != 0) {
        SceSleep(1);
    }
    SndRoomStrStop(3);
    SceExit();
}

static void reserveTask()
{
    RSF_ON(pG->room_no, RSF_RESERVE_SET);
    pG->em_list[0xFC].flag |= 1;
    pG->em_list[0xFD].flag |= 1;
    setEm(0xFC, -1, false, true, true);
    setEm(0xFD, -1, false, true, true);
    pWork->em_num += 2;
    SceExit();
}

static void openLid(u32 no, int opened)
{
    cObj* obj = NULL;
    float ang = 0.0f;

    switch (no) {
    case 0:
        obj = SmdGetObjPtr(0x36);
        ang = 1.7f;
        break;
    case 1:
        obj = SmdGetObjPtr(0x38);
        ang = 1.7f;
        break;
    default:
        SceExit();
        break;
    }
    if (obj) {
        obj->be_flag |= BE_MOVE;
        if (opened == 1) {
            obj->parts->ang.z = ang;
        } else {
            ang /= 30.0f;
            SndCall(6, 0x5B, NULL, 0, 0, NULL);
            for (int i = 0; i < 30; i++) {
                if (obj) {
                    obj->parts->ang.z += ang;
                }
                SceSleep(1);
            }
        }
    }
}

static void setOpenedLid(int no)
{
    openLid(no, 1);
    SceExit();
}

static void openLidTask(int no)
{
    openLid(no, 0);
}

static void openDoor(u32 no, int opened)
{
    cObj* obj = NULL;
    float ang = 0.0f;

    switch (no) {
    case 0:
        obj = SmdGetObjPtr(0x29);
        ang = -2.0943952f;
        break;
    case 1:
        obj = SmdGetObjPtr(0x2A);
        ang = -2.7925267f;
        break;
    case 2:
        obj = SmdGetObjPtr(0x2B);
        ang = -2.7925267f;
        break;
    default:
        SceExit();
        break;
    }
    if (obj) {
        obj->be_flag |= BE_MOVE;
        if (opened == 1) {
            obj->parts->ang.y = ang;
        } else {
            ang /= 30.0f;
            SndCall(6, 0x1C, NULL, 0, 0, NULL);
            for (int i = 0; i < 30; i++) {
                if (obj) {
                    obj->parts->ang.y += ang;
                }
                SceSleep(1);
            }
        }
    }
}

static void setOpenedDoor(int no)
{
    openDoor(no, 1);
    SceExit();
}

static void openDoorTask(int no)
{
    openDoor(no, 0);
}

void cPatrol104::getNextTarget(tagVec& target)
{
    now++;
    if (now >= num) {
        now = 0;
    }
    target = pos[now];
}

void cPatrol104::init(EM_PATROL_DATA& data)
{
    em.setPtr(data.em_no, -1, false);
    if (em.isAlive() == 1) {
        on = 1;
        em.getPos(pos[0]);
        pos[1] = data.pos;
        num = 2;
        now = 1;
        mode = data.mode;
        em.setGoto(&data.pos, 6);
    } else {
        on = 0;
    }
}

void cPatrol104::move()
{
    if (!on) {
        return;
    }
    if (RSF_CK(pG->room_no, RSF_RESERVE_SET)) {
        if (mode == 1) {
            em.destroy();
            return;
        }
        if (mode == 2) {
            em.setFindPL();
            on = 0;
            return;
        }
    }
    if (em.isAlive() == 0 || em.ckFindPL() == 1) {
        on = 0;
        return;
    }
    if (em.ckGoto() == 0) {
        Vec target;

        getNextTarget(target);
        em.setGoto(&target, 6);
    }
}

static void patrolTask()
{
    SceSleep(1);
    u32 num = 6;
    cPatrol104 patrol[6];
    for (u32 i = 0; i < num; i++) {
        patrol[i].init(em_patrol_data[i]);
    }
    SceSleep(1);
    for (;;) {
        for (u32 i = 0; i < num; i++) {
            patrol[i].move();
        }
        SceSleep(1);
    }
}

static void sceneEnd()
{
    SndStrReq(pWork->str_id, 4, 0x32, 0);
    CamCtrl.Comeback(0);
    SPF_OFF(STOP_FLAG_03);
    SceEventEnd(0);
    SceExit();
}

static void sceneTask()
{
    RSF_ON(pG->room_no, RSF_SCENE_DONE);
    if (SceCkFindPL(NULL) == 1) {
        SceExit();
    }
    pWork->str_id = SndStrReq(0, 0x15, 0x80000003, 0, 0, 0.0f);
    SceSetEventCancel(true, (void*)sceneEnd, NULL, -1, true);
    SceEventStart(true);
    SPF_ON(STOP_FLAG_03);
    STA_OFF(STATUS_FLAG_23);
    CamCtrl.CutCall(4);
    while (CamCtrl.IsMotionEnd() == 0) {
        SceSleep(1);
    }
    sceneEnd();
}

/* The two halves of the emblem are one: the door opens. */
static void keyTask()
{
    while (ItemMgr.check(ITEM_HEXAGONAL_EMBLEM) != 1) {
        SceSleep(1);
    }
    SceEventStart(false);
    CamCtrl.CutCall(12);
    SceSleep(20);
    SceAtSetEnable(0x97, true);
    SndCall(6, 3, NULL, 0, 0, NULL);
    SceMesSet(1, 0, 1, 100, mesBottom());
    Flg_on(pG->door_flag, 9);
    SceAtDataReset(0);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static void lockTask()
{
    SceUpCut(0, 12, 2, UP_CUT_ATTR_CAMERA_STAYS);
    if (ItemMgr.num(ITEM_HEXAGONAL_EMBLEM) == 0) {
        if (ItemMgr.num(ITEM_EMBLEM_RIGHT) == 1 && ItemMgr.num(ITEM_EMBLEM_LEFT) == 1) {
            SubScreenOpen(SS_OPEN_ITEM, SS_ATTR_EVENT);
        } else {
            CamCtrl.Comeback(0);
        }
    } else {
        SubScreenOpen(SS_OPEN_ITEM, SS_ATTR_EVENT);
    }
    SceExit();
}

void EmReset::init(EM_RESET_DATA& d, int n)
{
    data.em_no[0] = d.em_no[0];
    data.em_no[1] = d.em_no[1];
    data.em_no[2] = d.em_no[2];
    data.flag_no = d.flag_no;
    data.flag_no2 = d.flag_no2;
    data.end_flag = d.end_flag;
    data.set_flag = d.set_flag;
    data.stop_flag = d.stop_flag;
    count = 0;
    no = n;
    if (!RSF_CK(pG->room_no, data.end_flag)) {
        if (RSF_CK(pG->room_no, data.flag_no2)) {
            RSF_OFF(pG->room_no, data.flag_no2);
        } else {
            RSF_OFF(pG->room_no, data.flag_no);
        }
    }
}

bool EmReset::set()
{
    if (count >= 2) {
        RSF_ON(pG->room_no, data.stop_flag);
        return false;
    }
    if (RSF_CK(pG->room_no, data.stop_flag)) {
        return false;
    }
    if (!RMF_CK(data.set_flag)) {
        em[0].setEm(data.em_no[0], -1, false, false, true);
        em[1].setEm(data.em_no[1], -1, false, false, true);
        em[2].setEm(data.em_no[2], -1, false, false, true);
        RMF_ON(data.set_flag);
        count = 0;
    } else {
        if (em[0].ckResetEnable() != 1 || em[1].ckResetEnable() != 1 || em[2].ckResetEnable() != 1) {
            return false;
        }
        em[0].setReset();
        em[1].setReset();
        em[2].setReset();
    }
    count++;
    return true;
}

/* The part of the village where the player is, -1 = none */
static int getArea()
{
    if (SceAtHitCheck(4) == 1) {
        return 0;
    }
    if (SceAtHitCheck(5) == 1) {
        return 1;
    }
    if (SceAtHitCheck(6) == 1 || SceAtHitCheck(7) == 1) {
        return 2;
    }
    if (SceAtHitCheck(8) == 1) {
        return 3;
    }
    return -1;
}

static void setReset(int area)
{
    switch (area) {
    case 0:
        if (pWork->reset[2].set() != 1) {
            pWork->reset[3].set();
        }
        break;
    case 1:
        if (pWork->reset[3].set() != 1) {
            pWork->reset[2].set();
        }
        break;
    case 2:
        if (pWork->reset[0].set() != 1) {
            pWork->reset[1].set();
        }
        break;
    case 3:
        if (pWork->reset[1].set() != 1) {
            pWork->reset[0].set();
        }
        break;
    }
}

static void emTask()
{
    SceSleep(1);
    pWork->em_num = SceCountEmAlive(0x10, 0x20);
    if (pWork->em_num < 11) {
        pWork->em_num = 10;
    }
    pWork->field_0x08 = 0;
    for (u32 i = 0; i < 4; i++) {
        pWork->reset[i].init(em_reset_data[i], i);
    }
    for (;;) {
        SceSleep(1);
        if (!RSF_CK(pG->room_no, RSF_RESERVE_SET)) {
            continue;
        }
        u32 num = SceCountEmAlive(0x10, 0x20);
        if (SceAtHitCheck(3) == 1) {
            pWork->reset[1].count = 2;
            RSF_ON(pG->room_no, 5);
            RSF_ON(pG->room_no, 6);
            RSF_ON(pG->room_no, 7);
        }
        if (!RSF_CK(pG->room_no, RSF_EM_F8_SET) && SceAtHitCheck(0x15) == 1) {
            EmFarDeleteNoWrap(7, 0);
            RSF_ON(pG->room_no, RSF_EM_F8_SET);
            setEm(0xF8, -1, false, true, true);
            setEm(0xF9, -1, false, true, true);
            continue;
        }
        if (!RSF_CK(pG->room_no, RSF_EM_F2_SET) && num < 8 && (SceAtHitCheck(0x16) == 1 || SceAtHitCheck(0x17) == 1)) {
            RSF_ON(pG->room_no, RSF_EM_F2_SET);
            setEm(0xF2, -1, false, true, true);
            setEm(0xFE, -1, false, true, true);
            continue;
        }
        int area = getArea();
        if (area >= 0 && num < 7) {
            setReset(area);
        }
    }
}

static void event20Task()
{
    while (SceCheckEventStart() == 0) {
        SceSleep(1);
    }
    SndRoomStrStop(3);
    SceKill(pWork->bgm_task);
    RSF_ON(pG->room_no, RSF_EVENT_S20_DONE);
    EvtMgr.EvtReadExec("event/evd/r104s20.evd", 0, 0);
    FadeOut(1, 0);
    cEm* em = setEm(0x5E, -1, false, true, true);
    pWork->em.setPtr(em, true);
    setPosAng(pPL, -11843.0f, 0.0f, 12672.0f, 0.5f);
    FadeOut(1, 0);
    SubScreenOpen(SS_OPEN_SHOP, SS_ATTR_NONE);
    SceSleep(1);
    pWork->bgm_task = SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

static void event10Task()
{
    while (SceCheckEventStart() == 0) {
        SceSleep(1);
    }
    SCF_ON(SCENARIO_FLAG_31);
    RSF_ON(pG->room_no, RSF_EVENT_S10_DONE);
    EvtMgr.EvtReadExec("event/evd/r104s10.evd", 0, 0);
    SceExit();
}

static void event00Task()
{
    RSF_ON(pG->room_no, RSF_EVENT_S00_DONE);
    /* which of the two buttons has to be pressed */
    if (Rnd() & 0x80) {
        RMF_ON(RMF_BUTTON_KIND);
    } else {
        RMF_OFF(RMF_BUTTON_KIND);
    }
    bool skip = SYS_CK(SYSTEM_FLAG_19) != 0;
    if (SYS_CK(SYSTEM_FLAG_19) == 0) {
        SceEventStart(false);
        SYS_ON(SYSTEM_FLAG_15);
        if (pWork->door[0]) {
            pWork->door[0]->setOpenLock(1);
        }
        if (pWork->door[1]) {
            pWork->door[1]->setOpenLock(0);
        }
        EvtMgr.DivEvent(true);
        if (EvtMgr.EvtReadExec("event/evd/r104s00.evd", 0, 0x20) &&
            (!RMF_CK(RMF_EVENT_S00_CANCELLED) || EvtMgr.EvtReadExec("event/evd/r104s00c.evd", 0, 0x20))) {
            SYS_ON(SYSTEM_FLAG_15);
            if (RMF_CK(RMF_BUTTON_PRESSED)) {
                EvtMgr.EvtReadExec("event/evd/r104s01.evd", 0, 0x20);
            } else {
                SYS_OFF(SYSTEM_FLAG_19);
                EvtMgr.EvtReadExec("event/evd/r104s02.evd", 0, 2);
                for (;;) {
                    SceSleep(1);
                }
            }
        }
        if (pWork->door[0]) {
            pWork->door[0]->setNormal();
        }
        if (pWork->door[1]) {
            pWork->door[1]->setNormal();
        }
        EvtMgr.DivEvent(false);
        SceEventEnd(0);
    }
    setEm(0xF0, -1, false, true, true);
    setEm(0xF1, -1, false, true, true);
    setEm(0xF3, -1, false, true, true);
    setEm(0xF4, -1, false, true, true);
    setEm(0xF6, -1, false, true, true);
    setEm(0xF7, -1, false, true, true);
    setEm(0xFB, -1, false, true, true);
    SceExec(SCE_TASK_ANY, (void*)patrolTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExec(SCE_TASK_ANY, (void*)emTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SndBgmTblSet(0x104, 3);
    FadeKill(FADE_NO_2);
    if (!skip) {
        STA_OFF(STATUS_FLAG_73);
        OpeSetOpenTerm((OpeMdtNo)4, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    }
    SndRoomBgmVolSet(0, 0x28, 0);
    SceExit();
}

static void actBtnFunc()
{
    RMF_ON(RMF_BUTTON_PRESSED);
}

static void exitFunc()
{
    SndBgmTblSet(0x104, 1);
    RSF_ON(pG->room_no, RSF_LEFT);
}

static void Evt_R104S00_Func(Event* evt, u32 no)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        if (RMF_CK(RMF_EVENT_S00_CANCELLED)) {
            EvtCancelCut(evt, 30);
        }
        break;
    case EVT_FUNC_MOVE:
        switch (evt->cut) {
        case 0:
            if (evt->frame == 0) {
                FadeOut(2, 0);
            }
            if (evt->frame == 120) {
                FadeIn(2, 60);
            }
            break;
        case 30:
            evt->CancelNoSet();
            SPF_OFF(STOP_FLAG_17);
            if (!RMF_CK(RMF_BUTTON_PRESSED)) {
                evt->ActBtnInit();
                if (!RMF_CK(RMF_BUTTON_KIND)) {
                    ActBtn.set(ACTION_TYPE_DODGE, SCE_PRIORITY_5, (void*)actBtnFunc, NULL, 0x42, ActionButton::BTN_A_B,
                               ACTION_FUNC_TYPE_CALL, NULL);
                } else {
                    ActBtn.set(ACTION_TYPE_DODGE, SCE_PRIORITY_5, (void*)actBtnFunc, NULL, 0x42, ActionButton::BTN_L_R,
                               ACTION_FUNC_TYPE_CALL, NULL);
                }
            } else {
                evt->CancelSet();
            }
            break;
        }
        break;
    case EVT_FUNC_END:
        break;
    case EVT_FUNC_CANCEL:
        if (!evt->FlgCkStatus(Event::EVT_STATUS_17)) {
            RMF_ON(RMF_EVENT_S00_CANCELLED);
        }
        break;
    }
}

static void Evt_R104S01_Func(Event* evt, u32 no)
{
    if (evt->func_no == EVT_FUNC_END) {
        FadeOut(2, 0);
    }
}
