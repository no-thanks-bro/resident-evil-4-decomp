/* Room 227: the lift with the two cupboards that enemies jump onto, and the gondola */
#include "noname.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "act_btn.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "datactrl.h"
#include "em.h"
#include "em10.h"
#include "em_box.h"
#include "em_rack.h"
#include "em_switch.h"
#include "em_wrap.h"
#include "event.h"
#include "fade.h"
#include "game.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "math.h"
#include "mes.h"
#include "model.h"
#include "pad.h"
#include "pl_class.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2snd.h"
#include "quake.h"
#include "read.h"
#include "rnd.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_obj.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"

#define FALL_EM_MAX 16
#define BOX_MAX 3
#define LIFT_HEIGHT 15015.0f

/* What the game remembers of this room. */
enum R227_SAVE_FLAG {
    RSF_EVENT_S00_DONE = 0,
    RSF_RACK_FALLEN_0 = 1,
    RSF_RACK_FALLEN_1 = 2,
    RSF_LIFT_STARTED = 3,
    RSF_BOX_OPEN_0 = 4,
    RSF_BOX_OPEN_1 = 5,
    RSF_GONDOLA_USED = 6,
    RSF_SWITCH_SEEN = 7,
    RSF_ENEMY_SEEN = 8
};

/* What holds until the player leaves. */
enum R227_ROOM_FLAG {
    RMF_BUTTON_PRESSED = 0,
    RMF_BUTTON_KIND = 1,             /* which of the two buttons has to be pressed */
    RMF_EVENT_S00_CANCELLED = 2,     /* the player has skipped the scene */
    RMF_EM_EF_SET = 3
};

struct R227_WORK {
    cDataUnit* evd[3];               /* 0x000 */
    u8 field_0x0c[0x40];             /* 0x00C */
    cEmSwitch* sw;                   /* 0x04C */
    cObj* lift;                      /* 0x050 */
    cObj* lift_parts;                /* 0x054: goes up with it */
    float lift_y;                    /* 0x058: where the two stood */
    float lift_parts_y;              /* 0x05C */
    cSat* sat;                       /* 0x060: the floor of the lift */
    cSat* eat;                       /* 0x064 */
    cEmRack* rack[2];                /* 0x068: they stand on the lift and make it too heavy */
    cEmBox* box[BOX_MAX];            /* 0x070 */
    float box_y[BOX_MAX];            /* 0x07C */
    u32 reset_num;                   /* 0x088: how many enemies have come onto the lift */
    cEm* fall_em[FALL_EM_MAX];       /* 0x08C: those who die when they fall off it */
    cSceObj gondola;                 /* 0x0D0: the lift to room 228 */
    cEmWrap em[24];                  /* 0x210 */
};

static R227_WORK* pWork;

int barrel_tbl[BOX_MAX] = { 6, 7, 8 };

static void enemyTask();
static void openBox(int no, bool opened);
static void openBoxTask(int no);
static void setOpenedBox(int no);
static u32 countLiftEm();
static void rackTask0();
static void rackTask1();
static void clearFallEm();
static void addFallEm(cEm* em);
static void fallTask();
static bool resetEm(cEmWrap* em);
static void resetTask();
static void liftEnemyTask();
static void setLiftY(float y);
static bool ckLiftWeight();
static void useLift();
static void liftStay();
static void initLift();
static void setEnemyAgain();
static void lookEnemy();
static void lookSwitch();
static void setEnemyEvent();
static void initGondola();
static void useGondola(int up);
static void startScene();
static void pushButton();
static void evtFunc00(Event* evt, u32 arg);
static void evtFunc01(Event* evt, u32 arg);
static void evtFunc02(Event* evt, u32 arg);

