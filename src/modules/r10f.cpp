/* Room 10f: the gondola lift */
#include "noname.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em.h"
#include "em10.h"
#include "em_ctrl.h"
#include "em_set.h"
#include "em_window.h"
#include "em_wrap.h"
#include "est.h"
#include "game.h"
#include "global.h"
#include "item.h"
#include "light.h"
#include "main.h"
#include "main_mem.h"
#include "math.h"
#include "mes.h"
#include "model.h"
#include "motion.h"
#include "obj.h"
#include "obj00.h"
#include "obj_gondola.h"
#include "pl_npc.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "se_at.h"
#include "sscrn.h"
#include "st1.h"
#include "vu0vec.h"

#define GONDOLA_NUM 10
#define GONDOLA_EM_NUM 11
#define GONDOLA_FRAME 450       /* from one cabin to the next */
#define GONDOLA_FRAME_ALL (GONDOLA_NUM * GONDOLA_FRAME)

/* What the game remembers of this room. */
enum R10F_SAVE_FLAG {
    RSF_RIDE_DONE = 0,
    RSF_BOX_OPEN_0 = 1,
    RSF_BOX_OPEN_1 = 2,
    RSF_BOX_OPEN_2 = 3,
    RSF_SHELF_OPEN = 4,
    RSF_RIDE_SAVED = 5,              /* the game was saved behind the first ride */
    RSF_EM_SET = 6
};

struct R10F_WORK {
    cObjGondola* gondola[GONDOLA_NUM]; /* 0x00 */
    int ride_no;                     /* 0x28: the cabin of the player */
    u8 field_0x2c[0xC];              /* 0x2C */
    cEmWrap ride_em[GONDOLA_EM_NUM]; /* 0x38 */
    cEmWrap em[3];                   /* 0xBC */
    cEmWrap far_em[2];               /* 0xE0: move only when they can be seen */
};

static R10F_WORK* pWork;

struct GONDOLA_EM {
    s16 no;                          /* in ride_em, -1 = none */
    s16 list;                        /* line in the list of the stage */
};

static void farEmTask();
static void setEmTask();
static void rideTask(int side);
static void getOffTask(int side);
static void getOff(int side);
static void gondolaEmTask(int ride_no);
static cObj* setKey();
static void useKey();
static void keyCamTask();
static void keyTask();
static void lockTask(u32 room);
static void openBox(int smd);
static void setOpenedBox(int smd);
static void openShelf(int smd);
static void setOpenedShelf(int smd);

