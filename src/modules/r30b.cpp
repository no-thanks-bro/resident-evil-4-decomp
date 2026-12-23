/* Room 30b: the crane with the magnet */
#include "fade_white.h"
#include "flag_rsf.h"
#include "noname.h"
#include "act_btn.h"
#include "cam_ctrl.h"
#include "em10.h"
#include "em_ctrl.h"
#include "em_set.h"
#include "em_wrap.h"
#include "event.h"
#include "fade.h"
#include "foot_shadow.h"
#include "global.h"
#include "main_mem.h"
#include "math.h"
#include "mes.h"
#include "model.h"
#include "motion.h"
#include "pad.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "read.h"
#include "rnd.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "st3.h"
#include "sub.h"
#include "vu0vec.h"

/* What the game remembers of this room. */
enum R30B_SAVE_FLAG {
    RSF_START_DONE = 0,
    RSF_BOX_OPEN = 1,
    RSF_CRANE_DONE = 2,              /* the crane cannot be steered any more */
    RSF_GATE_DONE = 3,               /* somebody has closed the gate in front of the player */
    RSF_GATE_SHUT = 5,
    RSF_LEVER_PULLED = 6,
    RSF_NEAR_CRANE = 7,              /* the player has come to area 16 */
};

/* What holds until the player leaves. */
enum R30B_ROOM_FLAG {
    RMF_SEARCH_STARTED = 0,          /* the first one is caught, the others look for the player */
    RMF_ATTACK_STARTED = 1,
    RMF_CAUGHT0 = 2,                 /* the enemies that the crane has caught */
    RMF_CAUGHT1 = 3,
    RMF_CAUGHT2 = 4,
    RMF_CAUGHT3 = 5,
};

#define EM_NUM 11
#define CATCH_NUM 4      /* the first four can be caught by the crane */

/* The crane with the magnet, which the player steers. */
struct CRANE {
    u32 step;                        /* 0x00 */
    Vec pos;                         /* 0x10 */
    int count;                       /* 0x20 */
    int is_run;                      /* 0x24 */
    int em_no[EM_NUM];               /* 0x28: who hangs on it */
    int em_num;                      /* 0x54 */
    Vec speed;                       /* 0x60 */
};

struct R30B_WORK {
    cObj* hook;                      /* 0x0000 */
    cObj* wire;                      /* 0x0004 */
    cObj* shadow;                    /* 0x0008 */
    cEmPatrol patrol[EM_NUM];        /* 0x0010 */
    cEmRouteRun run[EM_NUM];         /* 0x1770 */
    cEmRouteExec route[EM_NUM];      /* 0x2ED0 */
    cEmWrap em[EM_NUM];              /* 0x4630 */
    CRANE crane;                     /* 0x46C0 */
    int rest;                        /* 0x4730 */
    int time;                        /* 0x4734: since the first one was caught */
    u32 se;                          /* 0x4738 */
    int is_bgm;                      /* 0x473C */
    u8 field_0x4740[0x10];           /* 0x4740 */
};

extern FOOT_SHADOW_TBL Obm72_fs_tbl;

static R30B_WORK* pWork;

static float shadow_y = -1000.0f;
static float shadow_x = -200.0f;
static float shadow_z = 700.0f;
static float crane_speed = 100.0f;
static float crane_accel = 5.0f;

static Vec patrol_tbl0[] = { { -11900.0f, -2000.0f, -6500.0f }, { -7000.0f, -2000.0f, -5000.0f } };
static Vec patrol_tbl2[] = { { -11500.0f, -2000.0f, -600.0f }, { -7400.0f, -2000.0f, -200.0f } };
static TarWork route_tbl0[] = { { { -6870.0f, -2000.0f, -3900.0f }, 14 } };
static TarWork route_tbl1[] = { { { -11590.0f, 1000.0f, -12800.0f }, 8 }, { { -8790.0f, -2000.0f, -2610.0f }, 14 } };
static TarWork route_tbl3[] = { { { -6000.0f, -2000.0f, -1200.0f }, 14 } };
static TarWork route_tbl2[] = { { { -11590.0f, 1000.0f, -12800.0f }, 8 }, { { -7480.0f, -2000.0f, 1400.0f }, 14 } };
static TarWork route_tbl2_near[] = { { { -7480.0f, -2000.0f, 1400.0f }, 14 } };
static Vec run_tbl[] = {
    { -5600.0f, -2000.0f, -4900.0f }, { -5780.0f, 1000.0f, -14700.0f }, { -10000.0f, 1000.0f, -14700.0f }
};
static Vec run_tbl_near[] = { { -5600.0f, -2000.0f, -4900.0f } };

