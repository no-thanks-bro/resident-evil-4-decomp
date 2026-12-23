/* Room 311: the wrecking ball that breaks the wall */
#include "fade_white.h"
#include "noname.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "atari.h"
#include "atari_info.h"
#include "cam_ctrl.h"
#include "em_door.h"
#include "em_wrap.h"
#include "ps2scheduler.h"
#include "eff_sys.h"
#include "est.h"
#include "fade.h"
#include "global.h"
#include "light.h"
#include "main.h"
#include "main_mem.h"
#include "mes.h"
#include "model.h"
#include "motion.h"
#include "pad.h"
#include "pl_npc.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "read.h"
#include "room_sub.h"
#include "route.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_obj.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"
#include "sub.h"

/* What the game remembers of this room. */
enum R311_SAVE_FLAG {
    RSF_GUARDS_CAME = 0,             /* the first ones have come through the shutter */
    RSF_WALL_BROKEN = 1,
};

/* What holds until the player leaves. */
enum R311_ROOM_FLAG {
    RMF_GUARDS_READY = 0,            /* they stand at their places */
    RMF_SHUTTER_UP = 1,
};

#define GUARD_NUM 6
#define HELP_NUM 4

/* The wrecking ball that breaks the wall, moved with a lever. */
struct R311_WORK {
    cObj* ball;                      /* 0x000 */
    cObj* lever;                     /* 0x004 */
    u32 hit_num;                     /* 0x008: how often it has hit the wall, 3 times is enough */
    int is_move;                     /* 0x00C */
    SCE_TASK* ashley_task;           /* 0x010 */
    SCE_TASK* guard_task;            /* 0x014 */
    SCE_TASK* shutter_task;          /* 0x018 */
    u32 core_kind;                   /* 0x01C: the effect of the wall */
    u32 help_num;                    /* 0x020: how many more have come */
    cSceObj shutter_up;              /* 0x030 */
    cSceObj shutter_down;            /* 0x170 */
    int is_shutter_up;               /* 0x2B0 */
};

static R311_WORK* pWork;

static const AtEffInfo eff_info = { 1, 0xD6, 1, 1, 3, 0xD6, 1, 0xD6, 1, 0xD6, 1, 0xD6, 1, 1, 3, 1, 3 };

/* The lines of the first enemies in the list */
static const u8 guard_no[GUARD_NUM] = { 0xF3, 0xF4, 0xF5, 0xF6, 0xFB, 0xFD };

static void gatherTask();
static int ashleyWarn();
static void initShutter();
static void moveShutter(int up);
static void shutterTask(int up);
static void skipGuards();
static void moveGuards();
static void guardTask();
static void enemyTask();
static void bgmTask();
static void shutterCheckTask();
static void ballHitTask();
static void ballDamageTask();
static void ballTask();
static void ashleyLeverTask();
static void leverEvent();
static void initBall();

