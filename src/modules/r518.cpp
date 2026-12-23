/* Room 518: the first room of a mission: levers that move two walls, a rope */
#include "fade_white.h"
#include "flag_rsf.h"
#include "noname.h"
#include "EtcModel.h"
#include "atari_info.h"
#include "cam_ctrl.h"
#include "em.h"
#include "em10.h"
#include "em_barrel.h"
#include "em_door.h"
#include "em_window.h"
#include "em_wrap.h"
#include "est.h"
#include "event.h"
#include "eye_of_ada.h"
#include "fade.h"
#include "game.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "math.h"
#include "mes.h"
#include "model.h"
#include "motion.h"
#include "obj13.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2snd.h"
#include "rnd.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "se_at.h"
#include "sscrn.h"
#include "st5.h"

/* What the game remembers of this room. */
enum R518_SAVE_FLAG {
    RSF_START_DONE = 0,
    RSF_EM_SET_0 = 1,                /* by the functions atEnemy0 to atEnemy4 */
    RSF_EM_SET_1 = 2,
    RSF_EM_SET_2 = 3,
    RSF_BARREL_FALLEN = 4,
    RSF_EM_SET = 5,                  /* setEnemy */
    RSF_WALLS_SHUT = 6,
    RSF_EM_SET_3 = 7,
    RSF_EM_SET_4 = 8,
    RSF_LEVER0_DOWN = 11,
    RSF_LEVER1_DOWN = 12,
    RSF_LEVER2_DOWN = 13,
    RSF_SAVED = 14,
    RSF_DOOR_OPEN = 15,
};

/* What holds until the player leaves. */
enum R518_ROOM_FLAG {
    RMF_CANCEL_BARREL = 0,
    RMF_WALL0_SHUT = 1,
    RMF_WALL1_SHUT = 2,
    RMF_WALL1_CLOSED = 35,           /* closeWall1 and openWall1; nothing reads the two */
    RMF_WALL1_OPEN = 36,
};

#define EM_NUM 10
#define CRANE_EM_NUM 15
#define CRANE_EM_ADD 11

/* The levers, the walls they move, and the numbers of their effects. */
enum {
    OBJ_LEVER0 = 0x2E,
    OBJ_LEVER1 = 0x2F,
    OBJ_LEVER2 = 0x30,
    OBJ_WALL0 = 0x2A,
    OBJ_WALL1 = 0x2B,
    OBJ_DOOR = 0x36
};

#define LEVER_UP -0.59f
#define LEVER_DOWN -1.24f
#define WALL_UP 10961.0f

static float lever_accel = 0.008f;

struct R518_WORK {
    cEmWrap show_em[4];              /* 0x00: the ones that the camera shows */
    cEmWrap em[EM_NUM];              /* 0x30 */
    cEmWrap crane_em[CRANE_EM_NUM];  /* 0xA8: the ones that come behind the barrel */
    cObj* rope;                      /* 0x15C: where Ada hangs on */
    u8 field_0x160[0x4];             /* 0x160 */
    s16 crane_em_add;                /* 0x164: how many came later */
    u16 crane_em_set;                /* 0x166: a bit for each that was there */
    float fall_speed;                /* 0x168 */
    int wall0_se;                    /* 0x16C */
    int wall0_end_se;                /* 0x170 */
    int wall1_se;                    /* 0x174 */
    int wall1_end_se;                /* 0x178 */
    AdaMissionStart* mission_start;  /* 0x17C */
};

static R518_WORK* pWork;

static void setLadder(int no);
static void setPlace();
static void hideObj();
static void showObj();
static void ropeTask();
static void moveLever(cObj* lever, float from, float to);
static void lever1Task();
static void lever2Task();
static void atLever0();
static void atLever1();
static void atLever2();
static void openWall0(int now);
static void closeWall0();
static void openWall1(int now);
static void closeWall1();
static void openDoor();
static void setOpenedDoor();
static void startTask();
static void enemy0End();
static void atEnemy0();
static void atEnemy1();
static void atEnemy2();
static void barrelEnd();
static void atBarrel();
static void setEnemy();
static void wallEnd();
static void atWall();
static void enemy3End();
static void atEnemy3();
static void enemy4End();
static void atEnemy4();
static void craneTask();
static void addCraneEm(int list_no);
static void barrelFall();
static void mesTask();

