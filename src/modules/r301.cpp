/* Room 301: enemies come in groups; a wall that only an explosion breaks, a gate with a lever */
#include "new.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "area.h"
#include "at_check.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em.h"
#include "em10.h"
#include "em_barrel.h"
#include "em_hit.h"
#include "em_wrap.h"
#include "est.h"
#include "game.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "mes.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2snd.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_obj.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sub.h"

/* What the game remembers of this room. */
enum R301_SAVE_FLAG {
    RSF_WALL_BROKEN = 0,
    RSF_WAITING_SET = 1,             /* the three men and the two others who wait */
    RSF_REINFORCED = 3,              /* the first one has called the others */
    RSF_BOX_OPEN = 4,
    RSF_GATE_OPEN = 5,
    RSF_SECOND_DEAD = 6,             /* one of the two who came next is dead: more may come */
    RSF_FALLEN_DEAD = 7,             /* the one who fell down is dead */
    RSF_PAIR_SENT = 8,               /* two of them have gone to their places */
    RSF_OBJ1_BROKEN = 9,             /* object 1 has been shot, its effect is gone */
};

/* What holds until the player leaves. */
enum R301_ROOM_FLAG {
    RMF_MORE_COME = 0,               /* the first two are dead, or the player is far enough */
    RMF_CANCEL_GATE = 1,
};

/* No more than so many enemies at the same time */
#define EM_ALIVE_MAX 9

struct R301_WORK {
    u32 dummy;                       /* 0x00 */
    cSceObj gate;                    /* 0x10 */
    int gate_eff;                    /* 0x150: number of the effects of the gate */
    int gate_snd;                    /* 0x154 */
    cEmHit* hit;                     /* 0x158: a thing in the scenery that can be shot */
};

static R301_WORK* pWork;

static void bgmTask();
static void endOpenGate();
static void openGateTask();
static void initGate();
static void reinforceTask();
static void emTask1();
static void emTask0_2();
static void emTask0();
static void ckFallTask();
static void emTask2();
static void emTask3();
static void emTask4();
static void emTask5();
static void breakWallTask();
static void openBox(int kind, bool opened);
static void openBoxTask(int kind);
static void setOpenedBox(int kind);

static const AtEffInfo eff_info = {
    1, 1, 0x2C, 1, 0x2F, 1, 0x2E, 1, 0x2D, 1, 0x20, 1, 0x20, 1, 0x2B, 1, 0x2F
};

void R301Init()
{
    pWork = (R301_WORK*)mem_calloc(sizeof(R301_WORK), NULL, 0, true, 13, 16);
    EatMgr.registEffInfo(EAT_EFFECT_TYPE_WATER, &eff_info);
    SceExec(SCE_TASK_ANY, (void*)emTask0, NULL, 0, SCE_PRIORITY_2, NULL);
    if (!RSF_CK(pG->room_no, RSF_WAITING_SET)) {
        SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)emTask5, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_REINFORCED)) {
        SceAtDataSet_exec(5, SCE_LEVEL_ANY, 0, (void*)emTask1, NULL, 1);
    }
    PlRegistMotion(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), 0, 0, 0, 0, 0, 0,
                   DataAdr(pG->room_data, 34), DataAdr(pG->room_data, 35), DataAdr(pG->room_data, 36),
                   DataAdr(pG->room_data, 37));
    if (!RSF_CK(pG->room_no, RSF_WALL_BROKEN)) {
        SceExec(SCE_TASK_ANY, (void*)breakWallTask, NULL, 0, SCE_PRIORITY_2, NULL);
    } else {
        SceAtSetEnable(2, false);
        cObj* wall = SmdGetObjPtr(0x2D);
        if (wall) {
            wall->be_flag &= ~BE_TRANS;
        }
    }
    SceSetItemEvent(10, 0x80, RSF_BOX_OPEN, 5, (void*)openBoxTask, (void*)setOpenedBox, NULL, false);
    EspDataLoad(DataAdr(pG->room_data, 33), 0xCE, ESP_DATALOAD_FLG_0);
    initGate();
    SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    if (!RSF_CK(pG->room_no, RSF_OBJ1_BROKEN)) {
        EstSet(SmdGetObjPtr(1), -1, NULL, NULL, 1, 1, 1, 2, NULL, NULL);
        pWork->hit = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &SmdGetObjPtr(1)->pos,
                              &SmdGetObjPtr(1)->ang, 0);
        YarareInitCube(pWork->hit, 0.0f, -250.0f, 0.0f, 450.0f, 450.0f, 450.0f, 0, 1);
    }
}