void R311Init()
{
    cEmDoor* door;
    cEmDoor* door2;

    pWork = (R311_WORK*)mem_calloc(sizeof(R311_WORK), NULL, 0, true, 13, 16);
    SubCharInit(1, pPL->pos, pPL->ang.y);
    STA_ON(STATUS_FLAG_65);
    EatMgr.registEffInfo(EAT_EFFECT_TYPE_WATER, &eff_info);
    SceExec(SCE_TASK_ANY, (void*)enemyTask, NULL, 0, SCE_PRIORITY_2, NULL);
    initShutter();
    initBall();
    SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    if (getRoomEtcDoor(4, &door, 1) && getRoomEtcDoor(5, &door2, 1)) {
        door->setDoor(door2);
    }
    SceExec(SCE_TASK_ANY, (void*)shutterCheckTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExec(SCE_TASK_ANY, (void*)gatherTask, NULL, 0, SCE_PRIORITY_2, NULL);
    EmReadSearch(GetEmIdFromList(0xF7) & 0xFF, NULL, 0);
    EstSet(NULL, -1, NULL, NULL, 1, 4, 0x901, 0, NULL, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 5, 0xA01, 0, NULL, NULL);
    STA_ON(STATUS_FLAG_55);
}

void R311Main()
{
    if (pPL->pos.z > -10200.0f) {
        STA_ON(STATUS_FLAG_55);
    } else {
        STA_OFF(STATUS_FLAG_55);
    }
}

/* When the player is up there, all of them go to the two ladders. */
static void gatherTask()
{
    cEmWrap wrap;
    Vec pos;

    for (;;) {
        while (!SceAtHitCheck(10)) {
            SceSleep(1);
        }
        SceSleep(15);
        int num = 0;
        for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
            cEm* em = EmMgr.fastAt(i);
            if (em->id >= 0x10 && em->id <= 0x20) {
                if (em->isAlive() != true) {
                    continue;
                }
                wrap.setPtr(em, true);
                if (num & 1) {
                    SceAtGetCenterPos(pos, 12);
                } else {
                    SceAtGetCenterPos(pos, 13);
                }
                num++;
                wrap.setGoto(&pos, 11);
            }
        }
        while (SceAtHitCheck(10) == 1) {
            SceSleep(1);
        }
        SceSleep(300);
    }
}

/* Ashley has seen somebody. 1 = the player does not want to see it. */
static int ashleyWarn()
{
    int is_skip = 0;

    if (pSUB && pSUB->pl_dist < 2.5e7f && (SubCharGetCondition() & 1)) {
        if (SubCharGetCondition() & 8) {
            return 0;
        }
        pSUB->dmg_info.set(0, 0x80);
        while (pSUB->pos.y >= 50.0f) {
            if (SubCharGetCondition() & 8) {
                return 0;
            }
            if (!(SubCharGetCondition() & 1)) {
                return 0;
            }
            if (Key.trg & 0x20000000) {
                goto skip;
            }
            SceSleep(1);
        }
        for (u32 i = 0; i < 30; i++) {
            if (Key.trg & 0x20000000) {
                goto skip;
            }
            SceSleep(1);
        }
        {
            SceEventStart(true);
            CamCtrl.CutCall(7);
            pSUB->setNoSuspend(1);
            SubCharCtrl(SCC_MODE_EVENT, 0);
            Vec target;
            Vec pos = pSUB->pos;
            pSUB->setPos(5043.0f, 0.0f, -1564.0f);
            SceAtGetCenterPos(target, 0);
            pSUB->setAng(0.0f, GetXZAngle(&pSUB->pos, &target), 0.0f);
            SceSleep(1);
            SubCharVoiceSet(6, 5);
            pSUB->cModel::motionSet(DataAdr(pG->room_data, 44), 10, 0, 1, 0);
            SceMesSet(4, 0xF0, 1, 100, mesBottom());
            while (!CamCtrl.IsMotionEnd()) {
                if (Key.trg & 0x20000000) {
                    is_skip = 1;
                    break;
                }
                SceSleep(1);
            }
            cMes.DeleteAll();
            SubCharCtrl(SCC_MODE_FOLLOW, 0);
            pSUB->setNoSuspend(0);
            pSUB->setPos(pos);
            pSUB->dmg_info.clear();
            SceEventEnd(0);
        }
        return is_skip;
    skip:
        pSUB->dmg_info.clear();
        is_skip = 1;
    } else {
        SceSleep(60);
    }
    return is_skip;
}

static void initShutter()
{
    cObj* obj = SmdGetObjPtr(0x9C);

    if (obj) {
        Vec pos = { 0.0f, 2800.0f, 0.0f };
        pWork->shutter_up.initMove1_pos(obj, 30, pos, 20.0f, 20.0f);
        Vec speed = { 0.0f, 0.0f, 0.0f };
        pWork->shutter_down.initMove3_y(obj, speed, 20.0f, 2800.0f, 0.1f);
        pWork->shutter_down.setReverse(true);
        pWork->shutter_up.setStartPos();
        pWork->is_shutter_up = 0;
    }
}

