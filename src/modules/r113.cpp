/* Room 113: a place like r103, later: three shelves, the hidden door and the scene with Ashley */
#include "new.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "act_btn.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em_rack.h"
#include "em_set.h"
#include "est.h"
#include "flr_at.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "math.h"
#include "mes.h"
#include "model.h"
#include "motion.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "r103.h"
#include "rnd.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "vu0math.h"

/* What the game remembers of this room. */
enum R113_SAVE_FLAG {
    RSF_SHELF_OPEN_0 = 0,
    RSF_SHELF_OPEN_1 = 1,
    RSF_SHELF_OPEN_2 = 2,
    RSF_EM_B7_SET = 3
};

struct R113_WORK {
    u32 field_0x00;                  /* 0x00 */
    u32 core_kind;                   /* 0x04: the number of the effect at the treasure */
    u32 str_id;                      /* 0x08: the speech of the scene, -1 = none */
};

static R113_WORK* pWork;

static const AtEffInfo eff_info = {
    1, 1, 0x2C, 1, 0x2F, 1, 0x2E, 1, 0x2D, 1, 0x20, 1, 0x20, 1, 0x2B, 1, 0x2F
};

static _DATA_WORK cesspit = { 0x52, 0x53, 0x81, 0x9F, 6, 5, 7 };
static _SHELF_SMD shelf[3] = { { 0x57, 0x58 }, { 0x59, 0x5A }, { 0x5B, 0x5C } };

static void treasureTask();
void r113_openShelf_main(_SHELF_SMD* smd, bool opened);
void r113_openedShelf(_SHELF_SMD* smd);
void r113_openShelf(_SHELF_SMD* smd);
void r113_checkInRoom();
static void hideDoorTask(int close);
static void sceneEnd();
static void sceneTask();
static void doorAshleyTask();
static void doorTask();
static void thunderTask();

void R113Init()
{
    cEmRack* rack;

    pWork = (R113_WORK*)mem_calloc(sizeof(R113_WORK), NULL, 0, true, 13, 16);
    SceExec(SCE_TASK_ANY, (void*)thunderTask, NULL, 0, SCE_PRIORITY_2, NULL);
    EstSet(pPL, -1, NULL, NULL, 3, 2, 0x800, 0, NULL, NULL);
    EstSet(pPL, -1, NULL, NULL, 1, 4, 0x800, 0, NULL, NULL);
    EstSet(pPL, -1, NULL, NULL, 1, 3, 0x800, 0, NULL, NULL);
    STA_ON(STATUS_FLAG_35);
    SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)doorTask, NULL, 1);
    if (!Flg_ck(pG->door_flag, 4) && STA_CK(STATUS_FLAG_65)) {
        SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)doorAshleyTask, NULL, 1);
    }
    EatMgr.registEffInfo(EAT_EFFECT_TYPE_4, &eff_info);
    SceExec(SCE_TASK_ANY, (void*)r103_initCesspit, &cesspit, 0, SCE_PRIORITY_2, NULL);
    r103_setSubMissionTarget(8);
    if (getRoomEtcRack(6, &rack, 1)) {
        rack->setRange(0.0f, 3000.0f, 0.0f, 3000.0f);
    }
    SceSetItemEvent(8, 0x8E, RSF_SHELF_OPEN_0, 10, (void*)r113_openShelf, (void*)r113_openedShelf, &shelf[0], false);
    SceSetItemEvent(9, 0x8F, RSF_SHELF_OPEN_1, 11, (void*)r113_openShelf, (void*)r113_openedShelf, &shelf[1], false);
    SceSetItemEvent(10, 0x8B, RSF_SHELF_OPEN_2, 9, (void*)r113_openShelf, (void*)r113_openedShelf, &shelf[2], false);
    SceAtDataSet_hide(4, (void*)hideDoorTask);
    FlrAtSetDefVal(0, 0, 3);
    if (!Flg_ck(pG->item_flag, 20)) {
        pWork->core_kind = EspPullCoreKind();
        EstSet(NULL, -1, NULL, NULL, 1, 6, 1, pWork->core_kind, NULL, NULL);
        SceAtDataSet_exec(0x82, SCE_LEVEL_ANY, 0, (void*)treasureTask, NULL, 1);
    }
}

