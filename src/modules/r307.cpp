/* Room 307: the panel with the lamps that locks the door, and the enemy on the table */
#include "flag_rsf.h"
#include "EtcModel.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em36.h"
#include "em_barred.h"
#include "em_ctrl.h"
#include "em_set.h"
#include "em_window.h"
#include "em_wrap.h"
#include "est.h"
#include "global.h"
#include "light.h"
#include "libc.h"
#include "main_mem.h"
#include "mes.h"
#include "obj.h"
#include "player.h"
#include "ps2snd.h"
#include "room_sub.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"

/* What the game remembers of this room. */
enum R307_SAVE_FLAG {
    RSF_EM_CAME = 0,                 /* the player has the item, the enemy has broken through the door */
    RSF_EM_SEEN = 1,                 /* the camera has shown the enemy on the table */
    RSF_PANEL_SOLVED = 2,
};

#define PANEL_LAMP_NUM 9

/* The states of the lamps of the panel */
struct R307_PANEL {
    int state[PANEL_LAMP_NUM];
};

struct R307_WORK {
    u32 str_id;                      /* 0x00 */
    cEmBarred* door;                 /* 0x04: the door that the panel opens */
    int lamp_kind[PANEL_LAMP_NUM];   /* 0x08: the effects of the lamps */
    int hit_kind[PANEL_LAMP_NUM];    /* 0x2C: the effects on the lamps that are right */
    int door_kind;                   /* 0x50 */
    int panel_kind;                  /* 0x54 */
    R307_PANEL panel;                /* 0x58 */
    u8 hit[PANEL_LAMP_NUM];          /* 0x7C: the lamp is right */
    u8 field_0x85[PANEL_LAMP_NUM];   /* 0x85 */
};

/* A lamp: the button that changes it, and its place */
struct R307_LAMP {
    int button;                      /* 0x00 */
    Vec pos;                         /* 0x10 */
};

/* A lamp of a solution, and its state there */
struct R307_ANSWER_LAMP {
    u8 no;                           /* 0x00 */
    int state;                       /* 0x04 */
};

struct R307_ANSWER {
    const R307_ANSWER_LAMP* lamp;    /* 0x00 */
    u8 num;                          /* 0x04 */
    int eff_no;                      /* 0x08 */
};

static R307_WORK* pWork;

static R307_LAMP lamp_tbl[PANEL_LAMP_NUM] = {
    { 2, { -195.5f, 1179.6f, -2038.1f } },
    { 1, { -195.5f, 1179.6f, -1933.1f } },
    { 0, { -195.5f, 1179.6f, -1829.1f } },
    { 3, { -273.5f, 1112.6f, -2038.1f } },
    { 2, { -273.5f, 1112.6f, -1933.1f } },
    { 1, { -273.5f, 1112.6f, -1829.1f } },
    { 1, { -348.6f, 1043.6f, -2038.1f } },
    { 3, { -348.6f, 1043.6f, -1933.1f } },
    { 0, { -348.6f, 1043.6f, -1829.1f } },
};

static void panelTask();
static void initPanel();
static void itemEvent();
static void bgmTask();
static void endEmEvent();
static void emEvent();
static void setAppear();
static void appearTask();

void R307Init()
{
    cEmWindow* window;

    pWork = (R307_WORK*)mem_calloc(sizeof(R307_WORK), NULL, 0, true, 13, 16);
    if (getRoomEtcWindow(10, &window, 1)) {
        window->SetEnableFence(false, (cEmWindow::EnableFenceFlag)0);
    }
    if (getRoomEtcWindow(11, &window, 1)) {
        window->SetEnableFence(false, (cEmWindow::EnableFenceFlag)0);
    }
    if (!RSF_CK(pG->room_no, RSF_EM_SEEN)) {
        SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)emEvent, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_EM_CAME)) {
        SceAtDataSet_exec(4, SCE_LEVEL_ANY, 0, (void*)itemEvent, NULL, 1);
    } else {
        SceAtSetEnable(2, false);
        cObj* obj = SmdGetObjPtr(6);
        if (obj) {
            obj->be_flag &= ~BE_TRANS;
        }
        EstSet(NULL, -1, NULL, NULL, 1, 0, 0, 0, NULL, NULL);
        if (!CkEmDie(0x32)) {
            SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
        }
        SceAtSetEnable(7, false);
        SceAtSetEnable(8, false);
    }
    initPanel();
}

