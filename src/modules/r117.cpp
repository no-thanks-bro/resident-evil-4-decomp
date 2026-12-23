/* Room 117: the puzzle of the three coloured lights that opens the bars, and the way down to Ashley */
#include "new.h"
#include "noname.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "act_btn.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em.h"
#include "em_ctrl.h"
#include "em_door.h"
#include "em_wrap.h"
#include "esp06.h"
#include "esp_array.h"
#include "esp_sub.h"
#include "est.h"
#include "event.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "math.h"
#include "mes.h"
#include "model.h"
#include "motion.h"
#include "pad.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2snd.h"
#include "read.h"
#include "rnd.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"
#include "st1.h"

/* What the game remembers of this room. */
enum R117_SAVE_FLAG {
    RSF_LIGHT_SOLVED = 1,
    RSF_LIGHT_ON = 2,
    RSF_LIGHT_ROT_0 = 3,             /* one for each of the four places of the first light */
    RSF_LIGHT_ROT_1 = 7,
    RSF_LIGHT_ROT_2 = 11,
    RSF_LAMP_ROT_0 = 15,             /* the same for the three lamps */
    RSF_LAMP_ROT_1 = 19,
    RSF_LAMP_ROT_2 = 23
};

struct R117_STEP {
    u8 no;                           /* 0x00: number in light_func */
    u8 sub;                          /* 0x01 */
};

struct R117_WORK {
    union {
        R117_STEP step;              /* 0x00: of the lights */
        u16 step_all;
    };
    s8 select;                       /* 0x02: the light that is turned */
    s8 light_rot[3];                 /* 0x03: how the lights are turned, in quarters */
    s8 lamp_rot[3];                  /* 0x06: the same for the lamps, from where they were at the start */
    cEsp* light[3];                  /* 0x0C */
    cObj* lamp[3];                   /* 0x18 */
    cObj* chandelier;                /* 0x24 */
    u32 snd_id;                      /* 0x28: the sound of the bars */
    u8 field_0x2c[0x10];             /* 0x2C */
    MODULE_DAT* em_module;           /* 0x3C */
};

static R117_WORK* pWork;

static void initLight();
static void setLight(int kind);
static void moveLamp(int no);
static void event00Task();
static void event10Task();
static void lightTask();
static void lightStart();
static void lightSelect();
static void lightEnd(int clear);
static void turnLight(int no, float dir);
static void openBars();
static void jumpTask();
static void toolStart();
static void toolEnd();
static void thunderTask();
void Evt_R117S00_Func(Event* evt, u32 no);
void Evt_R117S10_Func(Event* evt, u32 no);

static void (*light_func[2])() = { lightStart, lightSelect };

static const Vec chandelier_pos = { 0.0f, 9826.0f, -2072.0f };
static const Vec chandelier_ang = { 0.0f, 0.0f, 0.0f };

void R117Init()
{
    cEmDoor* door;

    pWork = (R117_WORK*)mem_calloc(sizeof(R117_WORK), NULL, 0, true, 13, 16);
    SceExec(SCE_TASK_ANY, (void*)thunderTask, NULL, 0, SCE_PRIORITY_2, NULL);
    pWork->chandelier = SetObjSmd(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), chandelier_pos, chandelier_ang, 0x10, true);
    pWork->chandelier->be_flag |= BE_NO_CLIP;
    initLight();
    if (!SCF_CK(SCENARIO_FLAG_0B)) {
        if (getRoomEtcDoor(0, &door, 1) != 0) {
            door->setCloseLock();
        }
        EmReadSearch(3, NULL, 0);
        SceAtDataSet_exec(7, SCE_LEVEL_ANY, 0, (void*)event00Task, NULL, 1);
        SceAtDataSet_exec(4, SCE_LEVEL_ANY, 0, (void*)jumpTask, NULL, 1);
        EvtMgr.SetFunc("evt_r117s00_func", (u32)Evt_R117S00_Func);
        EvtMgr.SetFunc("evt_r117s10_func", (u32)Evt_R117S10_Func);
        pWork->em_module = SearchEmModule(3);
    } else {
        if (!SYS_CK(SYSTEM_FLAG_17) && pG->part == 0) {
            setEm(0x50, -1, false, true, false);
            setEm(0x51, -1, false, true, false);
        }
        SmdGetObjPtr(0x2E)->be_flag &= ~BE_TRANS;
        EstSet(NULL, -1, NULL, NULL, 1, 0x27, 1, 2, NULL, NULL);
        SceAtSetEnable(2, false);
    }
    if (pG->part == 1) {
        EstSet(pPL, -1, NULL, NULL, 3, 2, 0x800, 0, NULL, NULL);
        EstSet(pPL, -1, NULL, NULL, 1, 0x26, 0x800, 0, NULL, NULL);
    }
}