void R227Init()
{
    pWork = (R227_WORK*)mem_calloc(sizeof(R227_WORK), NULL, 0, true, 13, 16);
    getRoomEtcSwitch(4, &pWork->sw, 1);
    if (pWork->sw) {
        pWork->sw->setAutoOpen();
        pWork->sw->setBarrel();
    }
    if (DebugTrg(1)) {
        RSF_OFF(pG->room_no, RSF_EVENT_S00_DONE);
    }
    EmReadSearch(0x14, NULL, 0);
    if (!RSF_CK(pG->room_no, RSF_EVENT_S00_DONE)) {
        if (Rnd() & 0x80) {
            RMF_ON(RMF_BUTTON_KIND);
        } else {
            RMF_OFF(RMF_BUTTON_KIND);
        }
        SceExec(SCE_TASK_ANY, (void*)startScene, NULL, 0, SCE_PRIORITY_2, NULL);
        EvtMgr.SetFunc("evt_r227s00_func", (u32)evtFunc00);
        EvtMgr.SetFunc("evt_r227s01_func", (u32)evtFunc01);
        EvtMgr.SetFunc("evt_r227s02_func", (u32)evtFunc02);
        pWork->evd[0] = DC.setData(EvtMgr.NameChange("evd/r227s00.evd"));
        pWork->evd[1] = DC.setData(EvtMgr.NameChange("evd/r227s01.evd"));
        pWork->evd[2] = DC.setData(EvtMgr.NameChange("evd/r227s02.evd"));
    } else {
        setEnemyEvent();
        if (!RSF_CK(pG->room_no, RSF_GONDOLA_USED)) {
            SndRoomStrStart(1, 3, true);
        }
    }
    initGondola();
    initLift();
    PlRegistMotion(DataAdr(pG->room_data, 34), DataAdr(pG->room_data, 35), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    SceSetItemEvent(0x11, 0x86, RSF_BOX_OPEN_0, 9, (void*)openBoxTask, (void*)setOpenedBox, (void*)0, false);
    SceSetItemEvent(0x12, 0x85, RSF_BOX_OPEN_1, 0xA, (void*)openBoxTask, (void*)setOpenedBox, (void*)1, false);
}

void R227Main()
{
}

/* Two more enemies come when there is room for them */
static void enemyTask()
{
    int step = 0;

    for (;;) {
        if (SceCountEmAlive(0x10, 0x20) < 7u && !Flg_ck(pG->loop_flag, 0)) {
            if (step == 0) {
                pWork->em[9].setEm(0xF7, -1, false, true, true);
                if (pWork->em[9].isAlive()) {
                    pWork->em[9].setGoto(&pPL->pos, 0xB);
                    pWork->em[9].setCharacter(2);
                }
                step++;
            } else if (step == 1) {
                pWork->em[8].setEm(0xF5, -1, false, true, true);
                if (pWork->em[8].isAlive()) {
                    pWork->em[8].setGoto(&pPL->pos, 0xB);
                    pWork->em[8].setCharacter(2);
                }
                break;
            }
        }
        SceSleep(1);
    }
    SceExit();
}

static void openBox(int no, bool opened)
{
    switch (no) {
    case 0:
        OpenBoxMain(OPEN_BOX_PARTS_X_MINUS, opened, 0x5B, 0xBC, -1, -1);
        break;
    case 1:
        OpenBoxMain(OPEN_BOX_PARTS_X_MINUS, opened, 0x5B, 0xA1, -1, -1);
        break;
    }
}

static void openBoxTask(int no)
{
    openBox(no, false);
}

static void setOpenedBox(int no)
{
    openBox(no, true);
    SceExit();
}

/* How many enemies stand on the lift */
static u32 countLiftEm()
{
    int num = 0;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        if (SceAtCheckHitModel(0xE, EmMgr.fastAt(i)) == true) {
            num++;
        }
    }
    return num;
}

/* The first cupboard is pushed off the lift: it tilts, then it falls */
static void rackTask0()
{
    float speed;
    float org_y;

    SceSleep(1);
    while (SceAtCheckHitModel(0xE, pWork->rack[0]) == true) {
        SceSleep(1);
    }
    RSF_ON(pG->room_no, RSF_RACK_FALLEN_0);
    for (;;) {
        pWork->rack[0]->parts->ang.x += RAD(-2.0f);
        if (pWork->rack[0]->parts->ang.x < RAD(-30.0f)) {
            break;
        }
        SceSleep(1);
    }
    org_y = pWork->rack[0]->pos.y;
    speed = 0.0f;
    for (;;) {
        cParts* parts = pWork->rack[0]->parts;

        if (parts->ang.x > RAD(-90.0f)) {
            parts->ang.x += RAD(-2.0f);
        }
        pWork->rack[0]->pos.y -= speed;
        speed += 20.0f;
        if (org_y - pWork->rack[0]->pos.y > 10000.0f) {
            break;
        }
        SceSleep(1);
    }
    pWork->rack[0]->setBreak(&pWork->rack[0]->pos);
    SceExit();
}