void R113Main()
{
    if (Flg_ck(pG->loop_flag, 0)) {
        if (!RSF_CK(pG->room_no, RSF_EM_B7_SET) && SceCountEmAlive(0x10, 0x20) < 6) {
            EmSetFromList2(0xB7, 1);
            RSF_ON(pG->room_no, RSF_EM_B7_SET);
        }
    }
}

/* The treasure is taken: its light goes out. */
static void treasureTask()
{
    SceAtExecute(0x82);
    EffectEspDelete(0, pWork->core_kind, NULL, NULL);
    EffectEspgenDelete(0, pWork->core_kind, NULL);
    EffectEfmDelete(0, pWork->core_kind, NULL);
    SceExit();
}

void r113_openShelf_main(_SHELF_SMD* smd, bool opened)
{
    cObj* left = SmdGetObjPtr(smd->left);
    cObj* right = SmdGetObjPtr(smd->right);

    if (left && right) {
        left->be_flag |= BE_MOVE;
        right->be_flag |= BE_MOVE;
        if (opened == true) {
            left->parts->ang.y = RAD(-110.0f);
            right->parts->ang.y = RAD(110.0f);
        } else {
            SndCall(6, 0x1A, NULL, 0, 0, NULL);
            SceExec(SCE_TASK_ANY, (void*)r113_checkInRoom, NULL, 0, SCE_PRIORITY_2, NULL);
            for (int i = 0; i < 30; i++) {
                if (left) {
                    left->parts->ang.y += RAD(-110.0f) / 30.0f;
                }
                if (right) {
                    right->parts->ang.y += RAD(110.0f) / 30.0f;
                }
                SceSleep(1);
            }
        }
    }
}

void r113_openedShelf(_SHELF_SMD* smd)
{
    r113_openShelf_main(smd, true);
    SceExit();
}

void r113_openShelf(_SHELF_SMD* smd)
{
    r113_openShelf_main(smd, false);
}

void r113_checkInRoom()
{
    STA_ON(STATUS_FLAG_34);
    while (SPF_CK(STOP_FLAG_1A)) {
        SceSleep(1);
    }
    STA_OFF(STATUS_FLAG_34);
    SceExit();
}

/* The lid of the hiding place opens or closes. */
static void hideDoorTask(int close)
{
    cObj* obj = SmdGetObjPtr(0x55);

    obj->be_flag |= BE_MOVE;
    if (close == 0) {
        float speed = 0.0f;

        SndCall(6, 0x14, &pSUB->pos, 0, 0, NULL);
        for (;;) {
            obj->parts->ang.z += speed;
            speed += 0.1f;
            if (obj->parts->ang.z > 1.692f) {
                obj->parts->ang.z = 1.692f;
                break;
            }
            SceSleep(1);
        }
    } else {
        SndCall(6, 0x13, &pSUB->pos, 0, 0, NULL);
        for (;;) {
            obj->parts->ang.z -= 0.2f;
            if (obj->parts->ang.z < 0.0f) {
                obj->parts->ang.z = 0.0f;
                break;
            }
            SceSleep(1);
        }
    }
    SceExit();
}

static void sceneEnd()
{
    if (pWork->str_id != 0xFFFFFFFF) {
        SndStrReq(pWork->str_id, 8, 0, 0);
    }
    SceAtDataReset(2);
    SceAtExecute(2);
    SceSleep(1);
    SceEventEnd(0);
    SceExit();
}