inline void moveShutterObj(cObj* obj, int up)
{
    pWork->is_shutter_up = up;
    if (pWork->is_shutter_up == 1) {
        SndCall(6, 6, &obj->pos, 0, 0, NULL);
        pWork->shutter_up.setStart();
        while (pWork->shutter_up.move() == 1) {
            SceSleep(1);
        }
        SndCall(6, 7, &obj->pos, 0, 0, NULL);
    } else {
        SndCall(6, 8, &obj->pos, 0, 0, NULL);
        pWork->shutter_down.setStart();
        while (pWork->shutter_down.move() == 1) {
            SceSleep(1);
        }
        SndCall(6, 9, &obj->pos, 0, 0, NULL);
    }
    pWork->shutter_task = NULL;
}

static void moveShutter(int up)
{
    cObj* obj = SmdGetObjPtr(0x9C);

    if (obj) {
        moveShutterObj(obj, up);
    }
}

static void shutterTask(int up)
{
    cObj* obj = SmdGetObjPtr(0x9C);

    if (obj == NULL) {
        SceExit();
    }
    moveShutterObj(obj, up);
    SceExit();
}

/* The scene is skipped: everybody stands where he would be at its end. */
static void skipGuards()
{
    Vec pos;
    cEmWrap em[GUARD_NUM];
    cEmWrap wrap;

    if (pWork->guard_task) {
        SceKill(pWork->guard_task);
    }
    if (pWork->shutter_task) {
        SceKill(pWork->shutter_task);
    }
    if (pWork->is_shutter_up == 1) {
        SceExec(SCE_TASK_ANY, (void*)shutterTask, (void*)0, 0, SCE_PRIORITY_2, NULL);
    }
    wrap.setEm(0xF0, -1, false, true, true);
    wrap.destroy();
    wrap.setEm(0xF1, -1, false, true, true);
    wrap.destroy();
    wrap.setEm(0xF2, -1, false, true, true);
    wrap.destroy();
    SceAtGetCenterPos(pos, 5);
    for (u32 i = 0; i < GUARD_NUM; i++) {
        em[i].setPtr(guard_no[i], -1, false);
        em[i].setPos(pos);
    }
    RMF_ON(RMF_GUARDS_READY);
    pWork->guard_task = NULL;
}

/* Four of them come through the shutter, one after the other. */
static void moveGuards()
{
    Vec pos;
    cEmWrap em[GUARD_NUM];

    SceAtGetCenterPos(pos, 5);
    for (u32 i = 0; i < GUARD_NUM; i++) {
        em[i].setPtr(guard_no[i], -1, false);
    }
    if (em[0].isAlive() == true || em[1].isAlive() == true || em[2].isAlive() == true || em[3].isAlive() == true) {
        pWork->shutter_task = SceExec(SCE_TASK_ANY, (void*)shutterTask, (void*)1, 0, SCE_PRIORITY_2, NULL);
        SceSleep(20);
        em[0].setGoto(&pos, 1);
        SceSleep(10);
        em[1].setGoto(&pos, 1);
        SceSleep(5);
        em[2].setGoto(&pos, 1);
        SceSleep(15);
        em[3].setGoto(&pos, 1);
        SceSleep(30);
        SceExec(SCE_TASK_ANY, (void*)shutterTask, (void*)0, 0, SCE_PRIORITY_2, NULL);
    }
    SceSleep(30);
    em[4].setGoto(&pos, 11);
    SceSleep(10);
    em[5].setGoto(&pos, 11);
    SceSleep(15);
    em[6].setGoto(&pos, 11); /* there are only six: this one lies behind the table */
    SceSleep(25);
    RMF_ON(RMF_GUARDS_READY);
    pWork->guard_task = NULL;
}