/* The second one, to the other side */
static void rackTask1()
{
    float speed;
    float org_y;

    SceSleep(1);
    while (SceAtCheckHitModel(0xE, pWork->rack[1]) == true) {
        SceSleep(1);
    }
    RSF_ON(pG->room_no, RSF_RACK_FALLEN_1);
    for (;;) {
        pWork->rack[1]->parts->ang.z += RAD(2.0f);
        if (pWork->rack[1]->parts->ang.z > RAD(30.0f)) {
            break;
        }
        SceSleep(1);
    }
    org_y = pWork->rack[1]->pos.y;
    speed = 0.0f;
    for (;;) {
        cParts* parts = pWork->rack[1]->parts;

        if (parts->ang.z < RAD(90.0f)) {
            parts->ang.z += RAD(2.0f);
        }
        pWork->rack[1]->pos.y -= speed;
        speed += 20.0f;
        if (org_y - pWork->rack[1]->pos.y > 10000.0f) {
            break;
        }
        SceSleep(1);
    }
    pWork->rack[1]->setBreak(&pWork->rack[1]->pos);
    SceExit();
}

static void clearFallEm()
{
    for (u32 i = 0; i < FALL_EM_MAX; i++) {
        pWork->fall_em[i] = NULL;
    }
}

static void addFallEm(cEm* em)
{
    if (em) {
        cEmWrap wrap;

        wrap.setPtr(em, true);
        if (wrap.isAlive()) {
            for (u32 i = 0; i < FALL_EM_MAX; i++) {
                if (pWork->fall_em[i] == NULL) {
                    pWork->fall_em[i] = em;
                    break;
                }
            }
        }
    }
}

/* Who is far below the player has fallen off the lift */
static void fallTask()
{
    for (;;) {
        if (RSF_CK(pG->room_no, RSF_LIFT_STARTED)) {
            SceExit();
        }
        for (u32 i = 0; i < FALL_EM_MAX; i++) {
            if (pWork->fall_em[i]) {
                cEmWrap em;

                em.setPtr(pWork->fall_em[i], true);
                if (em.getPosY() < pPL->pos.y - 200.0f && em.getHp() > 0) {
                    em.setHp(0);
                }
            }
        }
        SceSleep(1);
    }
}

/* A dead enemy comes again. */
static bool resetEm(cEmWrap* em)
{
    if (!em->ckResetEnable()) {
        return false;
    }
    em->setReset();
    pWork->reset_num++;
    SceSleep(30);
    return true;
}

