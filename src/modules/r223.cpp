/* Room 223: the lift with its lever and button, and the rock that dynamite breaks */
#include "flag_rsf.h"
#include "area.h"
#include "at_check.h"
#include "cam_ctrl.h"
#include "em.h"
#include "em_hit.h"
#include "em_wrap.h"
#include "est.h"
#include "global.h"
#include "item.h"
#include "item_model.h"
#include "light.h"
#include "main_mem.h"
#include "mes.h"
#include "model.h"
#include "motion.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2snd.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"

/* What the game remembers of this room. */
enum R223_SAVE_FLAG {
    RSF_LOWER_EM_SET = 0,
    RSF_JUMP_DOWN_DONE = 1,
    RSF_EM_D0_SET = 2,
    RSF_EM_RESET_DONE = 3,
    RSF_EM_CF_SET = 4,
    RSF_EM_D5_SET = 5,
    RSF_LEVER_READY = 6,
    RSF_LEVER_PULLED_1 = 7,
    RSF_BUTTON_PUSHED = 8,
    RSF_LEVER_PULLED_2 = 9,
    RSF_ROCK_BROKEN = 10             /* or the dynamite lies in front of it */
};

/* What holds until the player leaves. */
enum R223_ROOM_FLAG {
    RMF_ROCK_BREAKS = 0
};

/* The objects of the scenery */
enum {
    OBJ_GEAR0 = 0xA,
    OBJ_GEAR1 = 0xB,
    OBJ_LIFT = 0xC,
    OBJ_GEAR2 = 0xD,
    OBJ_CORPSE = 0x16,
    OBJ_LEVER = 0x18,
    OBJ_BUTTON = 0x19,
    OBJ_ROCK = 0x1D,
    OBJ_LIFT_FLOOR = 0x5B
};

struct R223_WORK {
    cEmWrap em[23];                  /* 0x000 */
    cModel* fall_obj;                /* 0x114: the one that falls onto the lift */
    cModel* item_obj;                /* 0x118 */
    u32 str_id;                      /* 0x11C */
    u32 snd_id;                      /* 0x120 */
    u32 lift_snd_id;                 /* 0x124 */
    u32 stop_snd_id;                 /* 0x128 */
};

static R223_WORK* pWork;

static Vec hit_ang = { 0.0f, 0.0f, 0.0f };
static float lever_accel_ang = 0.008f;
static float lever_accel_pos = 3.5f;
static float lever_start = -2.175f;
static float lever_end = -0.491f;
static float button_start = 5675.0f;
static float button_end = 5385.0f;
static float button_start2 = 5675.0f;
static float button_end2 = 5385.0f;

static void rockTask();
static void lookLever();
static void lookButton();
static void lookNothing();
static bool setNextEnemy(int force, int flag, int old, int no, int em_no);
static void enemyTask();
static void liftDown();
static void liftDown2();
static void takeItem();
static void itemTask();
static void lookRock();
static void breakRock();
static void bombTask();
static void bgmTask();

