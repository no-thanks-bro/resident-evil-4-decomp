/* Room 221: the boss in the corridors (em2c): the lift that needs its time, and the tanks of cold gas */
#include "fade_white.h"
#include "flag_rsf.h"
#include "TexRender.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em.h"
#include "em2c.h"
#include "em_wrap.h"
#include "est.h"
#include "game.h"
#include "global.h"
#include "light.h"
#include "main.h"
#include "main_mem.h"
#include "main_sub.h"
#include "math.h"
#include "mes.h"
#include "model.h"
#include "motion.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2snd.h"
#include "ps2sofdec.h"
#include "read.h"
#include "room.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_obj.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "se_at.h"

#define EM_BOSS 0x8C          /* the one with the long tail */
#define EM_BOSS_HIDDEN 0x8D   /* the same as long as he only strikes from the ceiling */
#define EM_STATUS_FROZEN (EM_STATUS_5)
#define SE_NONE 0xFFFFFFFF
#define DOOR_TIME 60
#define LIFT_TIME 90

/* What the game remembers of this room. */
enum R221_SAVE_FLAG {
    RSF_TANK_FALLEN_0 = 0,
    RSF_TANK_FALLEN_1 = 1,
    RSF_TANK_FALLEN_2 = 2,
    RSF_BOSS_CAME = 3,
    RSF_CHASE_STARTED = 4,
    RSF_LIFT_CALLED = 5,
    RSF_LIFT_THERE = 6,
    RSF_TANK_FALLEN_3 = 7,
    RSF_SWITCH_PUSHED = 8,
    RSF_WINDOW_SEEN = 9,
    RSF_LEFT = 10,
    RSF_SHUTTER_OPEN = 11
};

/* What holds until the player leaves. */
enum R221_ROOM_FLAG {
    RMF_GAS_HIT = 0,
    RMF_CANCEL = 2,                  /* the player has skipped the scene */
    RMF_ROPE_STARTED = 3,
    RMF_LIFT_LAMP_0 = 4,
    RMF_LIFT_LAMP_1 = 5,
    RMF_LIFT_LAMP_8 = 6,
    RMF_BOSS_BGM_ON = 7,
    RMF_BOSS_OUT = 8,
    RMF_CANCEL_SWITCH = 9,           /* the player has skipped the scene */
    RMF_BOSS_FIGHT_ON = 10
};

struct R221_WORK {
    cObj* tank[4];                   /* 0x00: the tanks with the cold gas */
    TexRenderMng* tex_render;        /* 0x10 */
    u8 lamp_kind;                    /* 0x14: number of the effects at the switch of the shutter */
    u32 bgm_chase;                   /* 0x18 */
    u32 bgm_fight;                   /* 0x1C */
    cSceObj door[2];                 /* 0x20: of the lift */
    cSceObj lever;                   /* 0x2A0 */
    cSceObj shutter_open;            /* 0x3E0 */
    cSceObj shutter_close;           /* 0x520 */
    u32 se_shutter;                  /* 0x660 */
    u32 se_lift_start;               /* 0x664 */
    u32 se_lift;                     /* 0x668 */
    u32 se_door;                     /* 0x66C */
    SCE_TASK* rope_stop;             /* 0x670 */
    SCE_TASK* rope_start;            /* 0x674 */
    float lift_y;                    /* 0x678 */
};

static TEXBLEND_TBL tex_blend;
static R221_WORK* pWork;

static void bossBgmTask();
static void meetBoss();
static void moveShutter(int close, int at_once);
static void moveLift(u32 mode);
static void setLiftLamp(int no);
static void appearBoss();
static void startChase();
static void initLift();
static void initTanks();
static void initWater();
static void fallTank(u32 no);

void R221Init()
{
    pWork = (R221_WORK*)mem_calloc(sizeof(R221_WORK), NULL, 0, true, 13, 16);
    initLift();
    initTanks();
    initWater();
}

void R221Main()
{
}