/* Enemies jump onto the lift: first two, then four, up to 15 times */
static void resetTask()
{
    int no[] = { 4, 2, 3, 5, 6, 7, 10, 11, 9, 8, -1 };

    for (int i = 0; no[i] != -1; i++) {
        pWork->em[no[i]].destroy();
    }
    pWork->em[20].setEm(0x81, -1, true, true, true);
    pWork->em[21].setEm(0x82, -1, true, true, true);
    pWork->em[20].setFlag(1);
    pWork->em[21].setFlag(1);
    addFallEm(pWork->em[20].getPtr());
    addFallEm(pWork->em[21].getPtr());
    pWork->reset_num = 2;
    for (;;) {
        if (RSF_CK(pG->room_no, RSF_LIFT_STARTED)) {
            SceExit();
        }
        if (pWork->reset_num >= 3) {
            break;
        }
        if (countLiftEm() < 3) {
            int max = Rnd() & 2;
            int num = 0;

            if (resetEm(&pWork->em[20]) == true) {
                num++;
            }
            if (max == num) {
                continue;
            }
            if (resetEm(&pWork->em[21]) == true) {
                num++;
            }
            if (max == num) {
                continue;
            }
        }
        SceSleep(90);
    }
    pWork->em[22].setEm(0x83, -1, true, true, true);
    pWork->em[23].setEm(0x84, -1, true, true, true);
    pWork->em[22].setFlag(1);
    pWork->em[23].setFlag(1);
    addFallEm(pWork->em[22].getPtr());
    addFallEm(pWork->em[23].getPtr());
    pWork->reset_num += 2;
    for (;;) {
        if (RSF_CK(pG->room_no, RSF_LIFT_STARTED)) {
            SceExit();
        }
        if (pWork->reset_num >= 15) {
            break;
        }
        if (countLiftEm() < 3) {
            int max = Rnd() & 2;
            int num = 0;

            if (resetEm(&pWork->em[20]) == true) {
                num++;
            }
            if (max == num) {
                continue;
            }
            if (resetEm(&pWork->em[21]) == true) {
                num++;
            }
            if (max == num) {
                continue;
            }
            if (resetEm(&pWork->em[22]) == true) {
                num++;
            }
            if (max == num) {
                continue;
            }
            if (resetEm(&pWork->em[23]) == true) {
                num++;
            }
            if (max == num) {
                continue;
            }
        }
        SceSleep(120);
    }
    SceExit();
}