void R518Init()
{
    pWork = (R518_WORK*)mem_calloc(sizeof(R518_WORK), NULL, 0, true, 13, 16);
    if (!RSF_CK(pG->room_no, RSF_START_DONE)) {
        pWork->mission_start = new AdaMissionStart;
        pWork->mission_start->read();
    }
    DBG_ON(DEBUG_FLAG_2A);
    setPlace();
    if (!RSF_CK(pG->room_no, RSF_START_DONE)) {
        SceExec(SCE_TASK_ANY, (void*)startTask, NULL, 0, SCE_PRIORITY_2, NULL);
    } else {
        SndBgmTblSet(0x518, 1);
        SndRoomBgmStart(0, 0);
    }
    if (!RSF_CK(pG->room_no, RSF_BARREL_FALLEN)) {
        EmSetSub((EM_WRAP_NO)0, (EM_LIST_NO)40, 0, pWork->em);
    }
    if (!RSF_CK(pG->room_no, RSF_EM_SET_0)) {
        SceAtDataSet_exec(5, SCE_LEVEL_ANY, 0, (void*)atEnemy0, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_EM_SET_1)) {
        SceAtDataSet_exec(6, SCE_LEVEL_ANY, 0, (void*)atEnemy1, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_EM_SET_2)) {
        SceAtDataSet_exec(7, SCE_LEVEL_ANY, 0, (void*)atEnemy2, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_BARREL_FALLEN)) {
        SceAtDataSet_exec(8, SCE_LEVEL_ANY, 0, (void*)atBarrel, NULL, 1);
        SeAtSetOnOff(3, 0);
    }
    if (!RSF_CK(pG->room_no, RSF_WALLS_SHUT)) {
        SceAtDataSet_exec(10, SCE_LEVEL_ANY, 0, (void*)atWall, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_EM_SET_3)) {
        SceAtDataSet_exec(11, SCE_LEVEL_ANY, 0, (void*)atEnemy3, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_EM_SET_4)) {
        SceAtDataSet_exec(12, SCE_LEVEL_ANY, 0, (void*)atEnemy4, NULL, 1);
    }
    cEmWindow* window;
    if (getRoomEtcWindow(0x1E, &window, 1)) {
        window->SetBreakModel();
        window->be_flag &= ~BE_TRANS;
    }
    SmdSetTrans(0x25, 0);
    SmdSetTrans(0x27, 0);
    hideObj();
    SmdSetTrans(0x1F, 0);
    SmdSetTrans(0x15, 0);
    SceAtSetEnable(18, false);
    SceAtSetEnable(38, true);
    SmdSetTrans(0x21, 0);
    SmdSetTrans(9, 0);
    SmdSetTrans(0x10, 0);
    SmdSetTrans(0x16, 0);
    SceAtSetEnable(40, true);
    SmdSetTrans(0x17, 0);
    SceAtSetEnable(41, true);
    SmdGetObjPtr(OBJ_LEVER0)->be_flag |= BE_MOVE;
    SmdGetObjPtr(OBJ_LEVER1)->be_flag |= BE_MOVE;
    SmdGetObjPtr(OBJ_LEVER2)->be_flag |= BE_MOVE;
    if (!RSF_CK(pG->room_no, RSF_LEVER0_DOWN)) {
        SceAtDataSet_exec(27, SCE_LEVEL_ANY, 0, (void*)atLever0, NULL, 1);
        EstSet(NULL, -1, NULL, NULL, 1, 7, 1, 3, NULL, NULL);
    } else if (!RSF_CK(pG->room_no, RSF_WALLS_SHUT)) {
        SmdGetObjPtr(OBJ_LEVER0)->parts->ang.z = LEVER_DOWN;
        EstSet(NULL, -1, NULL, NULL, 1, 8, 1, 3, NULL, NULL);
        openWall0(true);
    }
    if (!RSF_CK(pG->room_no, RSF_LEVER1_DOWN)) {
        SceAtDataSet_exec(28, SCE_LEVEL_ANY, 0, (void*)atLever1, NULL, 1);
    }
    EstSet(NULL, -1, NULL, NULL, 1, 10, 1, 4, NULL, NULL);
    if (!RSF_CK(pG->room_no, RSF_LEVER2_DOWN)) {
        SceAtDataSet_exec(29, SCE_LEVEL_ANY, 0, (void*)atLever2, NULL, 1);
    }
    EstSet(NULL, -1, NULL, NULL, 1, 12, 1, 5, NULL, NULL);
    SmdGetObjPtr(OBJ_LEVER1)->parts->ang.z = LEVER_DOWN;
    SmdGetObjPtr(OBJ_LEVER2)->parts->ang.z = LEVER_DOWN;
    EstSet(NULL, -1, NULL, NULL, 1, 10, 1, 4, NULL, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 12, 1, 5, NULL, NULL);
    openWall1(true);
    SceAtDataSet_exec(30, SCE_LEVEL_ANY, 0, (void*)ropeTask, NULL, 1);
    if (!RSF_CK(pG->room_no, RSF_DOOR_OPEN)) {
        EstSet(NULL, -1, NULL, NULL, 1, 19, 1, 6, NULL, NULL);
    } else {
        setOpenedDoor();
    }
    hideObj();
    if (pG->pl_type == 2) {
        Vec pos = { 0.0f, 0.0f, 0.0f };
        Vec ang = { 0.0f, 0.0f, 0.0f };

        pWork->rope = SetObjSmd(DataAdr(pG->room_data, 35), DataAdr(pG->room_data, 36), pos, ang, 0x10, true);
        pWork->rope->light_info.flag = 4;
        pWork->rope->motionSet(DataAdr(pG->room_data, 37), 10, 0, 1, 0);
        pWork->rope->motion.seq_speed = 0.0f;
        pWork->rope->be_flag |= BE_NO_CLIP;
    }
    SmdSetTrans(0x22, 0);
    for (u32 i = 0; i < 64; i++) {
        cEmBarrel* barrel;

        if (getRoomEtcDram(i, &barrel, 0)) {
            barrel->atari_info.flag &= ~0x200;
        }
    }
    if (RSF_CK(pG->room_no, RSF_LEVER0_DOWN)) {
        showObj();
        SceAtSetEnable(49, false);
    }
    SceAtDataSet_exec(0, SCE_LEVEL_ANY, 0, (void*)mesTask, NULL, 1);
    if (pG->room_no_old != 0x519 && RSF_CK(pG->room_no, RSF_SAVED) && SYS_CK(SYSTEM_FLAG_0C)) {
        setPosAng(pPL, 82984.0f, 10468.0f, 5357.0f, -2.28f);
        showObj();
        EstSet(NULL, -1, NULL, NULL, 1, 22, 1, 2, NULL, NULL);
        SeAtSetOnOff(3, 1);
        SceAtSetEnable(13, true);
        SceAtSetEnable(14, true);
        SceAtSetEnable(19, true);
        setEm(64, -1, true, true, true);
        setEm(65, -1, true, true, true);
        setEm(66, -1, true, true, true);
        setEm(97, -1, true, true, true);
    }
    setLadder(5);
    setLadder(29);
}