void R223Init()
{
    pWork = (R223_WORK*)mem_calloc(sizeof(R223_WORK), NULL, 0, true, 13, 16);
    RSF_ON(pG->room_no, RSF_LEVER_READY);
    SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)lookLever, NULL, 1);
    SceAtDataSet_exec(4, SCE_LEVEL_ANY, 0, (void*)lookButton, NULL, 1);
    SceAtDataSet_exec(5, SCE_LEVEL_ANY, 0, (void*)lookNothing, NULL, 1);
    {
        Vec pos = { 0.0f, 0.0f, 0.0f };
        Vec ang = { 0.0f, 0.0f, 0.0f };
        pWork->fall_obj = SetObjSmd(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), pos, ang, 0x10, true);
        u32 bin;
        u32 tpl;
        if (ItemGetBinTplAddr(ITEM_DYNAMITE, &bin, &tpl)) {
            pWork->item_obj = SetObjSmd(bin, tpl, pos, ang, 0x10, true);
        }
    }
    pWork->em[0].setEm(0xD4, 5, false, true, true);
    pWork->em[2].setEm(0xD9, 5, true, true, true);
    pWork->em[3].setEm(0xDB, 5, true, true, true);
    pWork->em[5].setEm(0xDA, 5, true, true, true);
    if (pG->level >= 4) {
        pWork->em[7].setEm(0xD2, 5, true, true, true);
        pWork->em[8].setEm(0xD3, 5, true, true, true);
        pWork->em[4].setEm(0xD7, 5, true, true, true);
        pWork->em[22].setEm(0xE1, -1, true, true, true);
    }
    if (setNextEnemy(1, RSF_EM_CF_SET, 3, 16, 0xCF) == true) {
        Vec pos;

        AreaGetCenterPos(pos, SceAtPtr(0xB)->area);
        pWork->em[16].setGoto(&pos, 7);
    }
    SceExec(SCE_TASK_ANY, (void*)enemyTask, NULL, 0, SCE_PRIORITY_2, NULL);
    if (!RSF_CK(pG->room_no, RSF_LEVER_PULLED_2)) {
        SceAtSetEnable(0x80, false);
    }
    SceAtDataSet_exec(0x80, SCE_LEVEL_ANY, 0, (void*)takeItem, NULL, 1);
    if (!RSF_CK(pG->room_no, RSF_ROCK_BROKEN)) {
        SceAtDataSet_exec(0x11, SCE_LEVEL_ANY, 0, (void*)lookRock, NULL, 1);
        SceExec(SCE_TASK_ANY, (void*)itemTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SceExec(SCE_TASK_ANY, (void*)rockTask, NULL, 0, SCE_PRIORITY_2, NULL);
    } else {
        SceAtSetEnable(0x11, false);
        SceAtSetEnable(0x12, false);
        SceAtSetEnable(0x13, false);
        SceAtSetEnable(0x14, false);
        SmdGetObjPtr(OBJ_ROCK)->be_flag &= ~BE_TRANS;
    }
    SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    if (RSF_CK(pG->room_no, RSF_LEVER_PULLED_1)) {
        float down;

        SmdGetObjPtr(OBJ_CORPSE)->setPos(-7794.0f, 4315.0f, -37212.0f);
        SmdGetObjPtr(OBJ_CORPSE)->setAng(0.0f, -0.121f, 0.0f);
        SmdGetObjPtr(OBJ_CORPSE)->be_flag |= BE_MOVE;
        SmdGetObjPtr(OBJ_CORPSE)->be_flag |= BE_TRANS;
        pWork->fall_obj->be_flag &= ~BE_TRANS;
        pWork->item_obj->setPos(-7935.68f, 4376.0f, -37032.8f);
        if (RSF_CK(pG->room_no, RSF_LEVER_PULLED_2)) {
            down = 3600.0f;
            EstSet(NULL, -1, NULL, NULL, 1, 0x16, 1, 3, NULL, NULL);
            EstSet(NULL, -1, NULL, NULL, 1, 0x18, 1, 3, NULL, NULL);
        } else {
            down = 1200.0f;
            SmdGetObjPtr(OBJ_BUTTON)->be_flag |= BE_MOVE;
            SmdGetObjPtr(OBJ_BUTTON)->pos.y = 5385.0f;
            EstSet(NULL, -1, NULL, NULL, 1, 0x17, 1, 3, NULL, NULL);
            EstSet(NULL, -1, NULL, NULL, 1, 0x19, 1, 3, NULL, NULL);
        }
        cObj* lift = SmdGetObjPtr(OBJ_LIFT);
        cObj* floor = SmdGetObjPtr(OBJ_LIFT_FLOOR);
        lift->be_flag |= BE_MOVE;
        floor->be_flag |= BE_MOVE;
        lift->pos.y -= down;
        floor->pos.y -= down;
        pWork->item_obj->pos.y -= down;
        SmdGetObjPtr(OBJ_CORPSE)->pos.y -= down;
    } else {
        EstSet(NULL, -1, NULL, NULL, 1, 0x16, 1, 3, NULL, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 0x18, 1, 3, NULL, NULL);
    }
    pWork->em[21].setEm(0xE0, -1, true, true, true);
    PlRegistMotion(0, 0, 0, 0, 0, 0, 0, 0, DataAdr(pG->room_data, 34), DataAdr(pG->room_data, 35), DataAdr(pG->room_data, 36),
                   DataAdr(pG->room_data, 37));
}

void R223Main()
{
}

