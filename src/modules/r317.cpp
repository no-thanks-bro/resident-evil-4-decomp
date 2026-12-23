/* Room 317: the talk with Krauser, and a lift */
#include "fade_white.h"
#include "noname.h"
#include "flag_rsf.h"
#include "act_btn.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em_cloth.h"
#include "est.h"
#include "event.h"
#include "fade.h"
#include "game.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "math.h"
#include "model.h"
#include "obj.h"
#include "pad.h"
#include "pl_class.h"
#include "player.h"
#include "ps2snd.h"
#include "rnd.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"
#include "sub.h"

/* What the game remembers of this room. */
enum R317_SAVE_FLAG {
    RSF_KRAUSER_SEEN = 0,
    RSF_SAVED = 1,
    RSF_KRAUSER_SAVED = 2,           /* the last part of the talk is reached */
    RSF_LIFT_UP = 3,
};

/* What holds until the player leaves. */
enum R317_ROOM_FLAG {
    RMF_MISSED_S00 = 0,              /* the button of this scene is not pressed yet */
    RMF_MISSED_S07 = 1,
    RMF_MISSED_S09 = 2,
    RMF_MISSED_S11 = 3,
    RMF_MISSED_S01 = 4,
    RMF_MISSED_S03 = 5,
    RMF_MISSED_S13 = 6,
    RMF_OTHER_BUTTON_S00 = 10,       /* by chance: which button it is */
    RMF_OTHER_BUTTON_S07 = 11,
    RMF_OTHER_BUTTON_S09 = 12,
    RMF_OTHER_BUTTON_S11 = 13,
    RMF_OTHER_BUTTON_S01 = 14,
    RMF_OTHER_BUTTON_S03 = 15,
    RMF_OTHER_BUTTON_S13 = 16,
};

struct R317_WORK {
    int push_num;                    /* 0x00: how often the button was hit in the last scene */
    int level;                       /* 0x04: how early the button is shown, 0 = late, 2 = early */
};

/* The lift, with the sound it makes. */
class cObjLift : public cObj {
public:
    int se;                          /* 0x3F0 */
};

struct ElevatorParam2 {
    s32 type;                        /* 0x00: 1 = down, 3 = up */
    s32 obj_no;                      /* 0x04 */
    s32 belt_no0;                    /* 0x08 */
    s32 belt_no1;                    /* 0x0C */
    Vec start;                       /* 0x10 */
    Vec end;                         /* 0x20 */
    Vec pl_start;                    /* 0x30 */
    Vec pl_end;                      /* 0x40 */
    Vec pl_ang;                      /* 0x50 */
    s32 cut_start;                   /* 0x60: the camera, -1 = none */
    s32 cut_end;                     /* 0x64 */
    s16 se_start;                    /* 0x68: -1 = none */
    s16 se_move;                     /* 0x6A */
    s16 se_stop;                     /* 0x6C */
};

static R317_WORK* pWork;

static ElevatorParam2 elevator_up = {
    3, 0x2A, 0x19, 0x1A, { 0.0f, 0.0f, 0.0f }, { 0.0f, 10825.0f, 0.0f }, { 6860.0f, -4775.0f, 11950.0f },
    { 6860.0f, 6016.0f, 11950.0f }, { 0.0f, PI, 0.0f }, 2, 3, 2, 4, 3
};
static ElevatorParam2 elevator_down = {
    1, 0x2A, 0x19, 0x1A, { 0.0f, 10825.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 6860.0f, 6016.0f, 11950.0f },
    { 6860.0f, -4775.0f, 11950.0f }, { 0.0f, PI / 2, 0.0f }, 3, 2, 2, 4, 3
};
static float lift_speed = 0.0f;
static float lift_speed_max = 100.0f;
static float lift_speed_min = 10.0f;
static float up_fade_speed = 30.0f;
static float up_accel = 1.0f;
static float down_start = 0.0f;
static float down_fade_speed = 40.0f;
static float down_accel = 1.5f;
static float up_start = 2000.0f;