void R307Main()
{
}

static const R307_PANEL start_panel = { { 1, 2, 0, 2, 2, 0, 1, 0, 3 } };

static const R307_ANSWER_LAMP answer_lamp0[] = { { 0, 2 }, { 3, 3 }, { 4, 3 }, { 5, 2 }, { 8, 2 } };
static const R307_ANSWER_LAMP answer_lamp1[] = { { 0, 2 }, { 3, 2 }, { 6, 3 }, { 7, 0 }, { 4, 3 }, { 5, 2 }, { 8, 2 } };

/* The two solutions */
static const R307_ANSWER answer_tbl[] = {
    { answer_lamp0, 5, 0x14 },
    { answer_lamp1, 7, 0x15 },
};

/* The effect of a lamp by its button and state, when it is right and otherwise */
static const u8 hit_eff[4 * 4] = {
    0x0C, 0x0F, 0x0E, 0x0D, 0x08, 0x0B, 0x0A, 0x09, 0x04, 0x07, 0x06, 0x05, 0x10, 0x13, 0x12, 0x11
};
static const u8 lamp_eff[4 * 4] = {
    0x22, 0x25, 0x24, 0x23, 0x1E, 0x21, 0x20, 0x1F, 0x1A, 0x1D, 0x1C, 0x1B, 0x26, 0x29, 0x28, 0x27
};

static bool checkAnswer()
{
    bool ret = false;
    u32 no = 0;
    u32 i;

    for (i = 0; i < 2; i++) {
        u32 j;

        for (j = 0; j < answer_tbl[i].num; j++) {
            const R307_ANSWER_LAMP* lamp = &answer_tbl[i].lamp[j];
            if (lamp->state != pWork->panel.state[lamp->no]) {
                break;
            }
            pWork->hit[lamp->no] = 1;
        }
        if (j == answer_tbl[i].num) {
            ret = true;
            no = i;
        }
    }
    for (i = 0; i < PANEL_LAMP_NUM; i++) {
        if (pWork->hit[i] == 1) {
            EffectEspDelete(0, pWork->lamp_kind[i], NULL, NULL);
            EffectEspgenDelete(0, pWork->lamp_kind[i], NULL);
            EffectEfmDelete(0, pWork->lamp_kind[i], NULL);
            EffectEspDelete(0, pWork->hit_kind[i], NULL, NULL);
            EffectEspgenDelete(0, pWork->hit_kind[i], NULL);
            EffectEfmDelete(0, pWork->hit_kind[i], NULL);
            EstSet(NULL, -1, &lamp_tbl[i].pos, NULL, 1, hit_eff[pWork->panel.state[i] + lamp_tbl[i].button * 4], 1,
                   pWork->lamp_kind[i], NULL, NULL);
            EstSet(NULL, -1, &lamp_tbl[i].pos, NULL, 1, 0x18, 1, pWork->hit_kind[i], NULL, NULL);
        }
    }
    if (ret == true) {
        SndCall(6, 5, NULL, 0, 0, NULL);
        SceSleep(15);
        EstSet(NULL, -1, NULL, NULL, 1, answer_tbl[no].eff_no, 1, pWork->panel_kind, NULL, NULL);
        return true;
    }
    SndCall(6, 4, NULL, 0, 0, NULL);
    return false;
}

