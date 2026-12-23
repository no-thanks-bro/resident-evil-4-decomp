/* Room 50a: the giant, who breaks two gates and two walls */
#include "new.h"
#include "flag_rsf.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "em.h"
#include "em_set.h"
#include "em_wrap.h"
#include "est.h"
#include "flr_at.h"
#include "game.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "math.h"
#include "model.h"
#include "player.h"
#include "ps2snd.h"
#include "read.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"

/* What the game remembers of this room. */
enum R50A_SAVE_FLAG {
    RSF_GATE0_BROKEN = 0,
    RSF_GATE1_BROKEN = 1,
    RSF_WALL0_BROKEN = 2,
    RSF_WALL1_BROKEN = 3,
    RSF_GIANT_CAME = 6,
};

/* What holds until the player leaves. */
enum R50A_ROOM_FLAG {
    RMF_GATE0_HIT = 0,               /* the giant (em2b) sets these four */
    RMF_GATE1_HIT = 1,
    RMF_WALL0_HIT = 2,
    RMF_WALL1_HIT = 3,
};

/* The things that the giant can break: two gates and two walls */
struct R50A_WORK {
    cSat* sat[4];                    /* 0x00 */
    cSat* eat[4];                    /* 0x10 */
    cEmWrap em;                      /* 0x20 */
    u32 str;                         /* 0x2C */
};

static R50A_WORK* pWork;

static void initParts();
static void breakTask();
static void breakGate0();
static void breakGate1();
static void setBrokenGate0();
static void setBrokenGate1();
static void breakWall0();
static void breakWall1();
static void setBrokenWall0();
static void setBrokenWall1();
static void eventEnd();
static void eventTask();
static void bgmTask();
static void upCut();
static void waitTask();

void R50aInit()
{
    pWork = (R50A_WORK*)mem_calloc(sizeof(R50A_WORK), NULL, 0, true, 13, 16);
    initParts();
    WireSetMot((WireIdEnum)3, 0, 0, 0, 0, 0, 0, DataAdr(pG->room_data, 37), DataAdr(pG->pl_data, 146));
    EmReadSearch(0x2B, NULL, 0);
    SceExec(SCE_TASK_ANY, (void*)breakTask, NULL, 0, SCE_PRIORITY_2, NULL);
    Vec gate_pos0 = { 13389.0f, -56.0f, 38152.0f };
    Vec gate_pos1 = { 20505.0f, -56.0f, 36293.0f };
    Vec wall_pos0 = { 1579.0f, 0.0f, 35259.0f };
    Vec wall_pos1 = { 44737.0f, 0.0f, 37383.0f };
    Vec gate_ang0 = { 0.0f, -3.2183871f, 0.0f };
    Vec gate_ang1 = { 0.0f, -2.9024825f, 0.0f };
    Vec wall_ang0 = { 0.0f, 0.7773697f, 0.0f };
    Vec wall_ang1 = { 0.0f, PI / 2, 0.0f };
    pWork->sat[0] = SatMgr.create(DataAdr(pG->room_data, 34), 0, &gate_pos0, &gate_ang0, 0);
    pWork->sat[1] = SatMgr.create(DataAdr(pG->room_data, 34), 0, &gate_pos1, &gate_ang1, 0);
    pWork->sat[2] = SatMgr.create(DataAdr(pG->room_data, 36), 0, &wall_pos0, &wall_ang0, 0);
    pWork->sat[3] = SatMgr.create(DataAdr(pG->room_data, 36), 0, &wall_pos1, &wall_ang1, 0);
    pWork->eat[0] = EatMgr.create(DataAdr(pG->room_data, 35), 0, &gate_pos0, &gate_ang0, 0);
    pWork->eat[1] = EatMgr.create(DataAdr(pG->room_data, 35), 0, &gate_pos1, &gate_ang1, 0);
    pWork->eat[2] = EatMgr.create(DataAdr(pG->room_data, 36), 0, &wall_pos0, &wall_ang0, 0);
    pWork->eat[3] = EatMgr.create(DataAdr(pG->room_data, 36), 0, &wall_pos1, &wall_ang1, 0);
    if (RSF_CK(pG->room_no, RSF_GATE0_BROKEN)) {
        setBrokenGate0();
    } else {
        SceAtSetEnable(0x83, false);
        SceAtSetEnable(0x87, false);
    }
    if (RSF_CK(pG->room_no, RSF_GATE1_BROKEN)) {
        setBrokenGate1();
    } else {
        SceAtSetEnable(0x88, false);
        SceAtSetEnable(0x8A, false);
        SceAtSetEnable(0xAC, false);
    }
    if (RSF_CK(pG->room_no, RSF_WALL0_BROKEN)) {
        setBrokenWall0();
    }
    if (RSF_CK(pG->room_no, RSF_WALL1_BROKEN)) {
        setBrokenWall1();
    }
    if (!RSF_CK(pG->room_no, RSF_GIANT_CAME)) {
        pWork->str = SndStrReq(1, 0x4C, 0x80000001, 0, 0, 0.0f);
        SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)eventTask, NULL, 1);
    }
    SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 2, SCE_PRIORITY_2, NULL);
    SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)upCut, NULL, 1);
    SceAtDataSet_exec(11, SCE_LEVEL_ANY, 0, (void*)waitTask, NULL, 1);
    SceAtSetEnable(10, false);
}