static void setOpenedBox(int no);
static void openBox(int no);
static void walkToGate();
static void gateEvent();
static void endGateEvent();
static void lever();
static void endLever();
static void moveGate(int is_close, int is_attack);
static void setGate(int is_close);
static void setEmTask();
int CalcMovePosDistAdd2(Vec* pos, const Vec* to, float max, Vec* speed, float accel);
static void enterCrane();
static void craneTask();
static void startEvent();
void Evt_R30BS00_Func(Event* evt, u32);
static void setPatrol();
static void searchTask();
static void attackTask();
static void attackTaskNear();
static void setCaught(int no);
static bool isCaught(int no);
static void bgmTask();

void R30bInit()
{
    pWork = (R30B_WORK*)mem_calloc(sizeof(R30B_WORK), NULL, 0, true, 13, 16);
    EvtMgr.SetFunc("evt_r30bs00_func", (u32)Evt_R30BS00_Func);
    if (STA_CK(STATUS_FLAG_65)) {
        if (!RSF_CK(pG->room_no, RSF_START_DONE)) {
            SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)startEvent, NULL, 1);
        }
        SceAtSetEnable(2, false);
        SceAtSetEnable(3, true);
    } else {
        SceAtSetEnable(2, true);
        SceAtSetEnable(3, false);
    }
    if (!STA_CK(STATUS_FLAG_65) && !RSF_CK(pG->room_no, RSF_CRANE_DONE)) {
        SceAtDataSet_exec(4, SCE_LEVEL_ANY, 0, (void*)craneTask, NULL, 1);
        SceAtDataSet_exec(16, SCE_LEVEL_ANY, 0, (void*)enterCrane, NULL, 1);
        SceAtSetEnable(6, false);
    } else {
        SceAtSetEnable(6, true);
    }
    Vec pos = { -14000.0f, 3000.0f, -5000.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };
    pWork->hook = SetObjSmd((u32)DataAdr(pG->room_data, 31), (u32)DataAdr(pG->room_data, 32), pos, ang, 0x10, true);
    cObj* hook = pWork->hook;
    if (hook) {
        MotionSetCore(hook, &hook->motion, (void*)DataAdr(pG->room_data, 33), NULL, 0, 1, 0);
        hook->be_flag |= BE_NO_CLIP;
        pWork->shadow =
            SetObjSmd((u32)DataAdr(pG->room_data, 31), (u32)DataAdr(pG->room_data, 32), hook->pos, hook->ang, 0x10, true);
        cObj* shadow = pWork->shadow;
        if (shadow) {
            MotionSetCore(shadow, &shadow->motion, (void*)DataAdr(pG->room_data, 33), NULL, 0, 1, 0);
            shadow->pos.y += shadow_y;
            shadow->pos.z += shadow_z;
            shadow->pos.x += shadow_x;
            shadow->be_flag |= BE_FOOT_SHADOW | BE_NO_CLIP;
            Vec sca = { 0.01f, 0.01f, 0.01f };
            shadow->setSca(sca);
            shadow->foot_shadow = &Obm72_fs_tbl;
            shadow->light_info.flag = 4;
        }
        pWork->wire =
            SetObjSmd((u32)DataAdr(pG->room_data, 40), (u32)DataAdr(pG->room_data, 32), hook->pos, hook->ang, 0x10, true);
        cObj* wire = pWork->wire;
        if (wire) {
            wire->be_flag |= BE_NO_CLIP;
        }
        cObj* rail = SmdGetObjPtr(13);
        if (rail) {
            rail->setPos(rail->pos.x, rail->pos.y, hook->pos.z);
        }
    }
    pWork->rest = 3;
    pWork->time = 0;
    if (!STA_CK(STATUS_FLAG_65)) {
        pWork->em[0].setPtr(0x35, -1, false);
        pWork->em[1].setPtr(0x36, -1, false);
        pWork->em[2].setPtr(0x3F, -1, false);
        pWork->em[3].setPtr(0x43, -1, false);
        setPatrol();
    } else {
        EmReadSearch(GetEmIdFromList(0x35) & 0xFF, NULL, 0);
        SceExec(SCE_TASK_ANY, (void*)setEmTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
        if (!RSF_CK(pG->room_no, RSF_GATE_DONE)) {
            SceAtDataSet_exec(9, SCE_LEVEL_ANY, 0, (void*)gateEvent, NULL, 1);
        }
    }
    SceAtDataSet_exec(8, SCE_LEVEL_ANY, 0, (void*)lever, NULL, 1);
    if (RSF_CK(pG->room_no, RSF_GATE_SHUT)) {
        setGate(1);
    } else {
        setGate(0);
    }
    SceSetItemEvent(5, 0x80, RSF_BOX_OPEN, 4, (void*)openBox, (void*)setOpenedBox, (void*)0x80, false);
}

void R30bMain()
{
}

static void setOpenedBox(int no)
{
    if (no == 0x80) {
        OpenBoxMain(OPEN_BOX_DOOR_Y_PLUS, true, 28, 29, -1, -1);
    }
    SceExit();
}