static void saveGame();
void R317EventS00();
void R317Elevator2Init();
void SceElevator2Main(ElevatorParam2* param);
void SceElevator2End(ElevatorParam2* param);
static void pushButton0();
static void pushButton1();
static void pushButton2();
static void pushButton3();
static void pushButton4();
static void pushButton5();
void Evt_R317S00_Func(Event* evt, u32);
void Evt_R317S01_Func(Event* evt, u32);
void Evt_R317S02_Func(Event* evt, u32);
void Evt_R317S03_Func(Event* evt, u32);
void Evt_R317S04_Func(Event* evt, u32);
void Evt_R317S05_Func(Event* evt, u32);
void Evt_R317S06_Func(Event* evt, u32);
void Evt_R317S07_Func(Event* evt, u32);
void Evt_R317S08_Func(Event* evt, u32);
void Evt_R317S09_Func(Event* evt, u32);
void Evt_R317S10_Func(Event* evt, u32);
void Evt_R317S11_Func(Event* evt, u32);
void Evt_R317S12_Func(Event* evt, u32);
void Evt_R317S13_Func(Event* evt, u32);
void Evt_R317S14_Func(Event* evt, u32);

void R317Init()
{
    pWork = (R317_WORK*)mem_calloc(sizeof(R317_WORK), NULL, 0, true, 13, 16);
    pWork->level = 0;
    if (pG->rank < 2 || pG->continue_cnt_room >= 4) {
        pWork->level = 2;
    } else if ((pG->rank >= 2 && pG->rank <= 3) || pG->continue_cnt_room >= 2) {
        pWork->level = 1;
    } else if (pG->rank >= 4) {
        pWork->level = 0;
    }
    R317Elevator2Init();
    SceAtDataSet_exec(6, SCE_LEVEL_ANY, 0, (void*)SceElevator2Main, &elevator_up, 1);
    SceAtDataSet_exec(7, SCE_LEVEL_ANY, 0, (void*)SceElevator2Main, &elevator_down, 1);
    EvtMgr.SetFunc("evt_r317s00_func", (u32)Evt_R317S00_Func);
    EvtMgr.SetFunc("evt_r317s01_func", (u32)Evt_R317S01_Func);
    EvtMgr.SetFunc("evt_r317s02_func", (u32)Evt_R317S02_Func);
    EvtMgr.SetFunc("evt_r317s03_func", (u32)Evt_R317S03_Func);
    EvtMgr.SetFunc("evt_r317s04_func", (u32)Evt_R317S04_Func);
    EvtMgr.SetFunc("evt_r317s05_func", (u32)Evt_R317S05_Func);
    EvtMgr.SetFunc("evt_r317s06_func", (u32)Evt_R317S06_Func);
    EvtMgr.SetFunc("evt_r317s07_func", (u32)Evt_R317S07_Func);
    EvtMgr.SetFunc("evt_r317s08_func", (u32)Evt_R317S08_Func);
    EvtMgr.SetFunc("evt_r317s09_func", (u32)Evt_R317S09_Func);
    EvtMgr.SetFunc("evt_r317s10_func", (u32)Evt_R317S10_Func);
    EvtMgr.SetFunc("evt_r317s11_func", (u32)Evt_R317S11_Func);
    EvtMgr.SetFunc("evt_r317s12_func", (u32)Evt_R317S12_Func);
    EvtMgr.SetFunc("evt_r317s13_func", (u32)Evt_R317S13_Func);
    EvtMgr.SetFunc("evt_r317s14_func", (u32)Evt_R317S14_Func);
    EvtMgr.SetFunc("evt_r317s99_func", (u32)Evt_R317S05_Func);
    if (!RSF_CK(pG->room_no, RSF_KRAUSER_SEEN)) {
        if (!RSF_CK(pG->room_no, RSF_KRAUSER_SAVED)) {
            SceAtDataSet_exec(8, SCE_LEVEL_ANY, 0, (void*)R317EventS00, NULL, 1);
        } else {
            SceExec(SCE_TASK_ANY, (void*)R317EventS00, NULL, 0, SCE_PRIORITY_2, NULL);
        }
    }
    EstSet(NULL, -1, NULL, NULL, 1, 0, 0x2001, 3, NULL, NULL);
    if (!RSF_CK(pG->room_no, RSF_SAVED)) {
        SceAtDataSet_exec(9, SCE_LEVEL_ANY, 0, (void*)saveGame, NULL, 1);
    }
    SCF_ON(SCENARIO_FLAG_4F);
}

void R317Main()
{
}

static void saveGame()
{
    if (RSF_CK(pG->room_no, RSF_SAVED)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_SAVED);
    SceAtSetEnable(9, false);
    GameSave.save(pSaveData, -1);
    SceExit();
}

