/* Room 204: the gate that the enemies let down when they have seen the player */
#include "noname.h"
#include "flag_rsf.h"
#include "light.h"
#include "EtcModel.h"
#include "TexRender.h"
#include "act_btn.h"
#include "area.h"
#include "cam_ctrl.h"
#include "em.h"
#include "em_barred.h"
#include "em_set.h"
#include "em_switch.h"
#include "em_wrap.h"
#include "eff_sys.h"
#include "est.h"
#include "event.h"
#include "global.h"
#include "main_mem.h"
#include "math.h"
#include "motion.h"
#include "obj00.h"
#include "sscrn.h"
#include "obj_wep.h"
#include "pad.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "read.h"
#include "room.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "stage.h"
#include "vu0math.h"

/* What the game remembers of this room. */
enum R204_SAVE_FLAG {
    RSF_EVENT_S00_DONE = 0,
    RSF_VIEW_DONE = 1,
    RSF_FOUND = 2,
    RSF_BOX_OPEN_0 = 3,
    RSF_BOX_OPEN_1 = 4,
    RSF_SHELF_OPEN = 5,
    RSF_SWITCH_USED = 6,
    RSF_TERM_OPENED = 7,
    RSF_GATE_DOWN = 8,
    RSF_BARRED_OPEN = 9
};

/* What holds until the player leaves. */
enum R204_ROOM_FLAG {
    RMF_BARRED_SEEN = 0,             /* somebody has opened the way: they run to it */
    RMF_FOUND_NOW = 1,
    RMF_GATE_FALLS = 2,
    RMF_ALL_THROUGH = 3,
    RMF_GATE_SHOWN = 4
};

enum { R204_EM_NUM = 11, R204_EM_MAX = 88, R204_LIST_TOP = 0x4A };

struct R204_WORK {
    cObj* rope[2];                   /* 0x000: the two ropes across the hall */
    cEmSwitch* sw;                   /* 0x008 */
    cEmBarred* barred0;              /* 0x00C: opened by the switch */
    cEmBarred* barred1;              /* 0x010 */
    cEmWrap em[R204_EM_MAX];         /* 0x014 */
    TexRenderMng* tex_render;        /* 0x434 */
    u32 time;                        /* 0x438: since the enemies have seen the player */
    cObj* torch[R204_EM_MAX];        /* 0x43C: what they hold in their hands */
    u8 core_kind[R204_EM_MAX];       /* 0x59C: its effect */
    int near_time;                   /* 0x5F4: how long the player has stood near them */
    u32 str_no;                      /* 0x5F8: their prayer */
};

static TEXBLEND_TBL tex_blend;
static R204_WORK* pWork;

static void roomExit();
static void roomSetup();
static void openBox(int no);
static void setOpenedBox(int no);
static void shelfFirst();
static void shelfOpen();
static void openLidZ(cObj* lid, int is_opened);
static void openLidX(cObj* lid, int is_opened);
static void openShelf(int is_opened);
static void viewEnd();
static void viewTask();
static void enemyTask();
static void gateTask();
static void rope0();
static void rope1();
static void eventTask();
static void operatorTask();
void Evt_R204S00_Func(Event* evt, u32 arg1);
static void torchTask();
static void switchTask();

static const Vec rope_pos0 = { 5437.0f, 6027.0f, -11079.0f };
static const Vec rope_pos1 = { -5114.0f, 6027.0f, -20975.0f };
static const Vec rope_ang0 = { 0.0f, -PI / 2.0f, 0.0f };
static const Vec rope_ang1 = { 0.0f, PI / 2.0f, 0.0f };
static const Vec rope_ofs = { 0.0f, 5826.0f, 5610.0f };

#define GATE_HEIGHT 5300.0f