void R518Main()
{
}

/* Ada climbs in her own way. */
static void setLadder(int no)
{
    u32 mot[20];
    cObjLadder* ladder;
    u32 etc;

    if (getRoomEtcLadder(no, &ladder, 1) && pG->pl_type == 2 && EtcGetDasAddr(6, &etc)) {
        mot[0] = DataAdr(pG->room_data, 38);
        mot[1] = DataAdr(pG->room_data, 39);
        mot[2] = DataAdr(pG->room_data, 40);
        mot[3] = DataAdr(pG->room_data, 41);
        mot[4] = DataAdr(pG->room_data, 42);
        mot[5] = DataAdr(pG->room_data, 43);
        mot[6] = GetEtcAddr(etc, "et06000.fcv");
        mot[7] = GetEtcAddr(etc, "et06001.fcv");
        mot[8] = GetEtcAddr(etc, "et06002.fcv");
        mot[9] = DataAdr(pG->room_data, 44);
        mot[10] = GetEtcAddr(etc, "et06003.fcv");
        mot[11] = GetEtcAddr(etc, "et060000.seq");
        mot[12] = GetEtcAddr(etc, "et060010.seq");
        mot[13] = GetEtcAddr(etc, "et060020.seq");
        mot[14] = GetEtcAddr(etc, "et060030.seq");
        mot[15] = GetEtcAddr(etc, "et060031.seq");
        mot[16] = GetEtcAddr(etc, "pl01106.fcv");
        mot[17] = GetEtcAddr(etc, "pl01107.fcv");
        mot[18] = GetEtcAddr(etc, "pl01108.fcv");
        mot[19] = GetEtcAddr(etc, "pl01118.fcv");
        ladder->setMotion(mot);
    }
}

static void setPlace()
{
    cEmBarrel* barrel;
    cEmDoor* door;

    SceAtSetEnable(24, false);
    SceAtSetEnable(25, false);
    SceAtSetEnable(26, false);
    SceAtSetEnable(36, false);
    SceAtSetEnable(45, false);
    SceAtSetEnable(54, false);
    SceAtSetEnable(13, false);
    SceAtSetEnable(14, false);
    SceAtSetEnable(19, false);
    if (RSF_CK(pG->room_no, RSF_WALLS_SHUT)) {
        SceAtSetEnable(10, false);
        SceAtSetEnable(39, false);
    }
    if (getRoomEtcDram(0x23, &barrel, 1)) {
        barrel->hp = 0;
        barrel->be_flag &= ~BE_TRANS;
        barrel->atari_info.off();
        barrel->pos.x = 73000.0f;
        barrel->be_flag |= BE_NO_AIM;
    }
    SceAtSetEnable(15, false);
    SceAtSetEnable(16, false);
    Vec pos = { 72593.0f, 9390.0f, 7073.0f };
    getRoomEtcDoor(2, &door, 1);
    if (door) {
        door->setOpen(&pos, 0, 1, 0);
    }
}

static void hideObj()
{
    SmdSetTrans(0x16, 0);
    SmdSetTrans(0x17, 0);
    SmdSetTrans(0x18, 0);
    SmdSetTrans(0x12, 0);
    SmdSetTrans(0x32, 0);
    SmdSetTrans(0x33, 0);
}

static void showObj()
{
    SmdSetTrans(0x12, 1);
    SmdSetTrans(0x32, 1);
    SmdSetTrans(0x33, 1);
}