/* The talk with Krauser. A button that is missed ends in one of the scenes in which Leon dies. */
void R317EventS00()
{
    if (RSF_CK(pG->room_no, RSF_KRAUSER_SEEN)) {
        SceExit();
    }
    SceAtSetEnable(8, false);
    SceEventStart(false);
    EvtMgr.DivEvent(true);
    if (!RSF_CK(pG->room_no, RSF_KRAUSER_SAVED)) {
        EvtMgr.EvtReadExec("event/evd/r317s00.evd", 0, 0);
        if (RMF_CK(RMF_MISSED_S00)) {
            EvtMgr.EvtReadExec("event/evd/r317s08.evd", 0, 2);
            for (;;) {
                SceSleep(1);
            }
        }
        EvtMgr.EvtReadExec("event/evd/r317s07.evd", 0, 0);
        if (RMF_CK(RMF_MISSED_S07)) {
            EvtMgr.EvtReadExec("event/evd/r317s10.evd", 0, 2);
            for (;;) {
                SceSleep(1);
            }
        }
        EvtMgr.EvtReadExec("event/evd/r317s09.evd", 0, 0);
        if (RMF_CK(RMF_MISSED_S09)) {
            EvtMgr.EvtReadExec("event/evd/r317s12.evd", 0, 2);
            for (;;) {
                SceSleep(1);
            }
        }
        EvtMgr.EvtReadExec("event/evd/r317s11.evd", 0, 0);
        if (RMF_CK(RMF_MISSED_S11)) {
            EvtMgr.EvtReadExec("event/evd/r317s02.evd", 0, 2);
            for (;;) {
                SceSleep(1);
            }
        }
        EvtMgr.EvtReadExec("event/evd/r317s01.evd", 0, 0);
        if (RMF_CK(RMF_MISSED_S01)) {
            EvtMgr.EvtReadExec("event/evd/r317s04.evd", 0, 2);
            for (;;) {
                SceSleep(1);
            }
        }
    }
    EvtMgr.EvtReadExec("event/evd/r317s03.evd", 0, 0);
    RSF_ON(pG->room_no, RSF_KRAUSER_SAVED);
    GameSave.save(pSaveData, -1);
    if (RMF_CK(RMF_MISSED_S03)) {
        EvtMgr.EvtReadExec("event/evd/r317s14.evd", 0, 2);
        for (;;) {
            SceSleep(1);
        }
    }
    EvtMgr.EvtReadExec("event/evd/r317s13.evd", 0, 0);
    if (RMF_CK(RMF_MISSED_S13)) {
        EvtMgr.EvtReadExec("event/evd/r317s06.evd", 0, 2);
        for (;;) {
            SceSleep(1);
        }
    }
    EvtMgr.EvtReadExec("event/evd/r317s05.evd", 0, 0);
    EvtMgr.EvtPosSet(6955.22f, 3006.15f, -26407.5f, 0.04028f);
    EvtMgr.DivEvent(false);
    SceEventEnd(0);
    pPL->setPos(6970.0f, 3006.0f, -26415.0f);
    pPL->setAng(0.0f, 1.5f, 0.0f);
    RSF_ON(pG->room_no, RSF_KRAUSER_SEEN);
    SCF_ON(SCENARIO_FLAG_3A);
    pPL->setWound();
    OpeSetOpenTerm((OpeMdtNo)20, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    EstSet(NULL, -1, NULL, NULL, 1, 0, 0x2001, 3, NULL, NULL);
    SceExit();
}

void R317Elevator2Init()
{
    cObj* obj = SmdGetObjPtr(0x2A);
    Vec down = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 10825.0f, 0.0f };

    if (RSF_CK(pG->room_no, RSF_LIFT_UP)) {
        obj->setPos(up);
    } else {
        obj->setPos(down);
    }
}