static void initLight()
{
    int i;

    if (RSF_CK(pG->room_no, RSF_LIGHT_SOLVED)) {
        pWork->light_rot[0] = 0;
        pWork->light_rot[1] = 0;
        pWork->light_rot[2] = 0;
        openBars();
        EstSet(NULL, -1, NULL, NULL, 1, 0x25, 1, 2, NULL, NULL);
        for (i = 0; i < 4; i++) {
            if (RSF_CK(pG->room_no, i + RSF_LAMP_ROT_0)) {
                pWork->lamp_rot[0] = i;
            }
            if (RSF_CK(pG->room_no, i + RSF_LAMP_ROT_1)) {
                pWork->lamp_rot[1] = i;
            }
            if (RSF_CK(pG->room_no, i + RSF_LAMP_ROT_2)) {
                pWork->lamp_rot[2] = i;
            }
        }
    } else {
        SceAtDataSet_exec(8, SCE_LEVEL_ANY, 8, (void*)lightTask, NULL, 1);
        if (!RSF_CK(pG->room_no, RSF_LIGHT_ON)) {
            pWork->light_rot[0] = 2;
            pWork->light_rot[1] = 3;
            pWork->light_rot[2] = 1;
            for (i = RSF_LIGHT_ROT_0; i < RSF_LAMP_ROT_0; i++) {
                RSF_OFF(pG->room_no, i);
            }
            RSF_ON(pG->room_no, pWork->light_rot[0] + RSF_LIGHT_ROT_0);
            RSF_ON(pG->room_no, pWork->light_rot[1] + RSF_LIGHT_ROT_1);
            RSF_ON(pG->room_no, pWork->light_rot[2] + RSF_LIGHT_ROT_2);
            pWork->lamp_rot[0] = 0;
            pWork->lamp_rot[1] = 0;
            pWork->lamp_rot[2] = 0;
            for (i = RSF_LAMP_ROT_0; i < RSF_LAMP_ROT_0 + 12; i++) {
                RSF_OFF(pG->room_no, i);
            }
            RSF_ON(pG->room_no, pWork->lamp_rot[0] + RSF_LAMP_ROT_0);
            RSF_ON(pG->room_no, pWork->lamp_rot[1] + RSF_LAMP_ROT_1);
            RSF_ON(pG->room_no, pWork->lamp_rot[2] + RSF_LAMP_ROT_2);
        } else {
            for (i = 0; i < 4; i++) {
                if (RSF_CK(pG->room_no, i + RSF_LIGHT_ROT_0)) {
                    pWork->light_rot[0] = i;
                }
                if (RSF_CK(pG->room_no, i + RSF_LIGHT_ROT_1)) {
                    pWork->light_rot[1] = i;
                }
                if (RSF_CK(pG->room_no, i + RSF_LIGHT_ROT_2)) {
                    pWork->light_rot[2] = i;
                }
                if (RSF_CK(pG->room_no, i + RSF_LAMP_ROT_0)) {
                    pWork->lamp_rot[0] = i;
                }
                if (RSF_CK(pG->room_no, i + RSF_LAMP_ROT_1)) {
                    pWork->lamp_rot[1] = i;
                }
                if (RSF_CK(pG->room_no, i + RSF_LAMP_ROT_2)) {
                    pWork->lamp_rot[2] = i;
                }
            }
            EstSet(NULL, -1, NULL, NULL, 1, 0, 1, 2, NULL, NULL);
            EstSet(NULL, -1, NULL, NULL, 1, 1, 1, 2, NULL, NULL);
            EstSet(NULL, -1, NULL, NULL, 1, 2, 1, 2, NULL, NULL);
            EstSet(NULL, -1, NULL, NULL, 1, 3, 1, 2, NULL, NULL);
            setLight(1);
        }
        EstSet(NULL, -1, NULL, NULL, 1, 0x11, 1, 3, NULL, NULL);
        SceAtSetEnable(5, false);
    }
    pWork->lamp[0] = SmdGetObjPtr(0x32);
    pWork->lamp[0]->ang.z = pWork->lamp_rot[0] * 1.5707964f;
    pWork->lamp[0]->matUpdate();
    pWork->lamp[1] = SmdGetObjPtr(0x30);
    pWork->lamp[1]->ang.z = pWork->lamp_rot[1] * 1.5707964f;
    pWork->lamp[1]->matUpdate();
    pWork->lamp[2] = SmdGetObjPtr(0x31);
    pWork->lamp[2]->ang.z = pWork->lamp_rot[2] * 1.5707964f;
    pWork->lamp[2]->matUpdate();
}