/* The rock breaks when the player hits it with something that explodes. */
static void rockTask()
{
    Vec pos = { 125.0f, 450.0f, -32060.0f };

    if (RSF_CK(pG->room_no, RSF_ROCK_BROKEN)) {
        SceExit();
    }
    cEmHit* hit = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &pos, &hit_ang, 1);
    YarareInitCube(hit, 0.0f, 0.0f, 0.0f, 400.0f, 400.0f, 400.0f, 0, 0xC1);
    while (!RMF_CK(RMF_ROCK_BREAKS)) {
        if (hit->ckStatus() == 1) {
            u8 weapon = hit->ckDmgWeapon();
            if (weapon == WEP_LAUNCHER || weapon == WEP_BLAST) {
                pWork->item_obj->be_flag &= ~BE_TRANS;
                breakRock();
                break;
            }
        }
        SceSleep(1);
    }
    if (hit) {
        EmMgr.destroy(hit);
    }
    SceExit();
}

/* A lever that turns or a button that goes down; mode 1: it stays there, 2: only back. */
static void moveLever(cModel* obj, float start, float end, int is_ang, int mode)
{
    float speed = 0.0f;
    float accel;
    float* p;

    if (is_ang == 1) {
        SndCall(6, 3, &obj->pos, 0, 0, NULL);
    } else {
        SndCall(6, 4, &obj->pos, 0, 0, NULL);
    }
    obj->be_flag |= BE_MOVE;
    if (is_ang == 1) {
        p = &obj->ang.x;
        accel = lever_accel_ang;
    } else {
        p = &obj->pos.y;
        accel = lever_accel_pos;
    }
    if (mode == 2) {
        speed = -accel;
    }
    for (;;) {
        int up;

        if (start < end) {
            *p += speed;
            up = 1;
        } else {
            *p -= speed;
            up = 0;
        }
        if (speed >= 0.0f) {
            if ((up && *p < end) || (!up && *p > end)) {
                speed += accel * 1.85f;
            } else {
                speed = -accel;
                if (mode == 1) {
                    break;
                }
            }
        } else {
            if ((up && *p > start) || (!up && *p < start)) {
                speed -= accel;
            } else {
                break;
            }
        }
        SceSleep(1);
    }
}

static void lever2End()
{
    EffectEspDelete(1, 4, NULL, NULL);
    EffectEspgenDelete(1, 4, NULL);
    EffectEfmDelete(1, 4, NULL);
    cObj* lift = SmdGetObjPtr(OBJ_LIFT);
    cObj* floor = SmdGetObjPtr(OBJ_LIFT_FLOOR);
    lift->be_flag |= BE_MOVE;
    floor->be_flag |= BE_MOVE;
    lift->pos.y = -2607.0f;
    floor->pos.y = -350.0f;
    pWork->fall_obj->pos.y = -3599.0f;
    pWork->item_obj->pos.y = 776.0f;
    SmdGetObjPtr(OBJ_CORPSE)->pos.y = 715.0f;
    SndStop(pWork->snd_id, 0);
    SndStop(pWork->lift_snd_id, 0);
    SndStop(pWork->stop_snd_id, 0);
    pWork->item_obj->be_flag &= ~BE_TRANS;
    SceAtSetEnable(0x80, true);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
}

static void lever2Cancel()
{
    lever2End();
    SceExit();
}

/* The lever for the second time: the lift goes down to the ground. */
static void pullLever2()
{
    RSF_ON(pG->room_no, RSF_LEVER_PULLED_2);
    moveLever(SmdGetObjPtr(OBJ_LEVER), lever_start, lever_end, 1, 1);
    SceSleep(15);
    SmdGetObjPtr(OBJ_LEVER)->ang.x = lever_start;
    SceEventEnd(0);
    SceEventStart(true);
    SceSetEventCancel(true, (void*)lever2Cancel, NULL, -1, true);
    liftDown2();
    SceSetEventCancel(false, NULL, NULL, -1, true);
    lever2End();
}