static void liftEnemyTask()
{
    SceSleep(30);
    if (pG->not_easy) {
        pWork->em[17].setEm(0x86, -1, true, true, true);
    }
    SceExec(SCE_TASK_ANY, (void*)fallTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceSleep(360);
    SceExec(SCE_TASK_ANY, (void*)resetTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

/* Moves the lift, and what stands on it, to a height above its place. */
static void setLiftY(float y)
{
    pWork->lift->pos.y = pWork->lift_y + y;
    pWork->lift_parts->pos.y = pWork->lift_parts_y + y;
    pWork->sat->setMatrix(pWork->lift->mat);
    pWork->eat->setMatrix(pWork->lift->mat);
    for (u32 i = 0; i < BOX_MAX; i++) {
        if (pWork->box[i]) {
            pWork->box[i]->pos.y = pWork->box_y[i] + y;
        }
    }
}

/* Is the lift light enough? The cupboards must be gone; an enemy weighs as much as two barrels. */
static bool ckLiftWeight()
{
    if (!RSF_CK(pG->room_no, RSF_RACK_FALLEN_0)) {
        return false;
    }
    if (!RSF_CK(pG->room_no, RSF_RACK_FALLEN_1)) {
        return false;
    }

    u32 weight = 0;
    for (u32 i = 0; i < BOX_MAX; i++) {
        if (pWork->box[i] && pWork->box[i]->hp > 0) {
            weight++;
        }
    }
    weight += countLiftEm() * 2;
    return weight < 4;
}

/* The player starts the lift; it stops as long as it is too heavy */
static void useLift()
{
    SceAtSetEnable(3, false);
    SceMesSet(0, 0, 1, 100, mesBottom());
    switch (SceMesGetSelection()) {
    case 1:
        SndCall(6, 0xB, NULL, 0, 0, NULL);
        if (ckLiftWeight() == true) {
            break;
        }
        SceMesSet(1, 0, 1, 100, mesBottom());
    case -1:
    case 0:
    case 2:
        SceAtSetEnable(3, true);
        SceExit();
        break;
    }
    GameSave.save(pSaveData, -1);
    SceAtSetEnable(0xD, true);
    SceAtSetEnable(0xF, true);
    SceAtSetEnable(0x14, true);
    SceExec(SCE_TASK_ANY, (void*)liftEnemyTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SndCall(6, 9, &pWork->lift->pos, 0, 0, NULL);

    float y = 0.0f;
    for (;;) {
        y += 10.0f;
        setLiftY(y);
        STA_ON(STATUS_FLAG_51);
        if (!ckLiftWeight()) {
            SndCall(6, 0xA, &pWork->lift->pos, 0, 0, NULL);
            QuakeExec(0, 0, 10, 20.0f, 2);
            while (!ckLiftWeight()) {
                SceSleep(1);
            }
            SceSleep(30);
            SndCall(6, 9, &pWork->lift->pos, 0, 0, NULL);
            QuakeExec(0, 0, 10, 20.0f, 2);
        }
        if (y > LIFT_HEIGHT) {
            break;
        }
        SceSleep(1);
    }
    setLiftY(LIFT_HEIGHT);
    STA_OFF(STATUS_FLAG_51);
    SndCall(6, 0xA, &pWork->lift->pos, 0, 0, NULL);
    QuakeExec(0, 0, 10, 20.0f, 2);
    RSF_ON(pG->room_no, RSF_LIFT_STARTED);
    SceAtSetEnable(0xD, false);
    SceAtSetEnable(0x10, false);
    SceExit();
}

/* The lift is already at the top */
static void liftStay()
{
    SceSleep(1);
    setLiftY(LIFT_HEIGHT);
    SceSleep(1);
    setLiftY(LIFT_HEIGHT);
    SceExit();
}

static void initLift()
{
    pWork->lift = SmdGetObjPtr(0xE3);
    pWork->lift_parts = SmdGetObjPtr(0xD6);
    if (pWork->lift && pWork->lift_parts) {
        pWork->lift->be_flag |= BE_MOVE;
        pWork->lift_parts->be_flag |= BE_MOVE;
        SceAtSetParent(0x13, pWork->lift, 0);
        pWork->lift_y = pWork->lift->pos.y;
        pWork->lift_parts_y = pWork->lift_parts->pos.y;

        Vec pos = { 0.0f, 0.0f, 0.0f };
        Vec ang = { 0.0f, 0.0f, 0.0f };
        pWork->sat = SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 1);
        pWork->eat = EatMgr.create(DataAdr(pG->room_data, 18), 0, &pos, &ang, 1);
        SceAtSetParent(0xA, pWork->lift, 0);
        SceAtSetParent(0xB, pWork->lift, 0);
        SceAtSetParent(0xC, pWork->lift, 0);
        SceAtSetParent(0xD, pWork->lift, 0);
        if (!RSF_CK(pG->room_no, RSF_LIFT_STARTED)) {
            SceAtSetEnable(0xA, true);
            SceAtSetEnable(0xB, true);
            SceAtSetEnable(0xC, true);
            SceAtSetEnable(0xD, false);
            setLiftY(0.0f);
            SceAtSetEnable(0xF, false);
            SceAtSetEnable(0x14, false);
            SceAtSetParent(0xE, pWork->lift, 0);
            SceAtSetParent(3, pWork->lift, 0);
            SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)useLift, NULL, 1);
        } else {
            SceAtSetEnable(0xA, true);
            SceAtSetEnable(0xB, true);
            SceAtSetEnable(0xC, true);
            SceAtSetEnable(0xD, false);
            SceAtSetEnable(0x10, false);
            setLiftY(0.0f);
            SceExec(SCE_TASK_ANY, (void*)liftStay, NULL, 0, SCE_PRIORITY_2, NULL);
        }
        if (getRoomEtcRack(5, &pWork->rack[0], 1) && !RSF_CK(pG->room_no, RSF_RACK_FALLEN_0)) {
            pWork->rack[0]->setRange(0.0f, 0.0f, 3000.0f, 0.0f);
            SceExec(SCE_TASK_ANY, (void*)rackTask0, NULL, 0, SCE_PRIORITY_2, NULL);
        }
        if (getRoomEtcRack(9, &pWork->rack[1], 1) && !RSF_CK(pG->room_no, RSF_RACK_FALLEN_1)) {
            pWork->rack[1]->setRange(0.0f, 0.0f, 0.0f, 3000.0f);
            SceExec(SCE_TASK_ANY, (void*)rackTask1, NULL, 0, SCE_PRIORITY_2, NULL);
        }
        for (u32 i = 0; i < BOX_MAX; i++) {
            if (getRoomEtcBox(barrel_tbl[i], &pWork->box[i], 1)) {
                pWork->box_y[i] = pWork->box[i]->pos.y;
            }
        }
        clearFallEm();
    }
}

/* The player comes back: the enemies of the first scene are still after him */
static void setEnemyAgain()
{
    SceSleep(1);
    SceExec(SCE_TASK_ANY, (void*)enemyTask, NULL, 0, SCE_PRIORITY_2, NULL);
    pWork->em[5].setPtr(0xF0, -1, false);
    pWork->em[6].setPtr(0xF1, -1, false);
    pWork->em[7].setPtr(0xF2, -1, false);
    pWork->em[7].setPtr(0xF8, -1, false);
    pWork->em[11].setPtr(0xF9, -1, false);
    pWork->em[5].setGoto(&pPL->pos, 0xB);
    pWork->em[5].setCharacter(2);
    pWork->em[6].setGoto(&pPL->pos, 0xB);
    pWork->em[6].setCharacter(2);
    pWork->em[7].setGoto(&pPL->pos, 0xB);
    pWork->em[7].setCharacter(2);
    pWork->em[7].setGoto(&pPL->pos, 0xB);
    pWork->em[7].setCharacter(2);
    pWork->em[11].setGoto(&pPL->pos, 0xB);
    pWork->em[11].setCharacter(2);
    SceExit();
}

static void lookEnemy()
{
    RSF_ON(pG->room_no, RSF_ENEMY_SEEN);
    SceExec(SCE_TASK_ANY, (void*)enemyTask, NULL, 0, SCE_PRIORITY_2, NULL);
    pWork->em[5].setEm(0xF0, -1, false, true, true);
    pWork->em[6].setEm(0xF1, -1, false, true, true);
    pWork->em[7].setEm(0xF2, -1, false, true, true);
    pWork->em[10].setEm(0xF8, -1, false, true, true);
    pWork->em[11].setEm(0xF9, -1, false, true, true);
    pWork->em[6].setGoto(&pPL->pos, 0xB);
    pWork->em[6].setCharacter(2);
    pWork->em[7].setGoto(&pPL->pos, 0xB);
    pWork->em[7].setCharacter(2);
    SceEventStart(true);
    pWork->em[5].setNoSuspend(true);
    pWork->em[6].setNoSuspend(true);
    pWork->em[7].setNoSuspend(true);
    pWork->em[10].setNoSuspend(true);
    pWork->em[11].setNoSuspend(true);
    CamCtrl.CutCall(5);
    FadeOut(1, 0);
    FadeIn(1, 15);
    while (!CamCtrl.IsMotionEnd()) {
        if (Key.trg & 0x20000000) {
            FadeIn(0, 10);
            SubScreenWait(20);
            break;
        }
        SceSleep(1);
    }
    CamCtrl.Comeback(0);
    pWork->em[5].setNoSuspend(false);
    pWork->em[6].setNoSuspend(false);
    pWork->em[7].setNoSuspend(false);
    pWork->em[10].setNoSuspend(false);
    pWork->em[11].setNoSuspend(false);
    SceEventEnd(0);
    SceSleep(450);
    pWork->em[10].setGoto(&pPL->pos, 0xB);
    pWork->em[10].setCharacter(2);
    pWork->em[11].setGoto(&pPL->pos, 0xB);
    pWork->em[11].setCharacter(2);
    SceSleep(450);
    SceSleep(450);
    SceSleep(450);
    SceExit();
}

/* An enemy goes to the switch and lets the barrels roll */
static void lookSwitch()
{
    bool skip;

    RSF_ON(pG->room_no, RSF_SWITCH_SEEN);
    pWork->em[0].setEm(0xE9, -1, true, true, true);
    pWork->em[4].setEm(0xED, -1, true, true, true);
    pWork->em[2].setEm(0xE6, -1, true, true, true);
    pWork->em[3].setEm(0xE7, -1, true, true, true);
    skip = false;
    if (pWork->em[4].getPtr() && pWork->sw) {
        ((cEm10*)pWork->em[4].getPtr())->setSwitch(pWork->sw);
        SceEventStart(true);
        SPF_ON(STOP_FLAG_03);
        STA_OFF(STATUS_FLAG_23);
        pWork->em[2].setTrans(false);
        pWork->em[3].setTrans(false);
        CamCtrl.CutCall(6);
        pWork->em[4].setFlag(1);
        FadeOut(1, 0);
        FadeIn(1, 15);
        while (!CamCtrl.IsMotionEnd()) {
            if (Key.trg & 0x20000000) {
                skip = true;
                break;
            }
            if (pWork->em[4].getPtr()) {
                pWork->em[4].getPtr()->dmg_info.time = 0x80;
            }
            if (pWork->em[2].getPtr()) {
                pWork->em[2].getPtr()->dmg_info.time = 0x80;
            }
            if (pWork->em[3].getPtr()) {
                pWork->em[3].getPtr()->dmg_info.time = 0x80;
            }
            SceSleep(1);
        }
        if (!skip) {
            CamCtrl.CutCall(7);
            while (!CamCtrl.IsMotionEnd()) {
                if (Key.trg & 0x20000000) {
                    skip = true;
                    break;
                }
                if (pWork->em[4].getPtr()) {
                    pWork->em[4].getPtr()->dmg_info.time = 0x80;
                }
                if (pWork->em[2].getPtr()) {
                    pWork->em[2].getPtr()->dmg_info.time = 0x80;
                }
                if (pWork->em[3].getPtr()) {
                    pWork->em[3].getPtr()->dmg_info.time = 0x80;
                }
                SceSleep(1);
            }
        }
        if (skip == true) {
            FadeIn(0, 10);
            SubScreenWait(20);
        }
        CamCtrl.Comeback(0);
        pWork->em[2].setTrans(true);
        pWork->em[3].setTrans(true);
        SPF_OFF(STOP_FLAG_03);
        SceEventEnd(0);
    }
    if (pWork->em[4].getPtr()) {
        pWork->em[4].getPtr()->dmg_info.time = 0;
    }
    if (pWork->em[2].getPtr()) {
        pWork->em[2].getPtr()->dmg_info.time = 0;
    }
    if (pWork->em[3].getPtr()) {
        pWork->em[3].getPtr()->dmg_info.time = 0;
    }
    SceExit();
}

static void setEnemyEvent()
{
    if (!RSF_CK(pG->room_no, RSF_SWITCH_SEEN)) {
        SceAtDataSet_exec(4, SCE_LEVEL_ANY, 0, (void*)lookSwitch, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_ENEMY_SEEN)) {
        SceAtDataSet_exec(9, SCE_LEVEL_ANY, 0, (void*)lookEnemy, NULL, 1);
    } else {
        SceExec(SCE_TASK_ANY, (void*)setEnemyAgain, NULL, 0, SCE_PRIORITY_2, NULL);
    }
}

static void initGondola()
{
    SceAtDataSet_exec(5, SCE_LEVEL_ANY, 0, (void*)useGondola, (void*)0, 1);
    SceAtDataSet_exec(6, SCE_LEVEL_ANY, 0, (void*)useGondola, (void*)1, 1);

    cObj* obj = SmdGetObjPtr(0xA2);
    Vec move = { 0.0f, 6850.0f, 0.0f };
    pWork->gondola.initMove1_pos(obj, 140, move, 20.0f, 20.0f);
    pWork->gondola.setVibration(10, 10, 2.0f, 0.5f, 2.0f);
    obj->be_flag |= BE_MOVE;
    if (pG->room_no_old == 0x228 || SYS_CK(SYSTEM_FLAG_17)) {
        pWork->gondola.setReverse(true);
    }
}

/* The player goes up or down */
static void useGondola(int up)
{
    if (!RMF_CK(RMF_EM_EF_SET)) {
        RMF_ON(RMF_EM_EF_SET);
        pWork->em[1].setEm(0xEF, -1, true, true, true);
    }
    SceEventStart(false);
    CLOTH_INFO* jacket = &leonJacket;
    jacket->flag |= 0x100;
    pPL->be_flag &= ~BE_FOOT_SHADOW;
    if (up == 0) {
        pWork->gondola.setReverse(false);
        CamCtrl.CutCall(3);
    } else {
        pWork->gondola.setReverse(true);
        CamCtrl.CutCall(4);
    }
    pWork->gondola.addChild(pPL);
    pPL->setNoSuspend(1);
    pPL->setAng(0.0f, -1.57f, 0.0f);
    SndCall(6, 0, NULL, 0, 0, NULL);
    while (pWork->gondola.move()) {
        SceSleep(1);
    }
    SndCall(6, 1, NULL, 0, 0, NULL);
    SndRoomStrStop(5);
    RSF_ON(pG->room_no, RSF_GONDOLA_USED);
    pPL->setNoSuspend(0);
    pWork->gondola.removeChild(pPL);
    CamCtrl.Comeback(0);
    pPL->be_flag |= BE_FOOT_SHADOW;
    jacket->flag &= ~0x100;
    SceEventEnd(0);
    SceExit();
}

static void startScene()
{
    RSF_ON(pG->room_no, RSF_EVENT_S00_DONE);
    Flg_on(pG->door_flag, 70);
    SceEventStart(false);
    EvtMgr.DivEvent(true);
    SceSleep(1);
    SYS_ON(SYSTEM_FLAG_15);
    if (SmdGetObjPtr(0x9A)) {
        SmdGetObjPtr(0x9A)->be_flag &= ~BE_TRANS;
    }
    EvtMgr.EvtReadExec("event/evd/r227s00.evd", 0, 0x20);
    if (RMF_CK(RMF_EVENT_S00_CANCELLED)) {
        EvtMgr.EvtReadExec("event/evd/r227s00c.evd", 0, 0x20);
    }
    if (RMF_CK(RMF_BUTTON_PRESSED)) {
        EvtMgr.EvtReadExec("event/evd/r227s01.evd", 0, 0x20);
    } else {
        EvtMgr.EvtReadExec("event/evd/r227s02.evd", 0, 2);
        SceExit();
    }
    if (SmdGetObjPtr(0x9A)) {
        SmdGetObjPtr(0x9A)->be_flag |= BE_TRANS;
    }
    pWork->evd[1]->setCommand(DATA_COMMAND_DELETE, NULL, 0);
    pWork->evd[2]->setCommand(DATA_COMMAND_DELETE, NULL, 0);
    EvtMgr.DivEvent(false);
    SceEventEnd(0);
    setEnemyEvent();
    SndBgmTblSet(0x227, 1);
    GameSave.save(pSaveData, -1);
    SceExit();
}

static void pushButton()
{
    RMF_ON(RMF_BUTTON_PRESSED);
    SceExit();
}

/* The first scene: the player lives only if he presses the button in time */
static void evtFunc00(Event* evt, u32 arg)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        if (RMF_CK(RMF_EVENT_S00_CANCELLED)) {
            EvtCancelCut(evt, 10);
        }
        break;
    case EVT_FUNC_MOVE:
        switch (evt->cut) {
        case 10:
            evt->CancelNoSet();
            break;
        case 11:
            SPF_OFF(STOP_FLAG_17);
            if (!RMF_CK(RMF_BUTTON_PRESSED)) {
                if (evt->frame >= 16) {
                    evt->ActBtnInit();
                    if (!RMF_CK(RMF_BUTTON_KIND)) {
                        ActBtn.set(ACTION_TYPE_DODGE, SCE_PRIORITY_5, (void*)pushButton, NULL, 0x42, ActionButton::BTN_A_B, ACTION_FUNC_TYPE_CALL, NULL);
                    } else {
                        ActBtn.set(ACTION_TYPE_DODGE, SCE_PRIORITY_5, (void*)pushButton, NULL, 0x42, ActionButton::BTN_L_R, ACTION_FUNC_TYPE_CALL, NULL);
                    }
                }
            } else {
                evt->CancelSet();
            }
            break;
        }
        break;
    case EVT_FUNC_END:
        break;
    case EVT_FUNC_CANCEL:
        if (!evt->FlgCkStatus(Event::EVT_STATUS_17)) {
            RMF_ON(RMF_EVENT_S00_CANCELLED);
        }
        break;
    }
}

static void evtFunc01(Event* evt, u32 arg)
{
}

static void evtFunc02(Event* evt, u32 arg)
{
}
