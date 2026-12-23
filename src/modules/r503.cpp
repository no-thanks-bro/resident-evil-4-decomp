/* Room 503: three lights on the wall that the player turns with three dials */
#include "new.h"
#include "noname.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "cam_ctrl.h"
#include "em_ctrl.h"
#include "em_wrap.h"
#include "esp06.h"
#include "esp_array.h"
#include "esp_sub.h"
#include "est.h"
#include "event.h"
#include "fade.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "math.h"
#include "mes.h"
#include "ps2snd.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "se_at.h"

/* What the game remembers of this room: three lights with four places each, three dials with four places each. */
enum R503_SAVE_FLAG {
    RSF_DOOR_OPEN = 1,
    RSF_LIGHT_ON = 2,
    RSF_LIGHT_POS = 3,
    RSF_DIAL_POS = 15,
    RSF_POS_END = 27,
    RSF_EVENT_S00_DONE = 27          /* the first number behind the places */
};

struct R503_STEP {
    u8 no;                           /* 0x00 */
    u8 sub;                          /* 0x01 */
};

struct R503_WORK {
    union {
        R503_STEP step;              /* 0x00 */
        u16 step_all;
    };
    s8 select;                       /* 0x02 */
    s8 light_pos[3];                 /* 0x03: 0 to 3, quarters of a turn */
    s8 dial_pos[3];                  /* 0x06 */
    cObj* dial[3];                   /* 0x0C */
    cEsp* light[3];                  /* 0x18 */
    u8 field_0x24[0x18];             /* 0x24 */
    int se;                          /* 0x3C */
    Vec door_pos[2];                 /* 0x40 */
    cObj* obj;                       /* 0x60 */
};

static R503_WORK* pWork;

static void puzzleInit();
static void setLight(int color);
static void closeDoor();
static void openDoor();
static void turnToLight(int no);
static void puzzleTask();
static void puzzleStart();
static void puzzleMain();
static void puzzleEnd(int solved);
static void turnLight(int no, float dir);
static void mesTask0();
static void mesTask1();
static void seAreaTask();
static void musicTask();

static void (*puzzle_func[])() = { puzzleStart, puzzleMain };

static const Vec obj_pos = { 0.0f, 9826.0f, -2072.0f };
static const Vec obj_ang = { 0.0f, 0.0f, 0.0f };

void R503Init()
{
    pWork = (R503_WORK*)mem_calloc(sizeof(R503_WORK), NULL, 0, true, 13, 16);
    pWork->obj = SetObjSmd(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), obj_pos, obj_ang, 0x10, true);
    pWork->obj->be_flag |= BE_NO_CLIP;
    SceAtSetEnable(23, false);
    puzzleInit();
    closeDoor();
    pWork->door_pos[0] = SmdGetObjPtr(1)->pos;
    pWork->door_pos[1] = SmdGetObjPtr(2)->pos;
    SceAtDataSet_exec(0, SCE_LEVEL_ANY, 0, (void*)mesTask0, NULL, 1);
    SceAtDataSet_exec(17, SCE_LEVEL_ANY, 0, (void*)mesTask1, NULL, 1);
    SceAtSetEnable(19, false);
    SceExec(SCE_TASK_ANY, (void*)seAreaTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExec(SCE_TASK_ANY, (void*)musicTask, NULL, 0, SCE_PRIORITY_2, NULL);
}