/* The player comes back and the boss still lives. */
static void meetBoss()
{
    cEmWrap boss;

    boss.setPtr(EM_BOSS, -1, false);
    boss.setFlag(1);
    RMF_ON(RMF_BOSS_FIGHT_ON);
    SceExec(SCE_TASK_ANY, (void*)bossBgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

/* The light at the switch of the shutter. */
static void setShutterLamp(int closed)
{
    EffectEspDelete(0, pWork->lamp_kind, NULL, NULL);
    EffectEspgenDelete(0, pWork->lamp_kind, NULL);
    EffectEfmDelete(0, pWork->lamp_kind, NULL);
    if (closed == 1) {
        EstSet(NULL, -1, NULL, NULL, 1, 14, 1, pWork->lamp_kind, NULL, NULL);
    } else {
        EstSet(NULL, -1, NULL, NULL, 1, 15, 1, pWork->lamp_kind, NULL, NULL);
    }
}

static void openShutterEnd()
{
    RSF_ON(pG->room_no, RSF_SHUTTER_OPEN);
    if (pWork->se_shutter) {
        SndStop(pWork->se_shutter, 0);
    }
    moveShutter(1, 1);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* The shutter opens by itself after some time, or when the boss is frozen. */
static void openShutterTask()
{
    cEmWrap boss;
    u32 time = isEasy() ? 900 : 1800;

    boss.setPtr(EM_BOSS, -1, true);
    if (!RMF_CK(RMF_BOSS_OUT) || boss.checkStatus(EM_STATUS_FROZEN)) {
        for (u32 i = 0; i < time; i++) {
            boss.setPtr(EM_BOSS, -1, true);
            if (RMF_CK(RMF_BOSS_OUT) && !boss.checkStatus(EM_STATUS_FROZEN)) {
                SceSleep(30);
                break;
            }
            SceSleep(1);
        }
        while (SceCheckEventStart() != 1) {
            SceSleep(1);
        }
    }
    SceSetEventCancel(true, (void*)openShutterEnd, NULL, -1, true);
    pWork->se_shutter = 0;
    SceEventStart(true);
    moveShutter(1, 0);
    SceSetEventCancel(false, NULL, NULL, -1, true);
    openShutterEnd();
}

static void pushSwitchEnd()
{
    if (RMF_CK(RMF_CANCEL_SWITCH)) {
        if (!RSF_CK(pG->room_no, RSF_BOSS_CAME)) {
            RSF_ON(pG->room_no, RSF_BOSS_CAME);
            RMF_ON(RMF_CANCEL);
            SceEventStart(false);
            appearBoss();
        }
    }
    cMes.DeleteAll();
    setShutterLamp(1);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    RSF_ON(pG->room_no, RSF_SWITCH_PUSHED);
    openShutterTask();
}

/* The player asks the shutter to open. */
static void pushSwitch()
{
    SceMesSet(8, 0, 1, 100, mesBottom());
    switch (SceMesGetSelection()) {
    case 1:
        break;
    case -1:
    case 0:
    case 2:
        SceExit();
        break;
    }
    SceAtSetEnable(0x18, false);
    cEmWrap boss;
    SceSetEventCancel(true, (void*)pushSwitchEnd, NULL, RMF_CANCEL_SWITCH, true);
    SceEventStart(true);
    CamCtrl.CutCall(8);
    SceSleep(10);
    SndCall(6, 7, NULL, 0, 0, NULL);
    setShutterLamp(1);
    SceSleep(10);
    boss.setPtr(EM_BOSS, -1, true);
    if (boss.checkStatus(EM_STATUS_FROZEN) == true) {
        SceMesSet(9, 0x30, 1, 100, mesBottom());
        SceMesWait();
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    pushSwitchEnd();
}

static void moveShutter(int open, int at_once)
{
    if (SmdGetObjPtr(0x46)) {
        if (open == 1) {
            SceAtSetEnable(0x17, false);
            SceAtSetEnable(0x18, false);
            Flg_on(pG->door_flag, 88);
        } else {
            SceAtSetEnable(0x17, true);
            SceAtSetEnable(0x18, true);
            SceAtDataSet_exec(0x18, SCE_LEVEL_ANY, 0, (void*)pushSwitch, NULL, 1);
            Flg_off(pG->door_flag, 88);
        }
        if (at_once == 1) {
            if (open == 1) {
                pWork->shutter_open.setEndPos();
                Flg_on(pG->door_flag, 88);
            } else {
                pWork->shutter_close.setEndPos();
                Flg_off(pG->door_flag, 88);
            }
        } else {
            CamCtrl.CutCall(8);
            SceSleep(15);
            SndCall(6, 0x11, NULL, 0, 0, NULL);
            setShutterLamp(open);
            SceSleep(15);
            pWork->se_shutter = SndCall(6, 5, NULL, 0, 0, NULL);
            if (open == 1) {
                pWork->shutter_open.setStart();
                while (pWork->shutter_open.move() == 1) {
                    SceSleep(1);
                }
            } else {
                pWork->shutter_close.setStart();
                while (pWork->shutter_close.move() == 1) {
                    SceSleep(1);
                }
            }
            SndCall(6, 6, NULL, 0, 0, NULL);
            pWork->se_shutter = 0;
            while (!CamCtrl.IsMotionEnd()) {
                SceSleep(1);
            }
            CamCtrl.Comeback(0);
        }
    }
}

static void initShutter()
{
    cObj* shutter = SmdGetObjPtr(0x46);

    if (shutter) {
        float height = 4386.0f - shutter->pos.y;
        const Vec move = { 0.0f, height, 0.0f };

        pWork->shutter_open.initMove1_pos(shutter, 90, move, 0.0f, 0.0f);
        pWork->shutter_open.setEndPos();
        Vec speed = { 0.0f, 0.0f, 0.0f };
        pWork->shutter_close.initMove3_y(shutter, speed, -10.0f, -height, 0.1f);
        pWork->lamp_kind = EspPullCoreKind();
        moveShutter(1, 1);
        if (RSF_CK(pG->room_no, RSF_SWITCH_PUSHED)) {
            setShutterLamp(1);
        }
    }
}

static void lookWindow()
{
    if (isJapanese() == true) {
        SceMesSet(6, 0, 1, 100, mesBottom());
    }
    SceExit();
}

/* The way he looks at from the window falls down. */
static void windowMovie()
{
    RSF_ON(pG->room_no, RSF_WINDOW_SEEN);
    Flg_off(pG->door_flag, 82);
    SceEventStart(true);
    pPL->setNoSuspend(1);
    systemVISetBlack(1);
    Sofdec.Initialize("movie/r229_ev.sfd", 0);
    SceSleep(1);
    SeAtSndCall(0);
    SceEventEnd(0);
    Vec pos = { -23572.0f, 3000.0f, -5848.0f };
    SndCall(6, 0x10, &pos, 0, 0, NULL);
    if (isJapanese() == true) {
        SceAtDataSet_exec(0, SCE_LEVEL_ANY, 0, (void*)lookWindow, NULL, 1);
    } else {
        SceAtSetEnable(0, false);
    }
    cObj* obj = SmdGetObjPtr(0x44);
    if (obj) {
        obj->be_flag &= ~BE_TRANS;
    }
    obj = SmdGetObjPtr(0x45);
    if (obj) {
        obj->be_flag |= BE_TRANS;
    }
    SceSleep(1);
    pPL->setNoSuspend(0);
    SceExit();
}

/* The two halves of the door of the lift. */
static void moveLiftDoor(int open, int at_once)
{
    cObj* door0 = SmdGetObjPtr(9);
    cObj* door1 = SmdGetObjPtr(10);

    if (door0 && door1) {
        if (at_once == 1) {
            if (open == 1) {
                SceAtSetEnable(7, false);
                pWork->door[0].setReverse(true);
                pWork->door[1].setReverse(true);
            } else {
                SceAtSetEnable(7, true);
            }
        } else {
            pWork->se_door = SndCall(6, 11, NULL, 0, 0, NULL);
            if (open == 1) {
                pWork->door[0].setReverse(false);
                pWork->door[1].setReverse(false);
            } else {
                SceAtSetEnable(7, true);
                pWork->door[0].setReverse(true);
                pWork->door[1].setReverse(true);
            }
            int second = 0;
            for (u32 i = 0; i < DOOR_TIME; i++) {
                if (i == 25) {
                    second = 1;
                }
                pWork->door[0].move();
                if (second == 1) {
                    pWork->door[1].move();
                }
                SceSleep(1);
            }
            if (open == 1) {
                SceAtSetEnable(7, false);
            }
        }
    }
}

/* The ropes of the lift start to run or stop: their picture moves. */
static void ropeTask(int stop)
{
    cObj* rope0 = SmdGetObjPtr(0x42);
    cObj* rope1 = SmdGetObjPtr(0x43);

    if (rope0 == NULL) {
        SceExit();
    }
    if (rope1 == NULL) {
        SceExit();
    }
    rope0->model_info->blend_flag |= 1;
    rope1->model_info->blend_flag |= 1;
    switch (stop) {
    case 0: {
        SceSleep(3);
        float speed = 0.001f;
        rope0->model_info->tex_speed_u = speed;
        rope1->model_info->tex_speed_u = -speed;
        for (;;) {
            SceSleep(1);
            speed += 0.001f;
            rope0->model_info->tex_speed_u = speed;
            rope1->model_info->tex_speed_u = -speed;
            if (speed > 0.04f) {
                rope0->model_info->tex_speed_u = 0.04f;
                rope1->model_info->tex_speed_u = -0.04f;
                break;
            }
        }
        break;
    }
    case 1: {
        float speed = 0.038f;
        rope0->model_info->tex_speed_u = speed;
        rope1->model_info->tex_speed_u = -speed;
        for (;;) {
            SceSleep(1);
            speed -= 0.002f;
            rope0->model_info->tex_speed_u = speed;
            rope1->model_info->tex_speed_u = -speed;
            if (speed <= 0.0f) {
                rope0->model_info->tex_speed_u = 0.0f;
                rope1->model_info->tex_speed_u = -0.0f;
                break;
            }
        }
        break;
    }
    }
    pWork->rope_stop = NULL;
    pWork->rope_start = NULL;
    SceExit();
}

/* 0 = it goes down with the player, 1 = it brings him, 2 = it comes empty. */
static void moveLift(u32 mode)
{
    cObj* lift = SmdGetObjPtr(0x41);

    if (lift == NULL) {
        if (mode == 1) {
            SceExit();
        } else {
            return;
        }
    }
    lift->be_flag |= BE_TRANS | BE_MOVE;
    int ride = 0;
    int leave = 0;
    switch (mode) {
    case 0:
        ride = 1;
        leave = 1;
        break;
    case 1:
        ride = 1;
        break;
    case 2:
        break;
    }
    Vec move = { 0.0f, -3000.0f, 0.0f };
    cSceObj obj;
    obj.initMove1_pos(lift, LIFT_TIME, move, 40.0f, 0.0f);
    obj.setVibration(10, 10, 2.0f, 0.5f, 2.0f);
    if (ride == 1) {
        SceEventStart(false);
        obj.addChild(pPL);
        pPL->setNoSuspend(1);
        if (leave == 1) {
            CamCtrl.CutCall(7);
        }
    }
    if (leave == 1) {
        moveLiftDoor(0, 0);
        SceSleep(15);
    } else {
        obj.setReverse(true);
    }
    if (ride == 1) {
        SceExec(SCE_TASK_ANY, (void*)ropeTask, NULL, 2, SCE_PRIORITY_2, NULL);
    }
    if (leave == 0) {
        if (ride == 1) {
            pWork->se_lift = SndCall(6, 15, &lift->pos, 0, 0, NULL);
        } else {
            pWork->se_lift = SndCall(6, 0, &lift->pos, 0, 0, NULL);
        }
    } else {
        pWork->se_lift = SndCall(6, 0, &lift->pos, 0, 0, NULL);
    }
    for (u32 i = 0; i < LIFT_TIME; i++) {
        if (leave == 1 && i == 60) {
            FadeOut(1, 30);
        }
        obj.move();
        SceSleep(1);
    }
    if (leave == 1) {
        if (!RSF_CK(pG->room_no, RSF_LEFT)) {
            RSF_ON(pG->room_no, RSF_LEFT);
            SceAtExecRoomJump(0x22B, vecZero, vecZero, 0, DOOR_EFF_FADE);
        } else {
            SceAtExecute(15);
        }
    } else {
        pWork->rope_stop = SceExec(SCE_TASK_ANY, (void*)ropeTask, (void*)1, 2, SCE_PRIORITY_2, NULL);
        SndCall(6, 1, NULL, 0, 0, NULL);
        pWork->se_lift_start = 0;
        pWork->se_lift = 0;
        moveLiftDoor(1, 0);
    }
    if (ride == 1) {
        pPL->setNoSuspend(0);
        CamCtrl.Comeback(0);
        SceEventEnd(2);
    }
    if (mode == 1) {
        SceExit();
    }
}

/* The lamps above the door show where the lift is. */
static void setLiftLamp(int no)
{
    switch (no) {
    case 0:
        EstSet(NULL, -1, NULL, NULL, 1, 0x18, 1, 0, NULL, NULL);
        break;
    case 1:
        EstSet(NULL, -1, NULL, NULL, 1, 0x17, 1, 0, NULL, NULL);
        break;
    case 2:
        EstSet(NULL, -1, NULL, NULL, 1, 0x16, 1, 0, NULL, NULL);
        break;
    case 3:
        EstSet(NULL, -1, NULL, NULL, 1, 0x15, 1, 0, NULL, NULL);
        break;
    case 4:
        EstSet(NULL, -1, NULL, NULL, 1, 0x14, 1, 0, NULL, NULL);
        break;
    case 5:
        EstSet(NULL, -1, NULL, NULL, 1, 0x13, 1, 0, NULL, NULL);
        break;
    case 6:
        EstSet(NULL, -1, NULL, NULL, 1, 0x12, 1, 0, NULL, NULL);
        break;
    case 7:
        EstSet(NULL, -1, NULL, NULL, 1, 0x11, 1, 0, NULL, NULL);
        break;
    case 8:
        EstSet(NULL, -1, NULL, NULL, 1, 0x10, 1, 0, NULL, NULL);
        break;
    }
}

static void liftComesEnd()
{
    if (RMF_CK(RMF_CANCEL)) {
        if (!RMF_CK(RMF_LIFT_LAMP_8)) {
            setLiftLamp(8);
        }
        cObj* lift = SmdGetObjPtr(0x41);
        if (lift) {
            lift->pos.y = pWork->lift_y;
            lift->setPos(lift->pos);
            lift->be_flag |= BE_TRANS;
        }
        if (pWork->se_lift_start) {
            SndStop(pWork->se_lift_start, 0);
        }
        if (pWork->se_lift) {
            SndStop(pWork->se_lift, 0);
        }
        if (pWork->rope_start) {
            SceKill(pWork->rope_start);
        }
        if (pWork->rope_stop) {
            SceKill(pWork->rope_stop);
        }
        cObj* rope0 = SmdGetObjPtr(0x42);
        cObj* rope1 = SmdGetObjPtr(0x43);
        if (rope0 && rope1) {
            rope0->model_info->blend_flag |= 1;
            rope1->model_info->blend_flag |= 1;
            rope0->model_info->tex_speed_u = 0.0f;
            rope1->model_info->tex_speed_u = 0.0f;
        }
        moveLiftDoor(1, 1);
        if (pWork->se_door) {
            SndStop(pWork->se_door, 0);
        }
    }
    cMes.DeleteAll();
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceAtSetEnable(8, false);
    SceExit();
}

/* The lift needs its time; when the boss is dead it is there at once. */
static void liftTask()
{
    u32 time = isEasy() ? 5400 : 7200;
    int lamp = 1;
    u32 next = time / 7;

    for (u32 i = 0; i < time; i++) {
        if (i >= next) {
            lamp++;
            next = time * lamp / 7;
            setLiftLamp(lamp);
        }
        cEmWrap boss;
        boss.setPtr(EM_BOSS, -1, true);
        if (RMF_CK(RMF_BOSS_OUT) && !boss.checkStatus(EM_STATUS_FROZEN)) {
            for (u32 j = 0; j < 180; j++) {
                SceSleep(1);
            }
            for (;;) {
                if (SceCheckEventStart() == 1 && RSF_CK(pG->room_no, RSF_SHUTTER_OPEN)) {
                    break;
                }
                SceSleep(1);
            }
            SceEventStart(false);
            pPL->setNoSuspend(1);
            boss.setNoSuspend(true);
            SceSleep(15);
            FadeOut(1, 15);
            SceSleep(30);
            for (u32 j = lamp + 1; j < 8; j++) {
                setLiftLamp(j);
            }
            FadeIn(1, 15);
            pPL->setNoSuspend(0);
            boss.setNoSuspend(false);
            SceEventEnd(0);
            break;
        }
        SceSleep(1);
    }
    for (;;) {
        if (SceCheckEventStart() == 1 && RSF_CK(pG->room_no, RSF_SHUTTER_OPEN)) {
            break;
        }
        SceSleep(1);
    }
    RSF_ON(pG->room_no, RSF_LIFT_THERE);
    Flg_on(pG->door_flag, 74);
    pWork->rope_stop = NULL;
    pWork->se_door = 0;
    pWork->se_lift = 0;
    RMF_OFF(RMF_LIFT_LAMP_8);
    SceSetEventCancel(true, (void*)liftComesEnd, NULL, RMF_CANCEL, true);
    SceEventStart(true);
    CamCtrl.CutCall(4);
    SceSleep(15);
    SndCall(6, 12, NULL, 0, 0, NULL);
    RMF_ON(RMF_LIFT_LAMP_8);
    setLiftLamp(8);
    SceSleep(15);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.CutCall(5);
    moveLift(2);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    liftComesEnd();
}

/* The player leaves with the lift; a boss that lives waits near the door. */
static void rideLift()
{
    if (!ckEmDie(5, EM_BOSS) && RMF_CK(RMF_BOSS_FIGHT_ON)) {
        cEmWrap boss;
        boss.setPtr(EM_BOSS, -1, true);
        pG->em_list[EM_BOSS].set_no = 2;
        pG->em_list[EM_BOSS].hp = boss.getHp();
        pG->em_list[EM_BOSS].pos_x = -1458;
        pG->em_list[EM_BOSS].pos_y = 50;
        pG->em_list[EM_BOSS].pos_z = -577;
        pG->em_list[EM_BOSS].ang_y = 6098;
    }
    if (pWork->bgm_fight != SE_NONE) {
        SndStrReq(pWork->bgm_fight, 4, 200, 0);
    }
    moveLift(0);
    SceExit();
}

static void bossBgmTask()
{
    cEmWrap boss;

    if (pWork->bgm_chase != SE_NONE) {
        SndStrReq(pWork->bgm_chase, 4, 200, 0);
    }
    pWork->bgm_fight = SndStrReq(0, 0x24, 0x80000003, 0, 0, 0.0f);
    for (;;) {
        boss.setPtr(EM_BOSS, -1, false);
        if (!boss.isActive()) {
            break;
        }
        SceSleep(1);
    }
    SndStrReq(pWork->bgm_fight, 4, 200, 0);
    SceExit();
}

static void appearBossEnd()
{
    appearBoss();
    SceExit();
}

static void appearBoss()
{
    cEmWrap boss;

    boss.setPtr(EM_BOSS, -1, true);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    STA_OFF(STATUS_FLAG_46);
    GamePointBossReset();
    if (RMF_CK(RMF_CANCEL)) {
        CamCtrl.clearAttachCamera();
        boss.destroy();
        ClearEmDie(EM_BOSS);
        pG->em_list[EM_BOSS].set_no = 0;
        pG->em_list[EM_BOSS].flag = 0;
        pG->em_list[EM_BOSS].pos_x = -1272;
        pG->em_list[EM_BOSS].pos_y = 88;
        pG->em_list[EM_BOSS].pos_z = -8097;
        pG->em_list[EM_BOSS].ang_y = -3003;
        boss.setEm(EM_BOSS, -1, true, true, true);
        SceAtSetEmItem(boss.getPtr(), 0x85);
        if (!RMF_CK(RMF_BOSS_BGM_ON)) {
            SceExec(SCE_TASK_ANY, (void*)bossBgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
        }
    }
    if (boss.getPtr()) {
        EffectEspDelete(1, 2, boss.getPtr(), NULL);
        EffectEspgenDelete(1, 2, boss.getPtr());
        EffectEfmDelete(1, 2, boss.getPtr());
    }
    SceAtPtr(1)->act_type = ACTION_TYPE_KNOCK_OVER;
    SceAtPtr(2)->act_type = ACTION_TYPE_KNOCK_OVER;
    SceAtPtr(3)->act_type = ACTION_TYPE_KNOCK_OVER;
    SceAtPtr(0x10)->act_type = ACTION_TYPE_KNOCK_OVER;
    SceAtPtr(1)->hit_type |= 0x80;
    SceAtPtr(2)->hit_type |= 0x80;
    SceAtPtr(3)->hit_type |= 0x80;
    SceAtPtr(0x10)->hit_type |= 0x80;
    boss.setNoSuspend(false);
    RMF_ON(RMF_BOSS_OUT);
    RMF_ON(RMF_BOSS_FIGHT_ON);
}

/* He comes out of the ceiling after some time, or when the player is at the switch. */
static void waitBossTask()
{
    cEmWrap hidden;
    cEmWrap boss;

    hidden.setPtr(EM_BOSS_HIDDEN, -1, true);
    hidden.setFlag(2);
    boss.setPtr(EM_BOSS, -1, true);
    boss.setFlag(2);
    u32 time = isEasy() ? 600 : 900;
    for (u32 i = 0; i < time; i++) {
        if (RSF_CK(pG->room_no, RSF_SWITCH_PUSHED)) {
            break;
        }
        SceSleep(1);
    }
    if (RSF_CK(pG->room_no, RSF_BOSS_CAME)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_BOSS_CAME);
    RMF_OFF(RMF_BOSS_BGM_ON);
    SceSetEventCancel(true, (void*)appearBossEnd, NULL, RMF_CANCEL, true);
    SceEventStart(true);
    STA_ON(STATUS_FLAG_46);
    EstSet(boss.getPtr(), -1, NULL, NULL, 0x24, 1, 1, 2, boss.getPtr(), NULL);
    RMF_ON(RMF_BOSS_BGM_ON);
    CamCtrl.clearAttachCamera();
    boss.setFlag(1);
    boss.setNoSuspend(true);
    SceExec(SCE_TASK_ANY, (void*)bossBgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    while (!boss.ckFlag(8)) {
        SceSleep(1);
    }
    boss.setNoSuspend(false);
    SceSetEventCancel(false, NULL, NULL, -1, true);
    appearBossEnd();
}

static void initLever()
{
    cObj* lever = SmdGetObjPtr(0x3A);

    if (lever) {
        Vec move = { 0.0f, -407.00006f, 0.0f };

        pWork->lever.initMove1_pos(lever, 7, move, 0.0f, 0.0f);
    }
}

static void moveLever(int at_once)
{
    if (SmdGetObjPtr(0x3A)) {
        if (at_once == 1) {
            pWork->lever.setEndPos();
        } else {
            SndCall(6, 2, NULL, 0, 0, NULL);
            while (pWork->lever.move() == 1) {
                SceSleep(1);
            }
        }
    }
}

static void callLiftEnd()
{
    if (RMF_CK(RMF_CANCEL)) {
        moveLever(1);
        moveShutter(0, 1);
        setShutterLamp(0);
        if (pWork->se_shutter) {
            SndStop(pWork->se_shutter, 0);
        }
        if (!RMF_CK(RMF_ROPE_STARTED)) {
            pWork->rope_start = SceExec(SCE_TASK_ANY, (void*)ropeTask, NULL, 2, SCE_PRIORITY_2, NULL);
        }
        if (pWork->se_lift_start == 0) {
            cObj* lift = SmdGetObjPtr(0x41);
            if (lift) {
                pWork->se_lift_start = SndCall(6, 0, &lift->pos, 0, 0, NULL);
            }
        }
        if (!RMF_CK(RMF_LIFT_LAMP_0)) {
            setLiftLamp(0);
        }
        if (!RMF_CK(RMF_LIFT_LAMP_1)) {
            setLiftLamp(1);
        }
    }
    cMes.DeleteAll();
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExec(SCE_TASK_ANY, (void*)waitBossTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExec(SCE_TASK_ANY, (void*)liftTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceAtSetEnable(0xD, false);
    SceExit();
}

/* The player calls the lift, and the shutter falls behind him. */
static void callLift()
{
    SceMesSet(2, 0, 1, 100, mesBottom());
    switch (SceMesGetSelection()) {
    case 1:
        break;
    case -1:
    case 0:
    case 2:
        SceExit();
        break;
    }
    pWork->se_shutter = 0;
    pWork->se_lift_start = 0;
    pWork->rope_start = NULL;
    SceSetEventCancel(true, (void*)callLiftEnd, NULL, RMF_CANCEL, true);
    SceEventStart(false);
    RSF_ON(pG->room_no, RSF_LIFT_CALLED);
    CamCtrl.CutCall(3);
    moveLever(0);
    SceMesSet(3, 0x30, 1, 100, mesBottom());
    SceMesWait();
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    cMes.DeleteAll();
    moveShutter(0, 0);
    CamCtrl.CutCall(6);
    cObj* lift = SmdGetObjPtr(0x41);
    if (lift) {
        pWork->se_lift_start = SndCall(6, 0, &lift->pos, 0, 0, NULL);
    }
    pWork->rope_start = SceExec(SCE_TASK_ANY, (void*)ropeTask, NULL, 2, SCE_PRIORITY_2, NULL);
    RMF_ON(RMF_ROPE_STARTED);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.CutCall(4);
    setLiftLamp(0);
    RMF_ON(RMF_LIFT_LAMP_0);
    SceSleep(15);
    setLiftLamp(1);
    RMF_ON(RMF_LIFT_LAMP_1);
    if (isEasy() == true) {
        SceMesSet(10, 0x30, 1, 100, mesBottom());
    } else {
        SceMesSet(4, 0x30, 1, 100, mesBottom());
    }
    SceMesWait();
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    callLiftEnd();
}

/* From now on he strikes from the ceiling. */
static void startChase()
{
    RSF_ON(pG->room_no, RSF_CHASE_STARTED);
    cEmWrap hidden;
    hidden.setPtr(EM_BOSS_HIDDEN, -1, true);
    hidden.setFlag(1);
    setEm(EM_BOSS, -1, true, true, true);
    SceAtSetEnable(9, false);
    SceAtSetEnable(10, false);
    SceAtSetEnable(11, false);
    SceAtSetEnable(12, false);
    for (;;) {
        if (RSF_CK(pG->room_no, RSF_BOSS_CAME)) {
            SceExit();
        }
        if (RMF_CK(RMF_BOSS_STRUCK)) {
            break;
        }
        SceSleep(1);
    }
    pWork->bgm_chase = SndStrReq(0, 0x23, 0x80000003, 0, 0, 0.0f);
    SceExit();
}

/* The door of the lift is closed: the player looks at it. */
static void lookLiftDoor()
{
    if (!RSF_CK(pG->room_no, RSF_LIFT_CALLED)) {
        if (!RSF_CK(pG->room_no, RSF_CHASE_STARTED)) {
            SceAtDataSet_exec(9, SCE_LEVEL_ANY, 0, (void*)startChase, NULL, 1);
        }
        SceEventStart(false);
        SceMesSet(0, 0, 1, 100, mesBottom());
        switch (SceMesGetSelection()) {
        case 1:
            SceMesSet(1, 0, 1, 100, mesBottom());
            break;
        case -1:
        case 0:
        case 2:
            break;
        }
        SceEventEnd(0);
    } else if (!RSF_CK(pG->room_no, RSF_LIFT_THERE)) {
        SceMesSet(5, 0, 1, 100, mesBottom());
    }
    SceExit();
}

static void enterCorridor()
{
    if (!RSF_CK(pG->room_no, RSF_CHASE_STARTED)) {
        SceAtDataSet_exec(10, SCE_LEVEL_ANY, 0, (void*)startChase, NULL, 1);
    }
    SceExit();
}

static void initLift()
{
    initLever();
    if (!RSF_CK(pG->room_no, RSF_LIFT_CALLED)) {
        SceAtDataSet_exec(0xD, SCE_LEVEL_ANY, 0, (void*)callLift, NULL, 1);
    } else {
        moveLever(1);
    }
    initShutter();
    if (!RSF_CK(pG->room_no, RSF_WINDOW_SEEN)) {
        SceAtDataSet_exec(0x1A, SCE_LEVEL_ANY, 0, (void*)windowMovie, NULL, 1);
        cObj* after = SmdGetObjPtr(0x45);
        if (after) {
            after->be_flag &= ~BE_TRANS;
        }
    } else {
        if (isJapanese() == true) {
            SceAtDataSet_exec(0, SCE_LEVEL_ANY, 0, (void*)lookWindow, NULL, 1);
        } else {
            SceAtSetEnable(0, false);
        }
        cObj* before = SmdGetObjPtr(0x44);
        if (before) {
            before->be_flag &= ~BE_TRANS;
        }
    }
    cObj* door0 = SmdGetObjPtr(9);
    cObj* door1 = SmdGetObjPtr(10);
    if (door0 && door1) {
        Vec open0 = { 3277.0f, door0->pos.y, 4196.0f };
        Vec open1 = { 3305.0f, door1->pos.y, 4212.0f };
        Vec move0;
        Vec move1;

        PSVECSubtract(&open0, &door0->pos, &move0);
        PSVECSubtract(&open1, &door1->pos, &move1);
        pWork->door[0].initMove1_pos(door0, 60, move0, 30.0f, 20.0f);
        pWork->door[1].initMove1_pos(door1, 30, move1, 30.0f, 20.0f);
        pWork->door[0].setVibration(10, 10, 1.0f, 0.3f, 1.0f);
        pWork->door[1].setVibration(10, 10, 1.0f, 0.3f, 1.0f);
    }
    if (!RSF_CK(pG->room_no, RSF_LIFT_THERE)) {
        cObj* lift = SmdGetObjPtr(0x41);
        if (lift) {
            lift->be_flag &= ~BE_TRANS;
            pWork->lift_y = lift->pos.y;
        }
        SceAtDataSet_exec(8, SCE_LEVEL_ANY, 0, (void*)lookLiftDoor, NULL, 1);
        if (RSF_CK(pG->room_no, RSF_LIFT_CALLED)) {
            SceExec(SCE_TASK_ANY, (void*)liftTask, NULL, 0, SCE_PRIORITY_2, NULL);
        }
        moveLiftDoor(0, 1);
    } else {
        if (pG->room_no_old == 0x220 && !SYS_CK(SYSTEM_FLAG_17) && !SYS_CK(SYSTEM_FLAG_0C)) {
            moveLiftDoor(0, 1);
            SceExec(SCE_TASK_ANY, (void*)moveLift, (void*)1, 0, SCE_PRIORITY_2, NULL);
        } else {
            moveLiftDoor(1, 1);
        }
        setLiftLamp(0);
        setLiftLamp(1);
        setLiftLamp(2);
        setLiftLamp(3);
        setLiftLamp(4);
        setLiftLamp(5);
        setLiftLamp(6);
        setLiftLamp(7);
        setLiftLamp(8);
    }
    SceAtDataSet_exec(0x16, SCE_LEVEL_ANY, 0, (void*)rideLift, NULL, 1);
    SceAtSetActColor(0x16, SCEAT_ACT_COL_GREEN);
    if (!RSF_CK(pG->room_no, RSF_CHASE_STARTED)) {
        SceAtDataSet_exec(11, SCE_LEVEL_ANY, 0, (void*)startChase, NULL, 1);
        SceAtDataSet_exec(12, SCE_LEVEL_ANY, 0, (void*)enterCorridor, NULL, 1);
    } else {
        if (!RSF_CK(pG->room_no, RSF_BOSS_CAME)) {
            setEm(EM_BOSS_HIDDEN, -1, true, true, true);
        } else {
            cEmWrap boss;
            boss.setEm(EM_BOSS, -1, false, true, true);
        }
        if (!ckEmDie(5, EM_BOSS)) {
            SceAtDataSet_exec(0x19, SCE_LEVEL_ANY, 0, (void*)meetBoss, NULL, 1);
        }
    }
    EmReadSearch(0x2C, NULL, 0);
}

/* A tank stands in the place of the room's own model. */
static cObj* setTank(int no, float ang_y)
{
    cObj* obj = SmdGetObjPtr(no);

    if (obj) {
        obj->be_flag &= ~BE_TRANS;
        Vec ang = { 0.0f, 0.0f, 0.0f };
        ang.y = LIMIT_ANGLE(ang_y);
        cObj* tank = SetObjSmd(DataAdr(pG->room_data, 32), DataAdr(pG->room_data, 33), obj->pos, ang, 0x10, true);
        tank->be_flag |= BE_NO_CLIP;
        return tank;
    }
    return NULL;
}

static void initTanks()
{
    pWork->tank[0] = setTank(0x1E, 0.15280247f);
    pWork->tank[1] = setTank(0x20, 3.85f);
    pWork->tank[2] = setTank(0x1F, 5.471593f);
    pWork->tank[3] = setTank(0x21, 3.1518683f);
    SceAtSetEnable(4, false);
    SceAtSetEnable(5, false);
    SceAtSetEnable(6, false);
    SceAtSetEnable(0x11, false);
    if (!RSF_CK(pG->room_no, RSF_BOSS_CAME)) {
        SceAtPtr(1)->act_type = ACTION_TYPE_CHECK;
        SceAtPtr(2)->act_type = ACTION_TYPE_CHECK;
        SceAtPtr(3)->act_type = ACTION_TYPE_CHECK;
        SceAtPtr(0x10)->act_type = ACTION_TYPE_CHECK;
    } else {
        SceAtPtr(1)->act_type = ACTION_TYPE_KNOCK_OVER;
        SceAtPtr(2)->act_type = ACTION_TYPE_KNOCK_OVER;
        SceAtPtr(3)->act_type = ACTION_TYPE_KNOCK_OVER;
        SceAtPtr(0x10)->act_type = ACTION_TYPE_KNOCK_OVER;
        SceAtPtr(1)->hit_type |= 0x80;
        SceAtPtr(2)->hit_type |= 0x80;
        SceAtPtr(3)->hit_type |= 0x80;
        SceAtPtr(0x10)->hit_type |= 0x80;
    }
    if (!RSF_CK(pG->room_no, RSF_TANK_FALLEN_0)) {
        SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)fallTank, NULL, 1);
    } else {
        SceAtSetEnable(0x12, false);
        pWork->tank[0]->be_flag &= ~BE_TRANS;
    }
    if (!RSF_CK(pG->room_no, RSF_TANK_FALLEN_1)) {
        SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)fallTank, (void*)1, 1);
    } else {
        SceAtSetEnable(0x13, false);
        pWork->tank[1]->be_flag &= ~BE_TRANS;
    }
    if (!RSF_CK(pG->room_no, RSF_TANK_FALLEN_2)) {
        SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)fallTank, (void*)2, 1);
    } else {
        SceAtSetEnable(0x14, false);
        pWork->tank[2]->be_flag &= ~BE_TRANS;
    }
    if (!RSF_CK(pG->room_no, RSF_TANK_FALLEN_3)) {
        SceAtDataSet_exec(0x10, SCE_LEVEL_ANY, 0, (void*)fallTank, (void*)3, 1);
    } else {
        SceAtSetEnable(0x15, false);
        pWork->tank[3]->be_flag &= ~BE_TRANS;
    }
}

/* The sounds of a tank that falls. */
static void tankSeTask(int type)
{
    switch (type) {
    case 0:
        SndCall(6, 8, NULL, 0, 0, NULL);
        SceSleep(60);
        break;
    case 1:
        SndCall(6, 9, NULL, 0, 0, NULL);
        SceSleep(95);
        break;
    }
    SndCall(6, 10, NULL, 0, 0, NULL);
    SceExit();
}

static void footSeTask()
{
    SceSleep(162);
    SndCall(5, 13, NULL, 0, 0, NULL);
    SceSleep(2);
    SndCall(5, 14, NULL, 0, 0, NULL);
    SceExit();
}

/* The empty tank fades away. */
static void clearTankTask(cObj* tank)
{
    SceSleep(60);
    for (u32 i = 0; i < 90; i++) {
        tank->alpha = (90 - i) / 90.0f;
        SceSleep(1);
    }
    tank->alpha = 0.0f;
    SceExit();
}

/* The player throws the tank over, and the cold gas fills the place. */
static void fallTank(u32 no)
{
    if (!RSF_CK(pG->room_no, RSF_BOSS_CAME)) {
        SceMesSet(7, 0, 1, 100, mesBottom());
        SceExit();
    }
    u32 at_no = 0;
    u32 est_gas = 0;
    u32 est_floor = 0;
    u32 est_end = 0;
    u32 est_valve = 0;
    u32 mot_pl = 0;
    u32 mot_tank = 0;
    Vec pos = { 0.0f, 0.0f, 0.0f };
    cObj* tank = NULL;
    u32 valve_time = 0;
    u32 gas_time = 0;

    switch (no) {
    case 0:
        tank = pWork->tank[0];
        RSF_ON(pG->room_no, RSF_TANK_FALLEN_0);
        at_no = 4;
        est_gas = 0;
        est_floor = 6;
        est_end = 1;
        est_valve = 9;
        mot_pl = DataAdr(pG->room_data, 36);
        mot_tank = DataAdr(pG->room_data, 37);
        valve_time = 0;
        gas_time = 0;
        pos.x = -17.89f;
        pos.y = 0.0f;
        pos.z = -1793.51f;
        SceAtSetEnable(0x12, false);
        SceExec(SCE_TASK_ANY, (void*)tankSeTask, NULL, 2, SCE_PRIORITY_2, NULL);
        break;
    case 1:
        tank = pWork->tank[1];
        RSF_ON(pG->room_no, RSF_TANK_FALLEN_1);
        at_no = 5;
        est_gas = 2;
        est_floor = 7;
        est_end = 3;
        est_valve = 10;
        mot_pl = DataAdr(pG->room_data, 34);
        mot_tank = DataAdr(pG->room_data, 35);
        valve_time = 50;
        gas_time = 90;
        pos.x = -1410.2101f;
        pos.y = 0.0f;
        pos.z = -1350.1799f;
        SceAtSetEnable(0x13, false);
        SceExec(SCE_TASK_ANY, (void*)tankSeTask, (void*)1, 2, SCE_PRIORITY_2, NULL);
        SceExec(SCE_TASK_ANY, (void*)footSeTask, NULL, 2, SCE_PRIORITY_2, NULL);
        break;
    case 2:
        tank = pWork->tank[2];
        RSF_ON(pG->room_no, RSF_TANK_FALLEN_2);
        at_no = 6;
        est_gas = 4;
        est_floor = 8;
        est_end = 5;
        est_valve = 9;
        mot_pl = DataAdr(pG->room_data, 36);
        mot_tank = DataAdr(pG->room_data, 37);
        valve_time = 0;
        gas_time = 0;
        pos.x = -17.89f;
        pos.y = 0.0f;
        pos.z = -1793.51f;
        SceAtSetEnable(0x14, false);
        SceExec(SCE_TASK_ANY, (void*)tankSeTask, NULL, 2, SCE_PRIORITY_2, NULL);
        break;
    case 3:
        tank = pWork->tank[3];
        RSF_ON(pG->room_no, RSF_TANK_FALLEN_3);
        at_no = 0x11;
        est_gas = 11;
        est_floor = 13;
        est_end = 12;
        est_valve = 10;
        mot_pl = DataAdr(pG->room_data, 34);
        mot_tank = DataAdr(pG->room_data, 35);
        valve_time = 50;
        gas_time = 90;
        pos.x = -1410.2101f;
        pos.y = 0.0f;
        pos.z = -1350.1799f;
        SceAtSetEnable(0x15, false);
        SceExec(SCE_TASK_ANY, (void*)tankSeTask, (void*)1, 2, SCE_PRIORITY_2, NULL);
        SceExec(SCE_TASK_ANY, (void*)footSeTask, NULL, 2, SCE_PRIORITY_2, NULL);
        break;
    }
    u32 kind_gas = EspPullCoreKind();
    u32 kind_floor = EspPullCoreKind();
    SceEventStart(false);
    SceAtSetEnable(at_no, true);
    pPL->setNoSuspend(1);
    tank->setNoSuspend(1);
    PlSetHand(1, 0);
    tank->ang.y = LIMIT_ANGLE(tank->ang.y);
    Mtx mat;
    low_RotMatrix(mat, tank->ang);
    TransMatrix(mat, tank->pos);
    PSMTXMultVec(mat, &pos, &pPL->pos);
    setPosAng(pPL, pPL->pos, tank->ang);
    if (mot_pl) {
        pPL->cModel::motionSet(mot_pl, 10, 0, 1, 0);
        if (mot_tank) {
            tank->motionSet(mot_tank, 10, 0, 1, 0);
        }
        u32 time = 0;
        while (MotionGetState(pPL) != 4) {
            if (time == valve_time) {
                EstSet(tank, -1, NULL, NULL, 1, est_valve, 1, 0, NULL, NULL);
            }
            if (gas_time != 0 && gas_time == time) {
                EstSet(NULL, -1, NULL, NULL, 1, est_gas, 1, kind_gas, NULL, NULL);
                EstSet(NULL, -1, NULL, NULL, 1, est_floor, 1, kind_floor, NULL, NULL);
            }
            time++;
            SceSleep(1);
        }
    }
    if (gas_time == 0) {
        EstSet(NULL, -1, NULL, NULL, 1, est_gas, 1, kind_gas, NULL, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, est_floor, 1, kind_floor, NULL, NULL);
    }
    PlSetHand(0, 0);
    pPL->setNoSuspend(0);
    tank->setNoSuspend(0);
    SceEventEnd(0);
    RMF_OFF(RMF_GAS_HIT);
    for (u32 i = 0; i < 300; i++) {
        if (RMF_CK(RMF_GAS_HIT)) {
            SceAtSetEnable(at_no, false);
        }
        RMF_OFF(RMF_GAS_HIT);
        SceSleep(1);
    }
    SceAtSetEnable(at_no, false);
    EffectEspDelete(0, kind_gas, NULL, NULL);
    EffectEspgenDelete(0, kind_gas, NULL);
    EffectEfmDelete(0, kind_gas, NULL);
    EffectEspgenDelete(0, kind_floor, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, est_end, 0, 0, NULL, NULL);
    SceExec(SCE_TASK_ANY, (void*)clearTankTask, tank, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

/* The water mirrors the room. */
static void initWater()
{
    TEXBLEND_TBL* tbl = &tex_blend;

    if (GetTexRenderMgr(&pWork->tex_render)) {
        tbl->num = 1;
        tbl->field_0x01 = 0;
        tbl->tex[0].no = 0xF7;
        tbl->tex[0].render_no = pWork->tex_render->no;
        pWork->tex_render->type = RTX_REPTYPE_1;
        EstSet(NULL, -1, NULL, NULL, 1, 0x1F, pWork->tex_render->est_flag | 1, 0, NULL, NULL);
    }
    cObj* water = SmdGetObjPtr(0x28);
    water->model_info->setTexBlendTbl(tbl);
    water->model_info->setBlendRatio(0xFF);
    water->model_info->color.a = 0xF0;
    water->overlay_kind = 2;
    water->field_0x15f = 0x10;
    water->overlay_rate = 0x30;
}