static void lever1End()
{
    SndStrReq(pWork->str_id, 8, 0, 0);
    SmdGetObjPtr(OBJ_CORPSE)->setPos(-7794.0f, 4315.0f, -37212.0f);
    SmdGetObjPtr(OBJ_CORPSE)->setAng(0.0f, -0.121f, 0.0f);
    SmdGetObjPtr(OBJ_CORPSE)->be_flag |= BE_MOVE;
    SmdGetObjPtr(OBJ_CORPSE)->be_flag |= BE_TRANS;
    pWork->fall_obj->be_flag &= ~BE_TRANS;
    pWork->item_obj->setPos(-7935.68f, 4376.0f, -37032.8f);
    EffectEspDelete(1, 4, NULL, NULL);
    EffectEspgenDelete(1, 4, NULL);
    EffectEfmDelete(1, 4, NULL);
    SmdGetObjPtr(OBJ_BUTTON)->be_flag |= BE_MOVE;
    SmdGetObjPtr(OBJ_BUTTON)->pos.y = 5385.0f;
    cObj* lift = SmdGetObjPtr(OBJ_LIFT);
    cObj* floor = SmdGetObjPtr(OBJ_LIFT_FLOOR);
    lift->be_flag |= BE_MOVE;
    floor->be_flag |= BE_MOVE;
    lift->pos.y = -207.0f;
    floor->pos.y = 2050.0f;
    pWork->fall_obj->pos.y = -1200.0f;
    pWork->item_obj->pos.y = 3176.0f;
    SmdGetObjPtr(OBJ_CORPSE)->pos.y = 3115.0f;
    EffectEspDelete(1, 3, NULL, NULL);
    EffectEspgenDelete(1, 3, NULL);
    EffectEfmDelete(1, 3, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 0x17, 1, 3, NULL, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 0x19, 1, 3, NULL, NULL);
    SndStop(pWork->snd_id, 0);
    SndStop(pWork->lift_snd_id, 0);
    SndStop(pWork->stop_snd_id, 0);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    pWork->em[18].setEm(0xD1, 5, true, true, true);
    SceExit();
}

static void fallEvent();

static void lever1Task()
{
    SceEventStart(true);
    SceSetEventCancel(true, (void*)lever1End, NULL, -1, true);
    fallEvent();
    liftDown();
    SceSetEventCancel(false, NULL, NULL, -1, true);
    lever1End();
}

static void pullLever1()
{
    moveLever(SmdGetObjPtr(OBJ_LEVER), lever_start, lever_end, 1, 1);
    SceSleep(15);
    if (!RSF_CK(pG->room_no, RSF_LEVER_READY)) {
        SceMesSet(3, 0x20, 1, 100, mesBottom());
    } else if (!RSF_CK(pG->room_no, RSF_LEVER_PULLED_1)) {
        RSF_ON(pG->room_no, RSF_LEVER_PULLED_1);
        SceExec(SCE_TASK_ANY, (void*)lever1Task, NULL, 0, SCE_PRIORITY_2, NULL);
    } else {
        SceMesSet(5, 0x20, 1, 100, mesBottom());
    }
    SmdGetObjPtr(OBJ_LEVER)->ang.x = lever_start;
    CamCtrl.Comeback(0);
    SceEventEnd(0);
}

static void lookLever()
{
    SceEventStart(true);
    CamCtrl.CutCall(0xA);
    if (RSF_CK(pG->room_no, RSF_LEVER_PULLED_2)) {
        SceMesSet(4, 0x20, 1, 100, mesBottom());
        CamCtrl.Comeback(0);
        SceEventEnd(0);
    } else {
        SceMesSet(2, 0x20, 1, 100, mesBottom());
        if (SceMesGetSelection() == 1) {
            if (RSF_CK(pG->room_no, RSF_BUTTON_PUSHED)) {
                pullLever2();
            } else {
                pullLever1();
            }
        } else {
            CamCtrl.Comeback(0);
            SceEventEnd(0);
        }
    }
    SceExit();
}

static void buttonPushed();