/* As SceElevator, but it goes to another floor of the same room. */
void SceElevator2Main(ElevatorParam2* param)
{
    cPlayer* pl = pPL;
    cObjLift* obj = (cObjLift*)SmdGetObjPtr(param->obj_no);
    cObj* belt0 = SmdGetObjPtr(param->belt_no0);
    cObj* belt1 = SmdGetObjPtr(param->belt_no1);

    if (obj == NULL) {
        SceExit();
    }
    if (belt0 == NULL) {
        SceExit();
    }
    if (belt1 == NULL) {
        SceExit();
    }
    int* se = &obj->se;
    float belt_max = 0.08f;
    float belt_min = 0.001f;
    float belt_accel = 0.001f;
    float belt_speed;
    float dist;
    float start;
    bool fade = false;
    if (param->type == 3) {
        dist = CalcStopDist(lift_speed_max, down_accel);
        start = dist + up_start;
        RSF_ON(pG->room_no, RSF_LIFT_UP);
    } else {
        dist = CalcStopDist(lift_speed_max, up_accel);
        start = dist + down_start;
        RSF_OFF(pG->room_no, RSF_LIFT_UP);
    }
    *se = 0;
    belt0->model_info->blend_flag |= 1;
    belt1->model_info->blend_flag |= 1;
    SceEventStart(false);
    CLOTH_INFO* jacket = &leonJacket;
    if (jacket) {
        jacket->flag |= 0x100;
    }
    SceSetEventCancel(true, (void*)SceElevator2End, param, -1, true);
    obj->setNoSuspend(1);
    obj->setPos(param->start);
    pPL->setNoSuspend(1);
    pPL->beginEvent(0);
    pPL->setPos(param->pl_start);
    pPL->setAng(param->pl_ang);
    pPL->be_flag &= ~BE_FOOT_SHADOW;
    if (param->cut_start != -1) {
        CamCtrl.CutCall(param->cut_start);
    }
    lift_speed = 0.0f;
    belt_speed = lift_speed;
    if (param->se_start != -1) {
        *se = SndCall(6, param->se_start, &obj->pos, 0, 0, NULL);
    }
    for (int i = 0; i < 10; i++) {
        obj->setPos(param->start);
        pPL->setPos(param->pl_start);
        obj->setPos(obj->pos.x, obj->pos.y + fRand1_1() * 10.0f, obj->pos.z);
        pPL->setPos(pPL->pos.x, pPL->pos.y + fRand1_1() * 10.0f, pPL->pos.z);
        SceSleep(1);
    }
    obj->setPos(param->start);
    pPL->setPos(param->pl_start);
    while (1) {
        if (param->type == 3) {
            lift_speed += up_accel;
        } else {
            lift_speed += down_accel;
        }
        if (lift_speed > lift_speed_max) {
            lift_speed = lift_speed_max;
        }
        float add;
        if (param->type == 3) {
            add = lift_speed;
        } else {
            add = -lift_speed;
        }
        obj->setPos(obj->pos.x, obj->pos.y + add, obj->pos.z);
        pPL->setPos(pPL->pos.x, pPL->pos.y + add, pPL->pos.z);
        belt_speed += belt_accel;
        if (belt_speed > belt_max) {
            belt_speed = belt_max;
        }
        float scroll = belt_speed;
        if (param->type != 3) {
            scroll = -scroll;
        }
        belt0->model_info->tex_speed_v = scroll;
        belt1->model_info->tex_speed_v = -scroll;
        if (!fade) {
            float fade_speed;
            if (param->type == 3) {
                fade_speed = up_fade_speed;
            } else {
                fade_speed = down_fade_speed;
            }
            if (lift_speed >= fade_speed) {
                FadeOut(2, 30);
                fade = true;
            }
        } else if (!FadeCheck(2)) {
            break;
        }
        SceSleep(1);
    }
    obj->setNoSuspend(1);
    obj->setPos(param->end);
    pPL->setNoSuspend(1);
    pPL->beginEvent(0);
    pPL->setPos(param->pl_end);
    pPL->setAng(param->pl_ang);
    pPL->be_flag &= ~BE_FOOT_SHADOW;
    if (param->cut_end != -1) {
        CamCtrl.CutCall(param->cut_end);
    }
    lift_speed = lift_speed_max;
    belt_speed = belt_max;
    float add = start;
    if (param->type == 3) {
        add = -add;
    }
    obj->setPos(obj->pos.x, obj->pos.y + add, obj->pos.z);
    pPL->setPos(pl->pos.x, pPL->pos.y + add, pl->pos.z);
    FadeIn(2, 30);
    if (param->se_move != -1) {
        *se = SndCall(6, param->se_move, &obj->pos, 0, 0, NULL);
    }
    while (1) {
        if (__builtin_fabsf(param->end.y - obj->pos.y) < dist) {
            if (param->type == 3) {
                lift_speed -= down_accel;
            } else {
                lift_speed -= up_accel;
            }
            if (lift_speed < lift_speed_min) {
                lift_speed = lift_speed_min;
            }
            belt_speed -= belt_accel;
            if (belt_speed < belt_min) {
                belt_speed = belt_min;
            }
        }
        float add;
        if (param->type == 3) {
            add = lift_speed;
        } else {
            add = -lift_speed;
        }
        obj->setPos(obj->pos.x, obj->pos.y + add, obj->pos.z);
        pPL->setPos(pPL->pos.x, pPL->pos.y + add, pPL->pos.z);
        float scroll = belt_speed;
        if (param->type != 3) {
            scroll = -scroll;
        }
        belt0->model_info->tex_speed_v = scroll;
        belt1->model_info->tex_speed_v = -scroll;
        bool end = false;
        if (param->type == 3 && obj->pos.y >= param->end.y) {
            end = true;
        }
        if (param->type == 1 && obj->pos.y <= param->end.y) {
            end = true;
        }
        if (end) {
            *se = 0;
            if (param->se_stop != -1) {
                SndCall(6, param->se_stop, &obj->pos, 0, 0, NULL);
            }
            obj->setPos(param->end);
            pPL->setPos(param->pl_end);
            pPL->setAng(param->pl_ang);
            belt0->model_info->tex_speed_v = 0.0f;
            belt1->model_info->tex_speed_v = 0.0f;
            break;
        }
        SceSleep(1);
    }
    for (int i = 0; i < 10; i++) {
        obj->setPos(param->end);
        pPL->setPos(param->pl_end);
        obj->setPos(obj->pos.x, obj->pos.y + fRand1_1() * 10.0f, obj->pos.z);
        pPL->setPos(pPL->pos.x, pPL->pos.y + fRand1_1() * 10.0f, pPL->pos.z);
        SceSleep(1);
    }
    obj->setPos(param->end);
    pPL->setPos(param->pl_end);
    SceSetEventCancel(false, NULL, NULL, -1, true);
    SceElevator2End(param);
}