static void openBox(int no)
{
    if (no == 0x80) {
        OpenBoxMain(OPEN_BOX_DOOR_Y_PLUS, false, 28, 29, -1, -1);
    }
}

static void walkToGate()
{
    Vec pos = { 6630.0f, 0.0f, 3660.0f };

    pWork->em[9].setEm(0x61, -1, false, true, true);
    cEmWrap* em = &pWork->em[9];
    em->setNoSuspend(true);
    em->setGoto(&pos, 4);
    while (em->ckGoto()) {
        SceSleep(1);
    }
    SndCall(6, 4, NULL, 0, 0, NULL);
    for (int i = 0; i < 20; i++) {
        SceSleep(1);
    }
}

/* Somebody closes the gate in front of the player. */
static void gateEvent()
{
    if (RSF_CK(pG->room_no, RSF_GATE_SHUT)) {
        SceExit();
    }
    if (RSF_CK(pG->room_no, RSF_GATE_DONE)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_GATE_DONE);
    SceAtSetEnable(9, false);
    SceEventStart(true);
    pWork->se = 0;
    SceSetEventCancel(true, (void*)endGateEvent, NULL, -1, true);
    CamCtrl.CutCall(6);
    walkToGate();
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    moveGate(1, 0);
    SceSetEventCancel(false, NULL, NULL, -1, true);
    endGateEvent();
}