void R10fInit()
{
    pWork = (R10F_WORK*)mem_calloc(sizeof(R10F_WORK), NULL, 0, true, 13, 16);
    if (!Flg_ck(pG->door_flag, 8)) {
        SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)lockTask, NULL, 1);
        SceExec(SCE_TASK_ANY, (void*)keyTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    if (!Flg_ck(pG->door_flag, 15)) {
        SceAtDataSet_exec(0, SCE_LEVEL_ANY, 0, (void*)lockTask, (void*)0x11D, 1);
    }
    if (!Flg_ck(pG->door_flag, 12)) {
        SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)lockTask, (void*)0x11E, 1);
    }
    Vec pos;
    Vec ang;
    pos.x = 0.0f;
    pos.y = -1000.0f;
    pos.z = 0.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    MOTION_INFO* motion = (MOTION_INFO*)mem_calloc(0x960, NULL, 0, true, 13, 16);
    for (u32 i = 0; i < GONDOLA_NUM; i++) {
        pWork->gondola[i] = SetGondola(DataAdr(pG->room_data, 35), DataAdr(pG->room_data, 36), &pos, &ang);
        pWork->gondola[i]->ot_kind = 8;
        if (pWork->gondola[i]) {
            pWork->gondola[i]->setMoveMotion(DataAdr(pG->room_data, 38), i * GONDOLA_FRAME);
            if (motion) {
                pWork->gondola[i]->setSubMotion(motion, DataAdr(pG->room_data, 48), DataAdr(pG->room_data, 49));
                motion++;
            }
        }
    }
    SeAtSetOnOff(4, 0);
    SceAtDataSet_exec(7, SCE_LEVEL_ANY, 0, (void*)rideTask, (void*)0, 1);
    SceAtDataSet_exec(8, SCE_LEVEL_ANY, 0, (void*)rideTask, (void*)1, 1);
    if (!RSF_CK(pG->room_no, RSF_RIDE_DONE)) {
        cEm10* em;

        SceAtDataSet_exec(9, SCE_LEVEL_ANY, 0, (void*)getOffTask, (void*)1, 1);
        em = (cEm10*)EmSetFromList2(0x32, 1);
        if (em) {
            em->route_ck = 0;
            em->setGondolaMotion(DataAdr(pG->room_data, 45), DataAdr(pG->room_data, 46), DataAdr(pG->room_data, 47),
                                 DataAdr(pG->room_data, 50));
        }
        em = (cEm10*)EmSetFromList2(0x35, 1);
        if (em) {
            em->route_ck = 0;
            em->setGondolaMotion(DataAdr(pG->room_data, 45), DataAdr(pG->room_data, 46), DataAdr(pG->room_data, 47),
                                 DataAdr(pG->room_data, 50));
        }
    }
    cEmWindow* window;
    if (getRoomEtcWindow(12, &window, 1)) {
        window->SetBreakModel();
    }
    SceSetItemEvent(10, 0x81, RSF_BOX_OPEN_0, 13, (void*)openBox, (void*)setOpenedBox, (void*)0x35, false);
    SceSetItemEvent(11, 0x8E, RSF_BOX_OPEN_1, 15, (void*)openBox, (void*)setOpenedBox, (void*)0x36, false);
    SceSetItemEvent(12, 0x8D, RSF_BOX_OPEN_2, 14, (void*)openBox, (void*)setOpenedBox, (void*)0x38, false);
    SceSetItemEvent(14, 0x87, RSF_SHELF_OPEN, 16, (void*)openShelf, (void*)setOpenedShelf, (void*)0x5E, false);
    if (!RSF_CK(pG->room_no, RSF_EM_SET)) {
        SceAtDataSet_exec(0x16, SCE_LEVEL_ANY, 0, (void*)setEmTask, NULL, 1);
    }
    SceExec(SCE_TASK_ANY, (void*)farEmTask, NULL, 0, SCE_PRIORITY_2, NULL);
}

void R10fMain()
{
}

static void farEmTask()
{
    SceSleep(2);
    pWork->far_em[0].setPtr(0x3D, -1, false);
    pWork->far_em[1].setPtr(0x49, -1, false);
    for (;;) {
        if (pWork->far_em[0].isAlive()) {
            if (Flg_ck(pG->loop_flag, 0)) {
                pWork->far_em[0].setMove(true);
                pWork->far_em[0].setTrans(true);
            } else {
                pWork->far_em[0].setMove(false);
                pWork->far_em[0].setTrans(false);
            }
        }
        if (pWork->far_em[1].isAlive()) {
            if (Flg_ck(pG->loop_flag, 1)) {
                pWork->far_em[1].setMove(true);
                pWork->far_em[1].setTrans(true);
            } else {
                pWork->far_em[1].setMove(false);
                pWork->far_em[1].setTrans(false);
            }
        }
        SceSleep(1);
    }
}

static void setEmTask()
{
    RSF_ON(pG->room_no, RSF_EM_SET);
    pWork->em[0].setEm(0x2E, -1, false, true, true);
    pWork->em[1].setEm(0x2F, -1, false, true, true);
    pWork->em[2].setEm(0x30, -1, false, true, true);
    SceExit();
}

/* The motions of the player, of Ashley and of the door of the cabin, for each end of the rope */
enum GONDOLA_MOT { GONDOLA_MOT_PL, GONDOLA_MOT_SUB, GONDOLA_MOT_DOOR, GONDOLA_MOT_NUM };

/* The steps of Ashley in her armour */
inline void armourSe(int time)
{
    if (pSUB) {
        if (time == 25) {
            SndCall(8, 0x43, &pSUB->pos, pSUB->id, 0, NULL);
        }
        if (time == 39) {
            SndCall(8, 0x43, &pSUB->pos, pSUB->id, 0, NULL);
        }
        if (time == 54) {
            SndCall(8, 0x43, &pSUB->pos, pSUB->id, 0, NULL);
        }
    }
}