void SceElevator2End(ElevatorParam2* param)
{
    cObjLift* obj = (cObjLift*)SmdGetObjPtr(param->obj_no);
    cObj* belt0 = SmdGetObjPtr(param->belt_no0);
    cObj* belt1 = SmdGetObjPtr(param->belt_no1);

    if (obj == NULL) {
        SceExit();
    }
    if (belt0 == NULL) {
        SceExit();
    }
    if (belt1 == NULL) {
        SceExit();
    }
    FadeKill(FADE_NO_2);
    obj->setPos(param->end);
    pPL->setPos(param->pl_end);
    belt0->model_info->tex_speed_v = 0.0f;
    belt1->model_info->tex_speed_v = 0.0f;
    if (obj->se) {
        obj->se = 0;
        if (param->se_stop != -1) {
            SndCall(6, param->se_stop, &obj->pos, 0, 0, NULL);
        }
    }
    CLOTH_INFO* jacket = &leonJacket;
    if (jacket) {
        jacket->flag &= ~0x100;
    }
    pPL->be_flag |= BE_FOOT_SHADOW;
    SceEventEnd(0);
    SceExit();
}

static void pushButton0()
{
    RMF_OFF(RMF_MISSED_S00);
    SceExit();
}

static void pushButton1()
{
    RMF_OFF(RMF_MISSED_S07);
    SceExit();
}

static void pushButton2()
{
    RMF_OFF(RMF_MISSED_S09);
    SceExit();
}

static void pushButton3()
{
    RMF_OFF(RMF_MISSED_S11);
    SceExit();
}

static void pushButton4()
{
    RMF_OFF(RMF_MISSED_S01);
    SceExit();
}

static void pushButton5()
{
    RMF_OFF(RMF_MISSED_S03);
    SceExit();
}

/* The effects of the room are not seen in the scenes. */
inline void deleteRoomEffect()
{
    EffectEspDelete(0x2001, 3, NULL, NULL);
    EffectEspgenDelete(0x2001, 3, NULL);
    EffectEfmDelete(0x2001, 3, NULL);
}

