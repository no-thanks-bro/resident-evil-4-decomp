/* Room 11b: the shore in the rain where the boat lands */
#include "new.h"
#include "noname.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "TexRender.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em.h"
#include "em_set.h"
#include "em_wrap.h"
#include "est.h"
#include "event.h"
#include "flr_at.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "math.h"
#include "model.h"
#include "obj1c.h"
#include "player.h"
#include "ps2snd.h"
#include "rnd.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"
#include "st1.h"

/* What the game remembers of this room. */
enum R11B_SAVE_FLAG {
    RSF_EVENT_S00_DONE = 0,
    RSF_EM_SCENE_STARTED = 1,
    RSF_BOAT_FAR = 2,                /* the boat was left at the other shore */
    RSF_EM_3E_SET = 3,
    RSF_EM_3F_SET = 4,
    RSF_NEXT_EM_SET = 5,             /* both of them */
    RSF_EM_SCENE_DONE = 6,
    RSF_SHORE_EM_DEAD = 7            /* one for each of the eight at the shore */
};

struct R11B_WORK {
    cEm* em[7];                      /* 0x00: of the scene in which they come */
    cEm* em_next[2];                 /* 0x1C: come when the first ones are dead */
    cEm* boat;                       /* 0x24 */
    TexRenderMng* tex_render[2];     /* 0x28 */
    u8 field_0x30[0x100];            /* 0x30 */
    cEmWrap em_shore[8];             /* 0x130 */
    u8 field_0x190[0x30];            /* 0x190 */
};

static R11B_WORK* pWork;

void R11bEmSet();
static void waitTask();
static void lightningOn();
static void lightningOff();
static void thunderTask();
static void setEmAlive();
static void emSceneEnd();
static void emSceneTask();
static void evt00Task();
static void bgmTask();
void Evt_R11BS00_Func(Event* evt, u32 no);
static void boatTask();

static const AtEffInfo eff_info = {
    1, 1, 0x2C, 1, 0x2F, 1, 0x2E, 1, 0x2D, 1, 0x20, 1, 0x20, 1, 0x2B, 1, 0x2F
};