void R204Init()
{
    pWork = (R204_WORK*)mem_calloc(sizeof(R204_WORK), NULL, 0, true, 13, 16);
    EvtMgr.SetFunc("evt_r204s00_func", (u32)Evt_R204S00_Func);
    SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)eventTask, NULL, 1);
    if (RSF_CK(pG->room_no, RSF_EVENT_S00_DONE) && !RSF_CK(pG->room_no, RSF_TERM_OPENED)) {
        SceExec(SCE_TASK_ANY, (void*)operatorTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    getRoomEtcSwitch(8, &pWork->sw, 1);
    getRoomEtcBarred(11, &pWork->barred0, 1);
    getRoomEtcBarred(6, &pWork->barred1, 1);
    if (pWork->sw && pWork->barred0) {
        pWork->sw->setBarred(pWork->barred0);
        pWork->sw->setBarred2nd(pWork->barred1);
        pWork->sw->setOpenOnly();
        if (RSF_CK(pG->room_no, RSF_BARRED_OPEN)) {
            pWork->sw->setOpened();
            pWork->barred0->setOpened();
            pWork->barred1->setOpened();
        } else {
            pWork->sw->setClosed();
            pWork->barred0->setClosed();
            pWork->barred1->setClosed();
        }
    }
    {
        Mtx mtx;
        Vec pos;

        low_RotMatrix(mtx, rope_ang0);
        PSMTXMultVec(mtx, &rope_ofs, &pos);
        PSVECAdd(&rope_pos0, &pos, &pos);
        pWork->rope[0] = SetObjSmd(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), pos, rope_ang0, 16, true);
        pWork->rope[0]->be_flag |= BE_NO_CLIP;
    }
    {
        Mtx mtx;
        Vec pos;

        low_RotMatrix(mtx, rope_ang1);
        PSMTXMultVec(mtx, &rope_ofs, &pos);
        PSVECAdd(&rope_pos1, &pos, &pos);
        pWork->rope[1] = SetObjSmd(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), pos, rope_ang1, 16, true);
        pWork->rope[1]->be_flag |= BE_NO_CLIP;
    }
    SceAtDataSet_exec(5, SCE_LEVEL_ANY, 0, (void*)rope0, NULL, 1);
    SceAtDataSet_exec(6, SCE_LEVEL_ANY, 0, (void*)rope1, NULL, 1);
    if ((pG->room_no_old == 0x205 && pG->part == 1) || DebugTrg(1)) {
        SCF_ON(SCENARIO_FLAG_2D);
        readEmList(1);
        if (!RSF_CK(pG->room_no, RSF_VIEW_DONE)) {
            SceExec(SCE_TASK_ANY, (void*)viewTask, NULL, 0, SCE_PRIORITY_2, NULL);
        }
        RSF_ON(pG->room_no, RSF_VIEW_DONE);
    }
    if (RSF_CK(pG->room_no, RSF_VIEW_DONE)) {
        if (pG->room_no_old == 0x205 && pG->part == 0) {
            RSF_ON(pG->room_no, RSF_FOUND);
            for (u32 i = 0; i < R204_EM_NUM; i++) {
                pG->em_list[i + R204_LIST_TOP].flag &= ~0x1;
            }
        }
        if (!RSF_CK(pG->room_no, RSF_FOUND)) {
            pWork->str_no = SndStrReq(1, 0x32, 0x80000003, 0, 0, 0.0f);
            SceExec(SCE_TASK_ANY, (void*)torchTask, NULL, 0, SCE_PRIORITY_2, NULL);
            for (u32 i = 0; i < R204_EM_NUM; i++) {
                if (i == 5 || i == 9) {
                    continue;
                }
                pWork->em[i].setEm(i + R204_LIST_TOP, 3, false, true, true);
                if (pWork->em[i].isAlive() == true) {
                    Vec ofs = { 0.0f, 10.0f, 179.0f };
                    Vec ang = { RAD(-10.0f), 0.0f, 0.0f };

                    if (i == 7) {
                        pWork->torch[7] = SetObj00(DataAdr(pG->room_data, 45), DataAdr(pG->room_data, 46), &ofs, &ang);
                        pWork->torch[7]->setNoSuspend(1);
                        OyaSetObj00(pWork->torch[7], pWork->em[7].getPtr(), 2);
                        pWork->core_kind[7] = EspPullCoreKind();
                        EstSet(pWork->torch[7], 0xFFFFFFFF, NULL, NULL, 0, 0x2D, 0x801, pWork->core_kind[7], NULL, NULL);
                    } else {
                        pWork->torch[i] = SetObj00(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &ofs, &ang);
                        pWork->torch[i]->setNoSuspend(1);
                        OyaSetObj00(pWork->torch[i], pWork->em[i].getPtr(), 2);
                        pWork->core_kind[i] = EspPullCoreKind();
                        EstSet(pWork->torch[i], 0xFFFFFFFF, NULL, NULL, 1, 0x1F, 0x801, pWork->core_kind[i], NULL, NULL);
                    }
                }
                if (i + R204_LIST_TOP == 0x51) {
                    pWork->em[i].motionSet(DataAdr(pG->room_data, 43), 0, 0, 5, 0);
                } else {
                    pWork->em[i].motionSet(DataAdr(pG->room_data, 44), 0, 0, 5, 0);
                }
            }
        }
        SmdSetTrans(0x14, 1);
        SmdSetTrans(0x17, 1);
        SmdSetTrans(0x18, 1);
        SceAtSetEnable(7, true);
        SceAtSetEnable(9, true);
        SceAtSetEnable(0xA, true);
        SceAtSetEnable(0xB, true);
        SceAtSetEnable(0x1A, true);
        SceAtSetEnable(0x10, false);
        SmdSetTrans(0x3A, 0);
        SmdSetTrans(0x3B, 0);
        SceAtSetEnable(0x12, false);
        SceAtSetEnable(0x13, false);
        SmdGetObjPtr(0x1C)->be_flag |= BE_MOVE;
        SmdGetObjPtr(0x1C)->ang.y = -2.72f;
        SceAtSetEnable(0xD, false);
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 1, 1, 0, NULL, NULL);
        SmdSetTrans(0x3C, 0);
        SmdSetTrans(0x3D, 1);
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 4, 1, 0, NULL, NULL);
    } else {
        SmdSetTrans(0x14, 0);
        SmdSetTrans(0x17, 0);
        SmdSetTrans(0x18, 0);
        SceAtSetEnable(7, false);
        SceAtSetEnable(9, false);
        SceAtSetEnable(0xA, false);
        SceAtSetEnable(0xB, false);
        SceAtSetEnable(0x1A, false);
        SmdSetTrans(0x3A, 1);
        SmdSetTrans(0x3B, 1);
        SceAtSetEnable(0x12, true);
        SceAtSetEnable(0x13, true);
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 2, 1, 0, NULL, NULL);
        SceAtSetEnable(0xD, true);
        SmdSetTrans(0x3C, 1);
        SmdSetTrans(0x3D, 0);
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 3, 1, 0, NULL, NULL);
    }
    if (pG->em_list_no == 3) {
        cEm* em0 = NULL;
        cEm* em1;

        if (Flg_ck(pG->em_die_flag[2], 85)) {
            EmListSetAlive(89, false);
        } else {
            em0 = setEm(89, -1, true, true, true);
        }
        em1 = setEm(85, -1, true, true, true);
        if (RSF_CK(pG->room_no, RSF_VIEW_DONE)) {
            if (em0 && em0->isAlive() == true) {
                EmMgr.destroy(em0);
            }
            SCF_ON(SCENARIO_FLAG_58);
            Flg_on(pG->door_flag, 84);
        } else {
            if (em1 && em1->isAlive() == true) {
                EmMgr.destroy(em1);
            }
        }
    }
    if (SCF_CK(SCENARIO_FLAG_23)) {
        SceAtSetEnable(0x11, false);
    }
    roomSetup();
    if (!RSF_CK(pG->room_no, RSF_EVENT_S00_DONE)) {
        EmReadSearch(0x14, NULL, 0);
    }
    if (SYS_CK(SYSTEM_FLAG_17) && RSF_CK(pG->room_no, RSF_GATE_DOWN)) {
        SceAtSetEnable(0xF, true);
        SmdGetObjPtr(0x39)->be_flag |= BE_MOVE;
        SmdGetObjPtr(0x39)->pos.y = 0.0f;
    } else {
        SmdGetObjPtr(0x39)->be_flag |= BE_MOVE;
        SmdGetObjPtr(0x39)->pos.y = GATE_HEIGHT;
        SceAtSetEnable(0xF, false);
    }
    SceSetRoomExitFunc((void*)roomExit, NULL);
    SceExec(SCE_TASK_ANY, (void*)enemyTask, NULL, 0, SCE_PRIORITY_2, NULL);
}