/* Makes the three lights: 1 = apart, 2 = they come together, 3 = they go apart again, 4 = one on the other, 0 = none */
static void setLight(int kind)
{
    u8 est_no[3];

    if (pWork->light[0]) {
        PushEsp(pWork->light[0]);
    }
    if (pWork->light[1]) {
        PushEsp(pWork->light[1]);
    }
    if (pWork->light[2]) {
        PushEsp(pWork->light[2]);
    }
    switch (kind) {
    case 1:
        est_no[0] = 5;
        est_no[1] = 13;
        est_no[2] = 9;
        break;
    case 2:
        est_no[0] = 6;
        est_no[1] = 14;
        est_no[2] = 10;
        break;
    case 3:
        est_no[0] = 7;
        est_no[1] = 15;
        est_no[2] = 11;
        break;
    case 4:
        est_no[0] = 8;
        est_no[1] = 16;
        est_no[2] = 12;
        break;
    default:
        pWork->light[0] = pWork->light[1] = pWork->light[2] = NULL;
        break;
    }
    if (kind != 0) {
        if (EspEstSetSelect(1, est_no[0], 0, &pWork->light[0], 1) == 1) {
            pWork->light[0]->ang.z = pWork->light_rot[0] * 1.5707964f;
        } else {
            pWork->light[0] = NULL;
        }
        if (EspEstSetSelect(1, est_no[1], 0, &pWork->light[1], 1) == 1) {
            pWork->light[1]->ang.z = pWork->light_rot[1] * 1.5707964f;
        } else {
            pWork->light[1] = NULL;
        }
        if (EspEstSetSelect(1, est_no[2], 0, &pWork->light[2], 1) == 1) {
            pWork->light[2]->ang.z = pWork->light_rot[2] * 1.5707964f;
        } else {
            pWork->light[2] = NULL;
        }
    }
}

void R117Main()
{
    if (RSF_CK(pG->room_no, RSF_LIGHT_ON)) {
        moveLamp(0);
        moveLamp(1);
        moveLamp(2);
    }
}

/* Turns the lamp to its light. */
static void moveLamp(int no)
{
    Vec dir;
    Vec ang;
    Mtx mat;
    Vec up = { 0.0f, 1.0f, 0.0f };
    int smd_no;

    switch (no) {
    case 0:
        smd_no = 0x1B;
        break;
    case 1:
        smd_no = 0x19;
        break;
    case 2:
        smd_no = 0x1A;
        break;
    default:
        return;
    }
    PSVECSubtract(&SmdGetObjPtr(smd_no)->pos, &pWork->light[no]->pos, &dir);
    SetOrientationZX(&dir, &up, mat);
    Matrix2AxisAngle(mat, ang);
    SmdGetObjPtr(smd_no)->ang = ang;
    SmdGetObjPtr(smd_no)->matUpdate();
}