void R11bInit()
{
    SceExec(SCE_TASK_ANY, (void*)boatTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SCF_ON(SCENARIO_FLAG_1C);
    SCF_ON(SCENARIO_FLAG_1E);
    SCF_ON(SCENARIO_FLAG_27);
    Flg_off(pG->door_flag, 0x18);
    Flg_off(pG->door_flag, 0x1E);
    Flg_off(pG->door_flag, 0x23);
    pWork = (R11B_WORK*)mem_calloc(sizeof(R11B_WORK), NULL, 0, true, 13, 16);
    EatMgr.registEffInfo(EAT_EFFECT_TYPE_WATER, &eff_info);
    SceExec(SCE_TASK_ANY, (void*)thunderTask, NULL, 0, SCE_PRIORITY_2, NULL);
    EvtMgr.SetFunc("evt_r11bs00_func", (u32)Evt_R11BS00_Func);
    EstSet(pPL, -1, NULL, NULL, 3, 2, 0x800, 0, NULL, NULL);
    EstSet(pPL, -1, NULL, NULL, 1, 2, 0x800, 0, NULL, NULL);
    STA_ON(STATUS_FLAG_35);
    if (RSF_CK(pG->room_no, RSF_EVENT_S00_DONE)) {
        SceExec(SCE_TASK_ANY, (void*)waitTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    EM_LIST* list = &pG->em_list[0x3C];
    list->set_no = 0;
    if (pG->room_no_old == 0x10D && !SYS_CK(SYSTEM_FLAG_17)) {
        Vec pos = { 141127.0f, -1299.0f, -57107.0f };
        Vec ang = { 0.0f, -0.68f, 0.0f };

        list->set_no = 1;
        pWork->boat = EmSetFromList2(0x3C, 0);
        pG->room_no_old = 0x11B;
        pWork->boat->setPos(pos);
        pWork->boat->setAng(ang);
    } else {
        pWork->boat = EmSetFromList2(0x3C, 0);
        list->set_no = 1;
        if (!RSF_CK(pG->room_no, RSF_BOAT_FAR)) {
            Vec pos = { 127560.0f, -1300.0f, 149100.0f };
            Vec ang = { 0.0f, 3.089821f, 0.0f };

            pWork->boat->setPos(pos);
            pWork->boat->setAng(ang);
            if (!RSF_CK(pG->room_no, RSF_EVENT_S00_DONE)) {
                RSF_ON(pG->room_no, RSF_EVENT_S00_DONE);
                SceExec(SCE_TASK_ANY, (void*)evt00Task, NULL, 0, SCE_PRIORITY_2, NULL);
            }
        }
    }
    if (pG->room_no_old == 0x11A) {
        RSF_ON(pG->room_no, RSF_EM_SCENE_STARTED);
        RSF_ON(pG->room_no, RSF_EM_SCENE_DONE);
        setEmAlive();
    }
    if (!RSF_CK(pG->room_no, RSF_EM_SCENE_STARTED)) {
        SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)emSceneTask, NULL, 1);
        SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 2, SCE_PRIORITY_2, NULL);
    }
    Vec pos;
    Vec ang;
    cObj1c* obj;
    pos.x = 60782.0f;
    pos.y = -1300.0f;
    pos.z = 45761.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    obj = SetFloatIsland(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), &pos, &ang);
    if (obj) {
        obj->sca.x = 1.5f;
        obj->sca.y = 1.5f;
        obj->sca.z = 1.5f;
        obj->setMotion(DataAdr(pG->room_data, 33), DataAdr(pG->room_data, 34), DataAdr(pG->room_data, 35),
                       DataAdr(pG->room_data, 36));
    }
    pos.x = 12708.0f;
    pos.y = -1300.0f;
    pos.z = 33719.0f;
    ang.x = 0.0f;
    ang.y = PI;
    ang.z = 0.0f;
    obj = SetFloatIsland(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), &pos, &ang);
    if (obj) {
        obj->sca.x = 2.0f;
        obj->sca.y = 2.0f;
        obj->sca.z = 2.0f;
        obj->setMotion(DataAdr(pG->room_data, 33), DataAdr(pG->room_data, 34), DataAdr(pG->room_data, 35),
                       DataAdr(pG->room_data, 36));
    }
    pos.x = 412.0f;
    pos.y = -1300.0f;
    pos.z = 64963.0f;
    ang.x = 0.0f;
    ang.y = PI / 2.0f;
    ang.z = 0.0f;
    obj = SetFloatIsland(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), &pos, &ang);
    if (obj) {
        obj->sca.x = 1.7f;
        obj->sca.y = 1.7f;
        obj->sca.z = 1.7f;
        obj->setMotion(DataAdr(pG->room_data, 33), DataAdr(pG->room_data, 34), DataAdr(pG->room_data, 35),
                       DataAdr(pG->room_data, 36));
    }
    pos.x = 53338.0f;
    pos.y = -1300.0f;
    pos.z = 70475.0f;
    ang.x = 0.0f;
    ang.y = PI / 4.0f;
    ang.z = 0.0f;
    obj = SetFloatIsland(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), &pos, &ang);
    if (obj) {
        obj->sca.x = 1.5f;
        obj->sca.y = 1.5f;
        obj->sca.z = 1.5f;
        obj->setMotion(DataAdr(pG->room_data, 33), DataAdr(pG->room_data, 34), DataAdr(pG->room_data, 35),
                       DataAdr(pG->room_data, 36));
    }
    TexRenderInit(&pWork->tex_render[0], 0xE0, RTX_REPTYPE_2);
    TexRenderInit(&pWork->tex_render[1], 0xE0, RTX_REPTYPE_2);
    FlrAtSetDefVal(0, 0, 3);
    pWork->em_shore[0].setPtr(0x53, -1, false);
    pWork->em_shore[1].setPtr(0x54, -1, false);
    pWork->em_shore[2].setPtr(0x55, -1, false);
    pWork->em_shore[3].setPtr(0x56, -1, false);
    pWork->em_shore[4].setPtr(0x57, -1, false);
    pWork->em_shore[5].setPtr(0x58, -1, false);
    pWork->em_shore[6].setPtr(0x59, -1, false);
    pWork->em_shore[7].setPtr(0x5A, -1, false);
    SceExec(SCE_TASK_ANY, (void*)R11bEmSet, NULL, 0, SCE_PRIORITY_2, NULL);
}

void R11bMain()
{
}