static void puzzleInit()
{
    int i;

    if (RSF_CK(pG->room_no, RSF_DOOR_OPEN)) {
        pWork->light_pos[0] = 0;
        pWork->light_pos[1] = 0;
        pWork->light_pos[2] = 0;
        closeDoor();
        EstSet(NULL, -1, NULL, NULL, 1, 0x25, 1, 2, NULL, NULL);
        for (i = 0; i < 4; i++) {
            if (RSF_CK(pG->room_no, i + RSF_DIAL_POS)) {
                pWork->dial_pos[0] = i;
            }
            if (RSF_CK(pG->room_no, i + RSF_DIAL_POS + 4)) {
                pWork->dial_pos[1] = i;
            }
            if (RSF_CK(pG->room_no, i + RSF_DIAL_POS + 8)) {
                pWork->dial_pos[2] = i;
            }
        }
    } else {
        SceAtDataSet_exec(8, SCE_LEVEL_ANY, 8, (void*)puzzleTask, NULL, 1);
        if (!RSF_CK(pG->room_no, RSF_LIGHT_ON)) {
            pWork->light_pos[0] = 1;
            pWork->light_pos[1] = 3;
            pWork->light_pos[2] = 0;
            for (i = RSF_LIGHT_POS; i < RSF_DIAL_POS; i++) {
                RSF_OFF(pG->room_no, i);
            }
            RSF_ON(pG->room_no, pWork->light_pos[0] + RSF_LIGHT_POS);
            RSF_ON(pG->room_no, pWork->light_pos[1] + RSF_LIGHT_POS + 4);
            RSF_ON(pG->room_no, pWork->light_pos[2] + RSF_LIGHT_POS + 8);
            pWork->dial_pos[0] = 0;
            pWork->dial_pos[1] = 0;
            pWork->dial_pos[2] = 0;
            for (i = RSF_DIAL_POS; i < RSF_POS_END; i++) {
                RSF_OFF(pG->room_no, i);
            }
            RSF_ON(pG->room_no, pWork->dial_pos[0] + RSF_DIAL_POS);
            RSF_ON(pG->room_no, pWork->dial_pos[1] + RSF_DIAL_POS + 4);
            RSF_ON(pG->room_no, pWork->dial_pos[2] + RSF_DIAL_POS + 8);
        } else {
            for (i = 0; i < 4; i++) {
                if (RSF_CK(pG->room_no, i + RSF_LIGHT_POS)) {
                    pWork->light_pos[0] = i;
                }
                if (RSF_CK(pG->room_no, i + RSF_LIGHT_POS + 4)) {
                    pWork->light_pos[1] = i;
                }
                if (RSF_CK(pG->room_no, i + RSF_LIGHT_POS + 8)) {
                    pWork->light_pos[2] = i;
                }
                if (RSF_CK(pG->room_no, i + RSF_DIAL_POS)) {
                    pWork->dial_pos[0] = i;
                }
                if (RSF_CK(pG->room_no, i + RSF_DIAL_POS + 4)) {
                    pWork->dial_pos[1] = i;
                }
                if (RSF_CK(pG->room_no, i + RSF_DIAL_POS + 8)) {
                    pWork->dial_pos[2] = i;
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
    pWork->dial[0] = SmdGetObjPtr(0x32);
    pWork->dial[0]->ang.z = pWork->dial_pos[0] * (PI / 2.0f);
    pWork->dial[0]->matUpdate();
    pWork->dial[1] = SmdGetObjPtr(0x30);
    pWork->dial[1]->ang.z = pWork->dial_pos[1] * (PI / 2.0f);
    pWork->dial[1]->matUpdate();
    pWork->dial[2] = SmdGetObjPtr(0x31);
    pWork->dial[2]->ang.z = pWork->dial_pos[2] * (PI / 2.0f);
    pWork->dial[2]->matUpdate();
}

/* The three parts of the light on the wall; 0 = none. */
static void setLight(int color)
{
    u8 est[3];

    if (pWork->light[0]) {
        PushEsp(pWork->light[0]);
    }
    if (pWork->light[1]) {
        PushEsp(pWork->light[1]);
    }
    if (pWork->light[2]) {
        PushEsp(pWork->light[2]);
    }
    switch (color) {
    case 1:
        est[0] = 5;
        est[1] = 13;
        est[2] = 9;
        break;
    case 2:
        est[0] = 6;
        est[1] = 14;
        est[2] = 10;
        break;
    case 3:
        est[0] = 7;
        est[1] = 15;
        est[2] = 11;
        break;
    case 4:
        est[0] = 8;
        est[1] = 16;
        est[2] = 12;
        break;
    default:
        pWork->light[0] = pWork->light[1] = pWork->light[2] = NULL;
        break;
    }
    if (color) {
        if (EspEstSetSelect(1, est[0], 0, &pWork->light[0], 1) == 1) {
            pWork->light[0]->ang.z = pWork->light_pos[0] * (PI / 2.0f);
        } else {
            pWork->light[0] = NULL;
        }
        if (EspEstSetSelect(1, est[1], 0, &pWork->light[1], 1) == 1) {
            pWork->light[1]->ang.z = pWork->light_pos[1] * (PI / 2.0f);
        } else {
            pWork->light[1] = NULL;
        }
        if (EspEstSetSelect(1, est[2], 0, &pWork->light[2], 1) == 1) {
            pWork->light[2]->ang.z = pWork->light_pos[2] * (PI / 2.0f);
        } else {
            pWork->light[2] = NULL;
        }
    }
}

static void closeDoor()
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

static void openDoor()
{
    SmdGetObjPtr(1)->be_flag |= BE_TRANS;
    SmdGetObjPtr(2)->be_flag |= BE_TRANS;
    SmdGetObjPtr(1)->pos = pWork->door_pos[0];
    SmdGetObjPtr(2)->pos = pWork->door_pos[1];
}

void R503Main()
{
    if (RSF_CK(pG->room_no, RSF_LIGHT_ON)) {
        turnToLight(0);
        turnToLight(1);
        turnToLight(2);
    }
}

/* A lamp looks at the part of the light that it makes. */
static void turnToLight(int no)
{
    Vec dir;
    Vec ang;
    Mtx mat;
    Vec up = { 0.0f, 1.0f, 0.0f };
    int obj;

    switch (no) {
    case 0:
        obj = 0x1B;
        break;
    case 1:
        obj = 0x19;
        break;
    case 2:
        obj = 0x1A;
        break;
    default:
        return;
    }
    PSVECSubtract(&SmdGetObjPtr(obj)->pos, &pWork->light[no]->pos, &dir);
    SetOrientationZX(&dir, &up, mat);
    Matrix2AxisAngle(mat, ang);
    SmdGetObjPtr(obj)->ang = ang;
    SmdGetObjPtr(obj)->matUpdate();
}

static void puzzleTask()
{
    pWork->step_all = 0;
    for (;;) {
        puzzle_func[pWork->step.no]();
        SceSleep(1);
    }
}

static void puzzleStart()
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
        while (!CamCtrl.IsMotionEnd()) {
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

/* Shows a message with a choice; the answer. */
static inline int mesSelect(int no)
{
    cMes.MesSet(no, 100, mesBottom(), 0x100052, 0, 0, 4);
    return SceMesGetSelection();
}

static void puzzleMain()
{
    /* The picture that the three parts give together, for each of their places. */
    u8 est[4][4][4] = {
        { { 0x17, 0x18, 0x16, 0x15 }, { 0x21, 0x24, 0x23, 0x22 }, { 0x1D, 0x20, 0x1F, 0x1E }, { 0x19, 0x1C, 0x1B, 0x1A } },
        { { 0x1A, 0x19, 0x1C, 0x1B }, { 0x15, 0x17, 0x18, 0x16 }, { 0x22, 0x21, 0x24, 0x23 }, { 0x1E, 0x1D, 0x20, 0x1F } },
        { { 0x1F, 0x1E, 0x1D, 0x20 }, { 0x1B, 0x1A, 0x19, 0x1C }, { 0x16, 0x15, 0x17, 0x18 }, { 0x23, 0x22, 0x21, 0x24 } },
        { { 0x24, 0x23, 0x22, 0x21 }, { 0x20, 0x1F, 0x1E, 0x1D }, { 0x1C, 0x1B, 0x1A, 0x19 }, { 0x18, 0x16, 0x15, 0x17 } },
    };
    float est_ang[4] = { 0.0f, 1.0f, 2.0f, 3.0f };

    switch (pWork->step.sub) {
    case 0: {
        int sel;

        sel = mesSelect(3);
        switch (sel) {
        case -1:
        case 5:
            puzzleEnd(false);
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
        int light_old = pWork->light_pos[pWork->select];
        int dial_old = pWork->dial_pos[pWork->select];

        if (mesSelect(4) != 1) {
            pWork->step.sub--;
        } else {
            pWork->light_pos[pWork->select]--;
            pWork->dial_pos[pWork->select]--;
            pWork->light_pos[pWork->select] = ROUND_LIMIT(pWork->light_pos[pWork->select], 0, 3);
            pWork->dial_pos[pWork->select] = ROUND_LIMIT(pWork->dial_pos[pWork->select], 0, 3);
            turnLight(pWork->select, -1.0f);
            RSF_OFF(pG->room_no, pWork->select * 4 + light_old + RSF_LIGHT_POS);
            RSF_OFF(pG->room_no, pWork->select * 4 + dial_old + RSF_DIAL_POS);
            RSF_ON(pG->room_no, pWork->select * 4 + pWork->light_pos[pWork->select] + RSF_LIGHT_POS);
            RSF_ON(pG->room_no, pWork->select * 4 + pWork->dial_pos[pWork->select] + RSF_DIAL_POS);
        }
        break;
    }
    case 2: {
        cEsp06* light;
        cEsp* esp;

        CamCtrl.CutCall(6);
        setLight(2);
        light = (cEsp06*)pWork->light[0];
        while (!light->isEnd()) {
            SceSleep(1);
        }
        EffectEspDelete(1, 3, NULL, NULL);
        EffectEspgenDelete(1, 3, NULL);
        EffectEfmDelete(1, 3, NULL);
        setLight(4);
        if (EspEstSetSelect(1, est[pWork->light_pos[0]][pWork->light_pos[1]][pWork->light_pos[2]], 0, &esp, 1) == 1) {
            esp->ang.z = est_ang[pWork->light_pos[0]] * (PI / 2.0f);
        }
        if (pWork->light_pos[0] == 2 && pWork->light_pos[1] == 2 && pWork->light_pos[2] == 2) {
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
            while (!light->isEnd()) {
                SceSleep(1);
            }
            setLight(1);
            while (!CamCtrl.IsMotionEnd()) {
                SceSleep(1);
            }
            CamCtrl.CutCall(2);
            pWork->step.sub = 0;
        }
        break;
    }
    case 3: {
        RSF_ON(pG->room_no, RSF_DOOR_OPEN);
        SceAtDataReset(8);
        RSF_OFF(pG->room_no, RSF_LIGHT_ON);
        SceSleep(15);
        float speed[10] = { 1.0f, 3.0f, 6.0f, 10.0f, 15.0f, 20.0f, 25.0f, 6.0f, 3.0f, 1.0f };
        int i;

        SceSleep(15);
        RoomSeCall(5, NULL, 0, 0, NULL);
        float dir = -2.0f;
        for (i = 0; i < 10; i++) {
            float add = RAD(speed[i]) * dir;

            for (int j = 0; j < 3; j++) {
                pWork->light[j]->ang.z -= add;
            }
            SceSleep(1);
        }
        SceSleep(30);
        CamCtrl.CutCall(5);
        pWork->se = RoomSeCall(13, NULL, 0, 0, NULL);
        SceSetEventCancel(true, (void*)puzzleEnd, (void*)true, -1, true);
        EstSet(NULL, -1, NULL, NULL, 1, 0x2A, 1, 4, NULL, NULL);
        SmdGetObjPtr(1)->be_flag |= BE_TRANS;
        SmdGetObjPtr(2)->be_flag |= BE_TRANS;
        SmdGetObjPtr(1)->pos.y += 2640.0f;
        SmdGetObjPtr(2)->pos.y += 2640.0f;
        for (i = 30; i < 150; i++) {
            SmdGetObjPtr(1)->pos.y -= 22.0f;
            SmdGetObjPtr(1)->matUpdate();
            SmdGetObjPtr(2)->pos.y -= 22.0f;
            SmdGetObjPtr(2)->matUpdate();
            SceSleep(1);
        }
        RoomSeCall(14, NULL, 0, 0, NULL);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        SceSleep(15);
        SceSetEventCancel(false, NULL, NULL, -1, true);
        puzzleEnd(true);
        SceExit();
        break;
    }
    }
}

static void puzzleEnd(int solved)
{
    if (solved) {
        SndStop(pWork->se, 0);
        openDoor();
        RSF_OFF(pG->room_no, RSF_LIGHT_ON);
        EffectEspDelete(1, 2, NULL, NULL);
        EffectEspgenDelete(1, 2, NULL);
        EffectEfmDelete(1, 2, NULL);
        setLight(0);
        EstSet(NULL, -1, NULL, NULL, 1, 0x25, 0x801, 2, NULL, NULL);
        EvtMgr.EvtReadExec("event/evd/r503s00.evd", 0, 0x10);
        RSF_ON(pG->room_no, RSF_EVENT_S00_DONE);
        SceSetEventCancel(false, NULL, NULL, -1, true);
        SceSetMissionEnd((CHAPTER_NO)20, 21);
        SceEventEnd(0);
    } else {
        SceEventEnd(0);
    }
    CamCtrl.Comeback(0);
    SceExit();
}

/* A quarter of a turn. */
static void turnLight(int no, float dir)
{
    float speed[10] = { 1.0f, 3.0f, 6.0f, 10.0f, 15.0f, 20.0f, 25.0f, 6.0f, 3.0f, 1.0f };

    RoomSeCall(5, NULL, 0, 0, NULL);
    for (int i = 0; i < 10; i++) {
        float add = RAD(speed[i]) * dir;

        pWork->light[no]->ang.z += add;
        pWork->dial[no]->ang.z += add;
        pWork->dial[no]->matUpdate();
        SceSleep(1);
    }
    pWork->light[no]->ang.z = pWork->light_pos[no] * (PI / 2.0f);
    pWork->dial[no]->ang.z = pWork->dial_pos[no] * (PI / 2.0f);
    pWork->dial[no]->matUpdate();
}

static void mesTask0()
{
    RoomSeCall(1, NULL, 0, 0, NULL);
    SceMesSet(0, 0, 1, 100, mesBottom());
    SceExit();
}

static void mesTask1()
{
    RoomSeCall(0, NULL, 0, 0, NULL);
    SceMesSet(1, 0, 1, 100, mesBottom());
    SceExit();
}

/* Turns the sound of the place off while the player stands in the area. */
static void seAreaTask()
{
    u32 old = 0;

    for (;;) {
        if (Flg_ck(pG->loop_flag, 0) != old) {
            if (Flg_ck(pG->loop_flag, 0)) {
                SeAtSetOnOff(0, 0);
            } else {
                SeAtSetOnOff(0, 1);
            }
        }
        old = Flg_ck(pG->loop_flag, 0);
        SceSleep(1);
    }
}

/* Music as long as there are enemies. */
static void musicTask()
{
    for (;;) {
        while (!SceCkFindPL(NULL)) {
            SceSleep(1);
        }
        SndRoomStrStart(1, 3, true);
        while (SceCountEmAliveGanado()) {
            SceSleep(1);
        }
        SndRoomStrStop(3);
        SceSleep(90);
    }
}

/* Starts the event of the place. Nothing calls it. */
static void eventTask()
{
    EvtMgr.EvtReadExec("event/evd/r503s00.evd", 0, 0x10);
    FadeOut(1, 0);
    SceSleep(10);
    SYS_ON(SYSTEM_FLAG_05);
    SceExit();
}