static void guardTask()
{
    moveGuards();
    SceExit();
}

/* The first ones, and those who come after them. */
static void enemyTask()
{
    u8 help_no[HELP_NUM] = { 0xF7, 0xF8, 0xF9, 0xFA };
    cEmWrap guard[GUARD_NUM];
    cEmWrap help[HELP_NUM];
    u32 i;

    RMF_OFF(RMF_GUARDS_READY);
    if (!RSF_CK(pG->room_no, RSF_GUARDS_CAME)) {
        while (!SceAtHitCheck(4)) {
            SceSleep(1);
        }
        int is_skip = ashleyWarn();
        SceEventStart(true);
        CamCtrl.CutCall(8);
        {
            cEmWrap em[GUARD_NUM];
            for (i = 0; i < GUARD_NUM; i++) {
                em[i].setPtr(guard_no[i], -1, false);
                em[i].setNoSuspend(true);
            }
            pWork->shutter_task = NULL;
            pWork->guard_task = SceExec(SCE_TASK_ANY, (void*)guardTask, NULL, 0, SCE_PRIORITY_2, NULL);
            while (!CamCtrl.IsMotionEnd()) {
                if (is_skip == 1 || (Key.trg & 0x20000000)) {
                    FadeIn(0, 10);
                    skipGuards();
                    SubScreenWait(20);
                    break;
                }
                SceSleep(1);
            }
            CamCtrl.Comeback(0);
            for (i = 0; i < GUARD_NUM; i++) {
                em[i].setNoSuspend(false);
            }
        }
        SceEventEnd(0);
    } else {
        moveGuards();
    }
    RSF_ON(pG->room_no, RSF_GUARDS_CAME);
    while (!RMF_CK(RMF_GUARDS_READY)) {
        SceSleep(1);
    }
    SceSleep(30);
    for (i = 0; i < GUARD_NUM; i++) {
        guard[i].setPtr(guard_no[i], -1, false);
        guard[i].setNoSuspend(false);
    }
    u32 set_num = 0;
    for (;;) {
        u32 num = 0;
        for (i = 0; i < GUARD_NUM; i++) {
            if (guard[i].isActive() == true) {
                num++;
            }
        }
        for (i = 0; i < HELP_NUM; i++) {
            if (help[i].isActive() == true) {
                num++;
            }
        }
        if (num < 5) {
            for (i = 0; i < 2; i++) {
                help[set_num].setEm(help_no[set_num], -1, false, true, true);
                set_num++;
            }
            if (set_num >= HELP_NUM) {
                break;
            }
        }
        SceSleep(1);
    }
    pWork->help_num = HELP_NUM;
    int is_more = 1;
    u32 max;
    switch (pG->rank) {
    case 1:
    case 2:
    default:
        max = 0;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        max = 8;
        break;
    case 7:
    case 8:
    case 9:
    case 10:
        max = 16;
        break;
    }
    for (;;) {
        u32 num = 0;
        for (i = 0; i < HELP_NUM; i++) {
            if (help[i].isActive() == true) {
                num++;
            }
        }
        if (is_more == 1 && num < 5) {
            u32 reset_num = 0;
            for (i = 0; i < HELP_NUM; i++) {
                if (help[i].ckResetEnable() == 1) {
                    help[i].setReset();
                    reset_num++;
                    pWork->help_num++;
                }
                if (reset_num >= 2) {
                    break;
                }
            }
        }
        if (!RSF_CK(pG->room_no, RSF_WALL_BROKEN)) {
            is_more = pWork->help_num <= max;
        } else {
            is_more = pWork->help_num < 5;
        }
        SceSleep(1);
    }
}