void R11bEmSet()
{
    SceSleep(2);
    for (;;) {
        int em_no[8] = { 0, 1, 2, 3, 4, 5, 6, 7 };
        int flag_no[8] = {
            RSF_SHORE_EM_DEAD, RSF_SHORE_EM_DEAD + 1, RSF_SHORE_EM_DEAD + 2, RSF_SHORE_EM_DEAD + 3,
            RSF_SHORE_EM_DEAD + 4, RSF_SHORE_EM_DEAD + 5, RSF_SHORE_EM_DEAD + 6, RSF_SHORE_EM_DEAD + 7
        };

        for (int i = 0; i < 8; i++) {
            if (!RSF_CK(pG->room_no, flag_no[i])) {
                if (pWork->em_shore[em_no[i]].isAlive()) {
                    if (Flg_ck(pG->loop_flag, 1)) {
                        pWork->em_shore[em_no[i]].setMove(true);
                        pWork->em_shore[em_no[i]].setTrans(true);
                    } else {
                        pWork->em_shore[em_no[i]].setMove(false);
                        pWork->em_shore[em_no[i]].setTrans(false);
                    }
                    if (pWork->em_shore[em_no[i]].getHp() <= 0) {
                        RSF_ON(pG->room_no, flag_no[i]);
                    }
                }
            }
        }
        if (RSF_CK(pG->room_no, RSF_EM_SCENE_DONE) && !RSF_CK(pG->room_no, RSF_NEXT_EM_SET) &&
            Flg_ck(pG->loop_flag, 2) && SceCountEmAlive(0x22, 0x22) < 2) {
            if (!RSF_CK(pG->room_no, RSF_EM_3E_SET)) {
                RSF_ON(pG->room_no, RSF_EM_3E_SET);
                pWork->em_next[0] = EmSetFromList2(0x3E, 1);
            } else if (!RSF_CK(pG->room_no, RSF_EM_3F_SET)) {
                RSF_ON(pG->room_no, RSF_EM_3F_SET);
                RSF_ON(pG->room_no, RSF_NEXT_EM_SET);
                pWork->em_next[1] = EmSetFromList2(0x3F, 1);
            }
        }
        SceSleep(1);
    }
}

static void waitTask()
{
    SceSleep(1);
    SceExit();
}

static void lightningOn()
{
    SmdGetObjPtr(0x2B)->model_info->color.r = 0xDA;
    SmdGetObjPtr(0x2B)->model_info->color.g = 0xF1;
    SmdGetObjPtr(0x2B)->model_info->color.b = 0xFF;
}

static void lightningOff()
{
    SmdGetObjPtr(0x2B)->model_info->color.r = 0x18;
    SmdGetObjPtr(0x2B)->model_info->color.g = 0x19;
    SmdGetObjPtr(0x2B)->model_info->color.b = 0x1A;
}

static void thunderTask()
{
    SceSleep(1);
    int wait = (u8)(Rnd() % 30) * 5 + 90;
    EffSetToolStateCallBack(0, lightningOn, lightningOff);
    for (;;) {
        if (wait == 0) {
            EstSet(NULL, -1, NULL, NULL, 1, 4, 1, 0, NULL, NULL);
            wait = (u8)(Rnd() % 30) * 5 + 90;
            SceSndCallThunder();
        }
        wait--;
        SceSleep(1);
    }
}

static void setEmAlive()
{
    EM_LIST* list;

    list = &pG->em_list[0x40];
    list->flag = 1;
    list->set_no = 0;
    list->pos_x = -5972;
    list->pos_y = 267;
    list->pos_z = -1348;
    list->em_flag |= 0x40000000;
    list = &pG->em_list[0x41];
    list->flag = 1;
    list->set_no = 0;
    list->pos_x = -5582;
    list->pos_y = 394;
    list->pos_z = -1958;
    list = &pG->em_list[0x3E];
    list->flag = 1;
    list->set_no = 0;
    list->pos_x = -6060;
    list->pos_y = 386;
    list->pos_z = -2616;
    list = &pG->em_list[0x3F];
    list->flag = 1;
    list->set_no = 0;
    list->pos_x = -6440;
    list->pos_y = 375;
    list->pos_z = -2932;
}

