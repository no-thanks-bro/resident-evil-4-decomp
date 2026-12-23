/* Room 20f: the gate that a valve opens, and three groups of enemies */
#include "flag_rsf.h"
#include "EtcModel.h"
#include "angle.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em10.h"
#include "em_ctrl.h"
#include "em_door.h"
#include "em_set.h"
#include "em_wrap.h"
#include "est.h"
#include "global.h"
#include "main_mem.h"
#include "player.h"
#include "ps2snd.h"
#include "read.h"
#include "room.h"
#include "room_sub.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "stage.h"

/* What the game remembers of this room. */
enum R20F_SAVE_FLAG {
    RSF_GATE_OPEN = 1,
    RSF_EM_SET_1 = 2,
    RSF_EM_SET_2 = 3,
    RSF_EM_SET_3 = 4
};

struct R20F_WORK {
    u8 field_0x00[0x10];             /* 0x000 */
    cEmPatrol patrol[3];             /* 0x010 */
    cEmGuard guard[3];               /* 0x670 */
    cEmWrap em[17];                  /* 0xD30 */
    cSat* sat[3];                    /* 0xDFC */
    cSat* eat[3];                    /* 0xE08 */
    u32 se_id;                       /* 0xE14 */
    u8 field_0xe18[0x8];             /* 0xE18 */
    /* size 0xE20 */
};

static R20F_WORK* pWork;

static void turnValve(cObj* obj, int dir);
static void gateEvent();
static void setGateOpen(u8 event);
static void bgmTask();
static void enemyTask();
static void setEm1();
static bool ckGuard(cEmWrap* em);
static void setEm2();
static void setEm3();
static void setPatrol();

static Vec guard_pos[3] = { { 54000.0f, 3500.0f, 24000.0f }, { 54500.0f, 3500.0f, 26000.0f }, { 51700.0f, 3500.0f, 25800.0f } };
static Vec patrol_pos0[4] = { { 58000.0f, 0.0f, 13000.0f }, { 58000.0f, 0.0f, 16300.0f }, { 66000.0f, 0.0f, 16300.0f }, { 66000.0f, 0.0f, 13000.0f } };
static Vec patrol_pos1[2] = { { 74000.0f, 3600.0f, 21300.0f }, { 74000.0f, 2000.0f, 14000.0f } };
static Vec patrol_pos2[4] = { { 65700.0f, 0.0f, 22700.0f }, { 71700.0f, 0.0f, 22700.0f }, { 65700.0f, 0.0f, 22700.0f }, { 59000.0f, 0.0f, 22700.0f } };

void R20fInit()
{
    pWork = (R20F_WORK*)mem_calloc(sizeof(R20F_WORK), NULL, 0, true, 13, 16);
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };
    for (int i = 0; i < 3; i++) {
        pWork->sat[i] = NULL;
        pWork->eat[i] = NULL;
    }
    pWork->sat[0] = SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 1);
    pWork->sat[1] = SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 2);
    pWork->sat[2] = SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos, &ang, 3);
    pWork->eat[1] = EatMgr.create(DataAdr(pG->room_data, 18), 0, &pos, &ang, 2);
    pWork->eat[2] = EatMgr.create(DataAdr(pG->room_data, 18), 0, &pos, &ang, 1);
    if (checkEmListNo(pG->room_no) == 4 && Flg_ck(pG->em_die_flag[3], 219)) {
        EmListSetAlive(0xF, false);
    }
    cEmDoor* door;
    getRoomEtcDoor(0xF, &door, 1);
    if (door) {
        door->setLock(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), 0, 0);
    }
    cObj* gate = SmdGetObjPtr(0x18);
    cObj* valve = SmdGetObjPtr(0x19);
    if (gate && valve) {
        if (RSF_CK(pG->room_no, RSF_GATE_OPEN)) {
            setGateOpen(0);
        } else {
            gate->setPos(gate->pos.x, 0.0f, gate->pos.z);
            valve->setAng(valve->ang.x, valve->ang.y, valve->ang.z);
            setSat(pWork->sat[0], true);
            setSat(pWork->sat[1], false);
            setSat(pWork->sat[2], false);
            setSat(pWork->eat[1], false);
            setSat(pWork->eat[2], false);
            SceAtDataSet_exec(5, SCE_LEVEL_ANY, 0, (void*)gateEvent, NULL, 1);
        }
        gate->matUpdate();
        valve->matUpdate();
    }
    if (checkEmListNo(pG->room_no) == 3 && !STA_CK(STATUS_FLAG_65)) {
        EmReadSearch(GetEmIdFromList(0xED), NULL, 0);
        SceExec(SCE_TASK_ANY, (void*)enemyTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    if (STA_CK(STATUS_FLAG_65)) {
        SmdSetTrans(0x10, 0);
        SceAtSetEnable(8, false);
    }
    SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 0, SCE_PRIORITY_2, NULL);
}