/* Ada swings on the rope to the other side and kicks who stands there. */
static void ropeTask()
{
    cPlayer* pl = pPL;

    pl->beginAction();
    pPL->atari_info.offSca();
    pPL->atari_info.offOba();
    pPL->atari_info.setPriority(cAtariInfo::PRIORITY_1);
    pPL->dmg_info.set(0, 0x80);
    pl->be_flag &= ~BE_FOOT_SHADOW;
    pl->setRightHand(1);
    pl->wep->setTrans(false, 0);
    PlSetHand(1, 0);
    pPL->setPos(58241.0f, 16680.2f, -11855.78f);
    pPL->setAng(0.0f, -0.18653207f, 0.0f);
    pPL->cModel::motionSet(DataAdr(pG->room_data, 34), 0, 0, 0x201, 0);
    pWork->rope->setNoSuspend(false);
    pWork->rope->motionSet(DataAdr(pG->room_data, 37), 10, 0, 1, 0);
    pWork->rope->motion.seq_speed = 1.0f;
    SndCall(6, 24, NULL, 0, 0, NULL);
    u32 frame = (u32)MotionGetMaxFrame(&pPL->motion);
    for (u32 i = 0; i < frame; i++) {
        if (i > 60 && i < frame - 30) {
            PlWepHitCheck2(NULL, &pPL->pos, &pPL->pos, WEP_HAND_GRE, 2, 1500.0f);
        }
        SceSleep(1);
        if (i == 80) {
            SndCall(6, 25, NULL, 0, 0, NULL);
        }
        if (i == 102) {
            SndCall(5, 20, NULL, 0, 0, NULL);
        }
    }
    PlSetHand(0, 0);
    pl->setRightHand(1);
    pl->wep->setTrans(true, 0);
    pl->endAction(5);
    pPL->dmg_info.clear();
    pPL->atari_info.onSca();
    pPL->atari_info.onOba();
    pPL->atari_info.setPriority(cAtariInfo::PRIORITY_0);
    pl->be_flag |= BE_FOOT_SHADOW;
    pWork->rope->setNoSuspend(true);
    SceExit();
}

/* Turns a lever, faster and faster. */
static void moveLever(cObj* lever, float from, float to)
{
    float speed = 0.0f;
    float accel;
    float* p;

    lever->be_flag |= BE_MOVE;
    SndCall(6, 15, &lever->pos, 0, 0, NULL);
    p = &lever->parts->ang.z;
    accel = lever_accel;
    for (;;) {
        int up;

        if (from < to) {
            *p += speed;
            up = 1;
        } else {
            *p -= speed;
            up = 0;
        }
        if (speed >= 0.0f) {
            if ((up && *p < to) || (!up && *p > to)) {
                speed += accel * 1.85f;
            } else {
                *p = to;
                break;
            }
        }
        SceSleep(1);
    }
}

static void lever1Task()
{
    moveLever(SmdGetObjPtr(OBJ_LEVER1), LEVER_DOWN, LEVER_UP);
    SceExit();
}

static void lever2Task()
{
    moveLever(SmdGetObjPtr(OBJ_LEVER2), LEVER_DOWN, LEVER_UP);
    SceExit();
}