static void lookButton()
{
    SceEventStart(true);
    CamCtrl.CutCall(0xB);
    if (!RSF_CK(pG->room_no, RSF_LEVER_PULLED_1) || RSF_CK(pG->room_no, RSF_BUTTON_PUSHED)) {
        SceMesSet(7, 0x20, 1, 100, mesBottom());
    } else {
        SceMesSet(6, 0x20, 1, 100, mesBottom());
        if (SceMesGetSelection() == 1) {
            RSF_ON(pG->room_no, RSF_BUTTON_PUSHED);
            moveLever(SmdGetObjPtr(OBJ_BUTTON), button_start, button_end, 0, 2);
            EffectEspDelete(1, 3, NULL, NULL);
            EffectEspgenDelete(1, 3, NULL);
            EffectEfmDelete(1, 3, NULL);
            pWork->snd_id = SndCall(6, 0, NULL, 0, 0, NULL);
            EstSet(NULL, -1, NULL, NULL, 1, 0x16, 1, 3, NULL, NULL);
            EstSet(NULL, -1, NULL, NULL, 1, 0x18, 1, 3, NULL, NULL);
            SceSleep(15);
            buttonPushed();
        }
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* Something falls down onto the lift. */
static void fallEvent()
{
    pWork->str_id = SndStrReq(1, 1, 0x80000003, 0, 0, 0.0f);
    SmdSetTrans(OBJ_CORPSE, 0);
    MotionSetCore(pWork->fall_obj, &pWork->fall_obj->motion, (void*)DataAdr(pG->room_data, 33), NULL, 0, 1, 0);
    EstSet(pWork->fall_obj, -1, NULL, NULL, 1, 0x1C, 1, 4, NULL, NULL);
    CamCtrl.CutCall(8);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.CutCall(9);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SmdGetObjPtr(OBJ_CORPSE)->setPos(-7794.0f, 4315.0f, -37212.0f);
    SmdGetObjPtr(OBJ_CORPSE)->setAng(0.0f, -0.121f, 0.0f);
    SmdGetObjPtr(OBJ_CORPSE)->be_flag |= BE_MOVE;
    SmdGetObjPtr(OBJ_CORPSE)->be_flag |= BE_TRANS;
    pWork->fall_obj->be_flag &= ~BE_TRANS;
    pWork->item_obj->setPos(-7935.68f, 4376.0f, -37032.8f);
}

static void buttonPushed()
{
}

static void lookNothing()
{
    SceExit();
}

/* Two or more of the enemies of the lower floor are dead. */
static bool ckLowerDead()
{
    if (!RSF_CK(pG->room_no, RSF_BUTTON_PUSHED)) {
        return false;
    }
    u32 num = 0;

    if (!pWork->em[7].isActive()) {
        num++;
    }
    if (!pWork->em[8].isActive()) {
        num++;
    }
    if (!pWork->em[4].isActive()) {
        num++;
    }
    if (!pWork->em[5].isActive()) {
        num++;
    }
    if (num < 2) {
        return false;
    }
    return true;
}

static bool ckButton()
{
    return RSF_CK(pG->room_no, RSF_BUTTON_PUSHED) != 0;
}

static void setFindGanade(cEmWrap* em)
{
    if (em->isAlive() == true && em->isNormalGanade() == true) {
        em->getPtr()->em_flag |= 1;
    }
}

/* A dead enemy comes back after a while. */
static bool resetEnemy(int no, u16* time)
{
    if (pWork->em[no].ckResetEnable() == true) {
        (*time)++;
        if (*time > 105) {
            *time = 0;
            pWork->em[no].setReset();
            setFindGanade(&pWork->em[no]);
            return true;
        }
    }
    return false;
}

/* An enemy takes the place of a dead one, once; force: also when that has happened before. */
static bool setNextEnemy(int force, int flag, int old, int no, int em_no)
{
    if (!RSF_CK(pG->room_no, flag)) {
        if (!pWork->em[old].isActive()) {
            RSF_ON(pG->room_no, flag);
            pWork->em[no].setEm(em_no, 5, true, true, true);
            setFindGanade(&pWork->em[no]);
            return true;
        }
    } else if (force == 1) {
        pWork->em[no].setEm(em_no, 5, true, true, true);
        setFindGanade(&pWork->em[no]);
        return true;
    }
    return false;
}

static void jumpDownEnd()
{
    pWork->em[13].setNoSuspend(false);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    STA_OFF(STATUS_FLAG_46);
    SceExit();
}

static void jumpDownTask()
{
    SceEventStart(true);
    STA_ON(STATUS_FLAG_46);
    pWork->em[13].setEm(0xCC, 5, true, true, true);
    setFindGanade(&pWork->em[13]);
    pWork->em[13].setNoSuspend(true);
    SceSetEventCancel(true, (void*)jumpDownEnd, NULL, -1, true);
    CamCtrl.CutCall(0x12);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    CamCtrl.CutCall(0x13);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    jumpDownEnd();
}

/* Four enemies go to and fro between two places; who comes when */
static void enemyTask()
{
    u8 pos_no[4];
    Vec round_pos[8];
    u16 time[6] = { 0 };
    Vec pos;
    u32 count;
    int no;
    u32 i;

    AreaGetCenterPos(round_pos[0], SceAtPtr(6)->area);
    AreaGetCenterPos(round_pos[1], SceAtPtr(7)->area);
    AreaGetCenterPos(round_pos[2], SceAtPtr(8)->area);
    AreaGetCenterPos(round_pos[3], SceAtPtr(9)->area);
    AreaGetCenterPos(round_pos[4], SceAtPtr(9)->area);
    AreaGetCenterPos(round_pos[5], SceAtPtr(0xA)->area);
    AreaGetCenterPos(round_pos[6], SceAtPtr(0xC)->area);
    AreaGetCenterPos(round_pos[7], SceAtPtr(0xB)->area);
    for (i = 0; i < 4; i++) {
        pos_no[i] = 1;
        pWork->em[i].setGoto(&round_pos[i * 2 + 1], 6);
    }
    count = 0;
    for (;;) {
        for (i = 0; i < 4; i++) {
            if (i == 3) {
                break;
            }
            if (pWork->em[i].ckFindPL() == true) {
                break;
            }
            if (!pWork->em[i].ckGoto()) {
                no = pos_no[i];
                if (no == 0) {
                    no = 1;
                    pos_no[i] = no;
                    pWork->em[i].setGoto(&round_pos[i * 2 + 1], 6);
                } else {
                    pos_no[i] = 0;
                    pWork->em[i].setGoto(&round_pos[i * 2], 6);
                }
            }
        }
        if (!RSF_CK(pG->room_no, RSF_LOWER_EM_SET) && Flg_ck(pG->loop_flag, 0) && ckLowerDead() == true) {
            RSF_ON(pG->room_no, RSF_LOWER_EM_SET);
            pWork->em[9].setEm(0xDC, 5, true, true, true);
            pWork->em[10].setEm(0xDD, 5, true, true, true);
            pWork->em[11].setEm(0xDE, 5, true, true, true);
            pWork->em[12].setEm(0xDF, 5, true, true, true);
            AreaGetCenterPos(pos, SceAtPtr(0xD)->area);
            pWork->em[9].setGoto(&pos, 7);
            pWork->em[10].setGoto(&pos, 7);
            pWork->em[11].setGoto(&pos, 7);
            pWork->em[12].setGoto(&pos, 7);
            pWork->em[13].setGoto(&pos, 7);
        }
        if (!RSF_CK(pG->room_no, RSF_JUMP_DOWN_DONE) && Flg_ck(pG->loop_flag, 0) && ckButton() == true) {
            RSF_ON(pG->room_no, RSF_JUMP_DOWN_DONE);
            if (pG->level >= 4) {
                SceExec(SCE_TASK_ANY, (void*)jumpDownTask, NULL, 0, SCE_PRIORITY_2, NULL);
            }
        }
        count++;
        if (count > 100) {
            count = 100;
            if (pWork->em[3].isActive() == true && Flg_ck(pG->loop_flag, 0) && !RSF_CK(pG->room_no, RSF_EM_D0_SET)) {
                RSF_ON(pG->room_no, RSF_EM_D0_SET);
                pWork->em[3].setGoto(&pPL->pos, 8);
                pWork->em[17].setEm(0xD0, 5, true, true, true);
                pWork->em[20].setEm(0xD6, 5, true, true, true);
                setFindGanade(&pWork->em[17]);
                setFindGanade(&pWork->em[20]);
                AreaGetCenterPos(pos, SceAtPtr(0xB)->area);
                pWork->em[17].setGoto(&pos, 7);
            }
        }
        if (setNextEnemy(0, RSF_EM_CF_SET, 3, 16, 0xCF) == true) {
            AreaGetCenterPos(pos, SceAtPtr(0xB)->area);
            pWork->em[16].setGoto(&pos, 7);
        }
        setNextEnemy(0, RSF_EM_D5_SET, 2, 19, 0xD5);
        if (setNextEnemy(0, RSF_EM_CF_SET, 3, 16, 0xCF)) {
            AreaGetCenterPos(pos, SceAtPtr(0xB)->area);
            pWork->em[16].setGoto(&pos, 7);
        }
        if (!RSF_CK(pG->room_no, RSF_EM_RESET_DONE) && resetEnemy(20, &time[0]) == true) {
            RSF_ON(pG->room_no, RSF_EM_RESET_DONE);
        }
        SceSleep(1);
    }
}

/* The lift goes down by a third, then the button lights up. */
static void liftDown()
{
    cObj* lift = SmdGetObjPtr(OBJ_LIFT);
    cObj* floor = SmdGetObjPtr(OBJ_LIFT_FLOOR);

    lift->be_flag |= BE_MOVE;
    floor->be_flag |= BE_MOVE;
    SmdGetObjPtr(OBJ_GEAR0)->be_flag |= BE_MOVE;
    SmdGetObjPtr(OBJ_GEAR1)->be_flag |= BE_MOVE;
    SmdGetObjPtr(OBJ_LIFT)->be_flag |= BE_MOVE;
    SmdGetObjPtr(OBJ_GEAR2)->be_flag |= BE_MOVE;
    CamCtrl.CutCall(0xE);
    pWork->lift_snd_id = SndCall(6, 5, &pWork->fall_obj->pos, 0, 0, NULL);
    int is_first = 1;
    int time = 0;
    float speed = 10.0f;
    for (u32 i = 0; i < 120; i++) {
        lift->pos.y -= speed;
        floor->pos.y -= speed;
        pWork->fall_obj->pos.y -= speed;
        SmdGetObjPtr(OBJ_CORPSE)->pos.y -= speed;
        pWork->item_obj->pos.y -= speed;
        SmdGetObjPtr(OBJ_GEAR0)->parts->ang.z += 0.035f;
        SmdGetObjPtr(OBJ_GEAR1)->parts->ang.z -= 0.035f;
        SmdGetObjPtr(OBJ_LIFT)->parts->ang.y += 0.035f;
        SmdGetObjPtr(OBJ_GEAR2)->parts->ang.x += 0.035f;
        if (is_first == 1) {
            if (!CamCtrl.IsMotionEnd()) {
                SceSleep(1);
            } else {
                is_first = 0;
                CamCtrl.CutCall(0xF);
                EstSet(NULL, -1, NULL, NULL, 1, 0x1B, 1, 4, NULL, NULL);
            }
        } else {
            time++;
            if (time == 50) {
                CamCtrl.CutCall(0xB);
                moveLever(SmdGetObjPtr(OBJ_BUTTON), button_start2, button_end2, 0, 1);
                SceSleep(15);
                EffectEspDelete(1, 3, NULL, NULL);
                EffectEspgenDelete(1, 3, NULL);
                EffectEfmDelete(1, 3, NULL);
                pWork->snd_id = SndCall(6, 0, NULL, 0, 0, NULL);
                EstSet(NULL, -1, NULL, NULL, 1, 0x17, 1, 3, NULL, NULL);
                EstSet(NULL, -1, NULL, NULL, 1, 0x19, 1, 3, NULL, NULL);
                SceSleep(35);
                CamCtrl.CutCall(0xF);
            }
            SceSleep(1);
        }
    }
    pWork->stop_snd_id = SndCall(6, 6, &pWork->fall_obj->pos, 0, 0, NULL);
    SceSleep(15);
    SceSleep(30);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
}

static void liftDown2()
{
    cObj* lift = SmdGetObjPtr(OBJ_LIFT);
    cObj* floor = SmdGetObjPtr(OBJ_LIFT_FLOOR);

    lift->be_flag |= BE_MOVE;
    floor->be_flag |= BE_MOVE;
    SmdGetObjPtr(OBJ_GEAR0)->be_flag |= BE_MOVE;
    SmdGetObjPtr(OBJ_GEAR1)->be_flag |= BE_MOVE;
    SmdGetObjPtr(OBJ_LIFT)->be_flag |= BE_MOVE;
    SmdGetObjPtr(OBJ_GEAR2)->be_flag |= BE_MOVE;
    CamCtrl.CutCall(0x10);
    EstSet(NULL, -1, NULL, NULL, 1, 0x1A, 1, 4, NULL, NULL);
    pWork->lift_snd_id = SndCall(6, 5, &pWork->fall_obj->pos, 0, 0, NULL);
    float speed = 2400.0f / 180.0f;
    while (floor->pos.y > -350.0f) {
        lift->pos.y -= speed;
        floor->pos.y -= speed;
        pWork->fall_obj->pos.y -= speed;
        SmdGetObjPtr(OBJ_CORPSE)->pos.y -= speed;
        pWork->item_obj->pos.y -= speed;
        SmdGetObjPtr(OBJ_GEAR0)->parts->ang.z += 0.035f;
        SmdGetObjPtr(OBJ_GEAR1)->parts->ang.z -= 0.035f;
        SmdGetObjPtr(OBJ_LIFT)->parts->ang.y += 0.035f;
        SmdGetObjPtr(OBJ_GEAR2)->parts->ang.x += 0.035f;
        SceSleep(1);
    }
    pWork->stop_snd_id = SndCall(6, 6, &pWork->fall_obj->pos, 0, 0, NULL);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSleep(15);
}

static void takeItem()
{
    SceAtDataReset(0x80);
    SceAtExecute(0x80);
    while (!SceAtItemFlgCk(0x80)) {
        SceSleep(1);
    }
    SceExit();
}

/* The player has the dynamite: it lies in front of the rock when he used it. */
static void itemTask()
{
    while (ItemMgr.check(ITEM_DYNAMITE) != 1) {
        SceSleep(1);
    }
    pWork->item_obj->setPos(-650.0f, 800.0f, -32100.0f);
    pWork->item_obj->be_flag |= BE_TRANS;
    RSF_ON(pG->room_no, RSF_ROCK_BROKEN);
    SceExec(SCE_TASK_ANY, (void*)bombTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

static void lookRock()
{
    SceUpCut(8, 0xC, -1, UP_CUT_ATTR_NONE);
    if (ItemMgr.num(ITEM_DYNAMITE)) {
        SubScreenOpen(SS_OPEN_ITEM, SS_ATTR_EVENT);
    }
    SceExit();
}

static void breakRock()
{
    Vec pos = { -2039.0f, 525.0f, -31894.0f };

    if (!RMF_CK(RMF_ROCK_BREAKS)) {
        RMF_ON(RMF_ROCK_BREAKS);
        EffectEspDelete(1, 2, NULL, NULL);
        EffectEspgenDelete(1, 2, NULL);
        EffectEfmDelete(1, 2, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 0x1F, 0, 0, NULL, NULL);
        SndCall(6, 8, &pos, 0, 0, NULL);
        PlWepHitCheck2(NULL, &pos, &pos, WEP_BLAST, 2, 6000.0f);
        SmdGetObjPtr(OBJ_ROCK)->be_flag &= ~BE_TRANS;
        SceAtSetEnable(0x11, false);
        SceAtSetEnable(0x12, false);
        SceAtSetEnable(0x13, false);
        SceAtSetEnable(0x14, false);
        RSF_ON(pG->room_no, RSF_ROCK_BROKEN);
        pWork->em[21].setFindPL();
        pWork->em[22].setFindPL();
        if (pWork->em[21].isActive()) {
            pWork->em[21].getPtr()->character = 0;
        }
        if (pWork->em[22].isActive()) {
            pWork->em[22].getPtr()->character = 0;
        }
        SceExit();
    }
}

static void bombTask()
{
    Vec pos = { -2039.0f, 525.0f, -31894.0f };

    SceAtSetEnable(0x11, false);
    SndCall(6, 7, &pos, 0, 0, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 0x1D, 1, 2, NULL, NULL);
    SceSleep(150);
    pWork->item_obj->be_flag &= ~BE_TRANS;
    breakRock();
    SceExit();
}

/* The music of a fight, as long as an enemy knows where the player is */
static void bgmTask()
{
    int on = 0;
    u32 str_id = 0;

    for (;;) {
        if (SceCkFindPL(NULL) == true) {
            if (on == 0) {
                str_id = SndStrReq(0, 0x10, 3, 0, 0, 0.0f);
                on = 1;
            }
        } else if (on == 1) {
            SndStrReq(str_id, 4, 600, 0);
            on = 0;
        }
        SceSleep(1);
    }
}