static void roomExit()
{
    RSF_OFF(pG->room_no, RSF_GATE_DOWN);
}

static void roomSetup()
{
    TEXBLEND_TBL* tbl = &tex_blend;

    if (GetTexRenderMgr(&pWork->tex_render)) {
        tbl->num = 1;
        tbl->field_0x01 = 0;
        tbl->tex[0].no = 0xF7;
        tbl->tex[0].render_no = pWork->tex_render->no;
        pWork->tex_render->type = RTX_REPTYPE_1;
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 0, pWork->tex_render->est_flag | 1, 0, NULL, NULL);
    }
    cObj* obj = SmdGetObjPtr(0x18);
    obj->model_info->setTexBlendTbl(tbl);
    obj->model_info->setBlendRatio(0xFF);
    obj->model_info->setBlendType(TEXANM_BLND_TYPE_2);
    SceAtLinkEtcDead(8, 0x2B, 1);
    SceAtLinkEtcDead(0x16, 2, 1);
    SceSetItemEvent(8, 0x88, RSF_BOX_OPEN_0, 5, (void*)openBox, (void*)setOpenedBox, NULL, false);
    SceSetItemEvent(0x16, 0x81, RSF_BOX_OPEN_1, 6, (void*)openBox, (void*)setOpenedBox, (void*)1, false);
    SceSetItemEvent(0x17, 0x87, RSF_SHELF_OPEN, 7, (void*)shelfFirst, (void*)shelfOpen, NULL, false);
}