void R50aMain()
{
    if (RSF_CK(pG->room_no, RSF_GIANT_CAME)) {
        if (SceCountEmAlive(0x2B, -1) == 0) {
            CamCtrl.AreaOnOff(1, 0, 0);
            SceAtSetEnable(4, true);
            SceAtSetEnable(5, true);
        } else {
            CamCtrl.AreaOnOff(1, 0, 1);
            SceAtSetEnable(4, false);
            SceAtSetEnable(5, false);
        }
    } else {
        CamCtrl.AreaOnOff(1, 0, 0);
    }
}

static void initParts()
{
    SceAtSetEnable(3, false);
    SmdSetTrans(35, 0);
    SmdSetTrans(36, 0);
    SceAtSetActColor(6, (SCEAT_ACT_COL)1);
}

static void breakTask()
{
    for (;;) {
        if (RMF_CK(RMF_GATE0_HIT) && !RSF_CK(pG->room_no, RSF_GATE0_BROKEN)) {
            RSF_ON(pG->room_no, RSF_GATE0_BROKEN);
            breakGate0();
        }
        if (RMF_CK(RMF_GATE1_HIT) && !RSF_CK(pG->room_no, RSF_GATE1_BROKEN)) {
            RSF_ON(pG->room_no, RSF_GATE1_BROKEN);
            breakGate1();
        }
        if (RMF_CK(RMF_WALL0_HIT) && !RSF_CK(pG->room_no, RSF_WALL0_BROKEN)) {
            RSF_ON(pG->room_no, RSF_WALL0_BROKEN);
            breakWall0();
        }
        if (RMF_CK(RMF_WALL1_HIT) && !RSF_CK(pG->room_no, RSF_WALL1_BROKEN)) {
            RSF_ON(pG->room_no, RSF_WALL1_BROKEN);
            breakWall1();
        }
        SceSleep(1);
    }
}

static void breakGate0()
{
    Vec pos = { 13370.0f, -70.0f, 38135.0f };
    Vec ang = { 0.0f, 3.054326f, 0.0f };

    SndCall(8, 0x1B, &pos, 0x2B, 0, NULL);
    EstSet(NULL, 0xFFFFFFFF, &pos, &ang, 1, 5, 0, 0, NULL, NULL);
    setBrokenGate0();
}

static void breakGate1()
{
    Vec pos = { 20500.0f, -60.0f, 36273.0f };
    Vec ang = { 0.0f, 3.3684855f, 0.0f };

    SndCall(8, 0x1B, &pos, 0x2B, 0, NULL);
    EstSet(NULL, 0xFFFFFFFF, &pos, &ang, 1, 5, 0, 0, NULL, NULL);
    setBrokenGate1();
}

static void setBrokenGate0()
{
    SatMgr.destroy(pWork->sat[0]);
    EatMgr.destroy(pWork->eat[0]);
    SmdSetTrans(4, 0);
    SmdSetTrans(5, 0);
    FlrAtSetOnOff(0, 0);
    FlrAtSetOnOff(2, 0);
    SceAtSetEnable(0x80, false);
    SceAtSetEnable(0x84, false);
    SceAtSetEnable(0x83, true);
    SceAtSetEnable(0x87, true);
}