static void bgmTask()
{
    for (;;) {
        while (!SceCkFindPL(NULL)) {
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

/* The shutter goes up while Ashley is locked up behind it. */
static void shutterCheckTask()
{
    int is_up = 0;

    for (;;) {
        if (is_up == 0) {
            if ((SubCharGetCondition() & 8) && SceAtHitCheck(9) == 1) {
                is_up = 1;
                RMF_ON(RMF_SHUTTER_UP);
                moveShutter(1);
                RMF_OFF(RMF_SHUTTER_UP);
            }
        } else {
            if (!(SubCharGetCondition() & 8) || !SceAtHitCheck(9)) {
                is_up = 0;
                moveShutter(0);
            }
        }
        SceSleep(1);
    }
}

/* The ball hits the wall. */
static void ballHitTask()
{
    SceSleep(59);
    if (pWork->hit_num == 3) {
        SndCall(6, 3, &pWork->ball->pos, 0, 0, NULL);
    } else {
        SndCall(6, 2, &pWork->ball->pos, 0, 0, NULL);
    }
    if (RSF_CK(pG->room_no, RSF_WALL_BROKEN)) {
        SceAtSetEnable(2, false);
        SceAtSetEnable(0, true);
        if (pWork->core_kind) {
            EffectEspDelete(0, pWork->core_kind, NULL, NULL);
            EffectEspgenDelete(0, pWork->core_kind, NULL);
            EffectEfmDelete(0, pWork->core_kind, NULL);
        }
    }
    SceSleep(10);
    SceAtSetEnable(1, true);
    SceExit();
}

/* Who stands in the way of the ball is hurt. */
static void ballDamageTask()
{
    if (pWork->ball == NULL) {
        SceExit();
    }
    for (u32 i = 0; i < 80; i++) {
        cParts* parts = pWork->ball->getPartsPtr(10);
        Vec pos = { 0.0f, -1100.0f, 0.0f };
        PSMTXMultVec(parts->mat, &pos, &pos);
        PlWepHitCheck2(NULL, &pos, &pos, WEP_BLAST, 3, 1500.0f);
        SceSleep(1);
    }
    SceExit();
}

/* The lever is pulled and the ball swings. */
static void ballTask()
{
    int is_skip = 0;

    pWork->is_move = 1;
    if (pWork->ball && pWork->lever) {
        SndCall(6, 0, &pWork->lever->pos, 0, 0, NULL);
        pWork->lever->motionSet(DataAdr(pG->room_data, 38), 10, 0, 1, 0);
        while (MotionGetState(pWork->lever) != 4) {
            SceSleep(1);
        }
        SceAtSetEnable(1, false);
        SceSleep(1);
        SndCall(6, 1, &pWork->ball->pos, 0, 0, NULL);
        pWork->ball->motionSet(DataAdr(pG->room_data, 34), 10, 0, 1, 0);
        SCE_TASK* task = SceExec(SCE_TASK_ANY, (void*)ballHitTask, NULL, 0, SCE_PRIORITY_2, NULL);
        pWork->hit_num++;
        switch (pWork->hit_num) {
        case 1:
            SceEventStart(true);
            pWork->ball->setNoSuspend(1);
            if (task) {
                task->task->attr |= 2;
            }
            EstSet(NULL, -1, NULL, NULL, 1, 0, 1, 0, NULL, NULL);
            CamCtrl.CutCall(4);
            while (!CamCtrl.IsMotionEnd()) {
                if (Key.trg & 0x20000000) {
                    FadeIn(0, 10);
                    SubScreenWait(20);
                    break;
                }
                SceSleep(1);
            }
            CamCtrl.Comeback(0);
            pWork->ball->setNoSuspend(0);
            if (task) {
                task->task->attr &= ~2;
            }
            SceEventEnd(0);
            break;
        case 2:
            SceExec(SCE_TASK_ANY, (void*)ballDamageTask, NULL, 2, SCE_PRIORITY_2, NULL);
            EstSet(NULL, -1, NULL, NULL, 1, 0, 0, 0, NULL, NULL);
            break;
        case 3:
            EstSet(NULL, -1, NULL, NULL, 1, 1, 1, 0, NULL, NULL);
            SPF_ON(STOP_FLAG_09);
            SubScreenWait(30);
            SceSleep(30);
            SPF_OFF(STOP_FLAG_09);
            SceEventStart(true);
            pWork->ball->setNoSuspend(1);
            if (task) {
                task->task->attr |= 2;
            }
            CamCtrl.CutCall(5);
            RSF_ON(pG->room_no, RSF_WALL_BROKEN);
            for (u32 i = 0; i < 29; i++) {
                if (Key.trg & 0x20000000) {
                    is_skip = 1;
                    break;
                }
                SceSleep(1);
            }
            RSF_ON(pG->room_no, RSF_WALL_BROKEN);
            Flg_on(pG->door_flag, 98);
            pWork->help_num = 0;
            while (!CamCtrl.IsMotionEnd()) {
                if ((Key.trg & 0x20000000) || is_skip == 1) {
                    FadeIn(0, 10);
                    SubScreenWait(20);
                    break;
                }
                SceSleep(1);
            }
            CamCtrl.Comeback(0);
            pWork->ball->setNoSuspend(0);
            if (task) {
                task->task->attr &= ~2;
            }
            SceEventEnd(0);
            break;
        }
        while (MotionGetState(pWork->ball) != 4) {
            SceSleep(1);
        }
        pWork->lever->motionSet(DataAdr(pG->room_data, 40), 10, 0, 1, 0);
        while (MotionGetState(pWork->lever) != 4) {
            SceSleep(1);
        }
    }
    pWork->is_move = 0;
    SceExit();
}

/* Ashley stays at the lever and pulls it again and again. */
static void ashleyLeverTask()
{
    if (pWork->lever) {
        Vec pos = { 12.87f, -1500.0f, 619.92004f };
        PSMTXMultVec(pWork->lever->mat, &pos, &pos);
        pSUB->ang.y = pWork->lever->ang.y + PI;
        setPosAng(pSUB, pos, pSUB->ang);
    }
    int wait = 0;
    SubCharCtrl(SCC_MODE_WAIT, 0);
    SubCharCtrl(SCC_MODE_EVENT, 2);
    pSUB->atari_info.setPriority(cAtariInfo::PRIORITY_3);
    pSUB->atari_info.set(100.0f, 200.0f, 0);
    pSUB->atari_info.on();
    pSUB->cModel::motionSet(DataAdr(pG->room_data, 43), 10, 0, 1, 0);
    u32 step;
    if (pWork->is_move == 1) {
        step = 3;
    } else {
        step = 0;
    }
    for (;;) {
        switch (step) {
        case 0:
            pSUB->cModel::motionSet(DataAdr(pG->room_data, 41), 10, 0, 1, 0);
            step++;
        case 1:
            if (MotionGetState(pSUB) == 4) {
                pSUB->cModel::motionSet(DataAdr(pG->room_data, 42), 10, 0, 1, 0);
                SceExec(SCE_TASK_ANY, (void*)ballTask, NULL, 0, SCE_PRIORITY_2, NULL);
                step++;
            }
            break;
        case 2:
            if (MotionGetState(pSUB) == 4) {
                step++;
            }
            break;
        case 3:
            if (pWork->is_move == 0) {
                wait = 60;
                step++;
            }
            break;
        case 4:
            if (wait != 0) {
                wait--;
            } else {
                step = 0;
            }
            break;
        }
        if (RSF_CK(pG->room_no, RSF_WALL_BROKEN) || (SubCharGetStatus() & 0x80) || (SubCharGetStatus() & 0x20000000) ||
            (SubCharGetStatus() & 0x2000000)) {
            break;
        }
        SceSleep(1);
    }
    SubCharCtrl(SCC_MODE_FOLLOW, 0);
    pSUB->atari_info.setPriority(cAtariInfo::PRIORITY_0);
    pSUB->atari_info.on();
    pWork->ashley_task = NULL;
    SceExit();
}

/* The player stands in front of the lever: he pulls it himself or sends Ashley. */
static void leverEvent()
{
    if (RSF_CK(pG->room_no, RSF_WALL_BROKEN)) {
        SceMesSet(3, 0, 1, 100, mesBottom());
        SceExit();
    }
    if (pSUB && RouteCkPosToPosDis(&pPL->pos, &pSUB->pos) < 4000.0f && !STA_CK(STATUS_FLAG_42)) {
        SceUpCut(1, 9, -1, UP_CUT_ATTR_NONE);
        int sel = SceMesGetSelection();
        switch (sel) {
        case 1:
            if (pWork->is_move == 1) {
                SceUpCut(2, 9, -1, UP_CUT_ATTR_NONE);
            } else {
                if (pWork->ashley_task) {
                    SceKill(pWork->ashley_task);
                    pWork->ashley_task = NULL;
                    SubCharCtrl(SCC_MODE_FOLLOW, 0);
                    pSUB->atari_info.setPriority(cAtariInfo::PRIORITY_0);
                }
                SceExec(SCE_TASK_ANY, (void*)ballTask, NULL, 0, SCE_PRIORITY_2, NULL);
            }
            break;
        case 2:
            if (pWork->ashley_task == NULL) {
                pWork->ashley_task = SceExec(SCE_TASK_ANY, (void*)ashleyLeverTask, NULL, 0, SCE_PRIORITY_2, NULL);
            }
            break;
        case -1:
        case 0:
        case 3:
            SceExit();
            break;
        }
    } else if (pWork->is_move == 1) {
        SceUpCut(2, 9, -1, UP_CUT_ATTR_NONE);
    } else {
        SceUpCut(0, 9, -1, UP_CUT_ATTR_NONE);
        int sel = SceMesGetSelection();
        switch (sel) {
        case 1:
            break;
        case -1:
        case 0:
        case 2:
            SceExit();
            break;
        }
        if (pWork->ashley_task) {
            SceKill(pWork->ashley_task);
        }
        SceExec(SCE_TASK_ANY, (void*)ballTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    SceExit();
}

static void initBall()
{
    pWork->ball = SetObjSmd(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), vecZero, vecZero, 0x10, true);
    if (pWork->ball) {
        pWork->ball->motionSet(DataAdr(pG->room_data, 33), 0, 0, 1, 0);
        pWork->ball->be_flag |= BE_NO_CLIP;
        pWork->ball->atari_info.init(0.0f, -2000.0f, 0.0f, 0.0f, 1100.0f, 1100.0f, 2000.0f, 10, 0x10, 0);
        pWork->ball->setNoSuspend(0);
    }
    Vec pos = { -9219.7f, 2309.3f, -4995.9f };
    Vec ang = { 0.0f, -2.9146998f, 0.0f };
    pWork->lever = SetObjSmd(DataAdr(pG->room_data, 35), DataAdr(pG->room_data, 36), pos, ang, 0x10, true);
    if (pWork->lever) {
        pWork->lever->motionSet(DataAdr(pG->room_data, 37), 10, 0, 1, 0);
        pWork->lever->be_flag |= BE_NO_CLIP;
    }
    pWork->is_move = 0;
    pWork->ashley_task = NULL;
    pWork->core_kind = 0;
    if (!RSF_CK(pG->room_no, RSF_WALL_BROKEN)) {
        SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)leverEvent, NULL, 1);
        SceAtSetEnable(0, false);
        pWork->hit_num = 0;
        pWork->core_kind = EspPullCoreKind();
        EstSet(NULL, -1, NULL, NULL, 1, 2, 1, pWork->core_kind, NULL, NULL);
    } else {
        SceAtSetEnable(2, false);
    }
}