/* Ashley climbs over the player and opens the door from the other side. */
static void sceneTask()
{
    int i;
    int frame;

    SceAtSetEnable(3, false);
    Flg_on(pG->door_flag, 4);
    pWork->str_id = 0xFFFFFFFF;
    SceEventStart(false);
    SceSetEventCancel(true, (void*)sceneEnd, NULL, -1, true);
    SubCharCtrl(SCC_MODE_EVENT, 0);
    pWork->str_id = SndStrReq(1, 0x27, 0x80000003, 0, 0, 0.0f);
    pPL->setNoSuspend(1);
    pSUB->setNoSuspend(1);
    PlSetHand(1, 0);

    Vec pos = { 3237.0f, 767.0f, -28450.0f };
    Vec pl_ofs = { 0.0f, 0.0f, 662.5f };
    Vec sub_ofs = { 100.49f, 0.0f, -474.38f };
    Vec ang = { 0.0f, -PI / 2.0f, 0.0f };
    Vec pl_pos;
    Vec sub_pos;
    Mtx mat;

    low_RotMatrix(mat, ang);
    TransMatrix(mat, pos);
    PSMTXMultVec(mat, &pl_ofs, &pl_pos);
    setPosAng(pPL, pl_pos, PI / 2.0f);
    low_RotMatrix(mat, pPL->ang);
    TransMatrix(mat, pl_pos);
    PSMTXMultVec(mat, &sub_ofs, &sub_pos);
    setPosAng(pSUB, sub_pos, pPL->ang);
    pPL->cModel::motionSet(DataAdr(pG->room_data, 31), 10, 0, 1, 0);
    pSUB->cModel::motionSet(DataAdr(pG->room_data, 32), 10, 0, 1, 0);
    pSUB->be_flag |= BE_CLOTH_RESET;
    frame = 0;
    while (MotionGetState(pPL) != 4) {
        if (pG->sub_costume == 2) {
            if (frame == 21) {
                SndCall(8, 0x4B, &pSUB->pos, pSUB->id, 0, NULL);
            }
            if (frame == 42) {
                SndCall(8, 0x43, &pSUB->pos, pSUB->id, 0, NULL);
            }
            if (frame == 62) {
                SndCall(8, 0x43, &pSUB->pos, pSUB->id, 0, NULL);
            }
            if (frame == 162) {
                SndCall(8, 0x4B, &pSUB->pos, pSUB->id, 0, NULL);
            }
            if (frame == 191) {
                SndCall(8, 0x4B, &pSUB->pos, pSUB->id, 0, NULL);
            }
            if (frame == 236) {
                SndCall(8, 0x4B, &pSUB->pos, pSUB->id, 0, NULL);
            }
            if (frame == 254) {
                SndCall(8, 0x43, &pSUB->pos, pSUB->id, 0, NULL);
            }
            frame++;
        }
        SceSleep(1);
    }
    PlSetHand(0, 0);
    pPL->endEvent(0);
    pPL->setNoSuspend(1);
    for (i = 0; i < 30; i++) {
        if (pG->sub_costume == 2) {
            if (frame == 326) {
                SndCall(8, 0x43, &pPL->pos, pSUB->id, 0, NULL);
            }
            frame++;
        }
        SceSleep(1);
    }
    SceSleep(30);
    CamCtrl.Comeback(0);
    SceSleep(30);
    SndCall(6, 11, NULL, 0, 0, NULL);
    SceSleep(10);
    SndCall(6, 0, NULL, 0, 0, NULL);
    SceMesSet(5, 0xF0, 1, 100, mesBottom());
    SceSleep(75);
    cMes.DeleteAll();
    pWork->str_id = 0xFFFFFFFF;
    SceSetEventCancel(false, NULL, NULL, -1, true);
    sceneEnd();
    SceExit();
}

static void doorAshleyTask()
{
    if (CheckAshleyActive() == 1) {
        ActBtn.set(ACTION_TYPE_PIGGYBACK, SCE_PRIORITY_5, (void*)sceneTask, NULL, 0x80, ActionButton::BTN_A,
                   ACTION_FUNC_TYPE_TASK, NULL);
    }
    SceExit();
}

static void doorTask()
{
    if (!Flg_ck(pG->door_flag, 4)) {
        SceUpCut(0, -1, 10, UP_CUT_ATTR_NONE);
    } else {
        SceAtExecute(2);
    }
    SceExit();
}

/* Lightning from time to time */
static void thunderTask()
{
    SceSleep(1);
    int wait = (u8)(Rnd() % 30) * 5 + 90;
    for (;;) {
        if (wait == 0) {
            if (EffGetAreaState(7)) {
                EstSet(NULL, -1, NULL, NULL, 1, 3, 1, 0, NULL, NULL);
            } else if (!STA_CK(STATUS_FLAG_26)) {
                EstSet(NULL, -1, NULL, NULL, 1, 1, 1, 0, NULL, NULL);
            }
            wait = (u8)(Rnd() % 30) * 5 + 90;
            SceSndCallThunder();
        }
        wait--;
        SceSleep(1);
    }
}