void R204Main()
{
    if (RSF_CK(pG->room_no, RSF_VIEW_DONE)) {
        if (!RMF_CK(RMF_BARRED_SEEN) && pWork->barred1->ckOpen() == true) {
            RMF_ON(RMF_BARRED_SEEN);
            if (RSF_CK(pG->room_no, RSF_GATE_DOWN)) {
                for (u32 i = 0; i < R204_EM_NUM; i++) {
                    pWork->em[i].setFindPL();
                }
                Vec pos = { -8927.0f, 6000.0f, -20216.0f };
                pWork->em[0].setGoto(&pos, 12);
                pWork->em[2].setGoto(&pos, 12);
                pWork->em[4].setGoto(&pos, 12);
                pWork->em[6].setGoto(&pos, 12);
                pWork->em[8].setGoto(&pos, 12);
                pWork->em[9].setGoto(&pos, 12);
            }
        }
        if (!RMF_CK(RMF_FOUND_NOW) && !RSF_CK(pG->room_no, RSF_FOUND)) {
            if (Flg_ck(pG->loop_flag, 1)) {
                pWork->near_time++;
                if (pWork->near_time == 270) {
                    Flg_on(pG->loop_flag, 0);
                }
            } else {
                pWork->near_time = 0;
            }
            if (SceCkFindPL(NULL) == true || Flg_ck(pG->loop_flag, 0) || STA_CK(STATUS_FLAG_08)) {
                RMF_ON(RMF_FOUND_NOW);
                RSF_ON(pG->room_no, RSF_FOUND);
                pWork->time = 1;
                SndStrReq(pWork->str_no, 4, 200, 0);
                for (u32 i = 0; i < R204_EM_NUM; i++) {
                    pG->em_list[i + R204_LIST_TOP].flag &= ~0x1;
                }
            }
        }
    }
    if (!RSF_CK(pG->room_no, RSF_SWITCH_USED)) {
        if (pWork->sw->ckSwitch() == 1 || DebugTrg(0)) {
            RSF_ON(pG->room_no, RSF_SWITCH_USED);
            SceExec(SCE_TASK_ANY, (void*)switchTask, NULL, 0, SCE_PRIORITY_2, NULL);
        }
    }
}

static void openBox(int no)
{
    if (no == 0) {
        openLidZ(SmdGetObjPtr(0x36), false);
    }
    if (no == 1) {
        openLidX(SmdGetObjPtr(0x37), false);
    }
}

static void setOpenedBox(int no)
{
    if (no == 0) {
        openLidZ(SmdGetObjPtr(0x36), true);
    }
    if (no == 1) {
        openLidX(SmdGetObjPtr(0x37), true);
    }
    SceExit();
}

static void shelfFirst()
{
    openShelf(false);
}

static void shelfOpen()
{
    openShelf(true);
    SceExit();
}

static void openLidZ(cObj* lid, int is_opened)
{
    if (is_opened == false) {
        SndCall(6, 0x5B, &lid->pos, 0, 0, NULL);
    }
    lid->be_flag |= BE_MOVE;
    if (is_opened == true) {
        lid->ang.z = -1.73f;
        return;
    }
    if (is_opened == false) {
        SndCall(6, 1, NULL, 0, 0, NULL);
    }
    for (;;) {
        lid->ang.z += -0.05f;
        if (lid->ang.z < -1.73f) {
            lid->ang.z = -1.73f;
            break;
        }
        SceSleep(1);
    }
}

static void openLidX(cObj* lid, int is_opened)
{
    if (is_opened == false) {
        SndCall(6, 0x5B, &lid->pos, 0, 0, NULL);
    }
    lid->be_flag |= BE_MOVE;
    if (is_opened == true) {
        lid->ang.x = -1.73f;
        return;
    }
    if (is_opened == false) {
        SndCall(6, 1, NULL, 0, 0, NULL);
    }
    for (;;) {
        lid->ang.x += -0.05f;
        if (lid->ang.x < -1.73f) {
            lid->ang.x = -1.73f;
            break;
        }
        SceSleep(1);
    }
}

static void openShelf(int is_opened)
{
    cObj* left = SmdGetObjPtr(0x34);
    cObj* right = SmdGetObjPtr(0x35);

    left->be_flag |= BE_MOVE;
    right->be_flag |= BE_MOVE;
    if (is_opened == false) {
        SndCall(6, 1, NULL, 0, 0, NULL);
    }
    if (is_opened == true) {
        left->ang.y = -2.83f;
        right->ang.y = 2.83f;
        return;
    }
    for (;;) {
        left->ang.y += -0.09f;
        right->ang.y -= -0.09f;
        if (left->ang.y < -2.83f) {
            left->ang.y = -2.83f;
            right->ang.y = 2.83f;
            break;
        }
        SceSleep(1);
    }
}

static void viewEnd()
{
    CamCtrl.Comeback(0);
    SceUpCutEnd();
    SPF_OFF(STOP_FLAG_03);
    SPF_OFF(STOP_FLAG_00);
    for (u32 i = 0; i < R204_EM_NUM; i++) {
        pWork->em[i].setNoSuspend(false);
    }
    SceExit();
}

/* The view of the praying enemies when the player comes in from above */
static void viewTask()
{
    for (u32 i = 0; i < R204_EM_NUM; i++) {
        pWork->em[i].setNoSuspend(true);
    }
    SceUpCutStart();
    STA_OFF(STATUS_FLAG_23);
    SPF_ON(STOP_FLAG_03);
    KeyStop(0x540EFCF1000);
    SceSetEventCancel(true, (void*)viewEnd, NULL, -1, false);
    CamCtrl.CutCall(2);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    viewEnd();
}

