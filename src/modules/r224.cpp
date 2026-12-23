/* Room 224: the two giants (em2b) over the melted iron: the trapdoor with its lever, and the wire */
#include "flag_rsf.h"
#include "act_btn.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "camera.h"
#include "em_wrap.h"
#include "em2b.h"
#include "est.h"
#include "game.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "math.h"
#include "motion.h"
#include "obj.h"
#include "obj_yagura.h"
#include "pad.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2snd.h"
#include "read.h"
#include "room_sub.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "vu0math.h"

/* What the game remembers of this room. */
enum R224_SAVE_FLAG {
    RSF_GIANT_DROPPED = 0,
    RSF_GATE_OPEN = 1
};

/* What holds until the player leaves, beside the flags of em2b.h. */
enum R224_ROOM_FLAG {
    RMF_LEVER_DOWN = 1,
    RMF_SLIDES = 4,
    RMF_START_DONE = 5
};

struct R224_WORK {
    cObj* pulley;                    /* 0x000: on the wire on which the player slides down */
    cObj* lid_wall;                  /* 0x004: keeps everybody off the closed trapdoor */
    cEmWrap em[2];                   /* 0x008: the two giants */
    CAMERA cam;                      /* 0x020: while the player holds the lever */
    u8 field_0x160[4];               /* 0x160 */
    u32 se_gate0;                    /* 0x164 */
    u32 se_gate1;                    /* 0x168 */
    Vec pl_pos;                      /* 0x170: where the player stood before the scene */
    /* size 0x180 */
};

static R224_WORK* pWork;

/* The lever that opens the trapdoor: up, down, and how fast it moves when it turns and when it slides */
static float lever_start = 1763.0f;
static float lever_end = 1424.0f;
static float lever_accel_ang = 0.008f;
static float lever_accel_pos = 3.5f;

static void gateCamera();
static void endStart();
static void startScene();
static void slideDown();
static void moveLever();
static void dropGiant();
static void openLid();
static void closeLid();
static void useLever();
static void waitAllDead();
static void openGate(int no);
static void closeGate();
static void lookGate();
static void bgmTask();

void R224Init()
{
    pWork = (R224_WORK*)mem_calloc(sizeof(R224_WORK), NULL, 0, true, 13, 16);
    SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)slideDown, NULL, 1);
    SceAtDataSet_exec(4, SCE_LEVEL_ANY, 0, (void*)useLever, NULL, 1);
    SceAtSetEnable(0xA, false);
    static const AtEffInfo eff_info = {
        1, 0xD6, 1, 1, 0x27, 0xD6, 1, 0xD6, 1, 0xD6, 1, 0xD6, 1, 1, 0x27, 1, 0x27
    };
    EatMgr.registEffInfo((EAT_EFFECT_TYPE)2, &eff_info);
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };
    pWork->pulley = SetObjSmd(DataAdr(pG->room_data, 33), DataAdr(pG->room_data, 34), pos, ang, 0x10, true);
    pWork->pulley->motionSet(DataAdr(pG->room_data, 35), 10, 0, 1, 0);
    pWork->pulley->motion.seq_speed = 0.0f;
    pWork->pulley->setAddColor(60, 80, 100);
    pWork->lid_wall = ObjMgr.create(cObjMgr::ID_SCR);
    pWork->lid_wall->pos.x = -4413.0f;
    pWork->lid_wall->pos.y = 0.0f;
    pWork->lid_wall->pos.z = -543.0f;
    pWork->lid_wall->atari_info.init(0.0f, 0.0f, 0.0f, 0.0f, 5100.0f, 5100.0f, 50000.0f, 0, 0x10, 0);
    pWork->lid_wall->atari_info.offSca();
    pWork->lid_wall->atari_info.offOba();
    SmdGetObjPtr(0x13)->be_flag |= BE_MOVE;
    SmdGetObjPtr(0x14)->be_flag |= BE_MOVE;
    SceAtSetEnable(5, false);
    SceAtSetEnable(6, false);
    SceAtSetEnable(7, true);
    SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 2, SCE_PRIORITY_2, NULL);
    PlRegistMotion(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    pos.x = 5113.53f;
    pos.y = 0.0f;
    pos.z = 7702.28f;
    ang.x = 0.0f;
    ang.y = 0.9817477f;
    ang.z = 0.0f;
    cObjYagura* yagura = SetYagura(DataAdr(pG->room_data, 42), DataAdr(pG->room_data, 43), &pos, &ang);
    if (yagura) {
        yagura->setMotionVib(DataAdr(pG->room_data, 44));
        yagura->setAddColor(30, 40, 40);
    }
    if (RSF_CK(pG->room_no, RSF_GATE_OPEN)) {
        cObj* gate = SmdGetObjPtr(0x16);
        gate->be_flag |= BE_MOVE;
        gate->pos.y = 7838.0f;
        gate = SmdGetObjPtr(0x12);
        gate->be_flag |= BE_MOVE;
        gate->pos.y = 4700.0f;
        SceAtSetEnable(8, false);
    } else {
        EmReadSearch(0x2B, NULL, 0);
        cObj* gate = SmdGetObjPtr(0x12);
        gate->be_flag |= BE_MOVE;
        gate->pos.y = 4700.0f;
        SceAtDataSet_exec(9, SCE_LEVEL_ANY, 0, (void*)startScene, NULL, 1);
    }
    STA_ON(STATUS_FLAG_55);
    EstSet(NULL, -1, NULL, NULL, 1, 0x29, 0x801, 0, NULL, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 0x2A, 0x901, 0, NULL, NULL);
}