/* Leon finds Ashley. */
static void event00Task()
{
    cEmDoor* door;

    SCF_ON(SCENARIO_FLAG_0B);
    Flg_off(pG->door_flag, 32);
    EvtMgr.EvtReadExec("event/evd/r117s00.evd", 0, 0);
    EvtMgr.EvtPosSet(9088.47f, 4213.93f, -5096.69f, -0.92355f);
    STA_OFF(STATUS_FLAG_73);
    STA_ON(STATUS_FLAG_65);
    SubCharInit(1, pPL->pos, pPL->ang.y);
    SubCharCtrl((SCC_MODE)4, 0);
    SceSleep(2);
    OpeOwTypeSet(3);
    OpeSetOpenTerm((OpeMdtNo)10, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    if (pG->clear_cnt == 0) {
        FadeOut(1, 0);
        SceAtExecute(0x8F);
        SceSleep(1);
    }
    SceAtDataSet_exec(6, SCE_LEVEL_ANY, 0, (void*)event10Task, NULL, 1);
    if (getRoomEtcDoor(0, &door, 1) != 0) {
        door->setNormal();
    }
    SceExit();
}

static void event10Task()
{
    Vec pos = { 9245.0f, -2507.0f, 2706.0f };

    SceEventStart(false);
    SYS_ON(SYSTEM_FLAG_15);
    EmMgr.destroy(pSUB);
    STA_OFF(STATUS_FLAG_65);
    SceSleep(3);
    EvtMgr.EvtReadExec("event/evd/r117s10.evd", 0, 0x10);
    EvtMgr.EvtPosSet(9086.52f, -2507.5f, 2839.55f, -0.46459f);
    EffectEspDelete(0x2001, 3, NULL, NULL);
    EffectEspgenDelete(0x2001, 3, NULL);
    EffectEfmDelete(0x2001, 3, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 0x27, 0x2001, 3, NULL, NULL);
    SceEventEnd(0);
    STA_ON(STATUS_FLAG_65);
    setPosAng(pPL, pos, -0.46134f);
    SubCharInit(1, pPL->pos, pPL->ang.y);
    SubCharCtrl((SCC_MODE)1, 0);
    SndBgmTblSet(0x117, 1);
    pG->part = 1;
    SceSetChapterEnd((CHAPTER_NO)3, -1);
    EstSet(pPL, -1, NULL, NULL, 3, 2, 0x800, 0, NULL, NULL);
    EstSet(pPL, -1, NULL, NULL, 1, 0x26, 0x800, 0, NULL, NULL);
    SceAtSetEnable(2, false);
    SceExit();
}

/* The three lights that have to make the sign on the wall */
static void lightTask()
{
    pWork->step_all = 0;
    for (;;) {
        light_func[pWork->step.no]();
        SceSleep(1);
    }
}

static void lightStart()
{
    SceEventStart(true);
    if (!RSF_CK(pG->room_no, RSF_LIGHT_ON)) {
        EstSet(NULL, -1, NULL, NULL, 1, 0x29, 1, 4, NULL, NULL);
        CamCtrl.CutCall(4);
        SceSleep(30);
        setLight(1);
        EstSet(NULL, -1, NULL, NULL, 1, 0, 1, 2, NULL, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 1, 1, 2, NULL, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 2, 1, 2, NULL, NULL);
        EstSet(NULL, -1, NULL, NULL, 1, 3, 1, 2, NULL, NULL);
        RoomSeCall(15, NULL, 0, 0, NULL);
        RSF_ON(pG->room_no, RSF_LIGHT_ON);
        while (CamCtrl.IsMotionEnd() == 0) {
            SceSleep(1);
        }
        SceSleep(30);
    }
    EffectEspDelete(1, 4, NULL, NULL);
    EffectEspgenDelete(1, 4, NULL);
    EffectEfmDelete(1, 4, NULL);
    CamCtrl.CutCall(2);
    pWork->step.no++;
}

/* Shows a message with a question; what the player chose. */
static inline int mesSelect(int no)
{
    cMes.MesSet(no, 100, mesBottom(), 0x100052, 0, 0, 4);
    return SceMesGetSelection();
}

static void lightSelect()
{
    /* the picture of all three lights together, by how each one is turned */
    const u8 est_no[4][4][4] = {
        { { 0x17, 0x18, 0x16, 0x15 }, { 0x21, 0x24, 0x23, 0x22 }, { 0x1D, 0x20, 0x1F, 0x1E }, { 0x19, 0x1C, 0x1B, 0x1A } },
        { { 0x1A, 0x19, 0x1C, 0x1B }, { 0x15, 0x17, 0x18, 0x16 }, { 0x22, 0x21, 0x24, 0x23 }, { 0x1E, 0x1D, 0x20, 0x1F } },
        { { 0x1F, 0x1E, 0x1D, 0x20 }, { 0x1B, 0x1A, 0x19, 0x1C }, { 0x16, 0x15, 0x17, 0x18 }, { 0x23, 0x22, 0x21, 0x24 } },
        { { 0x24, 0x23, 0x22, 0x21 }, { 0x20, 0x1F, 0x1E, 0x1D }, { 0x1C, 0x1B, 0x1A, 0x19 }, { 0x18, 0x16, 0x15, 0x17 } }
    };
    const float rot[4] = { 0.0f, 1.0f, 2.0f, 3.0f };
    cEsp* esp;

    switch (pWork->step.sub) {
    case 0: {
        int sel = mesSelect(3);

        switch (sel) {
        case -1:
        case 5:
            lightEnd(0);
            SceExit();
            pWork->step.no++;
            break;
        case 4:
            pWork->step.sub = 2;
            break;
        default:
            pWork->step.sub++;
            pWork->select = sel - 1;
            break;
        }
        break;
    }
    case 1: {
        int light_old = pWork->light_rot[pWork->select];
        int lamp_old = pWork->lamp_rot[pWork->select];

        if (mesSelect(4) != 1) {
            pWork->step.sub--;
        } else {
            pWork->light_rot[pWork->select]--;
            pWork->lamp_rot[pWork->select]--;
            pWork->light_rot[pWork->select] = ROUND_LIMIT(pWork->light_rot[pWork->select], 0, 3);
            pWork->lamp_rot[pWork->select] = ROUND_LIMIT(pWork->lamp_rot[pWork->select], 0, 3);
            turnLight(pWork->select, -1.0f);
            RSF_OFF(pG->room_no, pWork->select * 4 + light_old + RSF_LIGHT_ROT_0);
            RSF_OFF(pG->room_no, pWork->select * 4 + lamp_old + RSF_LAMP_ROT_0);
            RSF_ON(pG->room_no, pWork->select * 4 + pWork->light_rot[pWork->select] + RSF_LIGHT_ROT_0);
            RSF_ON(pG->room_no, pWork->select * 4 + pWork->lamp_rot[pWork->select] + RSF_LAMP_ROT_0);
        }
        break;
    }
    case 2: {
        CamCtrl.CutCall(6);
        setLight(2);
        cEsp06* light = (cEsp06*)pWork->light[0];
        do {
            if (light->isEnd()) {
                break;
            }
            SceSleep(1);
        } while (1);
        EffectEspDelete(1, 3, NULL, NULL);
        EffectEspgenDelete(1, 3, NULL);
        EffectEfmDelete(1, 3, NULL);
        setLight(4);
        if (EspEstSetSelect(1, est_no[pWork->light_rot[0]][pWork->light_rot[1]][pWork->light_rot[2]], 0, &esp, 1) == 1) {
            esp->ang.z = rot[pWork->light_rot[0]] * 1.5707964f;
        }
        if (pWork->light_rot[0] == 0 && pWork->light_rot[1] == 0 && pWork->light_rot[2] == 0) {
            RoomSeCall(4, NULL, 0, 0, NULL);
            EstSet(NULL, -1, NULL, NULL, 1, 4, 1, 2, NULL, NULL);
            SceSleep(60);
            pWork->step.sub++;
        } else {
            SceSleep(15);
            SceMesSet(5, 0x20, 1, 100, mesBottom());
            CamCtrl.CutCall(7);
            setLight(3);
            EstSet(NULL, -1, NULL, NULL, 1, 0x11, 1, 3, NULL, NULL);
            light = (cEsp06*)pWork->light[0];
            do {
                if (light->isEnd()) {
                    break;
                }
                SceSleep(1);
            } while (1);
            setLight(1);
            while (CamCtrl.IsMotionEnd() == 0) {
                SceSleep(1);
            }
            CamCtrl.CutCall(2);
            pWork->step.sub = 0;
        }
        break;
    }
    case 3:
        RSF_ON(pG->room_no, RSF_LIGHT_SOLVED);
        SceAtDataReset(8);
        CamCtrl.CutCall(5);
        pWork->snd_id = RoomSeCall(13, NULL, 0, 0, NULL);
        SceSetEventCancel(true, (void*)lightEnd, (void*)1, -1, true);
        EstSet(NULL, -1, NULL, NULL, 1, 0x28, 1, 0, NULL, NULL);
        for (int i = 0; i < 150; i++) {
            SmdGetObjPtr(1)->pos.y += 22.0f;
            SmdGetObjPtr(1)->matUpdate();
            SmdGetObjPtr(2)->pos.y += 22.0f;
            SmdGetObjPtr(2)->matUpdate();
            if (i == 110) {
                RoomSeCall(14, NULL, 0, 0, NULL);
            }
            SceSleep(1);
        }
        SceSetEventCancel(false, NULL, NULL, -1, true);
        lightEnd(1);
        SceExit();
        break;
    }
}

static void lightEnd(int clear)
{
    Vec pos = { -2910.0f, 4000.0f, 6610.0f };

    if (clear) {
        SndStop(pWork->snd_id, 0);
        openBars();
        RSF_OFF(pG->room_no, RSF_LIGHT_ON);
        EffectEspDelete(1, 2, NULL, NULL);
        EffectEspgenDelete(1, 2, NULL);
        EffectEfmDelete(1, 2, NULL);
        setLight(0);
        EstSet(NULL, -1, NULL, NULL, 1, 0x25, 0x801, 2, NULL, NULL);
    }
    setPosAng(pPL, pos, -3.11f);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* Turns a light and its lamp by a quarter. */
static void turnLight(int no, float dir)
{
    const float speed[10] = { 1.0f, 3.0f, 6.0f, 10.0f, 15.0f, 20.0f, 25.0f, 6.0f, 3.0f, 1.0f };

    RoomSeCall(5, NULL, 0, 0, NULL);
    for (int i = 0; i < 10; i++) {
        float add = speed[i] * 0.017453292f * dir;

        pWork->light[no]->ang.z += add;
        pWork->lamp[no]->ang.z += add;
        pWork->lamp[no]->matUpdate();
        SceSleep(1);
    }
    pWork->light[no]->ang.z = pWork->light_rot[no] * 1.5707964f;
    pWork->lamp[no]->ang.z = pWork->lamp_rot[no] * 1.5707964f;
    pWork->lamp[no]->matUpdate();
}

/* The bars in front of Ashley are gone. */
static void openBars()
{
    SceAtSetEnable(9, false);
    SceAtSetEnable(10, false);
    SmdGetObjPtr(1)->be_flag &= ~BE_TRANS;
    SmdGetObjPtr(2)->be_flag &= ~BE_TRANS;
    SceAtSetEnable(12, false);
    SceAtSetEnable(13, false);
    SceAtSetEnable(4, false);
    SceAtSetEnable(3, false);
    SceAtSetEnable(5, true);
}

/* Leon jumps to the chandelier, swings on it and jumps off to one side or the other. */
static void jumpTask()
{
    float z = 0.0f;
    float x = 0.0f;
    u32 pl_motion = 0;
    u32 obj_motion = 0;
    int is_far = 0;

    pPL->beginEvent(0);
    pWork->chandelier->beginEvent(0);
    pPL->dmg_info.time = 0x80;
    pPL->pos.x = -258.0f;
    pPL->pos.z = chandelier_pos.z - 5927.0f;
    setPosAng(pPL, pPL->pos, chandelier_ang.y);
    pPL->cModel::motionSet(DataAdr(pG->room_data, 37), 3, 0, 1, 0);
    pWork->chandelier->motionSet(DataAdr(pG->room_data, 33), 3, 0, 1, 0);
    PlSeCall(0x29, &pPL->pos, 0, 0, NULL);
    u32 count = 0;
    do {
        count++;
        if (count == 30) {
            RoomSeCall(8, &pPL->pos, 0, 0, NULL);
        }
        if (MotionGetState(pPL) & 4) {
            break;
        }
        SceSleep(1);
    } while (1);
    pPL->cModel::motionSet(DataAdr(pG->room_data, 38), 3, 0, 5, 0);
    pWork->chandelier->motionSet(DataAdr(pG->room_data, 34), 3, 0, 5, 0);
    int can_jump = 1;
    RoomSeCall(0x13, &pPL->pos, 0, 0, NULL);
    int loop = 1;
    count = 0;
    while (loop) {
        if (MotionGetState(pPL) & 1) {
            RoomSeCall(0x13, &pPL->pos, 0, 0, NULL);
        }
        if (can_jump) {
            ActBtn.set((ACTION_TYPE)0x3E, SCE_PRIORITY_5, NULL, NULL, 2, (ActionButton::DISP_FLAG)1, ACTION_FUNC_TYPE_CALL, NULL);
            if (Key.trg & 0x10000000000) {
                if (pPL->pos.z >= -1000.0f) {
                    x = -606.0f;
                    z = chandelier_pos.z + 1964.0f;
                    pl_motion = DataAdr(pG->room_data, 39);
                    obj_motion = DataAdr(pG->room_data, 35);
                    is_far = 1;
                } else {
                    x = -647.0f;
                    z = chandelier_pos.z + 926.0f;
                    pl_motion = DataAdr(pG->room_data, 40);
                    obj_motion = DataAdr(pG->room_data, 36);
                    is_far = 0;
                }
                loop = 0;
            }
        }
        count++;
        if (count >= 50) {
            can_jump = 1;
        }
        SceSleep(1);
    }
    pPL->pos.x = x;
    pPL->pos.z = z;
    setPosAng(pPL, pPL->pos, pPL->ang.y);
    pPL->cModel::motionSet(pl_motion, 3, 0, 0x201, 0);
    pWork->chandelier->motionSet(obj_motion, 3, 0, 1, 0);
    count = 0;
    PlSeCall(0x29, &pPL->pos, 0, 0, NULL);
    while (!(MotionGetState(pPL) & 4)) {
        count++;
        if (is_far == 1) {
            if (count == 31) {
                FootSeCall(13, &pPL->pos, 0, 0);
            } else if (count == 33) {
                FootSeCall(14, &pPL->pos, 0, 0);
            }
        } else if (count == 38) {
            FootSeCall(5, &pPL->pos, 0, 0);
        }
        if (count == 30) {
            RoomSeCall(0x14, &pWork->chandelier->pos, 0, 0, NULL);
        }
        SceSleep(1);
    }
    pPL->dmg_info.time = 0;
    pPL->endEvent(0);
    pWork->chandelier->endEvent(0);
    SceExit();
}

/* The colour of the room while the lightning is there */
static void toolStart()
{
    SmdGetObjPtr(0)->model_info->color.r = 0x5F;
    SmdGetObjPtr(0)->model_info->color.g = 0x87;
    SmdGetObjPtr(0)->model_info->color.b = 0x9B;
}

static void toolEnd()
{
    SmdGetObjPtr(0)->model_info->color.r = 0x32;
    SmdGetObjPtr(0)->model_info->color.g = 0x35;
    SmdGetObjPtr(0)->model_info->color.b = 0x35;
}

static void thunderTask()
{
    SceSleep(1);
    int wait = (u8)(Rnd() % 30) * 5 + 90;
    EffSetToolStateCallBack(0, toolStart, toolEnd);
    for (;;) {
        if (wait == 0) {
            if (EffGetAreaState(2)) {
                EstSet(NULL, -1, NULL, NULL, 1, 0x14, 1, 0, NULL, NULL);
            }
            wait = Rnd() % 30 * 8 + 150;
            SceSndCallThunder();
        }
        wait--;
        SceSleep(1);
    }
}

void Evt_R117S00_Func(Event* evt, u32 no)
{
}

void Evt_R117S10_Func(Event* evt, u32 no)
{
    switch (evt->func_no) {
    case EVT_FUNC_MOVE:
        break;
    case EVT_FUNC_END:
        SmdGetObjPtr(0x2E)->be_flag &= ~BE_TRANS;
        break;
    case EVT_FUNC_CANCEL:
        SmdGetObjPtr(0x2E)->be_flag &= ~BE_TRANS;
        break;
    }
}