/* When the enemies have seen the player, they run to the gate one after the other and let it down. */
static void enemyTask()
{
    int is_talk = false;

    for (;;) {
        Vec gate = { 0.0f, 0.0f, -58919.0f };
        Vec right = { 7890.0f, 0.0f, -24661.0f };
        Vec left = { -9690.0f, 0.0f, -23661.0f };
        u32 num = SceCountEmAlive(0x10, 0x20);

        if (pWork->time) {
            if (pWork->time == 1) {
                cEm* em = pWork->em[7].getPtr();

                if (em && em->dmg_info.isDamage()) {
                    SndStrReq(pWork->str_no, 4, 200, 0);
                    is_talk = true;
                    pWork->time = 35;
                }
            }

            cPlayer* pl = pPL;
            if (!is_talk && pl->checkEvent() == true && (num >= 4 || RMF_CK(RMF_GATE_SHOWN))) {
                if (pWork->time == 1) {
                    RMF_ON(RMF_GATE_SHOWN);
                    SndStrReq(pWork->str_no, 4, 200, 0);
                    SceUpCutStart();
                    STA_OFF(STATUS_FLAG_23);
                    pPL->dmg_info.set(0, 0x80);
                    SPF_ON(STOP_FLAG_03);
                    DPF_ON(DISP_FLAG_01);
                    PlEndCamera();
                    pl->wep->obj->setDisp(1, true);
                    CamCtrl.CutCall(15);
                    for (u32 i = 0; i < R204_EM_NUM; i++) {
                        pWork->em[i].setNoSuspend(true);
                    }
                    pWork->em[7].setGoto(&pPL->pos, 8);
                }
                if (pWork->time == 51) {
                    pWork->em[7].setGoto(&gate, 8);
                    if (!SPF_CK(STOP_FLAG_03)) {
                        RMF_ON(RMF_GATE_SHOWN);
                        SceUpCutStart();
                        STA_OFF(STATUS_FLAG_23);
                        pPL->dmg_info.set(0, 0x80);
                        SPF_ON(STOP_FLAG_03);
                        DPF_ON(DISP_FLAG_01);
                        PlEndCamera();
                    }
                    CamCtrl.CutCall(16);
                    for (u32 i = 0; i < R204_EM_NUM; i++) {
                        pWork->em[i].setNoSuspend(true);
                    }
                    if (pPL->pos.x > 0.0f) {
                        pWork->em[7].setAng(0.0f, 1.44f, 0.0f);
                    } else {
                        pWork->em[7].setAng(0.0f, -1.84f, 0.0f);
                    }
                }
                if (pWork->time == 135 && !RMF_CK(RMF_GATE_FALLS)) {
                    pWork->em[7].setGoto(&gate, 1);
                }
                if (pWork->time == 140 && RMF_CK(RMF_GATE_SHOWN)) {
                    for (u32 i = 0; i < R204_EM_NUM; i++) {
                        pWork->em[i].setNoSuspend(false);
                    }
                    CamCtrl.Comeback(0);
                    pPL->dmg_info.clear();
                    SPF_OFF(STOP_FLAG_03);
                    DPF_OFF(DISP_FLAG_01);
                    SceUpCutEnd();
                }
            }
            if (!RMF_CK(RMF_GATE_FALLS)) {
                switch (pWork->time - 30) {
                case 8:
                    pWork->em[0].setGoto(&gate, 1);
                    break;
                case 19:
                    pWork->em[2].setGoto(&left, 1);
                    break;
                case 20:
                    pWork->em[5].setGoto(&left, 1);
                    break;
                case 30:
                    pWork->em[9].setGoto(&left, 1);
                    break;
                case 40:
                    pWork->em[3].setGoto(&right, 1);
                    break;
                case 50:
                    pWork->em[10].setGoto(&right, 1);
                    break;
                case 65:
                    pWork->em[1].setGoto(&right, 1);
                    break;
                case 70:
                    pWork->em[4].setGoto(&gate, 1);
                    break;
                case 85:
                    pWork->em[6].setGoto(&gate, 1);
                    break;
                case 82:
                    pWork->em[8].setGoto(&gate, 1);
                    break;
                case 80:
                    pWork->em[7].setGoto(&gate, 1);
                case 100:
                    pWork->em[7].setGoto(&gate, 1);
                case 120:
                    pWork->em[7].setGoto(&gate, 1);
                case 219:
                    pWork->em[2].setGoto(&gate, 1);
                    break;
                case 220:
                    pWork->em[5].setGoto(&gate, 1);
                    break;
                case 230:
                    pWork->em[9].setGoto(&gate, 1);
                    break;
                case 240:
                    pWork->em[3].setGoto(&gate, 1);
                    break;
                case 250:
                    pWork->em[10].setGoto(&gate, 1);
                    break;
                case 265:
                    pWork->em[1].setGoto(&gate, 1);
                    break;
                }
            }
            if (num) {
                if (!RMF_CK(RMF_GATE_FALLS)) {
                    int is_through = false;

                    for (u32 i = 0; i < R204_EM_NUM; i++) {
                        if (pWork->em[i].getPosZ() < -28000.0f) {
                            is_through = true;
                        }
                    }
                    if (pWork->time >= 450 && is_through == true) {
                        SceExec(SCE_TASK_ANY, (void*)gateTask, NULL, 0, SCE_PRIORITY_2, NULL);
                    }
                    if (pWork->time > 300) {
                        SmdGetObjPtr(0x39)->pos.y -= GATE_HEIGHT / 750.0f;
                        if (!RMF_CK(RMF_GATE_FALLS) && SmdGetObjPtr(0x39)->pos.y < 1800.0f) {
                            SceExec(SCE_TASK_ANY, (void*)gateTask, NULL, 0, SCE_PRIORITY_2, NULL);
                        }
                    }
                }
            } else if (!RMF_CK(RMF_ALL_THROUGH)) {
                RMF_ON(RMF_ALL_THROUGH);
                RMF_ON(RMF_GATE_FALLS);
                for (u32 i = 0; i < R204_EM_NUM; i++) {
                    Vec pos = { 0.0f, 0.0f, -10400.0f };
                    pWork->em[i].setGoto(&pos, 12);
                }
            }
            pWork->time++;
        }
        if (num && !RMF_CK(RMF_GATE_FALLS) && pPL->pos.y < 3000.0f && pPL->pos.z < -25000.0f) {
            SceExec(SCE_TASK_ANY, (void*)gateTask, NULL, 0, SCE_PRIORITY_2, NULL);
        }
        SceSleep(1);
    }
}