/* A button of the panel: each of its lamps goes to the next state. */
static void pushButton(int button)
{
    u32 i;

    for (i = 0; i < PANEL_LAMP_NUM; i++) {
        if (lamp_tbl[i].button == button || pWork->hit[i] == 1) {
            EffectEspDelete(0, pWork->lamp_kind[i], NULL, NULL);
            EffectEspgenDelete(0, pWork->lamp_kind[i], NULL);
            EffectEfmDelete(0, pWork->lamp_kind[i], NULL);
            EffectEspDelete(0, pWork->hit_kind[i], NULL, NULL);
            EffectEspgenDelete(0, pWork->hit_kind[i], NULL);
            EffectEfmDelete(0, pWork->hit_kind[i], NULL);
        }
    }
    for (i = 0; i < PANEL_LAMP_NUM; i++) {
        if (lamp_tbl[i].button == button) {
            int state = pWork->panel.state[i];
            state++;
            state = ROUND_LIMIT(state, 0, 3);
            pWork->panel.state[i] = state;
            EstSet(NULL, -1, &lamp_tbl[i].pos, NULL, 1, lamp_eff[state + button * 4], 1, pWork->lamp_kind[i],
                   NULL, NULL);
        } else if (pWork->hit[i] == 1) {
            EstSet(NULL, -1, &lamp_tbl[i].pos, NULL, 1, lamp_eff[pWork->panel.state[i] + lamp_tbl[i].button * 4], 1,
                   pWork->lamp_kind[i], NULL, NULL);
        }
        pWork->hit[i] = 0;
    }
}

static void deletePanel()
{
    for (u32 i = 0; i < PANEL_LAMP_NUM; i++) {
        EffectEspDelete(0, pWork->lamp_kind[i], NULL, NULL);
        EffectEspgenDelete(0, pWork->lamp_kind[i], NULL);
        EffectEfmDelete(0, pWork->lamp_kind[i], NULL);
        EffectEspDelete(0, pWork->hit_kind[i], NULL, NULL);
        EffectEspgenDelete(0, pWork->hit_kind[i], NULL);
        EffectEfmDelete(0, pWork->hit_kind[i], NULL);
    }
    EffectEspDelete(0, pWork->panel_kind, NULL, NULL);
    EffectEspgenDelete(0, pWork->panel_kind, NULL);
    EffectEfmDelete(0, pWork->panel_kind, NULL);
}

static void startPanel()
{
    pWork->panel = start_panel;
    memset(pWork->hit, 0, sizeof(pWork->hit));
    memset(pWork->field_0x85, 0, sizeof(pWork->field_0x85));
    for (u32 i = 0; i < PANEL_LAMP_NUM; i++) {
        int button = lamp_tbl[i].button;
        int state = pWork->panel.state[i];
        EstSet(NULL, -1, &lamp_tbl[i].pos, NULL, 1, lamp_eff[state + button * 4], 1, pWork->lamp_kind[i], NULL, NULL);
    }
    EstSet(NULL, -1, NULL, NULL, 1, 0x17, 1, pWork->panel_kind, NULL, NULL);
}

static void panelTask()
{
    SceMesSet(0, 0, 1, 100, mesBottom());
    switch (SceMesGetSelection()) {
    case 1:
        break;
    case -1:
    case 0:
    case 2:
        SceExit();
        break;
    }

    bool end = false;
    startPanel();
    SndCall(6, 3, NULL, 0, 0, NULL);
    SceEventStart(false);
    CamCtrl.CutCall(7);
    bool open = false;
    int sel = 1;
    do {
        SceMesSet(1, 0x230, 1, 100, mesBottom());
        cMes.setCursor(0, (s8)sel - 1);
        SceMesWait();
        int ret = SceMesGetSelection();
        switch (ret) {
        case 1:
        case 2:
        case 3:
        case 4:
            sel = ret;
            pushButton(ret - 1);
            if (checkAnswer() == true) {
                end = true;
                open = true;
            }
            break;
        case 0:
            break;
        case -1:
        case 5:
            end = true;
            break;
        }
        SceSleep(1);
    } while (!end);
    if (open == true) {
        RSF_ON(pG->room_no, RSF_PANEL_SOLVED);
        Flg_on(pG->door_flag, 96);
        SceAtSetEnable(5, false);
        SceAtSetEnable(9, false);
        SceSleep(10);
        SndCall(6, 6, NULL, 0, 0, NULL);
        SceSleep(50);
        deletePanel();
        CamCtrl.CutCall(8);
        pPL->setNoSuspend(0);
        if (pWork->door) {
            SceSleep(10);
            EffectEspDelete(0, pWork->door_kind, NULL, NULL);
            EffectEspgenDelete(0, pWork->door_kind, NULL);
            EffectEfmDelete(0, pWork->door_kind, NULL);
            EstSet(pWork->door, -1, NULL, NULL, 1, 2, 1, pWork->door_kind, NULL, NULL);
            SndCall(6, 7, NULL, 0, 0, NULL);
            SceSleep(30);
            pWork->door->setLockMode(0);
            SceSleep(30);
        }
        CamCtrl.Comeback(0);
    } else {
        CamCtrl.Comeback(0);
        deletePanel();
    }
    SceEventEnd(0);
    SceExit();
}