void R224Main()
{
    if (RMF_CK(RMF_AT_WIRE)) {
        RMF_OFF(RMF_AT_WIRE);
        ActBtn.set((ACTION_TYPE)0x1B, SCE_PRIORITY_5, NULL, NULL, 2, (ActionButton::DISP_FLAG)1, ACTION_FUNC_TYPE_CALL, NULL);
        if (Key.trg & 0x10000000000) {
            SceExec(SCE_TASK_ANY, (void*)slideDown, NULL, 0, SCE_PRIORITY_2, NULL);
        }
    }
}

static void gateCamera()
{
    CamCtrl.CutCall(6);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    if (!RMF_CK(RMF_START_DONE)) {
        CamCtrl.CutCall(7);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
    }
    SceExit();
}

/* The end of the scene, also when the player skips it. */
static void endStart()
{
    Flg_off(pG->door_flag, 75);
    SndStop(pWork->se_gate0, 0);
    SndStop(pWork->se_gate1, 0);
    SmdGetObjPtr(0x16)->pos.y = 7838.0f;
    pWork->em[0].getPtr()->atari_info.on();
    pWork->em[1].getPtr()->atari_info.on();
    RMF_ON(RMF_START_DONE);
    SceAtDataSet_exec(0, SCE_LEVEL_ANY, 0, (void*)lookGate, NULL, 1);
    SceExec(SCE_TASK_ANY, (void*)waitAllDead, NULL, 0, SCE_PRIORITY_2, NULL);
    GamePointBossReset();
    pWork->em[0].getPtr()->atari_info.on();
    pWork->em[1].getPtr()->atari_info.on();
    pWork->em[0].setPos(7812.0f, 0.0f, -2048.0f);
    pWork->em[1].setPos(12864.0f, 0.0f, -4906.0f);
    pWork->em[0].setFlag(1);
    pWork->em[1].setFlag(1);
    pWork->em[0].setNoSuspend(false);
    pWork->em[1].setNoSuspend(false);
    SceEventEnd(0);
    pPL->setPos(pWork->pl_pos);
    closeGate();
    SceExit();
}