void R20fMain()
{
    if (!Flg_ck(pG->door_flag, 85)) {
        cEmDoor* door;
        getRoomEtcDoor(0xF, &door, 1);
        if (door) {
            if (!door->ckLock()) {
                Flg_on(pG->door_flag, 85);
            }
        }
    }
}

/* The wheel at the gate turns, dir 1 = to open it. */
static void turnValve(cObj* obj, int dir)
{
    int wait = 0;

    if (obj) {
        SndCall(6, 0, &obj->pos, 0, 0, NULL);
        CamCtrl.CutCall(7);
        for (;;) {
            if (!wait) {
                if (dir == 1) {
                    obj->ang.z += 0.06981317f;
                } else {
                    obj->ang.z -= 0.06981317f;
                }
                obj->matUpdate();
                if (dir == 1) {
                    if (obj->ang.z >= PI_1_2) {
                        obj->ang.z = PI_1_2;
                        return;
                    }
                } else {
                    if (obj->ang.z <= 0.0f) {
                        obj->ang.z = 0.0f;
                        return;
                    }
                }
            }
            SceSleep(1);
        }
    }
}

static void gateEvent()
{
    cObj* gate = SmdGetObjPtr(0x18);
    cObj* valve = SmdGetObjPtr(0x19);

    if (!RSF_CK(pG->room_no, RSF_GATE_OPEN)) {
        RSF_ON(pG->room_no, RSF_GATE_OPEN);
        SceAtSetEnable(5, false);
        SceEventStart(true);
        SceSetEventCancel(true, (void*)setGateOpen, (void*)1, -1, true);
        if (valve) {
            turnValve(valve, 1);
        }
        SceSleep(20);
        CamCtrl.CutCall(6);
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 0, 1, 2, NULL, NULL);
        SceSleep(70);
        if (gate) {
            pWork->se_id = SndCall(6, 1, &gate->pos, 0, 0, NULL);
            for (int i = 0; i < 70; i++) {
                float y = i * 3500.0f / 70.0f + 0.0f;
                gate->setPos(gate->pos.x, y, gate->pos.z);
                SceSleep(1);
            }
            SndCall(6, 2, &gate->pos, 0, 0, NULL);
            pWork->se_id = 0;
        }
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        SceSetEventCancel(false, NULL, NULL, -1, true);
        setGateOpen(1);
    }
}

/* The gate is open; `event` = at the end of its scene. */
static void setGateOpen(u8 event)
{
    if (pWork->se_id) {
        SndStop(pWork->se_id, 0);
    }
    cObj* gate = SmdGetObjPtr(0x18);
    cObj* valve = SmdGetObjPtr(0x19);
    EffectEspDelete(1, 2, NULL, NULL);
    EffectEspgenDelete(1, 2, NULL);
    EffectEfmDelete(1, 2, NULL);
    if (gate) {
        gate->setPos(gate->pos.x, 3500.0f, gate->pos.z);
    }
    if (valve) {
        valve->setAng(valve->ang.x, valve->ang.y, PI_1_2);
    }
    setSat(pWork->sat[0], false);
    setSat(pWork->sat[1], true);
    setSat(pWork->sat[2], true);
    setSat(pWork->eat[1], true);
    setSat(pWork->eat[2], true);
    if (event) {
        CamCtrl.Comeback(0);
        SceEventEnd(0);
        SceExit();
    }
}

static void bgmTask()
{
    bool play = false;

    for (;;) {
        if (SceCkFindPL(NULL) == true) {
            if (!play) {
                SndRoomStrStart(1, 0, true);
                play = true;
            }
        } else if (play == true) {
            SndRoomStrStop(3);
            play = false;
        }
        SceSleep(1);
    }
}