static void initPanel()
{
    pWork->door_kind = EspPullCoreKind();
    getRoomEtcBarred(0x32, &pWork->door, 1);
    if (!RSF_CK(pG->room_no, RSF_PANEL_SOLVED)) {
        SceAtDataSet_exec(5, SCE_LEVEL_ANY, 0, (void*)panelTask, NULL, 1);
        if (pWork->door) {
            pWork->door->setLockMode(1);
            EstSet(pWork->door, -1, NULL, NULL, 1, 1, 1, pWork->door_kind, NULL, NULL);
        }
        for (u32 i = 0; i < PANEL_LAMP_NUM; i++) {
            pWork->lamp_kind[i] = EspPullCoreKind();
            pWork->hit_kind[i] = EspPullCoreKind();
        }
        pWork->panel_kind = EspPullCoreKind();
    } else {
        SceAtSetEnable(9, false);
        if (pWork->door) {
            EstSet(pWork->door, -1, NULL, NULL, 1, 3, 1, pWork->door_kind, NULL, NULL);
        }
    }
}

/* The player takes the item: then the enemy comes. */
static void itemEvent()
{
    SceAtSetEnable(4, false);
    SceEventStart(false);
    LightMgr.onKind(0x7F);
    cModel* item = SceAtItemModelPtr(0x80);
    if (item) {
        item->setNoSuspend(1);
    }
    CamCtrl.CutCall(6);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceAtExecute(0x80);
    while (!SceAtItemFlgCk(0x80)) {
        SceSleep(1);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    setAppear();
    SceExit();
}

static void bgmTask()
{
    SndRoomStrStart(1, 3, true);
    SceSleep(30);
    while (SceCountEmAlive(0x36, -1)) {
        SceSleep(1);
    }
    SndRoomStrStop(3);
    SceExit();
}

static void endEmEvent()
{
    CamCtrl.Comeback(0);
    SndStrReq(pWork->str_id, 4, 200, 0);
    cEmWrap em;
    em.setPtr(0x32, -1, true);
    em.setNoSuspend(false);
    SceEventEnd(0);
    SceExit();
}

/* The camera shows the enemy on the table. */
static void emEvent()
{
    RSF_ON(pG->room_no, RSF_EM_SEEN);
    SceSetEventCancel(true, (void*)endEmEvent, NULL, -1, true);
    pWork->str_id = SndStrReq(0, 3, 0x80000003, 0, 0, 0.0f);
    SceEventStart(true);
    EffectEventDelete();
    cEmWrap em;
    em.setPtr(0x32, -1, true);
    em.setNoSuspend(true);
    CamCtrl.CutCall(4);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    endEmEvent();
}

static void setAppear()
{
    SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)appearTask, NULL, 1);
    cEmWrap em;
    em.setPtr(0x32, -1, true);
    if (em.getPtr()) {
        ((cEm36*)em.getPtr())->setR307Appear();
    }
    SceSleep(15);
}

/* The enemy breaks through the door. */
static void appearTask()
{
    RSF_ON(pG->room_no, RSF_EM_CAME);
    SCF_ON(SCENARIO_FLAG_33);
    SceAtSetEnable(7, false);
    SceAtSetEnable(8, false);
    Vec pos = { -4168.0f, 0.0f, -3932.0f };
    SndCall(6, 0, &pos, 0, 0, NULL);
    cObj* obj = SmdGetObjPtr(6);
    if (obj) {
        obj->be_flag &= ~BE_TRANS;
    }
    EstSet(NULL, -1, NULL, NULL, 1, 0, 0, 0, NULL, NULL);
    cEmWrap em;
    em.setPtr(0x32, -1, true);
    em.setNoSuspend(true);
    em.setFlag(1);
    SceAtSetEnable(2, false);
    em.setNoSuspend(false);
    SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    pG->em_list[0x32] = pG->em_list[0x33];
    EmListSetAlive(0x32, true);
    SceExit();
}