static void endGateEvent()
{
    if (pWork->se) {
        SndStop(pWork->se, 0);
        pWork->se = 0;
    }
    setGate(1);
    pWork->em[9].setNoSuspend(false);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* The lever that opens the gate again. The first time enemies wait behind it. */
static void lever()
{
    if (!RSF_CK(pG->room_no, RSF_GATE_SHUT)) {
        SceUpCut(6, -1, -1, UP_CUT_ATTR_CAMERA_STAYS);
        SceExit();
    }
    SceEventStart(true);
    SceMesCamSndSet(5, -1, -1, UP_CUT_ATTR_CAMERA_STAYS);
    if (SceMesGetSelection() != 1) {
        CamCtrl.Comeback(0);
        SceEventEnd(0);
        SceExit();
        return;
    }
    if (!RSF_CK(pG->room_no, RSF_LEVER_PULLED)) {
        pWork->em[4].setEm(0x37, -1, false, true, true);
        pWork->em[5].setEm(0x38, -1, false, true, true);
        pWork->em[6].setEm(0x5F, -1, false, true, true);
        pWork->em[4].setNoSuspend(true);
        pWork->em[5].setNoSuspend(true);
        pWork->em[6].setNoSuspend(true);
        SndRoomStrStart(1, 0, true);
        pWork->is_bgm = 1;
    }
    pWork->se = 0;
    SceSetEventCancel(true, (void*)endLever, NULL, -1, true);
    SndCall(6, 4, NULL, 0, 0, NULL);
    if (!RSF_CK(pG->room_no, RSF_LEVER_PULLED)) {
        moveGate(0, 1);
    } else {
        moveGate(0, 0);
    }
    if (!RSF_CK(pG->room_no, RSF_LEVER_PULLED)) {
        for (int i = 0; i < 30; i++) {
            SceSleep(1);
        }
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    endLever();
}

static void endLever()
{
    if (pWork->se) {
        SndStop(pWork->se, 0);
        pWork->se = 0;
    }
    setGate(0);
    if (!RSF_CK(pG->room_no, RSF_LEVER_PULLED)) {
        RSF_ON(pG->room_no, RSF_LEVER_PULLED);
        pWork->em[4].setFlag(1);
        pWork->em[5].setFlag(1);
        pWork->em[6].setFlag(1);
        pWork->em[4].setNoSuspend(false);
        pWork->em[5].setNoSuspend(false);
        pWork->em[6].setNoSuspend(false);
    }
    RSF_ON(pG->room_no, RSF_LEVER_PULLED);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static void moveGate(int is_close, int is_attack)
{
    CamCtrl.CutCall(7);
    cObj* obj = SmdGetObjPtr(21);
    if (obj) {
        if (is_close == 1) {
            SceAtSetEnable(13, true);
            pWork->se = SndCall(6, 2, &obj->pos, 0, 0, NULL);
            for (int i = 0; i <= 20; i++) {
                obj->setPos(obj->pos.x, i * -2500.0f / 20.0f + 2500.0f, obj->pos.z);
                SceSleep(1);
            }
            pWork->se = SndCall(6, 3, &obj->pos, 0, 0, NULL);
        } else {
            SceAtSetEnable(13, false);
            pWork->se = SndCall(6, 0, &obj->pos, 0, 0, NULL);
            for (int i = 0; i <= 20; i++) {
                if (i == 0 && is_attack == 1) {
                    pWork->em[4].setNoSuspend(true);
                    pWork->em[5].setNoSuspend(true);
                    pWork->em[6].setNoSuspend(true);
                    pWork->em[4].setFlag(1);
                    pWork->em[5].setFlag(1);
                    pWork->em[6].setFlag(1);
                    Vec pos0 = { 14280.0f, 0.0f, 3170.0f };
                    Vec pos1 = { 10814.0f, 0.0f, 6055.0f };
                    pWork->em[4].setGoto(&pos1, 1);
                    pWork->em[5].setGoto(&pos1, 1);
                    pWork->em[6].setGoto(&pos0, 1);
                    pWork->em[4].setFindPL();
                    pWork->em[5].setFindPL();
                    pWork->em[6].setFindPL();
                }
                obj->setPos(obj->pos.x, i * 2500.0f / 20.0f + 0.0f, obj->pos.z);
                SceSleep(1);
            }
            pWork->se = SndCall(6, 1, &obj->pos, 0, 0, NULL);
        }
    }
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
}

static void setGate(int is_close)
{
    cObj* obj = SmdGetObjPtr(21);

    if (obj) {
        if (is_close == 1) {
            obj->setPos(obj->pos.x, 0.0f, obj->pos.z);
            SceAtSetEnable(13, true);
            SceAtSetEnable(15, true);
            RSF_ON(pG->room_no, RSF_GATE_SHUT);
            Flg_off(pG->door_flag, 97);
        } else {
            obj->setPos(obj->pos.x, 2500.0f, obj->pos.z);
            SceAtSetEnable(13, false);
            SceAtSetEnable(15, false);
            RSF_OFF(pG->room_no, RSF_GATE_SHUT);
            Flg_on(pG->door_flag, 97);
        }
    }
}

static void setEmTask()
{
    SceSleep(2);
    pWork->em[0].setEm(0x35, -1, false, true, true);
    pWork->em[1].setEm(0x36, -1, false, true, true);
    pWork->em[2].setEm(0x3F, -1, false, true, true);
    pWork->em[3].setEm(0x43, -1, false, true, true);
    pWork->em[0].destroy();
    pWork->em[1].destroy();
    pWork->em[2].destroy();
    pWork->em[3].destroy();
    SceSleep(1);
    if (RSF_CK(pG->room_no, RSF_LEVER_PULLED)) {
        pWork->em[4].setEm(0x37, -1, false, true, true);
        pWork->em[5].setEm(0x38, -1, false, true, true);
        pWork->em[6].setEm(0x5F, -1, false, true, true);
    }
    pWork->em[7].setEm(0x5D, -1, false, true, true);
    pWork->em[8].setEm(0x60, -1, false, true, true);
    pWork->em[10].setEm(0x63, -1, false, true, true);
    if (RSF_CK(pG->room_no, RSF_GATE_DONE)) {
        pWork->em[9].setEm(0x61, -1, false, true, true);
    }
    SceExit();
}

/* As CalcMovePosDist, but the speed grows by "accel" up to "max", and shrinks again when "max" is 0. */
int CalcMovePosDistAdd2(Vec* pos, const Vec* to, float max, Vec* speed, float accel)
{
    float len = SQRTF(speed->x * speed->x + speed->y * speed->y + speed->z * speed->z);

    if (max > 0.0f) {
        Vec v;
        PSVECSubtract(to, pos, &v);
        VECNormalize(&v, &v)
        PSVECScale(&v, &v, accel);
        PSVECAdd(speed, &v, speed);
        len += accel;
        if (len > max) {
            len = max;
        }
        if (SQRTF(speed->x * speed->x + speed->y * speed->y + speed->z * speed->z) > len) {
            VECNormalize(speed, speed)
            PSVECScale(speed, speed, len);
        }
        PSVECAdd(pos, speed, pos);
        if (GetDistance(pos, to) <= max * max) {
            return 1;
        }
        return 0;
    }
    len -= accel;
    if (len < accel) {
        len = 0.0f;
        speed->x = 0.0f;
        speed->y = 0.0f;
        speed->z = 0.0f;
        return 1;
    }
    VECNormalize(speed, speed)
    PSVECScale(speed, speed, len);
    PSVECAdd(pos, speed, pos);
    return 0;
}

static void enterCrane()
{
    if (RSF_CK(pG->room_no, RSF_NEAR_CRANE)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_NEAR_CRANE);
    SceAtSetEnable(16, false);
    if (RMF_CK(RMF_SEARCH_STARTED) && !RMF_CK(RMF_ATTACK_STARTED) && !RSF_CK(pG->room_no, RSF_CRANE_DONE)) {
        RMF_ON(RMF_ATTACK_STARTED);
        SceExec(SCE_TASK_ANY, (void*)attackTaskNear, NULL, 0, SCE_PRIORITY_2, NULL);
        RSF_ON(pG->room_no, RSF_CRANE_DONE);
        SceAtSetEnable(4, false);
        SceAtSetEnable(6, true);
    }
    SceExit();
}

inline void stopCraneSe()
{
    if (pWork->se) {
        SndStop(pWork->se, 0);
        pWork->se = 0;
        SndCall(6, 6, NULL, 0, 0, NULL);
    }
}

/* The player steers the crane, lowers it, and drops whom he has caught into the pit. */
static void craneTask()
{
    CRANE* crane = &pWork->crane;

    memset(crane, 0, sizeof(CRANE));
    int em_tbl[CATCH_NUM] = { 0, 1, 2, 3 };
    int num = CATCH_NUM;
    cObj* hook = pWork->hook;
    cObj* wire = pWork->wire;
    cObj* shadow = pWork->shadow;
    cObj* rail = SmdGetObjPtr(13);
    if (hook == NULL) {
        SceExit();
    }
    if (wire == NULL) {
        SceExit();
    }
    if (shadow == NULL) {
        SceExit();
    }
    if (rail == NULL) {
        SceExit();
    }
    if (SceCkFindPL(NULL) == 1) {
        SceMesSet(3, 0, 1, 100, mesBottom());
        RMF_ON(RMF_ATTACK_STARTED);
        SceExec(SCE_TASK_ANY, (void*)attackTask, NULL, 0, SCE_PRIORITY_2, NULL);
        RSF_ON(pG->room_no, RSF_CRANE_DONE);
        SceAtSetEnable(4, false);
        SceAtSetEnable(6, true);
        SceExit();
    }
    SceMesSet(0, 0, 1, 100, mesBottom());
    if (SceMesGetSelection() != 1) {
        SceExit();
        return;
    }
    SceEventStart(false);
    CamCtrl.CutCall(3);
    for (int i = 0; i < num; i++) {
        if (pWork->em[em_tbl[i]].isActive()) {
            pWork->em[em_tbl[i]].setNoSuspend(true);
        }
    }
    crane->step = 0;
    crane->is_run = 1;
    crane->em_num = 0;
    crane->speed.x = 0.0f;
    crane->speed.y = 0.0f;
    crane->speed.z = 0.0f;
    pWork->se = 0;
    while (crane->is_run) {
        crane->pos.x = hook->pos.x;
        crane->pos.y = hook->pos.y;
        crane->pos.z = hook->pos.z;
        switch (crane->step) {
        case 0:
            ActBtn.set(ACTION_TYPE_OPERATE, SCE_PRIORITY_5, NULL, NULL, 2, ActionButton::BTN_15,
                       ACTION_FUNC_TYPE_CALL, NULL);
            SPF_OFF(STOP_FLAG_17);
            if (Key.trg & 0x40000000) {
                stopCraneSe();
                crane->is_run = 0;
            } else if (Key.trg & 0x10000000000) {
                stopCraneSe();
                MotionSetCore(hook, &hook->motion, (void*)DataAdr(pG->room_data, 34), NULL, 0, 1, 0);
                MotionSetCore(shadow, &shadow->motion, (void*)DataAdr(pG->room_data, 34), NULL, 0, 1, 0);
                crane->speed.x = 0.0f;
                crane->speed.y = 0.0f;
                crane->speed.z = 0.0f;
                SndCall(6, 7, NULL, 0, 0, NULL);
                crane->step++;
            } else {
                Vec pos = crane->pos;
                int is_move = 0;
                if (Key.on & 0x8000000) {
                    pos.x += crane_speed;
                    is_move = 1;
                }
                if (Key.on & 0x4000000) {
                    pos.x -= crane_speed;
                    is_move = 1;
                }
                if (Key.on & 0x1000000) {
                    pos.z += crane_speed;
                    is_move = 1;
                }
                if (Key.on & 0x2000000) {
                    pos.z -= crane_speed;
                    is_move = 1;
                }
                if (is_move == 1) {
                    if (pWork->se == 0) {
                        pWork->se = SndCall(6, 5, NULL, 0, 0, NULL);
                    }
                    CalcMovePosDistAdd2(&crane->pos, &pos, crane_speed, &crane->speed, crane_accel);
                } else {
                    stopCraneSe();
                    CalcMovePosDistAdd2(&crane->pos, &pos, 0.0f, &crane->speed, crane_accel);
                }
            }
            break;
        case 1:
            if (MotionGetState(hook)) {
                crane->step++;
            }
            break;
        case 2:
            crane->pos.y -= crane_speed;
            if (crane->pos.y <= 1300.0f) {
                crane->pos.y = 1300.0f;
                MotionSetCore(hook, &hook->motion, (void*)DataAdr(pG->room_data, 33), NULL, 0, 1, 0);
                MotionSetCore(shadow, &shadow->motion, (void*)DataAdr(pG->room_data, 33), NULL, 0, 1, 0);
                crane->step++;
            }
            break;
        case 3:
            if (MotionGetState(hook)) {
                for (int i = 0; i < num; i++) {
                    if (pWork->em[em_tbl[i]].isActive()) {
                        Vec pos;
                        pWork->em[em_tbl[i]].getPos(pos);
                        if (GetDistanceXZ(&pos, &crane->pos) <= 360000.0f) {
                            cEm10* em = (cEm10*)pWork->em[i].getPtr();
                            if (em) {
                                em->setUFOCatch((u32)DataAdr(pG->room_data, 38), (u32)DataAdr(pG->room_data, 39));
                                setCaught(i);
                                crane->em_no[crane->em_num] = i;
                                crane->em_num++;
                            }
                        }
                    }
                }
                if (!RMF_CK(RMF_SEARCH_STARTED)) {
                    RMF_ON(RMF_SEARCH_STARTED);
                    SceExec(SCE_TASK_ANY, (void*)searchTask, NULL, 0, SCE_PRIORITY_2, NULL);
                }
                crane->step++;
            }
            break;
        case 4:
            crane->pos.y += crane_speed;
            if (crane->pos.y >= 3000.0f) {
                crane->count = 0;
                crane->pos.y = 3000.0f;
                crane->step++;
            }
            break;
        case 5:
            crane->pos.y = 3000.0f;
            crane->pos.y += fRand1_1() * 100.0f;
            crane->count++;
            if (crane->count > 10) {
                if (pWork->se == 0) {
                    pWork->se = SndCall(6, 5, NULL, 0, 0, NULL);
                }
                crane->pos.y = 3000.0f;
                crane->step++;
            }
            break;
        case 6: {
            Vec pos = { -16500.0f, 3000.0f, -1300.0f };
            if (CalcMovePosDist(&crane->pos, &pos, crane_speed) == 1) {
                if (!RMF_CK(RMF_ATTACK_STARTED) && pWork->time > 700) {
                    RMF_ON(RMF_ATTACK_STARTED);
                    SceExec(SCE_TASK_ANY, (void*)attackTask, NULL, 0, SCE_PRIORITY_2, NULL);
                }
                stopCraneSe();
                MotionSetCore(hook, &hook->motion, (void*)DataAdr(pG->room_data, 34), NULL, 0, 1, 0);
                MotionSetCore(shadow, &shadow->motion, (void*)DataAdr(pG->room_data, 34), NULL, 0, 1, 0);
                SndCall(6, 8, NULL, 0, 0, NULL);
                crane->count = 0;
                crane->step++;
            }
            break;
        }
        case 7:
            if (crane->em_num > 0) {
                crane->count++;
                if (crane->count == 10) {
                    crane->count = 0;
                    int last = crane->em_num - 1;
                    pWork->em[crane->em_no[last]].setFlag(1);
                    crane->em_num--;
                }
            }
            if (MotionGetState(hook)) {
                crane->em_num = 0;
                crane->count = 0;
                crane->step++;
            }
            break;
        case 8:
            crane->count++;
            if (crane->count > 30) {
                MotionSetCore(hook, &hook->motion, (void*)DataAdr(pG->room_data, 33), NULL, 0, 1, 0);
                MotionSetCore(shadow, &shadow->motion, (void*)DataAdr(pG->room_data, 33), NULL, 0, 1, 0);
                crane->step++;
            }
            break;
        case 9: {
            Vec pos = { -14000.0f, 3000.0f, -5000.0f };
            if (CalcMovePosDist(&crane->pos, &pos, crane_speed) == 1) {
                crane->count = 0;
                crane->step++;
            }
            break;
        }
        case 10:
            crane->pos.x = -14000.0f;
            crane->pos.z = -5000.0f;
            crane->pos.x += fRand1_1() * 10.0f;
            crane->pos.z += fRand1_1() * 10.0f;
            crane->count++;
            if (crane->count > 10 && MotionGetState(hook)) {
                crane->pos.x = -14000.0f;
                crane->pos.z = -5000.0f;
                pWork->rest--;
                if (RMF_CK(RMF_ATTACK_STARTED) || (isCaught(0) && isCaught(1) && isCaught(2) && isCaught(3))) {
                    RSF_ON(pG->room_no, RSF_CRANE_DONE);
                    crane->is_run = 0;
                    SceAtSetEnable(4, false);
                    SceAtSetEnable(6, true);
                    if (!isCaught(0)) {
                        pWork->patrol[0].EndControl();
                    }
                    if (!isCaught(1)) {
                        pWork->patrol[1].EndControl();
                    }
                    if (!isCaught(2)) {
                        pWork->patrol[2].EndControl();
                    }
                    if (!isCaught(3)) {
                        pWork->patrol[3].EndControl();
                    }
                } else {
                    crane->step = 0;
                }
            }
            break;
        }
        if (crane->pos.x >= -6200.0f) {
            crane->speed.x = 0.0f;
        }
        if (crane->pos.x <= -16500.0f) {
            crane->speed.x = 0.0f;
        }
        if (crane->pos.z >= 1400.0f) {
            crane->speed.z = 0.0f;
        }
        if (crane->pos.z <= -5400.0f) {
            crane->speed.z = 0.0f;
        }
        if (crane->pos.x >= -6200.0f) {
            crane->pos.x = -6200.0f;
        }
        if (crane->pos.x <= -16500.0f) {
            crane->pos.x = -16500.0f;
        }
        if (crane->pos.z >= 1400.0f) {
            crane->pos.z = 1400.0f;
        }
        if (crane->pos.z <= -5400.0f) {
            crane->pos.z = -5400.0f;
        }
        if (crane->pos.y >= 3000.0f) {
            crane->pos.y = 3000.0f;
        }
        if (crane->pos.y <= 1300.0f) {
            crane->pos.y = 1300.0f;
        }
        hook->setPos(crane->pos);
        wire->setPos(crane->pos);
        shadow->setPos(crane->pos);
        shadow->setPos(shadow->pos.x + shadow_x, shadow->pos.y + shadow_y, shadow->pos.z + shadow_z);
        rail->setPos(rail->pos.x, rail->pos.y, crane->pos.z);
        if (crane->em_num > 0) {
            for (int i = 0; i < crane->em_num; i++) {
                if (crane->em_num == 1) {
                    Vec pos = { 0.0f, 0.0f, 0.0f };
                    Vec ofs = { 0.0f, -4000.0f, 0.0f };
                    pos.x = crane->pos.x + ofs.x;
                    pos.y = crane->pos.y + ofs.y;
                    pos.z = crane->pos.z + ofs.z;
                    if (pos.y < -2000.0f) {
                        pos.y = -2000.0f;
                    }
                    pWork->em[crane->em_no[i]].setPos(pos);
                } else {
                    Vec pos = { 0.0f, 0.0f, 0.0f };
                    Vec ang = { 0.0f, 0.0f, 0.0f };
                    Vec ofs_tbl[CATCH_NUM] = {
                        { 0.0f, -4000.0f, 200.0f }, { 0.0f, -4000.0f, -200.0f },
                        { -200.0f, -4000.0f, 0.0f }, { 200.0f, -4000.0f, 0.0f }
                    };
                    Vec ang_tbl[CATCH_NUM] = {
                        { 0.0f, 0.0f, 0.0f }, { 0.0f, PI, 0.0f }, { 0.0f, PI / 2, 0.0f }, { 0.0f, -PI / 2, 0.0f }
                    };
                    pos.x = crane->pos.x + ofs_tbl[i].x;
                    pos.y = crane->pos.y + ofs_tbl[i].y;
                    pos.z = crane->pos.z + ofs_tbl[i].z;
                    ang.x = ang_tbl[i].x;
                    ang.y = ang_tbl[i].y;
                    ang.z = ang_tbl[i].z;
                    if (pos.y < -2000.0f) {
                        pos.y = -2000.0f;
                    }
                    pWork->em[crane->em_no[i]].setPos(pos);
                    pWork->em[crane->em_no[i]].setAng(ang);
                }
            }
        }
        if (RMF_CK(RMF_SEARCH_STARTED)) {
            pWork->time++;
        }
        SceSleep(1);
    }
    for (int i = 0; i < num; i++) {
        if (pWork->em[em_tbl[i]].isActive()) {
            pWork->em[em_tbl[i]].setNoSuspend(false);
        }
    }
    SceEventEnd(0);
    SceExit();
}

static void startEvent()
{
    if (RSF_CK(pG->room_no, RSF_START_DONE)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_START_DONE);
    SceAtSetEnable(3, false);
    SceDestroyEm(0x10, 0x20);
    SndRoomStrStop(3);
    SceSleep(2);
    EvtMgr.EvtReadExec("event/evd/r30bs00.evd", 0, 0);
    FadeOut(2, 0);
    SYS_ON(SYSTEM_FLAG_15);
    Vec pos = { -6200.0f, 0.0f, -26100.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };
    SceAtExecRoomJump(0x310, pos, ang, 0, DOOR_EFF_BLUR);
    SceExit();
}

void Evt_R30BS00_Func(Event* evt, u32)
{
    switch (evt->func_no) {
    case EVT_FUNC_MOVE:
        switch (evt->cut) {
        case 0:
            break;
        case 5:
            if (evt->frame == 25) {
                FadeOut(2, 40);
            }
            break;
        }
        break;
    }
}

static void setPatrol()
{
    pWork->patrol[0].SetPatrol(0x35, patrol_tbl0, 2, 2, false);
    pWork->patrol[2].SetPatrol(0x3F, patrol_tbl2, 2, 2, false);
}

/* After the first catch the others go to look for the one who steers the crane. */
static void searchTask()
{
    if (!isCaught(1)) {
        pWork->route[1].SetRouteExec(0x36, route_tbl1, 2, 2, false);
    }
    if (isCaught(1)) {
        if (!isCaught(2)) {
            pWork->patrol[2].EndControl();
        }
        if (!isCaught(2)) {
            pWork->route[2].SetRouteExec(0x3F, route_tbl2, 2, 2, false);
        }
    } else {
        if (!isCaught(2)) {
            pWork->patrol[2].EndControl();
        }
        if (!isCaught(2)) {
            pWork->route[2].SetRouteExec(0x3F, route_tbl2_near, 1, 2, false);
        }
    }
    for (int i = 0; i < 10; i++) {
        SceSleep(1);
    }
    if (!isCaught(0)) {
        pWork->patrol[0].EndControl();
    }
    if (!isCaught(0)) {
        pWork->route[0].SetRouteExec(0x35, route_tbl0, 1, 2, false);
    }
    for (int i = 0; i < 10; i++) {
        SceSleep(1);
    }
    if (!isCaught(3)) {
        pWork->route[3].SetRouteExec(0x43, route_tbl3, 1, 2, false);
    }
    SceExit();
}

static void attackTask()
{
    if (!isCaught(0)) {
        pWork->route[0].EndControl();
    }
    if (!isCaught(0)) {
        pWork->run[0].SetRouteRun(0x35, run_tbl, 3, 2, false);
    }
    for (int i = 0; i < 20; i++) {
        SceSleep(1);
    }
    if (!isCaught(1)) {
        pWork->route[1].EndControl();
    }
    if (!isCaught(1)) {
        pWork->run[1].SetRouteRun(0x36, run_tbl, 3, 2, false);
    }
    for (int i = 0; i < 20; i++) {
        SceSleep(1);
    }
    if (!isCaught(3)) {
        pWork->route[3].EndControl();
    }
    if (!isCaught(3)) {
        pWork->run[3].SetRouteRun(0x43, run_tbl, 3, 2, false);
    }
    for (int i = 0; i < 10; i++) {
        SceSleep(1);
    }
    if (!isCaught(2)) {
        pWork->route[2].EndControl();
    }
    if (!isCaught(2)) {
        pWork->run[2].SetRouteRun(0x3F, run_tbl, 3, 2, false);
    }
    SceExit();
}

static void attackTaskNear()
{
    if (!isCaught(0)) {
        pWork->route[0].EndControl();
    }
    if (!isCaught(0)) {
        pWork->run[0].SetRouteRun(0x35, run_tbl_near, 1, 2, false);
    }
    for (int i = 0; i < 20; i++) {
        SceSleep(1);
    }
    if (!isCaught(1)) {
        pWork->route[1].EndControl();
    }
    if (!isCaught(1)) {
        pWork->run[1].SetRouteRun(0x36, run_tbl_near, 1, 2, false);
    }
    for (int i = 0; i < 20; i++) {
        SceSleep(1);
    }
    if (!isCaught(3)) {
        pWork->route[3].EndControl();
    }
    if (!isCaught(3)) {
        pWork->run[3].SetRouteRun(0x43, run_tbl_near, 1, 2, false);
    }
    for (int i = 0; i < 10; i++) {
        SceSleep(1);
    }
    if (!isCaught(2)) {
        pWork->route[2].EndControl();
    }
    if (!isCaught(2)) {
        pWork->run[2].SetRouteRun(0x3F, run_tbl_near, 1, 2, false);
    }
    SceExit();
}

static void setCaught(int no)
{
    if (no == 0) {
        RMF_ON(RMF_CAUGHT0);
    }
    if (no == 1) {
        RMF_ON(RMF_CAUGHT1);
    }
    if (no == 2) {
        RMF_ON(RMF_CAUGHT2);
    }
    if (no == 3) {
        RMF_ON(RMF_CAUGHT3);
    }
}

static bool isCaught(int no)
{
    if (no == 0 && RMF_CK(RMF_CAUGHT0)) {
        return true;
    }
    if (no == 1 && RMF_CK(RMF_CAUGHT1)) {
        return true;
    }
    if (no == 2 && RMF_CK(RMF_CAUGHT2)) {
        return true;
    }
    if (no == 3 && RMF_CK(RMF_CAUGHT3)) {
        return true;
    }
    return false;
}

static void bgmTask()
{
    pWork->is_bgm = 0;
    for (;;) {
        if (SceCkFindPL(NULL) == 1) {
            if (pWork->is_bgm == 0) {
                SndRoomStrStart(1, 0, true);
                pWork->is_bgm = 1;
            }
        } else {
            if (pWork->is_bgm == 1) {
                SndRoomStrStop(3);
                pWork->is_bgm = 0;
            }
        }
        SceSleep(1);
    }
}