void Evt_R317S00_Func(Event* evt, u32)
{
    bool is_button = false;

    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        deleteRoomEffect();
        evt->CancelNoSet();
        RMF_ON(RMF_MISSED_S00);
        if (Rnd() & 0x80) {
            RMF_ON(RMF_OTHER_BUTTON_S00);
        } else {
            RMF_OFF(RMF_OTHER_BUTTON_S00);
        }
        break;
    case EVT_FUNC_MOVE:
        if (pWork->level == 0) {
            if (evt->cut >= 5 && evt->frame >= 0) {
                is_button = true;
            }
        } else if (pWork->level == 1) {
            if ((evt->cut == 4 && evt->frame >= 9) || (evt->cut >= 5 && evt->frame >= 0)) {
                is_button = true;
            }
        } else {
            if ((evt->cut == 4 && evt->frame >= 3) || (evt->cut >= 5 && evt->frame >= 0)) {
                is_button = true;
            }
        }
        if (is_button == true) {
            SPF_OFF(STOP_FLAG_17);
            if (RMF_CK(RMF_MISSED_S00)) {
                int disp = !RMF_CK(RMF_OTHER_BUTTON_S00) ? 4 : 3;
                evt->ActBtnInit();
                ActBtn.set(ACTION_TYPE_NO_TEXT, SCE_PRIORITY_5, (void*)pushButton0, NULL, 0x42, (ActionButton::DISP_FLAG)disp,
                           ACTION_FUNC_TYPE_CALL, NULL);
            }
        }
        if (evt->cut == 3 && evt->frame == 1) {
            SndStrReq(0, 0x47, 0x80000003, 0, 0, 0.0f);
        }
        break;
    case EVT_FUNC_END:
        break;
    }
}

void Evt_R317S01_Func(Event* evt, u32)
{
    bool is_button = false;

    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        deleteRoomEffect();
        evt->CancelNoSet();
        RMF_ON(RMF_MISSED_S01);
        if (Rnd() & 0x80) {
            RMF_ON(RMF_OTHER_BUTTON_S01);
        } else {
            RMF_OFF(RMF_OTHER_BUTTON_S01);
        }
        break;
    case EVT_FUNC_MOVE:
        if (pWork->level == 0) {
            if (evt->cut == 6 && evt->frame >= 7) {
                is_button = true;
            }
        } else if (pWork->level == 1) {
            if (evt->cut == 6 && evt->frame >= 1) {
                is_button = true;
            }
        } else {
            if ((evt->cut == 5 && evt->frame >= 11) || (evt->cut == 6 && evt->frame >= 0)) {
                is_button = true;
            }
        }
        if (is_button == true) {
            SPF_OFF(STOP_FLAG_17);
            if (RMF_CK(RMF_MISSED_S01)) {
                int disp = !RMF_CK(RMF_OTHER_BUTTON_S01) ? 4 : 3;
                evt->ActBtnInit();
                ActBtn.set(ACTION_TYPE_NO_TEXT, SCE_PRIORITY_5, (void*)pushButton4, NULL, 0x42, (ActionButton::DISP_FLAG)disp,
                           ACTION_FUNC_TYPE_CALL, NULL);
            }
        }
        break;
    case EVT_FUNC_END:
        break;
    }
}

void Evt_R317S02_Func(Event* evt, u32)
{
    if (evt->func_no == EVT_FUNC_BEGIN) {
        deleteRoomEffect();
        evt->CancelNoSet();
    }
}

void Evt_R317S03_Func(Event* evt, u32)
{
    bool is_button = false;

    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        deleteRoomEffect();
        evt->CancelNoSet();
        if (RSF_CK(pG->room_no, RSF_KRAUSER_SAVED)) {
            evt->next_str = 0x75;
        }
        RMF_ON(RMF_MISSED_S03);
        if (Rnd() & 0x80) {
            RMF_ON(RMF_OTHER_BUTTON_S03);
        } else {
            RMF_OFF(RMF_OTHER_BUTTON_S03);
        }
        break;
    case EVT_FUNC_MOVE:
        if (pWork->level == 0) {
            if ((evt->cut == 20 && evt->frame >= 24) || (evt->cut == 21 && evt->frame >= 0)) {
                is_button = true;
            }
        } else if (pWork->level == 1) {
            if ((evt->cut == 20 && evt->frame >= 18) || (evt->cut == 21 && evt->frame >= 0)) {
                is_button = true;
            }
        } else {
            if ((evt->cut == 20 && evt->frame >= 12) || (evt->cut == 21 && evt->frame >= 0)) {
                is_button = true;
            }
        }
        if (is_button == true) {
            SPF_OFF(STOP_FLAG_17);
            if (RMF_CK(RMF_MISSED_S03)) {
                int disp = !RMF_CK(RMF_OTHER_BUTTON_S03) ? 4 : 3;
                evt->ActBtnInit();
                ActBtn.set(ACTION_TYPE_NO_TEXT, SCE_PRIORITY_5, (void*)pushButton5, NULL, 0x42, (ActionButton::DISP_FLAG)disp,
                           ACTION_FUNC_TYPE_CALL, NULL);
            }
        }
        if (evt->cut == 5 && evt->frame == 1) {
            SndStrReq(0, 0x48, 0x80000003, 0, 0, 0.0f);
        }
        break;
    case EVT_FUNC_END:
        break;
    }
}