static void atLever0()
{
    RSF_ON(pG->room_no, RSF_LEVER0_DOWN);
    SceEventStart(true);
    CamCtrl.CutCall(18);
    moveLever(SmdGetObjPtr(OBJ_LEVER0), LEVER_UP, LEVER_DOWN);
    EffectEspDelete(1, 3, NULL, NULL);
    EffectEspgenDelete(1, 3, NULL);
    EffectEfmDelete(1, 3, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 8, 1, 3, NULL, NULL);
    SndCall(6, 20, NULL, 0, 0, NULL);
    SceSleep(15);
    openWall0(false);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* The second wall needs both levers. */
static void atLever1()
{
    RSF_ON(pG->room_no, RSF_LEVER1_DOWN);
    SceEventStart(true);
    CamCtrl.CutCall(19);
    moveLever(SmdGetObjPtr(OBJ_LEVER1), LEVER_UP, LEVER_DOWN);
    EffectEspDelete(1, 4, NULL, NULL);
    EffectEspgenDelete(1, 4, NULL);
    EffectEfmDelete(1, 4, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 10, 1, 4, NULL, NULL);
    SndCall(6, 20, NULL, 0, 0, NULL);
    SceSleep(15);
    if (RSF_CK(pG->room_no, RSF_LEVER2_DOWN)) {
        openWall1(false);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static void atLever2()
{
    RSF_ON(pG->room_no, RSF_LEVER2_DOWN);
    SceEventStart(true);
    CamCtrl.CutCall(20);
    moveLever(SmdGetObjPtr(OBJ_LEVER2), LEVER_UP, LEVER_DOWN);
    EffectEspDelete(1, 5, NULL, NULL);
    EffectEspgenDelete(1, 5, NULL);
    EffectEfmDelete(1, 5, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 12, 1, 5, NULL, NULL);
    SndCall(6, 20, NULL, 0, 0, NULL);
    SceSleep(15);
    if (RSF_CK(pG->room_no, RSF_LEVER1_DOWN)) {
        openWall1(false);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static void openWall0(int now)
{
    cObj* wall;

    Flg_on(pG->door_flag, 150);
    showObj();
    wall = SmdGetObjPtr(OBJ_WALL0);
    wall->be_flag |= BE_MOVE;
    if (!now) {
        SceEventStart(true);
        CamCtrl.CutCall(21);
        EstSet(NULL, -1, NULL, NULL, 1, 24, 1, 0, NULL, NULL);
        SndCall(6, 16, &wall->pos, 0, 0, NULL);
        while (wall->pos.y < WALL_UP) {
            wall->pos.y += 100.0f - fRand0_1() * 100.0f;
            SceSleep(1);
        }
        SndCall(6, 17, &wall->pos, 0, 0, NULL);
        SceSleep(15);
        CamCtrl.Comeback(0);
        SceEventEnd(0);
    }
    wall->pos.y = WALL_UP;
    SceAtSetEnable(31, false);
    SceAtSetEnable(39, false);
}

static void closeWall0()
{
    cObj* wall;

    Flg_off(pG->door_flag, 150);
    pPL->setNoSuspend(true);
    CamCtrl.CutCall(23);
    EstSet(NULL, -1, NULL, NULL, 1, 25, 1, 7, NULL, NULL);
    wall = SmdGetObjPtr(OBJ_WALL0);
    wall->be_flag |= BE_MOVE;
    pWork->wall0_se = SndCall(6, 18, &wall->pos, 0, 0, NULL);
    while (wall->pos.y > 8124.0f) {
        wall->pos.y -= 100.0f - fRand0_1() * 100.0f;
        SceSleep(1);
    }
    pWork->wall0_end_se = SndCall(6, 19, &wall->pos, 0, 0, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 14, 1, 7, NULL, NULL);
    SceSleep(15);
    SceAtSetEnable(31, true);
    pPL->setNoSuspend(false);
    CamCtrl.Comeback(0);
    RMF_ON(RMF_WALL0_SHUT);
}

static void openWall1(int now)
{
    cObj* wall;

    RMF_ON(RMF_WALL1_OPEN);
    Flg_on(pG->door_flag, 152);
    wall = SmdGetObjPtr(OBJ_WALL1);
    wall->be_flag |= BE_MOVE;
    if (!now) {
        SceEventStart(true);
        CamCtrl.CutCall(22);
        EstSet(NULL, -1, NULL, NULL, 1, 27, 1, 0, NULL, NULL);
        SndCall(6, 16, &wall->pos, 0, 0, NULL);
        while (wall->pos.y < WALL_UP) {
            wall->pos.y += 100.0f - fRand0_1() * 100.0f;
            SceSleep(1);
        }
        SndCall(6, 17, &wall->pos, 0, 0, NULL);
        SceSleep(15);
        CamCtrl.Comeback(0);
        SceEventEnd(0);
    }
    wall->pos.y = WALL_UP;
    SceAtSetEnable(32, false);
    SceAtSetEnable(49, false);
}

static void closeWall1()
{
    cObj* wall;

    RMF_ON(RMF_WALL1_CLOSED);
    Flg_off(pG->door_flag, 152);
    CamCtrl.CutCall(31);
    EstSet(NULL, -1, NULL, NULL, 1, 26, 1, 7, NULL, NULL);
    SceExec(SCE_TASK_ANY, (void*)lever1Task, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExec(SCE_TASK_ANY, (void*)lever2Task, NULL, 0, SCE_PRIORITY_2, NULL);
    SceSleep(15);
    EffectEspDelete(1, 4, NULL, NULL);
    EffectEspgenDelete(1, 4, NULL);
    EffectEfmDelete(1, 4, NULL);
    EffectEspDelete(1, 5, NULL, NULL);
    EffectEspgenDelete(1, 5, NULL);
    EffectEfmDelete(1, 5, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 9, 1, 4, NULL, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 11, 1, 5, NULL, NULL);
    SndCall(6, 20, NULL, 0, 0, NULL);
    wall = SmdGetObjPtr(OBJ_WALL1);
    wall->be_flag |= BE_MOVE;
    pWork->wall1_se = SndCall(6, 16, &wall->pos, 0, 0, NULL);
    while (wall->pos.y > 8184.0f) {
        wall->pos.y -= 100.0f - fRand0_1() * 100.0f;
        SceSleep(1);
    }
    wall->pos.y = 8184.0f;
    pWork->wall1_end_se = SndCall(6, 17, &wall->pos, 0, 0, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 15, 1, 7, NULL, NULL);
    SceSleep(15);
    SceAtSetEnable(32, true);
    SceAtSetEnable(49, true);
    CamCtrl.Comeback(0);
    RMF_ON(RMF_WALL1_SHUT);
}

/* The way out of the room. */
static void openDoor()
{
    cObj* door;
    float end;

    Flg_on(pG->door_flag, 149);
    RSF_ON(pG->room_no, RSF_DOOR_OPEN);
    EffectEspDelete(1, 6, NULL, NULL);
    EffectEspgenDelete(1, 6, NULL);
    EffectEfmDelete(1, 6, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 20, 1, 6, NULL, NULL);
    SndCall(6, 20, NULL, 0, 0, NULL);
    SceAtSetEnable(44, false);
    SceAtSetEnable(17, false);
    SceEventStart(true);
    CamCtrl.CutCall(37);
    EstSet(NULL, -1, NULL, NULL, 1, 23, 1, 0, NULL, NULL);
    SceSleep(15);
    SndCall(6, 26, &SmdGetObjPtr(OBJ_DOOR)->pos, 0, 0, NULL);
    SndCall(6, 27, &SmdGetObjPtr(OBJ_DOOR)->pos, 0, 0, NULL);
    door = SmdGetObjPtr(OBJ_DOOR);
    end = door->parts->pos.x - 1140.0f;
    door->be_flag |= BE_MOVE;
    while (door->parts->pos.x > end) {
        door->parts->pos.x -= 38.0f - fRand0_1() * 38.0f;
        SceSleep(1);
    }
    door->parts->pos.x = end;
    SceSleep(15);
    CamCtrl.Comeback(0);
    showObj();
    SceEventEnd(0);
    RSF_ON(pG->room_no, RSF_SAVED);
    GameSave.save(pSaveData, -1);
}

static void setOpenedDoor()
{
    SceAtSetEnable(44, false);
    SceAtSetEnable(17, false);
    SmdGetObjPtr(OBJ_DOOR)->be_flag |= BE_MOVE;
    SmdGetObjPtr(OBJ_DOOR)->parts->pos.x -= 1140.0f;
    EstSet(NULL, -1, NULL, NULL, 1, 20, 1, 6, NULL, NULL);
}

static void startTask()
{
    SeAtSetOnOff(0, 0);
    SeAtSetOnOff(1, 0);
    SceSleep(1);
    RSF_ON(pG->room_no, RSF_START_DONE);
    SceEventStart(false);
    pWork->mission_start->init((CHAPTER_NO)24);
    while (pWork->mission_start->move()) {
        SceSleep(1);
    }
    FadeOut(1, 0);
    SceSleep(2);
    pWork->mission_start->quit();
    pWork->mission_start->dump();
    delete pWork->mission_start;
    FadeKill((FADE_NO)1);
    SceEventEnd(0);
    SceEventStart(false);
    EvtMgr.EvtReadExec("event/evd/r518s00.evd", 0, 0);
    SceEventEnd(0);
    SceAtExecute(188);
    FadeOut(1, 0);
    SceSleep(1);
    FadeOut(1, 0);
    SndBgmTblSet(0x518, 1);
    SndRoomBgmStart(0, 0);
    SubScreenOpen((SS_OPEN_FLAG)2, (SS_ATTR_FLAG)1);
    FadeOut(1, 0);
    SceSleep(1);
    while (!STA_CK(STATUS_FLAG_06)) {
        SceSleep(1);
    }
    SndRoomStrStart(1, 0, true);
    SeAtSetOnOff(0, 1);
    SeAtSetOnOff(1, 1);
    SceExit();
}

static void enemy0End()
{
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    STA_OFF(STATUS_FLAG_46);
    EmSetSub((EM_WRAP_NO)2, (EM_LIST_NO)88, 0, pWork->em);
    SceSleep(1);
    EmSetSub((EM_WRAP_NO)3, (EM_LIST_NO)84, 0, pWork->em);
    SceExit();
}

static void atEnemy0()
{
    RSF_ON(pG->room_no, RSF_EM_SET_0);
    EmSetSub((EM_WRAP_NO)1, (EM_LIST_NO)41, 0, pWork->em);
    cEm10* em = (cEm10*)pWork->em[1].getPtr();
    if (em) {
        Vec pos = { 40530.0f, 8667.0f, 31000.0f };

        em->setEvtMotion(DataAdr(pG->room_data, 48), DataAdr(pG->room_data, 49), 0, 0);
        em->setNoSuspend(true);
        em->setFindPL();
        em->setGoto(&pos, 11);
    }
    STA_ON(STATUS_FLAG_46);
    SceEventStart(true);
    SceSetEventCancel(true, (void*)enemy0End, NULL, -1, true);
    CamCtrl.CutCall(39);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    enemy0End();
}

/* The more enemies are left, the fewer new ones come. */
static void atEnemy1()
{
    RSF_ON(pG->room_no, RSF_EM_SET_1);
    EmFarDelete(3, (EM_WRAP_NO)EM_NUM, 1, pWork->em);
    switch (SceCountEmAlive(0x10, 0x20)) {
    case 0:
    case 1:
    case 2:
    case 3:
        EmSetSub((EM_WRAP_NO)4, (EM_LIST_NO)43, 0, pWork->em);
        SceSleep(1);
    case 4:
        EmSetSub((EM_WRAP_NO)5, (EM_LIST_NO)78, 0, pWork->em);
        SceSleep(1);
    case 5:
        EmSetSub((EM_WRAP_NO)6, (EM_LIST_NO)80, 0, pWork->em);
        SceSleep(1);
    case 6:
        EmSetSub((EM_WRAP_NO)7, (EM_LIST_NO)70, 0, pWork->em);
        SceSleep(1);
    case 7:
        EmSetSub((EM_WRAP_NO)8, (EM_LIST_NO)71, 0, pWork->em);
        SceSleep(1);
    case 8:
        EmSetSub((EM_WRAP_NO)9, (EM_LIST_NO)72, 0, pWork->em);
        break;
    }
    SceExit();
}

static void atEnemy2()
{
    RSF_ON(pG->room_no, RSF_EM_SET_2);
    EmFarDelete(5, (EM_WRAP_NO)EM_NUM, 1, pWork->em);
    switch (SceCountEmAlive(0x10, 0x20)) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        setEm(63, -1, true, true, true);
        SceSleep(1);
    case 6:
        setEm(81, -1, true, true, true);
        SceSleep(1);
    case 7:
        setEm(85, -1, true, true, true);
        SceSleep(1);
    case 8:
        setEm(96, -1, true, true, true);
        break;
    }
    SceExit();
}

static void barrelEnd()
{
    EffectEspDelete(1, 2, NULL, NULL);
    EffectEspgenDelete(1, 2, NULL);
    EffectEfmDelete(1, 2, NULL);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    pWork->show_em[0].destroy();
    EstSet(NULL, -1, NULL, NULL, 1, 22, 1, 2, NULL, NULL);
    SeAtSetOnOff(3, 1);
    SceAtSetEnable(13, true);
    SceAtSetEnable(14, true);
    SceAtSetEnable(19, true);
    pWork->crane_em[0].setEm(86, -1, true, true, true);
    SceSleep(1);
    pWork->crane_em[1].setEm(93, -1, true, true, true);
    SceSleep(1);
    pWork->crane_em[2].setEm(94, -1, true, true, true);
    SceSleep(1);
    pWork->crane_em[3].setEm(126, -1, true, true, true);
    pWork->crane_em_set = 0xF;
    SceExec(SCE_TASK_ANY, (void*)craneTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

/* An enemy lets a barrel fall into the way. */
static void atBarrel()
{
    RSF_ON(pG->room_no, RSF_BARREL_FALLEN);
    SceDestroyEm(0x10, 0x20);
    pWork->show_em[0].setEm(131, -1, true, true, true);
    pWork->show_em[0].setNoSuspend(true);
    cEm* em = pWork->show_em[0].getPtr();
    if (em) {
        em->motion.hokan_num = 0;
        em->motion.hokan_count = 0;
    }
    SceEventStart(false);
    EstSet(NULL, -1, NULL, NULL, 1, 21, 1, 2, NULL, NULL);
    SceSetEventCancel(true, (void*)barrelEnd, NULL, RMF_CANCEL_BARREL, true);
    SceExec(SCE_TASK_ANY, (void*)barrelFall, NULL, 0, SCE_PRIORITY_2, NULL);
    CamCtrl.CutCall(40);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    barrelEnd();
}

static void setEnemy()
{
    RSF_ON(pG->room_no, RSF_EM_SET);
    setEm(64, -1, true, true, true);
    SceSleep(1);
    setEm(65, -1, true, true, true);
    SceSleep(1);
    setEm(66, -1, true, true, true);
    SceSleep(1);
    setEm(97, -1, true, true, true);
}

/* Does what is left when the player does not want to see it. */
static void wallEnd()
{
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    if (!RMF_CK(RMF_WALL0_SHUT)) {
        SmdGetObjPtr(OBJ_WALL0)->pos.y = 8124.0f;
        SceAtSetEnable(31, true);
        if (pWork->wall0_se) {
            SndStop(pWork->wall0_se, 0);
        }
        if (pWork->wall0_end_se) {
            SndStop(pWork->wall0_end_se, 0);
        }
        RMF_ON(RMF_WALL0_SHUT);
    }
    if (!RSF_CK(pG->room_no, RSF_WALLS_SHUT)) {
        EffectEspDelete(1, 2, NULL, NULL);
        EffectEspgenDelete(1, 2, NULL);
        EffectEfmDelete(1, 2, NULL);
        setEm(45, -1, true, true, true);
        setEm(46, -1, true, true, true);
        setEm(47, -1, true, true, true);
        setEm(51, -1, true, true, true);
        setEm(54, -1, true, true, true);
        setEm(58, -1, true, true, true);
        RSF_ON(pG->room_no, RSF_WALLS_SHUT);
    }
    if (!RMF_CK(RMF_WALL1_SHUT)) {
        SmdGetObjPtr(OBJ_WALL1)->pos.y = 8184.0f;
        SceAtSetEnable(32, true);
        SceAtSetEnable(49, true);
        SmdGetObjPtr(OBJ_LEVER1)->parts->ang.z = LEVER_UP;
        SmdGetObjPtr(OBJ_LEVER2)->parts->ang.z = LEVER_UP;
        EffectEspDelete(1, 4, NULL, NULL);
        EffectEspgenDelete(1, 4, NULL);
        EffectEfmDelete(1, 4, NULL);
        EffectEspDelete(1, 5, NULL, NULL);
        EffectEspgenDelete(1, 5, NULL);
        EffectEfmDelete(1, 5, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 9, 1, 4, NULL, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 11, 1, 5, NULL, NULL);
        if (pWork->wall1_se) {
            SndStop(pWork->wall1_se, 0);
        }
        if (pWork->wall1_end_se) {
            SndStop(pWork->wall1_end_se, 0);
        }
        RMF_ON(RMF_WALL1_SHUT);
    }
    EffectEspDelete(1, 7, NULL, NULL);
    EffectEspgenDelete(1, 7, NULL);
    EffectEfmDelete(1, 7, NULL);
    pPL->setNoSuspend(false);
    Flg_off(pG->door_flag, 150);
    Flg_off(pG->door_flag, 152);
    SceExit();
}

static void atWall()
{
    SceEventStart(false);
    SceDestroyEm(0x10, 0x20);
    SceSetEventCancel(true, (void*)wallEnd, NULL, -1, true);
    closeWall0();
    EffectEspDelete(1, 2, NULL, NULL);
    EffectEspgenDelete(1, 2, NULL);
    EffectEfmDelete(1, 2, NULL);
    setEm(45, -1, true, true, true);
    setEm(46, -1, true, true, true);
    setEm(47, -1, true, true, true);
    setEm(51, -1, true, true, true);
    setEm(54, -1, true, true, true);
    setEm(58, -1, true, true, true);
    RSF_ON(pG->room_no, RSF_WALLS_SHUT);
    closeWall1();
    SceSetEventCancel(false, NULL, NULL, -1, true);
    SceEventEnd(0);
    SceExit();
}

static void enemy3End()
{
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    STA_OFF(STATUS_FLAG_46);
    pWork->show_em[3].setRno(1, 0, 0, 0);
    pWork->show_em[3].setNoSuspend(false);
    SceExit();
}

static void atEnemy3()
{
    while (!SceCheckEventStart()) {
        SceSleep(1);
    }
    RSF_ON(pG->room_no, RSF_EM_SET_3);
    pWork->show_em[3].setEm(133, -1, true, true, true);
    pWork->show_em[3].setNoSuspend(true);
    pWork->show_em[3].setFindPL();
    STA_ON(STATUS_FLAG_46);
    SceEventStart(true);
    SceSetEventCancel(true, (void*)enemy3End, NULL, -1, true);
    CamCtrl.CutCall(41);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    enemy3End();
}

static void enemy4End()
{
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    STA_OFF(STATUS_FLAG_46);
    pWork->show_em[2].setNoSuspend(false);
    SceExit();
}

static void atEnemy4()
{
    RSF_ON(pG->room_no, RSF_EM_SET_4);
    pWork->show_em[2].setEm(132, -1, true, true, true);
    pWork->show_em[2].setNoSuspend(true);
    pWork->show_em[2].setFindPL();
    cEm10* em = (cEm10*)pWork->show_em[2].getPtr();
    if (em) {
        em->setEvtMotion(DataAdr(pG->room_data, 48), DataAdr(pG->room_data, 49), 0, 0);
    }
    STA_ON(STATUS_FLAG_46);
    SceEventStart(true);
    SceSetEventCancel(true, (void*)enemy4End, NULL, -1, true);
    CamCtrl.CutCall(42);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    enemy4End();
}

/* Eleven more come one after the other, three at a time; when all are dead the door opens. */
static void craneTask()
{
    int list_no[CRANE_EM_ADD] = { 59, 67, 74, 87, 92, 124, 125, 127, 128, 129, 130 };
    int num;
    int i;

    do {
        num = 0;
        for (i = 0; i < CRANE_EM_NUM; i++) {
            if ((pWork->crane_em_set >> i) & 1) {
                if (pWork->crane_em[i].isActive()) {
                    num++;
                }
            }
        }
        if (num < 3) {
            addCraneEm(list_no[pWork->crane_em_add]);
        }
        SceSleep(1);
    } while (pWork->crane_em_add < CRANE_EM_ADD);
    do {
        num = 0;
        for (i = 0; i < CRANE_EM_NUM; i++) {
            if (pWork->crane_em[i].isActive()) {
                num++;
            }
        }
        SceSleep(1);
    } while (num != 0);
    setEnemy();
    openDoor();
    SceExit();
}

static void addCraneEm(int list_no)
{
    pWork->crane_em[pWork->crane_em_add + 4].setEm(list_no, -1, true, true, true);
    pWork->crane_em_set |= 1 << (pWork->crane_em_add + 4);
    pWork->crane_em_add++;
}

static void barrelFall()
{
    cEmBarrel* barrel;

    if (!getRoomEtcDram(0x23, &barrel, 1)) {
        SceExit();
    }
    barrel->be_flag |= BE_TRANS;
    pWork->fall_speed = 0.0f;
    while (barrel->pos.y > 10470.0f) {
        barrel->pos.y -= pWork->fall_speed;
        pWork->fall_speed += 5.0f;
        if (barrel->ang.z < RAD(120.0f)) {
            barrel->ang.z += RAD(4.0f);
        }
        RotMatrix(barrel->mat, barrel->ang);
        TransMatrix(barrel->mat, barrel->pos);
        ScaleMatrix(barrel->mat, barrel->sca);
        barrel->partsMatCalc();
        barrel->partsWorldCalc();
        if (RMF_CK(RMF_CANCEL_BARREL)) {
            break;
        }
        SceSleep(1);
    }
    if (!RMF_CK(RMF_CANCEL_BARREL)) {
        SndCall(6, 0, &barrel->pos, 0, 0, NULL);
    }
    barrel->be_flag &= ~BE_TRANS;
    SceExit();
}

static void mesTask()
{
    SceMesSet(2, 0, 1, 100, mesBottom());
    SceExit();
}