static void emSceneEnd()
{
    setEmAlive();
    EmMgr.destroy(pWork->em[0]);
    EmMgr.destroy(pWork->em[1]);
    EmMgr.destroy(pWork->em[2]);
    EmMgr.destroy(pWork->em[3]);
    EmMgr.destroy(pWork->em[4]);
    EmMgr.destroy(pWork->em[5]);
    EmMgr.destroy(pWork->em[6]);
    pWork->em[0] = EmSetFromList2(0x40, 1);
    pWork->em[1] = EmSetFromList2(0x41, 1);
    EffectEspDelete(1, 2, NULL, NULL);
    EffectEspgenDelete(1, 2, NULL);
    EffectEfmDelete(1, 2, NULL);
    RSF_ON(pG->room_no, RSF_EM_SCENE_DONE);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

static void emSceneTask()
{
    if (!RSF_CK(pG->room_no, RSF_EM_SCENE_STARTED)) {
        RSF_ON(pG->room_no, RSF_EM_SCENE_STARTED);
        pWork->em[0] = EmSetFromList2(0x40, 1);
        pWork->em[1] = EmSetFromList2(0x41, 1);
        pWork->em[2] = EmSetFromList2(0x42, 1);
        pWork->em[3] = EmSetFromList2(0x43, 1);
        pWork->em[4] = EmSetFromList2(0x44, 1);
        pWork->em[5] = EmSetFromList2(0x45, 1);
        pWork->em[6] = EmSetFromList2(0x46, 1);
        pWork->em[0]->setNoSuspend(1);
        pWork->em[1]->setNoSuspend(1);
        pWork->em[2]->setNoSuspend(1);
        pWork->em[3]->setNoSuspend(1);
        pWork->em[4]->setNoSuspend(1);
        pWork->em[5]->setNoSuspend(1);
        pWork->em[6]->setNoSuspend(1);
        SceEventStart(false);
        SndStrReq(1, 0x24, 0x80000003, 0, 0, 0.0f);
        pPL->setNoSuspend(1);
        pPL->setPos(-60735.0f, 2008.0f, -8455.0f);
        pPL->setAng(0.0f, 2.64f, 0.0f);
        EstSet(pWork->em[0], -1, NULL, NULL, 1, 10, 1, 2, NULL, NULL);
        EstSet(pWork->em[1], -1, NULL, NULL, 1, 10, 1, 2, NULL, NULL);
        EstSet(pWork->em[2], -1, NULL, NULL, 1, 10, 1, 2, NULL, NULL);
        EstSet(pWork->em[3], -1, NULL, NULL, 1, 10, 1, 2, NULL, NULL);
        EstSet(pWork->em[4], -1, NULL, NULL, 1, 10, 1, 2, NULL, NULL);
        EstSet(pWork->em[5], -1, NULL, NULL, 1, 10, 1, 2, NULL, NULL);
        EstSet(pWork->em[6], -1, NULL, NULL, 1, 10, 1, 2, NULL, NULL);
        SceSetEventCancel(true, (void*)emSceneEnd, NULL, -1, true);
        CamCtrl.CutCall(3);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        CamCtrl.CutCall(4);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        CamCtrl.CutCall(5);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        CamCtrl.CutCall(6);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        SceSetEventCancel(false, NULL, NULL, -1, true);
        emSceneEnd();
    }
}

static void evt00Task()
{
    SceSleep(1);
    SYS_ON(SYSTEM_FLAG_15);
    bool skip = SYS_CK(SYSTEM_FLAG_19);
    STA_ON(STATUS_FLAG_34);
    if (!SYS_CK(SYSTEM_FLAG_19)) {
        EvtMgr.EvtReadExec("event/evd/r11bs00.evd", 0, 0);
        EvtMgr.EvtPosSet(127515.0f, -175.002f, 170902.0f, -1.33523f);
    }
    SYS_OFF(SYSTEM_FLAG_15);
    STA_OFF(STATUS_FLAG_34);
    SndBgmTblSet(0x11B, 1);
    SceExec(SCE_TASK_ANY, (void*)waitTask, NULL, 0, SCE_PRIORITY_2, NULL);
    if (!skip) {
        OpeSetOpenTerm((OpeMdtNo)8, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    }
    if (SYS_CK(SYSTEM_FLAG_19)) {
        SndRoomBgmStart(0, 30);
    }
    SceExit();
}

static void bgmTask()
{
    if (RSF_CK(pG->room_no, RSF_EM_SCENE_STARTED)) {
        SceExit();
    }
    while (!RSF_CK(pG->room_no, RSF_EM_SCENE_STARTED)) {
        SceSleep(1);
    }
    SndRoomStrStart(1, 0, true);
    SceSleep(30);
    for (;;) {
        int count = 0;

        for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
            cEm* em = EmMgr.fastAt(i);

            if (em->id == 0x22 && em->hp > 0) {
                count += em->isAlive();
            }
        }
        if (count == 0 || STA_CK(STATUS_FLAG_2A)) {
            break;
        }
        SceSleep(1);
    }
    SndRoomStrStop(3);
    SceExit();
}

void Evt_R11BS00_Func(Event* evt, u32 no)
{
}

/* Keeps where the boat was left: here or at the other shore. */
static void boatTask()
{
    bool ride = STA_CK(STATUS_FLAG_2A);

    for (;;) {
        if (ride) {
            if (!STA_CK(STATUS_FLAG_2A)) {
                Vec pos = pWork->boat->pos;
                Vec far_pos = { -49902.0f, -700.0f, 22743.0f };
                Vec near_pos = { 126064.0f, -700.0f, 148628.0f };

                ride = false;
                if (SQ_DIST_XZ(&pos, &far_pos) < SQ_DIST_XZ(&pos, &near_pos)) {
                    RSF_ON(pG->room_no, RSF_BOAT_FAR);
                } else {
                    RSF_OFF(pG->room_no, RSF_BOAT_FAR);
                }
            }
        } else if (STA_CK(STATUS_FLAG_2A)) {
            ride = true;
        }
        SceSleep(1);
    }
}