/* The player steps into a cabin; side: 0 = above, 1 = below. */
static void rideTask(int side)
{
    u32 mot[2][GONDOLA_MOT_NUM] = {
        { DataAdr(pG->room_data, 39), DataAdr(pG->room_data, 40), DataAdr(pG->room_data, 41) },
        { DataAdr(pG->room_data, 39), DataAdr(pG->room_data, 40), DataAdr(pG->room_data, 44) },
    };
    Vec pl_pos[2] = { { 22905.391f, 10254.28f, -36713.238f }, { 22905.391f, -18215.59f, -151632.31f } };
    Vec sub_pos[2] = { { 22633.779f, 10254.28f, -36313.699f }, { 22633.779f, -18215.59f, -151232.8f } };
    Vec pos;
    Vec ang;

    if (pSUB && !CheckAshleyActive()) {
        cMes.MesSet(0x76, 100, mesBottom(), 1, 0, 0, 4);
        SceExit();
    }
    SceEventStart(false);
    SndStrReq(1, 0xE1, 0x80000003, 0, 0, 0.0f);
    pPL->setNoSuspend(1);
    setPosAng(pPL, pl_pos[side], PI / 2.0f);
    pPL->cModel::motionSet(DataAdr(pG->room_data, 39), 0, 0, 0x201, 0);
    if (pSUB) {
        SubCharCtrl(SCC_MODE_EVENT, 0);
        pSUB->setNoSuspend(1);
        setPosAng(pSUB, sub_pos[side], PI / 2.0f);
        pSUB->cModel::motionSet(DataAdr(pG->room_data, 40), 0, 0, 1, 0);
    }
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    cObj* door = SetObj00(DataAdr(pG->room_data, 35), DataAdr(pG->room_data, 36), &pos, &ang);
    door->setNoSuspend(1);
    MotSetObj00(door, mot[side][GONDOLA_MOT_DOOR], 1, 0);
    int time = 0;
    while (!(MotionGetState(pPL) & 4)) {
        if (pG->sub_costume == 2) {
            armourSe(time);
            time++;
        }
        SceSleep(1);
    }
    if (RSF_CK(pG->room_no, RSF_RIDE_DONE)) {
        for (u32 i = 0; i < GONDOLA_NUM; i++) {
            if (pWork->gondola[i]) {
                u32 frame;

                if (side == 0) {
                    frame = (i * GONDOLA_FRAME + 150) % GONDOLA_FRAME_ALL;
                } else {
                    frame = (i * GONDOLA_FRAME + 400) % GONDOLA_FRAME_ALL;
                }
                if (i == 0) {
                    pWork->gondola[i]->setMoveMotion(DataAdr(pG->room_data, 37), frame);
                } else {
                    pWork->gondola[i]->setMoveMotion(DataAdr(pG->room_data, 38), frame);
                }
                pWork->gondola[i]->setNoSuspend(1);
            }
        }
        s8 cut = 5;
        if (side == 0) {
            cut = 6;
            pWork->ride_no = 1;
            ang.x = 0.0f;
            ang.y = PI / 2.0f;
            ang.z = 0.0f;
            SeAtSetOnOff(4, 1);
        } else {
            pWork->ride_no = 4;
            ang.x = 0.0f;
            ang.y = -PI / 2.0f;
            ang.z = 0.0f;
        }
        pWork->gondola[pWork->ride_no]->setRidePL();
        pPL->setAng(ang);
        if (pSUB) {
            pSUB->setAng(ang);
        }
        CamCtrl.CutCall(cut);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        FadeOut(0, 10);
        while (FadeCheck(0)) {
            SceSleep(1);
        }
        for (u32 i = 0; i < GONDOLA_NUM; i++) {
            if (pWork->gondola[i]) {
                pWork->gondola[i]->setNoSuspend(0);
            }
        }
        CamCtrl.Comeback(0);
    } else {
        for (u32 i = 0; i < GONDOLA_NUM; i++) {
            if (pWork->gondola[i]) {
                pWork->gondola[i]->setMoveMotion(DataAdr(pG->room_data, 38), i * GONDOLA_FRAME);
            }
        }
        pWork->ride_no = 0;
        pWork->gondola[0]->setRidePL();
        SceExec(SCE_TASK_ANY, (void*)gondolaEmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    door->setNoSuspend(0);
    ObjMgr.destroy(door);
    pPL->setNoSuspend(0);
    if (pSUB) {
        pSUB->setNoSuspend(0);
    }
    SceEventEnd(0);
    if (RSF_CK(pG->room_no, RSF_RIDE_DONE)) {
        getOff(side == 0);
    }
    SubCharCtrl(SCC_MODE_FOLLOW, 0);
    SceExit();
}

static void getOffTask(int side)
{
    getOff(side);
    SceExit();
}

/* The player steps out of the cabin. */
static void getOff(int side)
{
    u32 mot[2][GONDOLA_MOT_NUM] = {
        { DataAdr(pG->room_data, 42), DataAdr(pG->room_data, 43), DataAdr(pG->room_data, 41) },
        { DataAdr(pG->room_data, 42), DataAdr(pG->room_data, 43), DataAdr(pG->room_data, 44) },
    };
    Vec pl_pos[2] = { { 24039.85f, 10254.28f, -35429.5f }, { 24182.15f, -18215.59f, -150270.25f } };
    Vec sub_pos[2] = { { 24323.65f, 10254.28f, -34651.578f }, { 24465.949f, -18215.59f, -149492.94f } };
    Vec pos;
    Vec ang;

    SceAtSetEnable(9, false);
    SceEventStart(false);
    SndStrReq(1, 0xE2, 0x80000003, 0, 0, 0.0f);
    pPL->setNoSuspend(1);
    setPosAng(pPL, pl_pos[side], -PI / 2.0f);
    pPL->cModel::motionSet(DataAdr(pG->room_data, 42), 0, 0, 0x201, 0);
    if (pSUB) {
        SubCharCtrl(SCC_MODE_EVENT, 0);
        pSUB->setNoSuspend(1);
        setPosAng(pSUB, sub_pos[side], -PI / 2.0f);
        pSUB->cModel::motionSet(DataAdr(pG->room_data, 43), 0, 0, 1, 0);
    }
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    cObj* door = SetObj00(DataAdr(pG->room_data, 35), DataAdr(pG->room_data, 36), &pos, &ang);
    door->setNoSuspend(1);
    MotSetObj00(door, mot[side][GONDOLA_MOT_DOOR], 1, 0);
    if (RSF_CK(pG->room_no, RSF_RIDE_DONE)) {
        FadeIn(0, 10);
    }
    SeAtSetOnOff(4, 0);
    int time = 0;
    while (!(MotionGetState(pPL) & 4)) {
        if (pG->sub_costume == 2) {
            armourSe(time);
            time++;
        }
        SceSleep(1);
    }
    door->setNoSuspend(0);
    ObjMgr.destroy(door);
    pPL->setNoSuspend(0);
    if (pSUB) {
        pSUB->setNoSuspend(0);
    }
    if (side == 0) {
        pPL->setAng(0.0f, -0.35f, 0.0f);
    }
    SceEventEnd(0);
    SubCharCtrl(SCC_MODE_FOLLOW, 0);
    pWork->gondola[pWork->ride_no]->setGetOffPL();
    if (!RSF_CK(pG->room_no, RSF_RIDE_DONE)) {
        RSF_ON(pG->room_no, RSF_RIDE_DONE);
    }
    if (!RSF_CK(pG->room_no, RSF_RIDE_SAVED)) {
        RSF_ON(pG->room_no, RSF_RIDE_SAVED);
        GameSave.save(pSaveData, -1);
        for (int i = 0; i < GONDOLA_EM_NUM; i++) {
            pWork->ride_em[i].destroy();
        }
    }
}

/* Puts enemies into the cabins that come towards the player. */
static void gondolaEmTask(int ride_no)
{
    cEmWrap wrap;
    GONDOLA_EM tbl[6][3] = {
        { { 0, 0x36 }, { -1, -1 }, { -1, -1 } },
        { { 1, 0x37 }, { 2, 0x38 }, { 3, 0x39 } },
        { { 4, 0x3A }, { 5, 0x3B }, { -1, -1 } },
        { { 6, 0x4B }, { -1, -1 }, { -1, -1 } },
        { { 7, 0x4C }, { 8, 0x4D }, { 9, 0x4E } },
        { { 10, 0x4F }, { -1, -1 }, { -1, -1 } },
    };
    int no = ride_no;

    if (no < 3) {
        no += 7;
    } else {
        no -= 3;
    }
    for (u32 i = 0; i < 6; i++) {
        while (pWork->gondola[no]->motion.seq_frame <= 2000.0f) {
            SceSleep(1);
        }
        for (u32 j = 0; j < 3; j++) {
            if (tbl[i][j].no == -1) {
                break;
            }
            if (pWork->ride_em[tbl[i][j].no].setEm(tbl[i][j].list, -1, false, true, false) == true) {
                cEm* em = pWork->ride_em[tbl[i][j].no].getPtr();

                em->route_ck = 0;
                pWork->gondola[no]->setRideEm(em);
            }
        }
        no--;
        no = ROUND_LIMIT(no, 0, GONDOLA_NUM - 1);
    }
    SceExit();
}

/* The key in the hand of the player */
static cObj* setKey()
{
    Vec pos = { -139.3f, -43.01f, 32.75f };
    Vec ang = { -0.34927526f, -2.473737f, 1.6477758f };
    cObj* obj = SetObjSmd(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), vecZero, vecZero, 0x10, true);

    obj->be_flag |= BE_MOVE;
    obj->setParent(pPL, 10, pos, ang);
    return obj;
}

/* The player opens the door with the key. */
static void useKey()
{
    SceEventStart(false);
    cObj* key = setKey();
    cPlayer* pl = pPL;
    pl->setNoSuspend(1);
    pl->wep->setTrans(false, 0);
    pl->setRightHand(DataAdr(pG->room_data, 34));
    pl->cModel::motionSet(DataAdr(pG->room_data, 33), 5, 0, 1, 0);
    u32 kind = EspPullCoreKind();
    EstSet(key, -1, NULL, NULL, 1, 0, 1, kind, NULL, NULL);
    Vec door_pos = { 13293.0f, 4000.0f, 14581.0f };
    Vec ofs = { 45.54f, 0.0f, -984.69f };
    float ang_y = PI / 2.0f;
    Vec door_ang = { 0.0f, ang_y, 0.0f };
    Mtx m;
    Vec pos;
    Vec ang;
    low_RotMatrix(m, door_ang);
    TransMatrix(m, door_pos);
    PSMTXMultVec(m, &ofs, &pos);
    pl->setPos(pos);
    ang.x = 0.0f;
    ang.y = ang_y;
    ang.z = 0.0f;
    pl->setAng(ang);
    SndStrReq(1, 0xE3, 0x80000003, 0, 0, 0.0f);
    SCE_TASK* task = SceExec(SCE_TASK_ANY, (void*)keyCamTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceSleep(30);
    while (MotionGetState(pl) != 4) {
        SceSleep(1);
    }
    SndCall(6, 8, NULL, 0, 0, NULL);
    SceSleep(30);
    SceKill(task);
    CamCtrl.Comeback(0);
    EffectEspDelete(0, kind, NULL, NULL);
    EffectEspgenDelete(0, kind, NULL);
    EffectEfmDelete(0, kind, NULL);
    pl->wep->setTrans(true, 0);
    pl->setRightHand(1);
    pl->setNoSuspend(0);
    key->be_flag &= ~BE_TRANS;
    SceEventEnd(0);
    Flg_on(pG->door_flag, 8);
    SceAtDataReset(2);
}

static void keyCamTask()
{
    CamCtrl.CutCall(7);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.CutCall(8);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.CutCall(9);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    for (;;) {
        SceSleep(1);
    }
}

static void keyTask()
{
    while (ItemMgr.check(ITEM_FALSE_EYE) != 1) {
        SceSleep(1);
    }
    useKey();
    SceExit();
}

static void lockTask(u32 room)
{
    SndCall(6, 7, NULL, 0, 0, NULL);
    if (room == 0) {
        if (ItemMgr.num(ITEM_FALSE_EYE)) {
            SceMesSet(0, 0, 1, 100, mesBottom());
            SubScreenOpen(SS_OPEN_ITEM, SS_ATTR_EVENT);
            SceExit();
        }
    }
    switch (room) {
    case 0:
        SceMesSet(0, 0, 1, 100, mesBottom());
        break;
    case 0x11D:
        SceMesSet(1, 0, 1, 100, mesBottom());
        break;
    case 0x11E:
        SceMesSet(2, 0, 1, 100, mesBottom());
        break;
    }
    SceExit();
}

static void openBox(int smd)
{
    OpenBoxMain(OPEN_BOX_DOORS, false, 0x1C, -1, smd, -1);
}

static void setOpenedBox(int smd)
{
    OpenBoxMain(OPEN_BOX_DOORS, true, 0x1C, -1, smd, -1);
    SceExit();
}

static void openShelf(int smd)
{
    OpenBoxMain(OPEN_BOX_LID_X_PLUS, false, 0x5B, smd, -1, -1);
}

static void setOpenedShelf(int smd)
{
    OpenBoxMain(OPEN_BOX_LID_X_PLUS, true, 0x5B, smd, -1, -1);
    SceExit();
}