/* The gate comes down; those who stand under it step back, those behind it are gone. */
static void gateTask()
{
    RMF_ON(RMF_GATE_FALLS);
    for (u32 i = 0; i < R204_EM_NUM; i++) {
        if (pWork->em[i].getPosZ() < -26000.0f) {
            pWork->em[i].setNoSuspend(true);
        }
    }
    pWork->rope[0]->setNoSuspend(0);
    pWork->rope[1]->setNoSuspend(0);
    SceEventStart(true);
    CamCtrl.CutCall(12);
    SndCall(6, 0x4D, &SmdGetObjPtr(0x39)->pos, 0, 0, NULL);
    int time = 0;
    while (SmdGetObjPtr(0x39)->pos.y > 0.0f) {
        if (time == 30 || time == 60 || time == 75) {
            SCE_AT_DATA* at = SceAtPtr(0x19);

            for (u32 i = 0; i < R204_EM_NUM; i++) {
                if (pWork->em[i].isAlive() == true) {
                    if (AreaHitCheck(&at->area, &pWork->em[i].getPtr()->pos)) {
                        pWork->em[i].setGoto(&pWork->em[i].getPtr()->pos, 10);
                    }
                }
            }
        }
        time++;
        SmdGetObjPtr(0x39)->pos.y -= GATE_HEIGHT / 60.0f;
        if (SmdGetObjPtr(0x39)->pos.y < 1800.0f) {
            SceAtSetEnable(0xF, true);
        } else {
            SceAtSetEnable(0xF, false);
        }
        SceSleep(1);
    }
    SmdGetObjPtr(0x39)->pos.y = 0.0f;
    SndCall(6, 0x4E, &SmdGetObjPtr(0x39)->pos, 0, 0, NULL);
    SceSleep(15);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceAtSetEnable(0xF, true);
    for (u32 i = 0; i < R204_EM_NUM; i++) {
        if (pWork->em[i].getPosZ() < -33000.0f) {
            pWork->em[i].destroy();
        }
    }
    for (u32 i = 0; i < R204_EM_NUM; i++) {
        pWork->em[i].setNoSuspend(false);
    }
    pWork->rope[0]->setNoSuspend(1);
    pWork->rope[1]->setNoSuspend(1);
    RSF_ON(pG->room_no, RSF_GATE_DOWN);
    SceSleep(1);
    for (u32 i = 0; i < R204_EM_NUM; i++) {
        Vec pos = { 0.0f, 0.0f, -10400.0f };
        pWork->em[i].setGoto(&pos, 12);
    }
    SceExit();
}