void Evt_R317S04_Func(Event* evt, u32)
{
    if (evt->func_no == EVT_FUNC_BEGIN) {
        deleteRoomEffect();
        evt->CancelNoSet();
    }
}

void Evt_R317S05_Func(Event* evt, u32)
{
    if (evt->func_no == EVT_FUNC_BEGIN) {
        deleteRoomEffect();
        evt->CancelNoSet();
    }
}

void Evt_R317S06_Func(Event* evt, u32)
{
    if (evt->func_no == EVT_FUNC_BEGIN) {
        deleteRoomEffect();
        evt->CancelNoSet();
    }
}

void Evt_R317S07_Func(Event* evt, u32)
{
    bool is_button = false;

    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        deleteRoomEffect();
        evt->CancelNoSet();
        RMF_ON(RMF_MISSED_S07);
        if (Rnd() & 0x80) {
            RMF_ON(RMF_OTHER_BUTTON_S07);
        } else {
            RMF_OFF(RMF_OTHER_BUTTON_S07);
        }
        break;
    case EVT_FUNC_MOVE:
        if (pWork->level == 0) {
            if ((evt->cut == 7 && evt->frame >= 77) || (evt->cut == 8 && evt->frame >= 0)) {
                is_button = true;
            }
        } else if (pWork->level == 1) {
            if ((evt->cut == 7 && evt->frame >= 71) || (evt->cut == 8 && evt->frame >= 0)) {
                is_button = true;
            }
        } else {
            if ((evt->cut == 7 && evt->frame >= 65) || (evt->cut == 8 && evt->frame >= 0)) {
                is_button = true;
            }
        }
        if (is_button == true) {
            SPF_OFF(STOP_FLAG_17);
            if (RMF_CK(RMF_MISSED_S07)) {
                int disp = !RMF_CK(RMF_OTHER_BUTTON_S07) ? 4 : 3;
                evt->ActBtnInit();
                ActBtn.set(ACTION_TYPE_NO_TEXT, SCE_PRIORITY_5, (void*)pushButton1, NULL, 0x42, (ActionButton::DISP_FLAG)disp,
                           ACTION_FUNC_TYPE_CALL, NULL);
            }
        }
        break;
    case EVT_FUNC_END:
        break;
    }
}

void Evt_R317S08_Func(Event* evt, u32)
{
    if (evt->func_no == EVT_FUNC_BEGIN) {
        deleteRoomEffect();
        evt->CancelNoSet();
    }
}

void Evt_R317S09_Func(Event* evt, u32)
{
    bool is_button = false;

    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        deleteRoomEffect();
        evt->CancelNoSet();
        RMF_ON(RMF_MISSED_S09);
        if (Rnd() & 0x80) {
            RMF_ON(RMF_OTHER_BUTTON_S09);
        } else {
            RMF_OFF(RMF_OTHER_BUTTON_S09);
        }
        break;
    case EVT_FUNC_MOVE:
        if (pWork->level == 0) {
            if ((evt->cut == 8 && evt->frame >= 16) || (evt->cut == 9 && evt->frame >= 0)) {
                is_button = true;
            }
        } else if (pWork->level == 1) {
            if ((evt->cut == 8 && evt->frame >= 10) || (evt->cut == 9 && evt->frame >= 0)) {
                is_button = true;
            }
        } else {
            if ((evt->cut == 8 && evt->frame >= 4) || (evt->cut == 9 && evt->frame >= 0)) {
                is_button = true;
            }
        }
        if (is_button == true) {
            SPF_OFF(STOP_FLAG_17);
            if (RMF_CK(RMF_MISSED_S09)) {
                int disp = !RMF_CK(RMF_OTHER_BUTTON_S09) ? 4 : 3;
                evt->ActBtnInit();
                ActBtn.set(ACTION_TYPE_NO_TEXT, SCE_PRIORITY_5, (void*)pushButton2, NULL, 0x42, (ActionButton::DISP_FLAG)disp,
                           ACTION_FUNC_TYPE_CALL, NULL);
            }
        }
        break;
    case EVT_FUNC_END:
        break;
    }
}