static void setBrokenGate1()
{
    SatMgr.destroy(pWork->sat[1]);
    EatMgr.destroy(pWork->eat[1]);
    SmdSetTrans(6, 0);
    SmdSetTrans(7, 0);
    FlrAtSetOnOff(1, 0);
    FlrAtSetOnOff(3, 0);
    SceAtSetEnable(0x86, false);
    SceAtSetEnable(0x89, false);
    SceAtSetEnable(0xAB, false);
    SceAtSetEnable(0x88, true);
    SceAtSetEnable(0x8A, true);
    SceAtSetEnable(0xAC, true);
}

static void breakWall0()
{
    Vec pos = { 1329.0f, 0.0f, 35360.0f };
    Vec ang = { 0.0f, -2.3561945f, 0.0f };

    SndCall(8, 0x1B, &pos, 0x2B, 0, NULL);
    EstSet(NULL, 0xFFFFFFFF, &pos, &ang, 1, 3, 0, 0, NULL, NULL);
    setBrokenWall0();
}

static void breakWall1()
{
    Vec pos = { 44629.0f, 0.0f, 37658.0f };
    Vec ang = { 0.0f, -PI / 2, 0.0f };

    SndCall(8, 0x1B, &pos, 0x2B, 0, NULL);
    EstSet(NULL, 0xFFFFFFFF, &pos, &ang, 1, 3, 0, 0, NULL, NULL);
    setBrokenWall1();
}

static void setBrokenWall0()
{
    SatMgr.destroy(pWork->sat[2]);
    EatMgr.destroy(pWork->eat[2]);
    SmdSetTrans(14, 0);
    SmdSetTrans(15, 0);
    SmdSetTrans(16, 0);
}

static void setBrokenWall1()
{
    SatMgr.destroy(pWork->sat[3]);
    EatMgr.destroy(pWork->eat[3]);
    SmdSetTrans(18, 0);
    SmdSetTrans(17, 0);
    SmdSetTrans(19, 0);
}

static void eventEnd()
{
    EffectEspDelete(1, 0, pWork->em.getPtr(), NULL);
    EffectEspgenDelete(1, 0, pWork->em.getPtr());
    EffectEfmDelete(1, 0, pWork->em.getPtr());
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    pWork->em.setNoSuspend(false);
    pPL->setPos(219.0f, 0.0f, 25932.0f);
    pPL->setAng(0.0f, 3.1f, 0.0f);
    GamePointBossReset();
    pWork->em.destroy();

    cEmWrap em;
    em.setEm(18, -1, true, true, true);
    em.setPos(529.26f, -25.64f, 5624.71f);
    em.setAng(0.0f, -0.3f, 0.0f);
    SceExit();
}

static void eventTask()
{
    RSF_ON(pG->room_no, RSF_GIANT_CAME);
    pWork->em.setEm(19, -1, true, true, true);
    EM_LIST* list = &pG->em_list[18];
    list->pos_x = -165;
    list->pos_y = 8;
    list->pos_z = 3078;
    list->ang_y = 0x3FA4;
    list->flag |= 1;
    list->set_no = 1;
    SceEventStart(false);
    SndStrReq(pWork->str, 2, 0, 0);
    pWork->em.setNoSuspend(true);
    SceSetEventCancel(true, (void*)eventEnd, NULL, -1, true);
    CamCtrl.CutCall(2);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    eventEnd();
}

/* The music of the fight, as long as a giant is alive */
static void bgmTask()
{
    bool playing = false;

    for (;;) {
        bool alive = false;
        for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
            cEm* em = EmMgr.fastAt(i);
            if (em->id == 0x2B) {
                if (!em->checkStatus(EM_STATUS_5)) {
                    continue;
                }
                if (em->hp <= 0) {
                    continue;
                }
                if (em->isAlive() == true) {
                    alive = true;
                }
            }
        }
        if (alive == true) {
            if (!playing) {
                SndRoomStrStart(1, 0, true);
                playing = true;
            }
        } else if (playing == true) {
            SndRoomStrStop(3);
            playing = false;
        }
        SceSleep(1);
    }
}

static void upCut()
{
    SceUpCut(0, -1, 4, (UP_CUT_ATTR)0);
    SceExit();
}

static void waitTask()
{
    for (int i = 0; i < 86; i++) {
        SceSleep(1);
    }
    SceAtSetEnable(10, true);
    SceExit();
}