/* The rope on the right: the player slides down and lets go when the button is pressed. */
static void rope0()
{
    cPlayer* pl = pPL;
    Mtx mtx;
    Vec pos;
    u32 mot;
    u32 rope_mot;
    int is_far;

    pPL->beginEvent(0);
    pWork->rope[0]->beginEvent(0);
    low_RotMatrix(mtx, rope_ang0);
    PSMTXMultVec(mtx, &rope_ofs, &pos);
    PSVECAdd(&rope_pos0, &pos, &pos);
    pPL->pos.z = pos.z - 258.0f;
    pPL->pos.x = pos.x + 5927.0f;
    setPosAng(pPL, pPL->pos, rope_ang0);
    pPL->cModel::motionSet(DataAdr(pG->room_data, 37), 3, 0, 1, 0);
    pWork->rope[0]->cModel::motionSet(DataAdr(pG->room_data, 33), 3, 0, 1, 0);
    PlSeCall(0x29, &pPL->pos, 0, 0, NULL);
    pl->dmg_info.set(0, 0x80);
    pl->be_flag &= ~BE_FOOT_SHADOW;

    u32 time = 0;
    do {
        time++;
        if (time == 30) {
            RoomSeCall(8, &pPL->pos, 0, 0, NULL);
        }
        if (MotionGetState(pPL) & 4) {
            break;
        }
        SceSleep(1);
    } while (1);
    pPL->cModel::motionSet(DataAdr(pG->room_data, 38), 3, 0, 5, 0);
    pWork->rope[0]->cModel::motionSet(DataAdr(pG->room_data, 34), 3, 0, 5, 0);
    RoomSeCall(0x13, &pPL->pos, 0, 0, NULL);
    float x;
    float z;
    for (;;) {
        if (MotionGetState(pPL) & 1) {
            RoomSeCall(0x13, &pPL->pos, 0, 0, NULL);
        }
        ActBtn.set(ACTION_TYPE_JUMP_3, SCE_PRIORITY_5, NULL, NULL, 2, ActionButton::BTN_A, ACTION_FUNC_TYPE_CALL, NULL);
        u32 frame = (u32)MotionGetCurrentFrame(&pPL->motion);
        if (Key.trg & 0x10000000000) {
            if (frame < 5 || frame > 70) {
                z = pos.z + -606.0f;
                x = pos.x - 1964.0f;
                mot = DataAdr(pG->room_data, 39);
                rope_mot = DataAdr(pG->room_data, 35);
                is_far = true;
            } else {
                z = pos.z + -647.0f;
                x = pos.x - 926.0f;
                mot = DataAdr(pG->room_data, 41);
                rope_mot = DataAdr(pG->room_data, 36);
                is_far = false;
            }
            break;
        }
        SceSleep(1);
    }
    pPL->pos.x = x;
    pPL->pos.z = z;
    setPosAng(pPL, pPL->pos, pPL->ang);
    pPL->cModel::motionSet(mot, 3, 0, 1, 0);
    pWork->rope[0]->cModel::motionSet(rope_mot, 3, 0, 1, 0);
    time = 0;
    PlSeCall(0x29, &pPL->pos, 0, 0, NULL);
    while (!(MotionGetState(pPL) & 4)) {
        time++;
        if (is_far == true) {
            if (time == 31) {
                FootSeCall(13, &pPL->pos, 0, 0);
            } else if (time == 33) {
                FootSeCall(14, &pPL->pos, 0, 0);
            }
        } else {
            if (time == 38) {
                FootSeCall(5, &pPL->pos, 0, 0);
            }
        }
        if (time == 30) {
            RoomSeCall(0x14, &pWork->rope[0]->pos, 0, 0, NULL);
        }
        SceSleep(1);
    }
    pl->dmg_info.clear();
    pl->be_flag |= BE_FOOT_SHADOW;
    pPL->endEvent(0);
    pWork->rope[0]->endEvent(0);
    SceExit();
}