/* The gate goes up and the two giants come in. */
static void startScene()
{
    pWork->pl_pos = pPL->pos;
    pPL->setPos(3000.0f, 0.0f, 0.0f);
    SceEventStart(false);
    SceExec(SCE_TASK_ANY, (void*)gateCamera, NULL, 0, SCE_PRIORITY_2, NULL);
    pWork->em[0].setEm(200, -1, true, true, true);
    pWork->em[1].setEm(201, -1, true, true, true);
    pWork->em[0].setNoSuspend(true);
    pWork->em[1].setNoSuspend(true);
    if (pWork->em[0].getPtr()) {
        pWork->em[0].getPtr()->atari_info.off();
        pWork->em[1].getPtr()->atari_info.off();
        pWork->em[0].setPos(16700.0f, 0.0f, -7320.0f);
        pWork->em[1].setPos(19580.0f, 0.0f, -8040.0f);
    }
    SceSetEventCancel(true, (void*)endStart, NULL, -1, true);
    pWork->se_gate0 = SndCall(6, 2, &SmdGetObjPtr(0x16)->pos, 0, 0, NULL);
    pWork->se_gate1 = SndCall(6, 6, &SmdGetObjPtr(0x12)->pos, 0, 0, NULL);
    SceAtDataReset(0);
    SceAtSetEnable(8, false);
    EstSet(NULL, -1, NULL, NULL, 1, 0x3E, 1, 3, NULL, NULL);
    float speed = 100.0f;
    while (1) {
        cObj* gate = SmdGetObjPtr(0x16);
        gate->be_flag |= BE_MOVE;
        gate->pos.y += speed;
        if (gate->pos.y > 7838.0f) {
            break;
        }
        SceSleep(1);
    }
    SndCall(6, 3, &SmdGetObjPtr(0x16)->pos, 0, 0, NULL);
    SndCall(6, 7, &SmdGetObjPtr(0x12)->pos, 0, 0, NULL);
    pWork->em[0].setFlag(1);
    SceSleep(10);
    pWork->em[1].setFlag(1);
    SceSleep(60);
    pWork->em[0].getPtr()->atari_info.on();
    pWork->em[1].getPtr()->atari_info.on();
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    endStart();
}

/* The player slides down the wire. */
static void slideDown()
{
    cPlayer* pl = pPL;

    if (RMF_CK(RMF_SLIDES)) {
        SceExit();
    }
    RMF_ON(RMF_SLIDES);
    pl->beginAction();
    pPL->atari_info.offSca();
    pPL->atari_info.offOba();
    pPL->atari_info.setPriority(cAtariInfo::PRIORITY_1);
    pPL->dmg_info.set(0, 0x80);
    pl->setRightHand(1);
    pl->wep->setTrans(false, 0);
    PlSetHand(1, 0);
    cParts* parts = pWork->pulley->getPartsPtr(0);
    Vec pos;
    pos.x = -29.17f;
    pos.y = 0.0f;
    pos.z = -269.88998f;
    PSMTXMultVec(parts->mat, &pos, &pos);
    pos.y = 6000.0f;
    SndCall(6, 8, NULL, 0, 0, NULL);
    pPL->setPos(pos);
    pPL->ang.y = -2.1991148f;
    pPL->setNoSuspend(1);
    pPL->cModel::motionSet(DataAdr(pG->room_data, 36), 0, 0, 0x201, 0);
    pWork->pulley->motionSet(DataAdr(pG->room_data, 35), 0, 0, 1, 0);
    pWork->pulley->motion.seq_speed = 1.0f;
    u32 frame = (u32)MotionGetMaxFrame(&pPL->motion);
    SceSleep(90);
    SndCall(6, 9, NULL, 0, 0, NULL);
    SceSleep(frame - 90);
    PlSetHand(0, 0);
    pl->setRightHand(1);
    pl->wep->setTrans(true, 0);
    pl->endAction(0);
    pPL->dmg_info.clear();
    pPL->atari_info.onSca();
    pPL->atari_info.onOba();
    pPL->atari_info.setPriority(cAtariInfo::PRIORITY_0);
    RMF_OFF(RMF_SLIDES);
    SceExit();
}

