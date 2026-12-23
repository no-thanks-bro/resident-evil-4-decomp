/* Room 11d: a yard with buildings: the hiding place, the man with the item, enemies that patrol */
#include "new.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "area.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em.h"
#include "player.h"
#include "room_sub.h"
#include "em10.h"
#include "em_ctrl.h"
#include "em_door.h"
#include "em_set.h"
#include "em_wrap.h"
#include "est.h"
#include "flr_at.h"
#include "game.h"
#include "global.h"
#include "item.h"
#include "light.h"
#include "main_mem.h"
#include "mes.h"
#include "model.h"
#include "obj00.h"
#include "obj13.h"
#include "pad.h"
#include "pl_sub.h"
#include "ps2snd.h"
#include "read.h"
#include "rnd.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"
#include "st1.h"

/* What the game remembers of this room. */
enum R11D_SAVE_FLAG {
    RSF_EM_TASK_STARTED = 0,
    RSF_HIDE_CUT_SEEN = 1,           /* the first of the two views from the hiding place */
    RSF_START_DONE = 2,
    RSF_SCENE_DONE = 3,
    RSF_ITEM_TAKEN = 4,
    RSF_SECOND_EM_SEEN = 5,
    RSF_PATROL_SET = 6,
    RSF_YARD_SET = 7,
    RSF_RESERVE_SET = 8,
    RSF_GOTO_DONE = 9
};

/* What holds until the player leaves. */
enum R11D_ROOM_FLAG {
    RMF_ITEM_EM_SET = 0,
    RMF_SECOND_EM_SET = 1,
    RMF_SCENE_ON = 2
};

struct R11D_WORK {
    u8 item_core;                    /* 0x000: the effects of what the enemy carries */
    u8 scene_core;                   /* 0x001: of the scene in which two enemies come */
    u8 start_core;                   /* 0x002: of the scene at the start */
    cEmWrap item_em;                 /* 0x004: he carries the item */
    cEmWrap second_em;               /* 0x010 */
    cEmDoor* door;                   /* 0x01C */
    u32 str_id;                      /* 0x020: the sound of the scene */
    cModelInfo* item_model;          /* 0x024 */
    cEmPatrol patrol[5];             /* 0x030 */
    cEmWrap em_ad0[10];              /* 0xAD0 */
    cEmWrap em_e6;                   /* 0xB48: named after its line in the list of enemies */
    cEmWrap em_ec;                   /* 0xB54 */
    cEmWrap em_dd;                   /* 0xB60 */
    cEmWrap em_df;                   /* 0xB6C */
    cEmWrap em_e0;                   /* 0xB78 */
    cEmWrap em_e1;                   /* 0xB84 */
    cEmWrap em_e2;                   /* 0xB90 */
    cEmWrap em_e3;                   /* 0xB9C */
    cEmWrap em_e4;                   /* 0xBA8 */
    cEmWrap em_e5;                   /* 0xBB4 */
    cEmWrap em_e7;                   /* 0xBC0 */
    cEmWrap em_e8;                   /* 0xBCC */
    cEmWrap em_f5;                   /* 0xBD8 */
    cEmWrap em_ed;                   /* 0xBE4 */
    cEmWrap em_ee;                   /* 0xBF0 */
    cEmWrap em_ef;                   /* 0xBFC */
    cEmWrap em_f2;                   /* 0xC08 */
    cEmWrap em_f3;                   /* 0xC14 */
    cEmWrap em_f4;                   /* 0xC20 */
    cEmWrap em_e9;                   /* 0xC2C */
    cEmWrap em_ea;                   /* 0xC38 */
    cEmWrap em_eb;                   /* 0xC44 */
    cEmWrap em_dc;                   /* 0xC50 */
};

static R11D_WORK* pWork;

/* How often Ashley hid here since the camera was changed */
static u8 hide_count = 0;

static void patrolTask();
static void yardTask();
static void reserveTask();
static void gotoTask();
static void keyTask();
static void lockTask();
static void itemTask();
static void setItemEm();
static void setSecondEm();
static void sceneEnd();
static void sceneTask();
static void setSceneEm();
static void startEnd();
static void startTask();
static void moveLid(int step, int smd_no);
static void hideFunc0(int step);
static void hideFunc1(int step);
static void hideFunc2(int step);
static void takeTask();
static void emTask();
static void thunderTask();
static void bgmTask();