void Evt_R317S10_Func(Event* evt, u32)
{
    if (evt->func_no == EVT_FUNC_BEGIN) {
        deleteRoomEffect();
        evt->CancelNoSet();
    }
}

void Evt_R317S11_Func(Event* evt, u32)
{
    bool is_button = false;

    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        deleteRoomEffect();
        evt->CancelNoSet();
        RMF_ON(RMF_MISSED_S11);
        if (Rnd() & 0x80) {
            RMF_ON(RMF_OTHER_BUTTON_S11);
        } else {
            RMF_OFF(RMF_OTHER_BUTTON_S11);
        }
        break;
    case EVT_FUNC_MOVE:
        if (pWork->level == 0) {
            if (evt->cut == 2 && evt->frame >= 74) {
                is_button = true;
            }
        } else if (pWork->level == 1) {
            if (evt->cut == 2 && evt->frame >= 68) {
                is_button = true;
            }
        } else {
            if (evt->cut == 2 && evt->frame >= 62) {
                is_button = true;
            }
        }
        if (is_button == true) {
            SPF_OFF(STOP_FLAG_17);
            if (RMF_CK(RMF_MISSED_S11)) {
                int disp = !RMF_CK(RMF_OTHER_BUTTON_S11) ? 4 : 3;
                evt->ActBtnInit();
                ActBtn.set(ACTION_TYPE_NO_TEXT, SCE_PRIORITY_5, (void*)pushButton3, NULL, 0x42, (ActionButton::DISP_FLAG)disp,
                           ACTION_FUNC_TYPE_CALL, NULL);
            }
        }
        break;
    case EVT_FUNC_END:
        break;
    }
}

void Evt_R317S12_Func(Event* evt, u32)
{
    if (evt->func_no == EVT_FUNC_BEGIN) {
        deleteRoomEffect();
        evt->CancelNoSet();
    }
}

void Evt_R317S13_Func(Event* evt, u32)
{
    bool is_button = false;

    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        deleteRoomEffect();
        evt->CancelNoSet();
        RMF_ON(RMF_MISSED_S13);
        pWork->push_num = 0;
        if (Rnd() & 0x80) {
            RMF_ON(RMF_OTHER_BUTTON_S13);
        } else {
            RMF_OFF(RMF_OTHER_BUTTON_S13);
        }
        break;
    case EVT_FUNC_MOVE:
        if (pWork->level == 0) {
            if (evt->cut == 10 && evt->getFrame() >= 0) {
                is_button = true;
            }
        } else if (pWork->level == 1) {
            if ((evt->cut == 9 && evt->getFrame() >= 15) || (evt->cut == 10 && evt->getFrame() >= 0)) {
                is_button = true;
            }
        } else {
            if ((evt->cut == 9 && evt->getFrame() >= 0) || (evt->cut == 10 && evt->getFrame() >= 0)) {
                is_button = true;
            }
        }
        if (is_button == true) {
            SPF_OFF(STOP_FLAG_17);
            int disp;
            if (evt->cut == 10 && evt->getFrame() >= 40) {
                disp = !RMF_CK(RMF_OTHER_BUTTON_S13) ? 2 : 13;
            } else {
                disp = RMF_CK(RMF_OTHER_BUTTON_S13) ? 2 : 13;
            }
            evt->ActBtnInit();
            ActBtn.set(ACTION_TYPE_NO_TEXT, SCE_PRIORITY_5, NULL, NULL, 0x42, (ActionButton::DISP_FLAG)disp, ACTION_FUNC_TYPE_CALL,
                       NULL);
            int level = pWork->level;
            int num = 17;
            if (level == 1) {
                num = 13;
            }
            if (level == 2) {
                num = 8;
            }
            if (disp == 2) {
                if (Key.trg & 0x10000000000) {
                    pWork->push_num++;
                }
            } else {
                if (Key.trg & 0x40000000000) {
                    pWork->push_num++;
                }
            }
            if (pWork->push_num >= num) {
                RMF_OFF(RMF_MISSED_S13);
            }
        }
        break;
    case EVT_FUNC_END:
        break;
    }
}

void Evt_R317S14_Func(Event* evt, u32)
{
    if (evt->func_no == EVT_FUNC_BEGIN) {
        deleteRoomEffect();
        evt->CancelNoSet();
    }
}