/* Brings the enemies as the player goes on. */
static void enemyTask()
{
    SceSleep(1);
    if (isEasy() == true) {
        pWork->em[2].setEm(0xDC, -1, false, true, true);
        pWork->em[3].setEm(0xDF, -1, false, true, true);
        pWork->em[4].setEm(0xE0, -1, false, true, true);
        pWork->em[5].setEm(0xE1, -1, false, true, true);
        pWork->em[6].setEm(0xE2, -1, false, true, true);
        pWork->em[11].setEm(0xEB, -1, false, true, true);
        pWork->em[12].setEm(0xEC, -1, false, true, true);
        pWork->em[2].destroy();
        pWork->em[3].destroy();
        pWork->em[4].destroy();
        pWork->em[5].destroy();
        pWork->em[6].destroy();
        pWork->em[11].destroy();
        pWork->em[12].destroy();
    }
    setPatrol();
    for (;;) {
        if (RSF_CK(pG->room_no, RSF_GATE_OPEN)) {
            if (!RSF_CK(pG->room_no, RSF_EM_SET_1) && Flg_ck(pG->loop_flag, 1)) {
                RSF_ON(pG->room_no, RSF_EM_SET_1);
                setEm1();
            }
            if (!RSF_CK(pG->room_no, RSF_EM_SET_2) && Flg_ck(pG->loop_flag, 0)) {
                RSF_ON(pG->room_no, RSF_EM_SET_2);
                setEm2();
            }
            if (!RSF_CK(pG->room_no, RSF_EM_SET_3) && Flg_ck(pG->loop_flag, 0)) {
                int dead = 0;
                if (!pWork->em[2].isActive()) {
                    dead++;
                }
                if (!pWork->em[3].isActive()) {
                    dead++;
                }
                if (!pWork->em[4].isActive()) {
                    dead++;
                }
                if (!pWork->em[5].isActive()) {
                    dead++;
                }
                if (!pWork->em[6].isActive()) {
                    dead++;
                }
                if (dead >= 3) {
                    RSF_ON(pG->room_no, RSF_EM_SET_3);
                    setEm3();
                }
            }
        }
        SceSleep(1);
    }
}

static void setEm1()
{
    Vec pos = { 49000.0f, 3500.0f, 26500.0f };

    SndCall(6, 3, &pos, 0, 0, NULL);
    pWork->em[7].setEm(0xE5, -1, false, true, true);
    pWork->em[8].setEm(0xE6, -1, false, true, true);
}

/* He stays at his place while the player is below. */
static bool ckGuard(cEmWrap* em)
{
    cEm10* p = (cEm10*)em->getPtr();

    if (p && p->wk.shield == NULL) {
        return false;
    }
    if (pPL->pos.y < 3000.0f) {
        return true;
    }
    return false;
}

static void setEm2()
{
    pWork->em[9].setEm(0xE9, -1, false, true, true);
    pWork->em[10].setEm(0xEA, -1, false, true, true);
    pWork->guard[0].SetGuard(0xE9, &guard_pos[0], 1, PI, ckGuard, 0, true);
    pWork->guard[1].SetGuard(0xEA, &guard_pos[1], 1, PI, ckGuard, 0, true);
}

static void setEm3()
{
    pWork->em[13].setEm(0xED, -1, false, true, true);
    pWork->guard[2].SetGuard(0xED, &guard_pos[2], 1, PI, ckGuard, 0, true);
}

static void setPatrol()
{
    pWork->patrol[0].SetPatrol(0xDC, patrol_pos0, 4, 0, false);
    pWork->patrol[1].SetPatrol(0xE1, patrol_pos1, 2, 0, false);
    pWork->patrol[2].SetPatrol(0xE2, patrol_pos2, 4, 0, false);
    pWork->em[2].setPtr(0xDC, -1, false);
    pWork->em[3].setPtr(0xDF, -1, false);
    pWork->em[4].setPtr(0xE0, -1, false);
    pWork->em[5].setPtr(0xE1, -1, false);
    pWork->em[6].setPtr(0xE2, -1, false);
}