/* The enemies do not come in through the locked door any more. */
inline void closeExit()
{
    EMI_DATA* emi = pG->emi;

    if (emi) {
        EMI_POINT* point = &emi->point[52];

        if (point->type == 5) {
            point->type = 0;
        }
    }
}

/* Has an enemy that is near enough seen the player? */
inline int ckFound(float range)
{
    int found = 0;
    float dist;

    if (SceCkFindPL(&dist) == 1 && dist < range) {
        found = 1;
    }
    return found;
}

void R11dInit()
{
    cObjLadder* ladder;

    pWork = (R11D_WORK*)mem_calloc(sizeof(R11D_WORK), NULL, 0, true, 13, 16);
    EstSet(pPL, -1, NULL, NULL, 3, 1, 0x800, 0, NULL, NULL);
    EstSet(pPL, -1, NULL, NULL, 1, 0, 0x800, 0, NULL, NULL);
    STA_ON(STATUS_FLAG_35);
    EmReadSearch(GetEmIdFromList(0xE6), NULL, 0);
    if (!RSF_CK(pG->room_no, RSF_EM_TASK_STARTED)) {
        SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)emTask, NULL, 1);
    } else {
        SceExec(SCE_TASK_ANY, (void*)emTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    if (!Flg_ck(pG->door_flag, 15)) {
        SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)takeTask, NULL, 1);
    } else {
        SmdGetObjPtr(0x20)->be_flag &= ~BE_TRANS;
    }
    EspDataLoad(DataAdr(pG->room_data, 31), 0xCE, ESP_DATALOAD_FLG_0);
    SceAtDataSet_hide(3, (void*)hideFunc0);
    SceAtDataSet_hide(4, (void*)hideFunc1);
    SceAtDataSet_hide(5, (void*)hideFunc2);
    if (!RSF_CK(pG->room_no, RSF_START_DONE)) {
        SceExec(SCE_TASK_ANY, (void*)startTask, NULL, 0, SCE_PRIORITY_2, NULL);
    } else {
        SceExec(SCE_TASK_ANY, (void*)thunderTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    if (!RSF_CK(pG->room_no, RSF_SCENE_DONE)) {
        SmdGetObjPtr(0x1A)->be_flag &= ~BE_TRANS;
        SceAtDataSet_exec(6, SCE_LEVEL_ANY, 0, (void*)sceneTask, NULL, 1);
    } else {
        setSceneEm();
    }
    if (!Flg_ck(pG->door_flag, 11)) {
        if (getRoomEtcDoor(0x26, &pWork->door, 1)) {
            pWork->door->setKey((KEY_FLAG)0xB);
        }
        SceAtDataSet_exec(8, SCE_LEVEL_ANY, 0, (void*)lockTask, NULL, 1);
        SceExec(SCE_TASK_ANY, (void*)keyTask, NULL, 0, SCE_PRIORITY_2, NULL);
    } else {
        closeExit();
    }
    FlrAtSetDefVal(0, 0, 3);
    if (getRoomEtcLadder(1, &ladder, 1)) {
        ladder->setCamera(12);
    }
    if (!RSF_CK(pG->room_no, RSF_PATROL_SET)) {
        SceAtDataSet_exec(0x16, SCE_LEVEL_ANY, 0, (void*)patrolTask, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_YARD_SET)) {
        SceAtDataSet_exec(0x17, SCE_LEVEL_ANY, 0, (void*)yardTask, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_GOTO_DONE)) {
        SceAtDataSet_exec(0x19, SCE_LEVEL_ANY, 0, (void*)gotoTask, NULL, 1);
    }
    pWork->em_dc.setEm(0xDC, -1, false, true, true);
    pWork->em_df.setEm(0xDF, -1, false, true, true);
    pWork->em_e0.setEm(0xE0, -1, false, true, true);
    pWork->em_e1.setEm(0xE1, -1, false, true, true);
    pWork->em_e3.setEm(0xE3, -1, false, true, true);
    pWork->em_e4.setEm(0xE4, -1, false, true, true);
    SceExec(SCE_TASK_ANY, (void*)reserveTask, NULL, 0, SCE_PRIORITY_2, NULL);
}

void R11dMain()
{
}

static void patrolTask()
{
    Vec pos[2];

    RSF_ON(pG->room_no, RSF_PATROL_SET);
    pWork->em_df.destroy();
    pWork->em_e0.destroy();
    pWork->em_e1.destroy();
    pWork->em_e3.destroy();
    pWork->em_e4.destroy();
    pWork->em_e5.destroy();
    pWork->em_dd.setEm(0xDD, -1, false, true, true);
    pWork->em_e2.setEm(0xE2, -1, false, true, true);
    pWork->em_e7.setEm(0xE7, -1, false, true, true);
    pWork->em_e8.setEm(0xE8, -1, false, true, true);
    pWork->em_f5.setEm(0xF5, -1, false, true, true);
    AreaGetCenterPos(pos[0], SceAtPtr(0xA)->area);
    AreaGetCenterPos(pos[1], SceAtPtr(0xB)->area);
    pWork->patrol[0].SetPatrol(0xE2, pos, 2, 0, false);
    AreaGetCenterPos(pos[0], SceAtPtr(0xC)->area);
    AreaGetCenterPos(pos[1], SceAtPtr(0xD)->area);
    pWork->patrol[1].SetPatrol(0xDD, pos, 2, 0, false);
    AreaGetCenterPos(pos[0], SceAtPtr(0xE)->area);
    AreaGetCenterPos(pos[1], SceAtPtr(0xF)->area);
    pWork->patrol[2].SetPatrol(0xE8, pos, 2, 0, false);
    AreaGetCenterPos(pos[0], SceAtPtr(0x10)->area);
    AreaGetCenterPos(pos[1], SceAtPtr(0x11)->area);
    pWork->patrol[3].SetPatrol(0xF5, pos, 2, 0, false);
    AreaGetCenterPos(pos[0], SceAtPtr(0x12)->area);
    AreaGetCenterPos(pos[1], SceAtPtr(0x13)->area);
    pWork->patrol[4].SetPatrol(0xE7, pos, 2, 0, false);
    SceExit();
}

static void yardTask()
{
    RSF_ON(pG->room_no, RSF_YARD_SET);
    pWork->em_ed.setPtr(0xED, -1, false);
    pWork->em_f2.setPtr(0xF2, -1, false);
    pWork->em_f4.setPtr(0xF4, -1, false);
    pWork->em_ed.destroy();
    pWork->em_f2.destroy();
    pWork->em_f4.destroy();
    pWork->em_ef.setEm(0xEF, -1, false, true, true);
    pWork->em_e9.setEm(0xE9, -1, false, true, true);
    pWork->em_ea.setEm(0xEA, -1, false, true, true);
    pWork->em_eb.setEm(0xEB, -1, false, true, true);
    SceExit();
}

static void reserveTask()
{
    SceSleep(2);
    for (;;) {
        if (!RSF_CK(pG->room_no, RSF_RESERVE_SET) && Flg_ck(pG->loop_flag, 0) && (!pWork->em_df.isActive() || !pWork->em_e0.isActive() || !pWork->em_e1.isActive() || !pWork->em_e3.isActive() || !pWork->em_e4.isActive())) {
            pWork->em_e5.setEm(0xE5, -1, false, true, true);
            RSF_ON(pG->room_no, RSF_RESERVE_SET);
        }
        SceSleep(1);
    }
}

static void gotoTask()
{
    RSF_ON(pG->room_no, RSF_GOTO_DONE);
    Vec pos[3] = { { 5440.0f, 3200.0f, -2220.0f }, { 10960.0f, 3200.0f, -10500.0f }, { -1840.0f, 3200.0f, -15170.0f } };
    pWork->em_ed.setPtr(0xED, -1, false);
    pWork->em_f2.setPtr(0xF2, -1, false);
    pWork->em_f4.setPtr(0xF4, -1, false);
    if (pWork->em_ed.isActive()) {
        pWork->em_ed.setGoto(pos, 1);
    }
    if (pWork->em_f2.isActive()) {
        pWork->em_f2.setGoto(pos, 1);
    }
    if (pWork->em_f4.isActive()) {
        pWork->em_f4.setGoto(pos, 1);
    }
    pWork->em_e6.setPtr(0xE6, -1, false);
    pWork->em_ec.setPtr(0xEC, -1, false);
    if (pWork->em_e6.isAlive() && !pWork->em_e6.isActive()) {
        pWork->em_e6.destroy();
    }
    if (pWork->em_ec.isAlive() && !pWork->em_ec.isActive()) {
        pWork->em_ec.destroy();
    }
    SceExit();
}

static void keyTask()
{
    while (ItemMgr.check(ITEM_CAMP_KEY) != 1) {
        SceSleep(1);
    }
    Flg_on(pG->door_flag, 11);
    SceUpCut(2, -1, 2, UP_CUT_ATTR_NONE);
    SceAtSetEnable(8, false);
    GameSave.save(pSaveData, -1);
    closeExit();
    SceExit();
}

static void lockTask()
{
    if (ItemMgr.num(ITEM_CAMP_KEY) == 0) {
        SceUpCut(1, -1, 3, UP_CUT_ATTR_CAMERA_STAYS);
        CamCtrl.Comeback(0);
    } else {
        SndCall(6, 3, NULL, 0, 0, NULL);
        SubScreenOpen(SS_OPEN_ITEM, SS_ATTR_EVENT);
    }
    SceExit();
}

static void itemTask()
{
    while (SceAtItemFlgCk(0x80) == 0) {
        SceSleep(1);
    }
    RSF_ON(pG->room_no, RSF_ITEM_TAKEN);
    pWork->item_model->be_flag &= ~INFO_BE_TRANS;
    EffectEspDelete(0, pWork->item_core, NULL, NULL);
    EffectEspgenDelete(0, pWork->item_core, NULL);
    EffectEfmDelete(0, pWork->item_core, NULL);
    SceExit();
}

static void setItemEm()
{
    pWork->item_em.setEm(0xE6, -1, false, true, true);
    RMF_ON(RMF_ITEM_EM_SET);
    if (pWork->item_em.isAlive() == 1) {
        Vec pos = { 0.0f, -2.0f, 180.0f };
        Vec ang = { 0.0f, 0.0f, 0.0f };
        cObj* obj = SetObj00(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &pos, &ang);
        OyaSetObj00(obj, pWork->item_em.getPtr(), 2);
        obj->setNoSuspend(1);
        pWork->item_model = ModInfoMgr.create(DataAdr(pG->room_data, 33), DataAdr(pG->room_data, 34));
        if (pWork->item_model) {
            pWork->item_em.addModel(pWork->item_model);
        }
        pWork->item_core = EspPullCoreKind();
        EstSet(obj, -1, NULL, NULL, 0, 0x2D, 0x801, pWork->item_core, NULL, NULL);
        SceExec(SCE_TASK_ANY, (void*)itemTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
}

static void setSecondEm()
{
    if (pWork->second_em.setEm(0xEC, -1, false, true, true) == 1) {
        cEm10* em = (cEm10*)pWork->second_em.getPtr();
        if (em) {
            em->setR11DMotion(DataAdr(pG->room_data, 35));
        }
    }
    RMF_ON(RMF_SECOND_EM_SET);
    SmdGetObjPtr(0x32)->be_flag &= ~BE_TRANS;
    SmdGetObjPtr(0x1A)->be_flag |= BE_TRANS;
    if (!RSF_CK(pG->room_no, RSF_SECOND_EM_SEEN)) {
        RSF_ON(pG->room_no, RSF_SECOND_EM_SEEN);
        EstSet(NULL, -1, NULL, NULL, 1, 7, 1, 0, NULL, NULL);
    }
    EstSet(NULL, -1, NULL, NULL, 1, 8, 1, 0, NULL, NULL);
}

static void sceneEnd()
{
    setSceneEm();
    if (pWork->scene_core) {
        EffectEspDelete(0, pWork->scene_core, NULL, NULL);
        EffectEspgenDelete(0, pWork->scene_core, NULL);
        EffectEfmDelete(0, pWork->scene_core, NULL);
    }
    pWork->item_em.setNoSuspend(false);
    pWork->second_em.setNoSuspend(false);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    STA_OFF(STATUS_FLAG_46);
    RMF_OFF(RMF_SCENE_ON);
    /* The ones that were there go, others come */
    u32 old_no[11] = { 0xDD, 0xDF, 0xE0, 0xE1, 0xE2, 0xE3, 0xE4, 0xE5, 0xE7, 0xE8, 0xF5 };
    u32 new_no[3] = { 0xED, 0xF2, 0xF4 };
    u32 i;
    for (i = 0; i < 11; i++) {
        cEmWrap em;

        em.setPtr(old_no[i], -1, false);
        if (em.isAlive() != 1 || ((cEm10*)em.getPtr())->ckTakeAway() != 1) {
            em.destroy();
        }
    }
    for (i = 0; i < 3; i++) {
        setEm(new_no[i], -1, false, true, true);
    }
    cObjLadder* ladder;
    if (getRoomEtcLadder(0, &ladder, 1) && ladder->getStatus() == LADDER_RESET) {
        ladder->setStand();
    }
    if (getRoomEtcLadder(0x27, &ladder, 1) && ladder->getStatus() == LADDER_RESET) {
        ladder->setStand();
    }
    SceExit();
}

static void sceneTask()
{
    RSF_ON(pG->room_no, RSF_SCENE_DONE);
    RMF_ON(RMF_SCENE_ON);
    pWork->str_id = SndStrReq(1, 8, 0x80000001, 0, 0, 0.0f);
    while (PlGetStatus() & 0x80000) {
        SceSleep(1);
    }
    pPL->dmg_info.set(0, 0x80);
    KeyStop(0x540EFCF1000);
    SceSleep(15);
    SceEventStart(false);
    STA_ON(STATUS_FLAG_46);
    pPL->setNoSuspend(1);
    pWork->scene_core = 0;
    SceSetEventCancel(true, (void*)sceneEnd, NULL, -1, true);
    pPL->setNoSuspend(1);
    SndRoomStrStart(1, 0, true);
    SndStrReq(pWork->str_id, 2, 0, 0);
    setItemEm();
    pWork->item_em.setNoSuspend(true);
    pWork->scene_core = EspPullCoreKind();
    EstSet(NULL, -1, NULL, NULL, 1, 9, 1, pWork->scene_core, NULL, NULL);
    CamCtrl.CutCall(4);
    while (CamCtrl.IsMotionEnd() == 0) {
        SceSleep(1);
    }
    EffectEspDelete(0, pWork->scene_core, NULL, NULL);
    EffectEspgenDelete(0, pWork->scene_core, NULL);
    EffectEfmDelete(0, pWork->scene_core, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 0xA, 1, pWork->scene_core, NULL, NULL);
    CamCtrl.CutCall(5);
    if (pWork->item_em.isAlive() == 1) {
        while (pWork->item_em.getPosY() > 300.0f) {
            SceSleep(1);
        }
    }
    SceSleep(30);
    while (CamCtrl.IsMotionEnd() == 0) {
        SceSleep(1);
    }
    pWork->item_em.setNoSuspend(false);
    EffectEspDelete(0, pWork->scene_core, NULL, NULL);
    EffectEspgenDelete(0, pWork->scene_core, NULL);
    EffectEfmDelete(0, pWork->scene_core, NULL);
    setSecondEm();
    pWork->second_em.setNoSuspend(true);
    CamCtrl.CutCall(6);
    while (CamCtrl.IsMotionEnd() == 0) {
        SceSleep(1);
    }
    sceneEnd();
}

static void setSceneEm()
{
    if (!RSF_CK(pG->room_no, RSF_ITEM_TAKEN) && !RMF_CK(RMF_ITEM_EM_SET)) {
        setItemEm();
    }
    if (!RMF_CK(RMF_SECOND_EM_SET)) {
        setSecondEm();
    }
}

static void startEnd()
{
    EffectEspDelete(0, pWork->start_core, NULL, NULL);
    EffectEspgenDelete(0, pWork->start_core, NULL);
    EffectEfmDelete(0, pWork->start_core, NULL);
    SndStrReq(pWork->str_id, 4, 0x32, 0);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExec(SCE_TASK_ANY, (void*)thunderTask, NULL, 0, SCE_PRIORITY_2, NULL);
    GameSave.save(pSaveData, -1);
    SceExit();
}

static void startTask()
{
    SceSleep(1);
    RSF_ON(pG->room_no, RSF_START_DONE);
    pWork->str_id = SndStrReq(0, 0x16, 0x80000003, 0, 0, 0.0f);
    SceSetEventCancel(true, (void*)startEnd, NULL, -1, true);
    SceEventStart(true);
    STA_OFF(STATUS_FLAG_23);
    pWork->start_core = EspPullCoreKind();
    EstSet(NULL, -1, NULL, NULL, 1, 3, 1, pWork->start_core, NULL, NULL);
    CamCtrl.CutCall(2);
    while (CamCtrl.IsMotionEnd() == 0) {
        SceSleep(1);
    }
    CamCtrl.CutCall(3);
    while (CamCtrl.IsMotionEnd() == 0) {
        SceSleep(1);
    }
    startEnd();
}

static void moveLid(int step, int smd_no)
{
    cObj* obj = SmdGetObjPtr(smd_no);

    obj->be_flag |= BE_MOVE;
    if (step == 0) {
        float speed = 0.0f;

        SndCall(6, 0x14, &pSUB->pos, 0, 0, NULL);
        for (;;) {
            obj->parts->ang.x -= speed;
            speed += 0.1f;
            if (obj->parts->ang.x < -1.692f) {
                obj->parts->ang.x = -1.692f;
                break;
            }
            SceSleep(1);
        }
    } else {
        SndCall(6, 0x13, &pSUB->pos, 0, 0, NULL);
        for (;;) {
            obj->parts->ang.x += 0.2f;
            if (obj->parts->ang.x > 0.0f) {
                obj->parts->ang.x = 0.0f;
                break;
            }
            SceSleep(1);
        }
    }
    SceExit();
}

static void hideFunc0(int step)
{
    if (step == 0) {
        if (!RSF_CK(pG->room_no, RSF_HIDE_CUT_SEEN)) {
            RSF_ON(pG->room_no, RSF_HIDE_CUT_SEEN);
            SceAtPtr(3)->hide.cut_no = 8;
        } else {
            hide_count++;
            if (hide_count >= 8) {
                RSF_OFF(pG->room_no, RSF_HIDE_CUT_SEEN);
                hide_count = 0;
            }
            SceAtPtr(3)->hide.cut_no = 12;
        }
    }
    moveLid(step, 0x23);
}

static void hideFunc1(int step)
{
    moveLid(step, 0x27);
}

static void hideFunc2(int step)
{
    moveLid(step, 0x25);
}

static void takeTask()
{
    SceEventStart(false);
    CamCtrl.CutCall(0xA);
    SceSleep(15);
    SmdSetTrans(0x20, 0);
    Flg_on(pG->door_flag, 15);
    SndCall(6, 0xB, NULL, 0, 0, NULL);
    SceMesSet(0, 0, 1, 100, mesBottom());
    SceAtDataReset(1);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static void emTask()
{
    RSF_ON(pG->room_no, RSF_EM_TASK_STARTED);
    u8 em_no[10] = { 0xD2, 0xD7, 0xD3, 0xD8, 0xD4, 0xD9, 0xD5, 0xDA, 0xD6, 0xDB };
    int i = 0;
    SceSleep(1);
    for (;;) {
        if ((u32)SceCountEmAlive(0x10, 0x20) < 5) {
            cEm10* em = (cEm10*)setEm(em_no[i], -1, false, true, true);
            if (em) {
                em->setFindPL();
            }
            i++;
            if (i == 10) {
                break;
            }
            SceSleep(60);
        }
        SceSleep(1);
    }
    SceExit();
}

static void thunderTask()
{
    SceSleep(1);
    int wait = (u8)(Rnd() % 30) * 5 + 90;
    for (;;) {
        /* not during the scene */
        while (RMF_CK(RMF_SCENE_ON)) {
            SceSleep(1);
        }
        if (wait == 0) {
            if (!STA_CK(STATUS_FLAG_26)) {
                EstSet(NULL, -1, NULL, NULL, 1, 1, 1, 0, NULL, NULL);
            }
            wait = (u8)(Rnd() % 30) * 5 + 90;
            SceSndCallThunder();
        }
        wait--;
        SceSleep(1);
    }
}

static void bgmTask()
{
    float range = 30000.0f;
    int on = 0;

    for (;;) {
        if (ckFound(range) == 1) {
            if (on == 0) {
                SndRoomStrStart(1, 0, true);
                on = 1;
            }
        } else if (on == 1) {
            SndRoomStrStop(3);
            on = 0;
        }
        SceSleep(1);
    }
}