/* The rope on the left: the player slides down and lets go when the button is pressed. */
static void rope1()
{
    cPlayer* pl = pPL;
    Mtx mtx;
    Vec pos;
    u32 mot;
    u32 rope_mot;
    int is_far;

    pPL->beginEvent(0);
    pWork->rope[1]->beginEvent(0);
    low_RotMatrix(mtx, rope_ang1);
    PSMTXMultVec(mtx, &rope_ofs, &pos);
    PSVECAdd(&rope_pos1, &pos, &pos);
    pPL->pos.z = pos.z - -258.0f;
    pPL->pos.x = pos.x + -5927.0f;
    setPosAng(pPL, pPL->pos, rope_ang1);
    pPL->cModel::motionSet(DataAdr(pG->room_data, 37), 3, 0, 1, 0);
    pWork->rope[1]->cModel::motionSet(DataAdr(pG->room_data, 33), 3, 0, 1, 0);
    PlSeCall(0x29, &pPL->pos, 0, 0, NULL);
    pl->dmg_info.set(0, 0x80);
    pl->be_flag &= ~BE_FOOT_SHADOW;

    u32 time = 0;
    do {
        time++;
        if (time == 30) {
            RoomSeCall(8, &pPL->pos, 0, 0, NULL);
        }
        if (MotionGetState(pPL) & 4) {
            break;
        }
        SceSleep(1);
    } while (1);
    pPL->cModel::motionSet(DataAdr(pG->room_data, 38), 3, 0, 5, 0);
    pWork->rope[1]->cModel::motionSet(DataAdr(pG->room_data, 34), 3, 0, 5, 0);
    RoomSeCall(0x13, &pPL->pos, 0, 0, NULL);
    float x;
    float z;
    for (;;) {
        if (MotionGetState(pPL) & 1) {
            RoomSeCall(0x13, &pPL->pos, 0, 0, NULL);
        }
        ActBtn.set(ACTION_TYPE_JUMP_3, SCE_PRIORITY_5, NULL, NULL, 2, ActionButton::BTN_A, ACTION_FUNC_TYPE_CALL, NULL);
        u32 frame = (u32)MotionGetCurrentFrame(&pPL->motion);
        if (Key.trg & 0x10000000000) {
            if (frame < 5 || frame > 70) {
                z = pos.z + 606.0f;
                x = pos.x - -1964.0f;
                mot = DataAdr(pG->room_data, 39);
                rope_mot = DataAdr(pG->room_data, 35);
                is_far = true;
            } else {
                z = pos.z + 647.0f;
                x = pos.x - -926.0f;
                mot = DataAdr(pG->room_data, 41);
                rope_mot = DataAdr(pG->room_data, 36);
                is_far = false;
            }
            break;
        }
        SceSleep(1);
    }
    pPL->pos.x = x;
    pPL->pos.z = z;
    setPosAng(pPL, pPL->pos, pPL->ang);
    pPL->cModel::motionSet(mot, 3, 0, 1, 0);
    pWork->rope[1]->cModel::motionSet(rope_mot, 3, 0, 1, 0);
    time = 0;
    PlSeCall(0x29, &pPL->pos, 0, 0, NULL);
    while (!(MotionGetState(pPL) & 4)) {
        time++;
        if (is_far == true) {
            if (time == 31) {
                FootSeCall(13, &pPL->pos, 0, 0);
            } else if (time == 33) {
                FootSeCall(14, &pPL->pos, 0, 0);
            }
        } else {
            if (time == 38) {
                FootSeCall(5, &pPL->pos, 0, 0);
            }
        }
        if (time == 30) {
            RoomSeCall(0x14, &pWork->rope[1]->pos, 0, 0, NULL);
        }
        SceSleep(1);
    }
    pl->dmg_info.clear();
    pl->be_flag |= BE_FOOT_SHADOW;
    pPL->endEvent(0);
    pWork->rope[1]->endEvent(0);
    for (u32 i = 0; i < R204_EM_NUM; i++) {
        pWork->em[i].setFindPL();
    }
    SceExit();
}

static void eventTask()
{
    if (!RSF_CK(pG->room_no, RSF_EVENT_S00_DONE)) {
        RSF_ON(pG->room_no, RSF_EVENT_S00_DONE);
        SCF_ON(SCENARIO_FLAG_2D);
        SndRoomStrVolSet(1, 200);
        EvtMgr.EvtReadExec("event/evd/r204s00.evd", 0, 0x10);
        EvtMgr.EvtPosSet(124.281f, -0.00219f, -51745.4f, -2.65682f);
        SndRoomStrVolReset(500);
        if (pSUB) {
            EmMgr.destroy((cEm*)pSUB);
            STA_OFF(STATUS_FLAG_65);
        }
        SceSetChapterEnd(CHAPTER_3_1, -1);
        operatorTask();
    }
    SceExit();
}

static void operatorTask()
{
    RSF_ON(pG->room_no, RSF_TERM_OPENED);
    OpeSetOpenTerm((OpeMdtNo)14, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    SceExit();
}

void Evt_R204S00_Func(Event* evt, u32 arg1)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        break;
    case EVT_FUNC_MOVE:
        break;
    case EVT_FUNC_END:
        SmdSetTrans(0xC, 1);
        break;
    }
}

/* The torch of a dead enemy goes out. */
static void torchTask()
{
    for (;;) {
        for (u32 i = 0; i < R204_EM_NUM; i++) {
            if (pWork->core_kind[i] && pWork->em[i].isActive() != true) {
                pWork->torch[i]->be_flag &= ~BE_TRANS;
                EffectEspDelete(0, pWork->core_kind[i], NULL, NULL);
                EffectEspgenDelete(0, pWork->core_kind[i], NULL);
                EffectEfmDelete(0, pWork->core_kind[i], NULL);
                pWork->core_kind[i] = 0;
            }
        }
        SceSleep(1);
    }
}

static void switchTask()
{
    SceEventStart(true);
    pPL->setNoSuspend(1);
    pWork->sw->setNoSuspend(1);
    SPF_ON(STOP_FLAG_00);
    DPF_OFF(DISP_FLAG_01);
    CamCtrl.CutCall(13);
    SceSleep(40);
    pWork->barred1->setClosed();
    SceSleep(1);
    pWork->barred1->setOpen(0);
    CamCtrl.CutCall(14);
    SceSleep(40);
    CamCtrl.Comeback(0);
    SPF_OFF(STOP_FLAG_00);
    SceEventEnd(0);
    pPL->setNoSuspend(0);
    RSF_ON(pG->room_no, RSF_BARRED_OPEN);
    SceExit();
}