void R301Main()
{
    if (!RSF_CK(pG->room_no, RSF_OBJ1_BROKEN)) {
        if (pWork->hit->ckStatus() == 1) {
            pWork->hit->hp = 0;
            RSF_ON(pG->room_no, RSF_OBJ1_BROKEN);
            EffectEspDelete(1, 2, NULL, NULL);
            EffectEspgenDelete(1, 2, NULL);
            EffectEfmDelete(1, 2, NULL);
            EstSet(NULL, -1, &SmdGetObjPtr(1)->pos, &SmdGetObjPtr(1)->ang, 1, 2, 1, 0, NULL, NULL);
            SndCall(6, 8, &SmdGetObjPtr(1)->pos, 0, 0, NULL);
        }
    }
}

/* Music while an enemy sees the player */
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

static void endOpenGate()
{
    if (RMF_CK(RMF_CANCEL_GATE)) {
        EffectEspDelete(0, pWork->gate_eff, NULL, NULL);
        EffectEspgenDelete(0, pWork->gate_eff, NULL);
        EffectEfmDelete(0, pWork->gate_eff, NULL);
        if (pWork->gate_snd) {
            SndStop(pWork->gate_snd, 0);
        }
        pWork->gate.setEndPos();
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceAtSetEnable(16, false);
    SceAtSetEnable(17, false);
    GameSave.save(pSaveData, -1);
    SceExit();
}

/* The lever that opens the gate */
static void openGateTask()
{
    SceMesSet(1, 0, 1, 0x64, mesBottom());
    switch (SceMesGetSelection()) {
    case 1:
        break;
    case -1:
    case 0:
    case 2:
        SceExit();
        break;
    }
    RSF_ON(pG->room_no, RSF_GATE_OPEN);
    Flg_on(pG->door_flag, 91);
    SceAtSetEnable(15, false);
    pWork->gate_eff = 0;
    pWork->gate_snd = 0;
    SceSetEventCancel(true, (void*)endOpenGate, NULL, RMF_CANCEL_GATE, true);
    SceEventStart(false);
    CamCtrl.CutCall(6);
    pWork->gate_eff = EspPullCoreKind();
    EstSet(NULL, -1, NULL, NULL, 1, 4, 1, pWork->gate_eff, NULL, NULL);
    SndCall(6, 5, NULL, 0, 0, NULL);
    SceSleep(15);
    pWork->gate_snd = SndCall(6, 6, NULL, 0, 0, NULL);
    while (pWork->gate.move() == 1) {
        SceSleep(1);
    }
    SndCall(6, 7, NULL, 0, 0, NULL);
    pWork->gate_snd = 0;
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSleep(15);
    SceSetEventCancel(false, NULL, NULL, -1, true);
    endOpenGate();
}

static void initGate()
{
    cObj* obj = SmdGetObjPtr(0x3C);
    if (obj) {
        Vec pos = { 0.0f, 3270.0f, 0.0f };
        pWork->gate.initMove1_pos(obj, 90, pos, 20.0f, 0.0f);
        pWork->gate.setVibration(5, 5, 1.0f, 0.4f, 2.0f);
        if (!RSF_CK(pG->room_no, RSF_GATE_OPEN)) {
            SceAtDataSet_exec(15, SCE_LEVEL_ANY, 0, (void*)openGateTask, NULL, 1);
        } else {
            pWork->gate.setEndPos();
            SceAtSetEnable(16, false);
            SceAtSetEnable(17, false);
        }
    }
}

static void reinforceTask()
{
    SceSleep(90);
    SceExec(SCE_TASK_ANY, (void*)emTask2, NULL, 0, SCE_PRIORITY_2, NULL);
    SceSleep(300);
    SceExec(SCE_TASK_ANY, (void*)emTask3, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

static void emTask1()
{
    RSF_ON(pG->room_no, RSF_REINFORCED);
    cEmWrap em;
    Vec pos;
    Vec em_pos;
    em.setPtr(0x11, -1, false);
    SceSleep(1);
    for (;;) {
        if (em.isActive()) {
            pos = pPL->pos;
            em.getPos(em_pos);
            pos.y += 1700.0f;
            em_pos.y += 1700.0f;
            if (EatMgr.hitCheck(pos, em_pos, NULL, NULL, 0, 0) || !Front_check(pPL, em.getPtr(), PI / 6)) {
                SceSleep(1);
            } else {
                break;
            }
        } else {
            break;
        }
    }
    em.setFlag(1);
    SceExec(SCE_TASK_ANY, (void*)reinforceTask, NULL, 0, SCE_PRIORITY_2, NULL);
    for (;;) {
        if (!em.isActive()) {
            SceExit();
        }
        if (em.getPtr() == NULL || ((cEm10*)em.getPtr())->ckWeapon()) {
            SceSleep(1);
        } else {
            break;
        }
    }
    AreaGetCenterPos(pos, SceAtPtr(14)->area);
    em.setGoto(&pos, 1);
    while (em.ckGoto()) {
        SceSleep(1);
    }
    em.clearFindPL();
    pos.x = 10363.0f;
    pos.y = 0.0f;
    pos.z = -40259.0f;
    em.setGoto(&pPL->pos, 8);
    SceExit();
}

static void emTask0_2()
{
    cEmWrap em;
    cEmWrap em2;
    cEmWrap em3;
    Vec pos;

    em.setPtr(0x12, -1, false);
    em.setFindPL();
    SceSleep(180);
    while ((u32)SceCountEmAlive(0x10, 0x20) >= 8) {
        SceSleep(1);
    }
    em2.setPtr(0x22, -1, false);
    em2.setFindPL();
    em3.setPtr(0xF, -1, false);
    em3.setFindPL();
    AreaGetCenterPos(pos, SceAtPtr(6)->area);
    em2.setGoto(&pos, 11);
    AreaGetCenterPos(pos, SceAtPtr(8)->area);
    em3.setGoto(&pos, 11);
    RSF_ON(pG->room_no, RSF_PAIR_SENT);
    int arrived2 = 0;
    int arrived3 = 0;
    for (;;) {
        if (arrived2 == 0 && !em2.ckGoto()) {
            em2.setFindPL();
            arrived2 = 1;
        }
        if (arrived3 == 0 && !em3.ckGoto()) {
            em3.setFindPL();
            arrived3 = 1;
        }
        if (arrived2 == 1 && arrived3 == 1) {
            break;
        }
        SceSleep(1);
    }
    SceExit();
}

static void emTask0()
{
    cEmWrap em;
    Vec pos;
    Vec em_pos;

    em.setEm(0x16, -1, false, true, true);
    SceSleep(1);
    if (em.isActive() == true) {
        /* FAKE: `goto` for `break`: what follows stands behind the loop */
        for (;;) {
            if (!em.isActive()) {
                goto next;
            }
            if (em.ckFindPL() == 1) {
                pos = pPL->pos;
                em.getPos(em_pos);
                pos.y += 1700.0f;
                em_pos.y += 1700.0f;
                if (!EatMgr.hitCheck(pos, em_pos, NULL, NULL, 0, 0)) {
                    goto found;
                }
            }
            SceSleep(1);
        }
found:
        AreaGetCenterPos(pos, SceAtPtr(4)->area);
        em.setGoto(&pos, 1);
next:;
    }
    SceSleep(90);
    SceExec(SCE_TASK_ANY, (void*)emTask0_2, NULL, 0, SCE_PRIORITY_2, NULL);
    if (em.isActive() == true) {
        do {
            if (em.isActive()) {
                if (!em.ckGoto()) {
                    em.setGoto(&pPL->pos, 8);
                    break;
                }
            } else {
                break;
            }
            SceSleep(1);
        } while (1);
    }
    SceSleep(300);
    SceExec(SCE_TASK_ANY, (void*)emTask4, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

/* An enemy that fell down comes for the player; when he is dead the next ones may come. */
static void ckFallTask()
{
    cEmWrap em;

    em.setPtr(0x18, -1, false);
    while (em.isActive()) {
        if (em.getPosY() < -5000.0f) {
            em.setGoto(&pPL->pos, 11);
            break;
        }
        SceSleep(1);
    }
    for (;;) {
        if (!em.isActive()) {
            RSF_ON(pG->room_no, RSF_FALLEN_DEAD);
        }
        SceSleep(1);
    }
}

static void emTask2()
{
    cEmWrap em;
    cEmWrap em2;
    cEmWrap next;
    cEmWrap next2;
    cEmWrap em5;
    cEmWrap em6;
    cEmWrap next3;
    cEmWrap next4;
    Vec pos;

    EmFarDeleteNoWrap(7, 1);
    em.setPtr(0x17, -1, false);
    em2.setPtr(0x18, -1, false);
    em.setFlag(1);
    em2.setFlag(1);
    SceSleep(10);
    AreaGetCenterPos(pos, SceAtPtr(11)->area);
    em.setGoto(&pos, 1);
    AreaGetCenterPos(pos, SceAtPtr(7)->area);
    em2.setGoto(&pos, 11);
    SceExec(SCE_TASK_ANY, (void*)ckFallTask, NULL, 0, SCE_PRIORITY_2, NULL);
    u32 no[4] = { 0x1A, 0x1B, 0x1E, 0x1F };
    int set = 0;
    int set2 = 0;
    int set3 = 0;
    int set4 = 0;
    while ((em.isActive() || em2.isActive()) && SceAtHitCheck(13) != 1) {
        SceSleep(1);
    }
    RMF_ON(RMF_MORE_COME);
    for (;;) {
        if (set == 0 && !em.isActive() && (u32)SceCountEmAlive(0x10, 0x20) < EM_ALIVE_MAX) {
            next.setEm(no[0], -1, false, true, true);
            next.setFlag(1);
            next.setGoto(&pPL->pos, 11);
            set = 1;
            SceSleep(1);
        }
        if (set == 1 && set2 == 0 && !next.isActive() && (u32)SceCountEmAlive(0x10, 0x20) < EM_ALIVE_MAX) {
            next2.setEm(no[1], -1, false, true, true);
            next2.setFlag(1);
            next2.setGoto(&pPL->pos, 11);
            set2 = 1;
            SceSleep(1);
        }
        if (set3 == 0 && RSF_CK(pG->room_no, RSF_SECOND_DEAD) && (u32)SceCountEmAlive(0x10, 0x20) < EM_ALIVE_MAX) {
            next3.setEm(no[2], -1, false, true, true);
            next3.setFlag(1);
            next3.setGoto(&pPL->pos, 11);
            set3 = 1;
            SceSleep(1);
        }
        if (set2 == 1 && set4 == 0 && !next2.isActive() && (u32)SceCountEmAlive(0x10, 0x20) < EM_ALIVE_MAX) {
            next4.setEm(no[3], -1, false, true, true);
            next4.setFlag(1);
            next4.setGoto(&pPL->pos, 11);
            set4 = 1;
            SceSleep(1);
        }
        if (set == 1 && set2 == 1 && set3 == 1 && set4 == 1) {
            break;
        }
        SceSleep(1);
    }
    SceExit();
}

static void emTask3()
{
    while (!RMF_CK(RMF_MORE_COME)) {
        SceSleep(1);
    }
    cEmWrap em;
    cEmWrap em2;
    cEmWrap next;
    cEmWrap next2;
    cEmWrap next3;
    while ((u32)SceCountEmAlive(0x10, 0x20) >= EM_ALIVE_MAX) {
        SceSleep(1);
    }
    em.setPtr(0x11, -1, false);
    em2.setPtr(0x12, -1, false);
    u32 no[3] = { 0x13, 0x1C, 0x1D };
    int set = 0;
    int set2 = 0;
    SceSleep(1);
    for (;;) {
        if (set == 0 && !em.isActive() && (u32)SceCountEmAlive(0x10, 0x20) < EM_ALIVE_MAX) {
            next.setEm(no[0], -1, false, true, true);
            next.setGoto(&pPL->pos, 11);
            set = 1;
            SceSleep(1);
        }
        if (set2 == 0 && !em2.isActive() && RSF_CK(pG->room_no, RSF_FALLEN_DEAD) &&
            (u32)SceCountEmAlive(0x10, 0x20) < EM_ALIVE_MAX) {
            next2.setEm(no[1], -1, false, true, true);
            next2.setGoto(&pPL->pos, 11);
            SceSleep(300);
            for (;;) {
                if ((u32)SceCountEmAlive(0x10, 0x20) < EM_ALIVE_MAX) {
                    next3.setEm(no[2], -1, false, true, true);
                    next3.setGoto(&pPL->pos, 11);
                    set2 = 1;
                    break;
                }
                SceSleep(1);
            }
        }
        if (set2 == 1 && (!next2.isActive() || !next3.isActive())) {
            RSF_ON(pG->room_no, RSF_SECOND_DEAD);
        }
        SceSleep(1);
    }
}

static void emTask4()
{
    while (!RMF_CK(RMF_MORE_COME)) {
        SceSleep(1);
    }
    cEmWrap em;
    while (!RSF_CK(pG->room_no, RSF_PAIR_SENT)) {
        SceSleep(1);
    }
    em.setPtr(0xF, -1, false);
    u32 no[2] = { 0x10, 0x15 };
    int set = 0;
    SceSleep(1);
    cEmWrap next;
    cEmWrap next2;
    for (;;) {
        if (set == 0 && !em.isActive()) {
            Vec pos;

            SceSleep(300);
            AreaGetCenterPos(pos, SceAtPtr(12)->area);
            while (SceAtHitCheck(19) == 1) {
                SceSleep(1);
            }
            for (;;) {
                if ((u32)SceCountEmAlive(0x10, 0x20) < EM_ALIVE_MAX) {
                    next.setEm(no[0], -1, false, true, true);
                    next.setGoto(&pos, 11);
                    break;
                }
                SceSleep(1);
            }
            SceSleep(30);
            while (SceAtHitCheck(19) == 1) {
                SceSleep(1);
            }
            for (;;) {
                if ((u32)SceCountEmAlive(0x10, 0x20) < EM_ALIVE_MAX) {
                    next2.setEm(no[1], -1, false, true, true);
                    next2.setGoto(&pos, 11);
                    break;
                }
                SceSleep(1);
            }
            set = 1;
        }
        if (set == 1) {
            break;
        }
        SceSleep(1);
    }
    int arrived = 0;
    int arrived2 = 0;
    for (;;) {
        if (arrived == 0 && !next.ckGoto()) {
            next.setGoto(&pPL->pos, 11);
            arrived = 1;
        }
        if (arrived2 == 0 && !next2.ckGoto()) {
            next2.setGoto(&pPL->pos, 11);
            arrived2 = 1;
        }
        if (arrived != 1 || arrived2 != 1) {
            SceSleep(1);
        } else {
            break;
        }
    }
    SceExit();
}

/* Three men and two others wait; four of those who are there already come too. */
static void emTask5()
{
    RSF_ON(pG->room_no, RSF_WAITING_SET);
    EmFarDeleteNoWrap(4, 1);
    cEmWrap em;
    cEmWrap em2;
    cEmWrap em3;
    cEmWrap em4;
    cEmWrap em5;
    em.setEm(0xD, -1, false, true, true);
    em2.setEm(0xE, -1, false, true, true);
    em3.setEm(0x20, -1, false, true, true);
    em4.setEm(0xCF, -1, false, true, true);
    em5.setEm(0xD0, -1, false, true, true);
    while (!SceAtHitCheck(9)) {
        SceSleep(1);
    }
    em.setFindPL();
    em2.setFindPL();
    em3.setFindPL();
    em4.setFindPL();
    em5.setFindPL();
    int num = 0;
    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* p = EmMgr.fastAt(i);
        if (p->id == 0x20 && em.getPtr() != p && em2.getPtr() != p && em3.getPtr() != p && p->type != 6) {
            cEmWrap other;

            other.setPtr(p, true);
            if (other.isActive() == true) {
                other.setGoto(&pPL->pos, 11);
                num++;
            }
        }
        if (num == 4) {
            break;
        }
    }
    SceExit();
}

/* A wall that only a grenade or a rocket breaks */
static void breakWallTask()
{
    Vec pos = { 9293.0f, -6600.0f, 8202.0f };
    cEmBarrel* dram;

    if (getRoomEtcDram(0x12, &dram, 1)) {
        pos = dram->pos;
    }
    Vec ang = { 0.0f, 0.0f, 0.0f };
    cEmHit* hit = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &pos, &ang, 1);
    YarareInit(hit, 0.0f, 0.0f, 0.0f, 100.0f, 100.0f, 0, 0x41);
    SceSleep(1);
    for (;;) {
        if (hit->ckStatus() == 1) {
            u32 weapon = hit->ckDmgWeapon();
            switch (weapon) {
            case WEP_LAUNCHER:
            case WEP_BLAST:
            case WEP_HAND_GRE: {
                RSF_ON(pG->room_no, RSF_WALL_BROKEN);
                SceAtSetEnable(2, false);
                EmMgr.destroy(hit);
                cObj* wall = SmdGetObjPtr(0x2D);
                if (wall) {
                    wall->be_flag &= ~BE_TRANS;
                }
                SndCall(6, 2, &wall->pos, 0, 0, NULL);
                EstSet(NULL, -1, NULL, NULL, 1, 0, 0, 0, NULL, NULL);
                SceExit();
                break;
            }
            }
        }
        SceSleep(1);
    }
}

static void openBox(int kind, bool opened)
{
    switch (kind) {
    case 0:
        OpenBoxMain(OPEN_BOX_PARTS_Z_PLUS, opened, 0x5B, 0x2E, -1, -1);
        break;
    }
}

static void openBoxTask(int kind)
{
    openBox(kind, false);
}

static void setOpenedBox(int kind)
{
    openBox(kind, true);
    SceExit();
}