/* The lever goes down, and up again when the trapdoor is closed. */
static void moveLever()
{
    cObj* obj = SmdGetObjPtr(0x3F);
    float start = lever_start;
    float end = lever_end;
    int is_ang = 0;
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
            } else if (RMF_CK(RMF_LEVER_DOWN)) {
                speed = 0.0f;
                *p = lever_end;
            } else {
                speed = -accel;
            }
        } else {
            if ((up && *p > start) || (!up && *p < start)) {
                speed -= accel;
            } else {
                *p = lever_start;
                SceAtSetEnable(4, true);
                break;
            }
        }
        SceSleep(1);
    }
    SceExit();
}

/* The trapdoor opens for a while; a giant who stands on it falls into the melted iron. */
static void dropGiant()
{
    SceSleep(15);
    RMF_ON(RMF_LID_OPEN);
    cEm2b* em0 = (cEm2b*)pWork->em[0].getPtr();
    cEm2b* em1 = (cEm2b*)pWork->em[1].getPtr();
    if (em0) {
        if (em0->ckR224Drop() == 1) {
            RSF_ON(pG->room_no, RSF_GIANT_DROPPED);
            em0->setNoSuspend(1);
        }
    }
    if (RSF_CK(pG->room_no, RSF_GIANT_DROPPED)) {
        if (em1) {
            Vec center = { -4450.0f, 0.0f, -562.0f };
            Vec dir;
            PSVECSubtract(&em1->pos, &center, &dir);
            if (PSVECMag(&dir) < 4000.0f) {
                VECNormalize(&dir, &dir);
                PSVECScale(&dir, &dir, 4000.0f);
                Vec pos;
                PSVECAdd(&em1->pos, &dir, &pos);
                pos.y = 0.0f;
                em1->cModel::setPos(pos);
            }
        }
    } else if (em1) {
        if (em1->ckR224Drop() == 1) {
            RSF_ON(pG->room_no, RSF_GIANT_DROPPED);
            em1->setNoSuspend(1);
        }
    }
    CamCtrl.CutCall(5);
    SceEventStart(true);
    EstSet(NULL, -1, NULL, NULL, 1, 0x40, 1, 2, NULL, NULL);
    openLid();
    SceSleep(60);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    if (em0) {
        em0->setNoSuspend(0);
    }
    if (em1) {
        em1->setNoSuspend(0);
    }
    SceSleep(750);
    EffectEspgenDelete(0, 2, NULL);
    SceSleep(15);
    RMF_OFF(RMF_LID_OPEN);
    SceSleep(135);
    EstSet(NULL, -1, NULL, NULL, 1, 0x3F, 1, 2, NULL, NULL);
    closeLid();
    if (RSF_CK(pG->room_no, RSF_GIANT_DROPPED)) {
        RMF_ON(RMF_ONE_GIANT_LEFT);
    }
    SceExit();
}

static void openLid()
{
    float speed = 0.01f;
    float accel = 0.005f;

    SmdGetObjPtr(0x13)->setNoSuspend(1);
    SmdGetObjPtr(0x14)->setNoSuspend(1);
    SmdGetObjPtr(0x13)->ang.x = 0.0f;
    SmdGetObjPtr(0x14)->ang.x = 0.0f;
    SceAtSetEnable(4, false);
    pWork->lid_wall->atari_info.onSca();
    pWork->lid_wall->atari_info.onOba();
    SceAtSetEnable(5, true);
    SceAtSetEnable(6, true);
    SceAtSetEnable(7, false);
    SndCall(6, 10, &SmdGetObjPtr(0x13)->pos, 0, 0, NULL);
    while (1) {
        speed += accel;
        if (SmdGetObjPtr(0x13)->ang.x > 1.3f) {
            break;
        }
        SmdGetObjPtr(0x13)->ang.x += speed;
        SmdGetObjPtr(0x14)->ang.x -= speed;
        SceSleep(1);
    }
}

static void closeLid()
{
    float speed = 0.01f;
    float accel = 0.005f;

    SmdGetObjPtr(0x13)->be_flag |= BE_MOVE;
    SmdGetObjPtr(0x14)->be_flag |= BE_MOVE;
    pWork->lid_wall->atari_info.onSca();
    pWork->lid_wall->atari_info.onOba();
    SndCall(6, 11, &SmdGetObjPtr(0x13)->pos, 0, 0, NULL);
    float end = 0.0f;
    while (1) {
        speed += accel;
        if (SmdGetObjPtr(0x13)->ang.x < end) {
            SmdGetObjPtr(0x13)->ang.x = end;
            SmdGetObjPtr(0x14)->ang.x = end;
            break;
        }
        SmdGetObjPtr(0x13)->ang.x -= speed;
        SmdGetObjPtr(0x14)->ang.x += speed;
        SceSleep(1);
    }
    SceAtSetEnable(5, false);
    SceAtSetEnable(6, false);
    SceAtSetEnable(7, true);
    pWork->lid_wall->atari_info.offSca();
    pWork->lid_wall->atari_info.offOba();
    RMF_OFF(RMF_LEVER_DOWN);
}

/* The player takes the lever; he can look to the sides until he pulls it. */
static void useLever()
{
    int state = 0;

    if (RSF_CK(pG->room_no, RSF_GIANT_DROPPED)) {
        SceMesSet(0, 0, 1, 100, mesBottom());
    } else {
        pPL->beginEvent(0);
        pPL->cModel::motionSet(DataAdr(pG->room_data, 38), 3, 0, 1, 0);
        u32 wait = (u32)MotionGetMaxFrame(&pPL->motion);
        Vec pos = { -13250.0f, 0.0f, -7400.0f };
        pPL->ang.y = RAD(-144.0f);
        pPL->setPos(pos);
        while (1) {
            if (!(PlGetStatus() & 0x20000)) {
                break;
            }
            if (Key.trg & 0x40000000) {
                break;
            }
            if (state == 0) {
                if (--wait == 0) {
                    state = 1;
                    pPL->cModel::motionSet(DataAdr(pG->room_data, 39), 5, 0, 5, 0);
                    pWork->cam = pG->camera;
                }
            } else if (state == 1) {
                ActBtn.set((ACTION_TYPE)0x14, SCE_PRIORITY_5, NULL, NULL, 2, (ActionButton::DISP_FLAG)1, ACTION_FUNC_TYPE_CALL, NULL);
                CAMERA* cam = &pWork->cam;
                float rot = 0.0f;
                pos.x = cam->target.x - cam->pos.x;
                pos.y = cam->target.y - cam->pos.y;
                pos.z = cam->target.z - cam->pos.z;
                float dir = Vu0Atan2f(pos.x, pos.z) * (180.0f / PI);
                if (dir < 90.0f && (Key.on & 8)) {
                    rot = 2.5f;
                }
                if (dir > 50.0f && (Key.on & 4)) {
                    rot -= 2.5f;
                }
                Mtx m;
                PSMTXRotRad(m, 'y', rot * DEG_TO_RAD);
                PSMTXMultVecSR(m, &pos, &pos);
                PSVECAdd(&pos, &cam->pos, &cam->target);
                CameraSetOrientationUp(&pWork->cam);
                CamCtrl.extra = &pWork->cam;
                if (Key.trg & 0x10000000000) {
                    pPL->cModel::motionSet(DataAdr(pG->room_data, 40), 5, 0, 1, 0);
                    wait = (u32)MotionGetMaxFrame(&pPL->motion);
                    SceExec(SCE_TASK_ANY, (void*)moveLever, NULL, 0, SCE_PRIORITY_2, NULL);
                    state = 2;
                    if (!RMF_CK(RMF_LEVER_DOWN)) {
                        RMF_ON(RMF_LEVER_DOWN);
                        SceExec(SCE_TASK_ANY, (void*)dropGiant, NULL, 0, SCE_PRIORITY_2, NULL);
                    }
                }
            } else {
                if (--wait == 0) {
                    break;
                }
            }
            SceSleep(1);
        }
        cPlayer* pl = pPL;
        pl->endEvent(0);
        pl->mot_hokan = 12;
    }
    SceExit();
}

static void waitAllDead()
{
    while (SceCountEmAlive(0x2B, -1)) {
        SceSleep(1);
    }
    RSF_ON(pG->room_no, RSF_GATE_OPEN);
    SceSleep(270);
    openGate(0);
    Flg_on(pG->door_flag, 75);
    SceExit();
}

static void openGate(int no)
{
    SndCall(6, 2, &SmdGetObjPtr(0x16)->pos, 0, 0, NULL);
    SndCall(6, 6, &SmdGetObjPtr(0x12)->pos, 0, 0, NULL);
    SceAtDataReset(0);
    SceAtSetEnable(0xA, false);
    SceAtSetEnable(8, false);
    SceEventStart(true);
    CamCtrl.CutCall(6);
    EstSet(NULL, -1, NULL, NULL, 1, 0x3E, 1, 3, NULL, NULL);
    float speed = 100.0f;
    while (1) {
        cObj* gate = SmdGetObjPtr(0x16);
        gate->be_flag |= BE_MOVE;
        gate->pos.y += speed;
        if (gate->pos.y > 7838.0f) {
            break;
        }
        if (no == 0) {
            gate = SmdGetObjPtr(0x12);
            gate->be_flag |= BE_MOVE;
            gate->pos.y += speed * 2.0f;
        }
        SceSleep(1);
    }
    SndCall(6, 3, &SmdGetObjPtr(0x16)->pos, 0, 0, NULL);
    SndCall(6, 7, &SmdGetObjPtr(0x12)->pos, 0, 0, NULL);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
}

static void closeGate()
{
    SndCall(6, 2, &SmdGetObjPtr(0x16)->pos, 0, 0, NULL);
    SndCall(6, 6, &SmdGetObjPtr(0x12)->pos, 0, 0, NULL);
    SceAtDataSet_exec(0, SCE_LEVEL_ANY, 0, (void*)lookGate, NULL, 1);
    SceAtSetEnable(0xA, true);
    SceAtSetEnable(8, true);
    float end0 = 2767.0f;
    float speed0 = 50.0f;
    float end1 = 1570.0f;
    float speed1 = 150.0f;
    while (1) {
        u32 closed = 0;
        cObj* gate = SmdGetObjPtr(0x16);
        gate->be_flag |= BE_MOVE;
        if (gate->pos.y > end0) {
            gate->pos.y -= speed0;
        } else {
            gate->pos.y = end0;
            closed++;
        }
        gate = SmdGetObjPtr(0x12);
        gate->be_flag |= BE_MOVE;
        if (gate->pos.y > end1) {
            gate->pos.y -= speed1;
        } else {
            gate->pos.y = end1;
            closed++;
        }
        if (closed >= 2) {
            break;
        }
        SceSleep(1);
    }
    SndCall(6, 3, &SmdGetObjPtr(0x16)->pos, 0, 0, NULL);
    SndCall(6, 7, &SmdGetObjPtr(0x12)->pos, 0, 0, NULL);
}

static void lookGate()
{
    SndCall(6, 1, NULL, 0, 0, NULL);
    SceMesSet(1, 0, 1, 100, mesBottom());
    SceExit();
}

/* Music as long as one of the giants is there. */
static void bgmTask()
{
    int playing = 0;

    while (1) {
        int found = 0;
        for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
            cEm* em = EmMgr.fastAt(i);
            if (em->id != 0x2B) {
                continue;
            }
            if (em->checkStatus(EM_STATUS_5) && em->hp > 0 && em->isAlive()) {
                found = 1;
            }
        }
        if (found == 1) {
            if (playing == 0) {
                SndRoomStrStart(5, 0, true);
                playing = 1;
            }
        } else if (playing == 1) {
            SndRoomStrStop(3);
            playing = 0;
        }
        SceSleep(1);
    }
}
