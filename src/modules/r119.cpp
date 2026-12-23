/* Room 119: the fight with the giant (em2b) between three huts */
#include "new.h"
#include "flag_rsf.h"
#include "noname.h"
#include "EtcModel.h"
#include "atari.h"
#include "cockpit.h"
#include "datactrl.h"
#include "eff_sys.h"
#include "em.h"
#include "em2b.h"
#include "em_set.h"
#include "em_torch.h"
#include "em_tree.h"
#include "est.h"
#include "event.h"
#include "flr_at.h"
#include "giant_room.h"
#include "game.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "math.h"
#include "model.h"
#include "obj.h"
#include "player.h"
#include "ps2snd.h"
#include "read.h"
#include "rnd.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "st1.h"

/* What the game remembers of this room. */
enum R119_SAVE_FLAG {
    RSF_BOSS_MET = 0,
    RSF_HUT_BROKEN_0 = 1,
    RSF_HUT_BROKEN_1 = 2,
    RSF_HUT_BROKEN_2 = 3,
    RSF_HUT_CRACKED_0 = 4,
    RSF_HUT_CRACKED_1 = 5,
    RSF_HUT_CRACKED_2 = 6,
    RSF_BOSS_DEAD = 7
};

/* What holds until the player leaves, behind the flags of giant_room.h. */
enum R119_ROOM_FLAG {
    RMF_HELPER_STARTED = 6,
    RMF_PARASITE_STARTED = 7
};

struct R119_WORK {
    cEm* boss;                       /* 0x00: a giant */
    cEm* helper;                     /* 0x04: comes when the fight takes long */
    u8 field_0x08[0x40];             /* 0x08 */
    cSat* sat[3];                    /* 0x48: of the huts */
    cSat* eat[3];                    /* 0x54 */
};

static R119_WORK* pWork;

static Vec hut_pos[3] = {
    { 112971.0f, 2262.0f, 16941.0f }, { 117073.0f, 2262.0f, 17411.0f }, { 121549.0f, 2262.0f, 15823.0f }
};
static Vec hut_ang[3] = { { 0.0f, -3.1642818f, 0.0f }, { 0.0f, -3.1642818f, 0.0f }, { 0.0f, -4.0020399f, 0.0f } };

/* How strong two lights are, after and during a lightning */
static float light0_off = 1.0f;
static float light1_off = 0.95f;
static float light0_on = 1.5f;
static float light1_on = 1.5f;

static void lightningOn();
static void lightningOff();
static void thunderTask();
static void bossTask();
static void parasiteTask();
static void helperTask();
static void hutTask();
static void breakHut0();
static void breakHut1();
static void breakHut2();
static void crackHut0();
static void crackHut1();
static void crackHut2();
static void deleteHut0();
static void hideHut1();
static void deleteHut1();
static void deleteHut2();
static void setCrack0();
static void setCrackWall1();
static void setCrack1();
static void setCrack2();
static void setHutSmd();
void Evt_R119S00_Func(Event* evt, u32 no);
void Evt_R119S10_Func(Event* evt, u32 no);
void Evt_R119S20_Func(Event* evt, u32 no);

/* Turns the two wings of the gate as they are left after the fight. */
inline void openGate()
{
    cObj* obj;

    obj = SmdGetObjPtr(0x21);
    if (obj) {
        Vec ang = { -0.2159845f, -1.4628042f, -2.1205752f };
        obj->setAng(ang);
    }
    obj = SmdGetObjPtr(0x22);
    if (obj) {
        Vec ang = { -1.259219f, 1.5707964f, 1.259219f };
        obj->setAng(ang);
    }
}

void R119Init()
{
    DC.setAramSort(false);
    pWork = (R119_WORK*)mem_calloc(sizeof(R119_WORK), NULL, 0, true, 13, 16);
    EmReadSearch(0x2B, NULL, 0);
    EmReadSearch(0x21, NULL, 0);
    EvtMgr.SetFunc("evt_r119s00_func", (u32)Evt_R119S00_Func);
    EvtMgr.SetFunc("evt_r119s10_func", (u32)Evt_R119S10_Func);
    EvtMgr.SetFunc("evt_r119s20_func", (u32)Evt_R119S20_Func);
    if (!RSF_CK(pG->room_no, RSF_BOSS_MET)) {
        SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)bossTask, NULL, 1);
        SmdSetTrans(0x2C, 0);
        SceAtSetEnable(5, false);
    } else {
        SceAtSetEnable(5, true);
        SmdSetTrans(0x24, 0);
        SmdSetTrans(0x25, 0);
    }
    SmdGetObjPtr(0x2C)->be_flag |= BE_MOVE;
    SmdGetObjPtr(0x25)->be_flag |= BE_MOVE;
    SmdGetObjPtr(0x24)->be_flag |= BE_MOVE;
    SceExec(SCE_TASK_ANY, (void*)hutTask, NULL, 0, SCE_PRIORITY_2, NULL);
    pWork->sat[0] = SatMgr.create(DataAdr(pG->room_data, 31), 0, &hut_pos[0], &hut_ang[0], 0);
    pWork->sat[1] = SatMgr.create(DataAdr(pG->room_data, 31), 0, &hut_pos[1], &hut_ang[1], 0);
    pWork->sat[2] = SatMgr.create(DataAdr(pG->room_data, 31), 0, &hut_pos[2], &hut_ang[2], 0);
    pWork->eat[0] = EatMgr.create(DataAdr(pG->room_data, 32), 0, &hut_pos[0], &hut_ang[0], 0);
    pWork->eat[1] = EatMgr.create(DataAdr(pG->room_data, 32), 0, &hut_pos[1], &hut_ang[1], 0);
    pWork->eat[2] = EatMgr.create(DataAdr(pG->room_data, 32), 0, &hut_pos[2], &hut_ang[2], 0);
    setHutSmd();
    if (RSF_CK(pG->room_no, RSF_HUT_CRACKED_0)) {
        setCrack0();
    }
    if (RSF_CK(pG->room_no, RSF_HUT_CRACKED_1)) {
        setCrack1();
    }
    if (RSF_CK(pG->room_no, RSF_HUT_CRACKED_2)) {
        setCrack2();
    }
    if (RSF_CK(pG->room_no, RSF_HUT_BROKEN_0)) {
        deleteHut0();
    } else {
        SceAtSetEnable(0xA3, false);
        SceAtSetEnable(0xA4, false);
    }
    if (RSF_CK(pG->room_no, RSF_HUT_BROKEN_1)) {
        deleteHut1();
    } else {
        SceAtSetEnable(0xA2, false);
    }
    if (RSF_CK(pG->room_no, RSF_HUT_BROKEN_2)) {
        deleteHut2();
    } else {
        SceAtSetEnable(0x9F, false);
        SceAtSetEnable(0xA0, false);
        SceAtSetEnable(0xA1, false);
    }
    SceExec(SCE_TASK_ANY, (void*)thunderTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceAtSetEnable(3, false);
    SceAtSetEnable(4, false);
    Vec pos;
    Vec ang;
    cEmTree* tree;
    pos.x = 108540.0f;
    pos.y = 2350.0f;
    pos.z = 9387.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    tree = (cEmTree*)SetTree(DataAdr(pG->room_data, 34), DataAdr(pG->room_data, 35), &pos, &ang);
    tree->light_info.mask &= ~0x10000;
    pos.x = 109167.0f;
    pos.y = 2350.0f;
    pos.z = 18073.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    tree = (cEmTree*)SetTree(DataAdr(pG->room_data, 34), DataAdr(pG->room_data, 35), &pos, &ang);
    tree->light_info.mask &= ~0x10000;
    pos.x = 123623.0f;
    pos.y = 2350.0f;
    pos.z = 8190.0f;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    tree = (cEmTree*)SetTree(DataAdr(pG->room_data, 34), DataAdr(pG->room_data, 35), &pos, &ang);
    tree->light_info.mask &= ~0x10000;
    cObj* obj;
    obj = SmdGetObjPtr(0x21);
    if (obj) {
        Vec ang = { -0.2159845f, -1.4628042f, -2.1205752f };
        obj->setAng(ang);
    }
    obj = SmdGetObjPtr(0x22);
    if (obj) {
        Vec ang = { -1.259219f, 1.5707964f, 1.259219f };
        obj->setAng(ang);
    }
}

void R119Main()
{
    SmdGetObjPtr(0x24);
}

static void lightningOn()
{
    if (EffGetToolState() == 1) {
        LightMgr.at(2)->bright = light0_on;
        LightMgr.at(6)->bright = light1_on;
    } else if (EffGetToolState() == 2) {
        LightMgr.at(2)->bright = light0_off;
        LightMgr.at(6)->bright = light1_off;
    }
}

static void lightningOff()
{
    LightMgr.at(2)->bright = 0.509f;
    LightMgr.at(6)->bright = 0.897f;
}

static void thunderTask()
{
    SceSleep(1);
    int wait = (u8)(Rnd() % 30) * 5 + 240;
    EffSetToolStateCallBack(0, lightningOn, lightningOff);
    for (;;) {
        if (wait == 0) {
            EstSet(NULL, -1, NULL, NULL, 1, 0, 1, 0, NULL, NULL);
            wait = (u8)(Rnd() % 30) * 5 + 240;
            SceSndCallThunder();
        }
        wait--;
        SceSleep(1);
    }
}

static void bossTask()
{
    cObj* obj;

    RSF_ON(pG->room_no, RSF_BOSS_MET);
    STA_ON(STATUS_FLAG_34);
    EvtMgr.EvtReadExec("event/evd/r119s00.evd", 0, 0);
    EvtMgr.EvtPosSet(117298.0f, 2306.12f, 11272.3f, 2.70456f);
    pWork->boss = EmSetFromList2(0x28, 0);
    GamePointBossReset();
    R119_WORK* work = pWork;
    Cckpt.life_meter.boss = work->boss;
    STA_OFF(STATUS_FLAG_34);
    {
        Vec ang;

        ang.x = 0.0f;
        ang.y = 3.03f;
        ang.z = 0.0f;
        pPL->setAng(ang);
    }
    Flg_off(pG->door_flag, 0x20);
    Flg_off(pG->door_flag, 0x25);
    Flg_off(pG->door_flag, 0x2C);
    Flg_off(pG->door_flag, 0x2D);
    obj = SmdGetObjPtr(0x21);
    if (obj) {
        Vec ang = { 0.0f, -1.51458f, 0.0f };
        obj->setAng(ang);
    }
    obj = SmdGetObjPtr(0x22);
    if (obj) {
        Vec ang = { 0.0f, 1.60316f, 0.0f };
        obj->setAng(ang);
    }
    SceAtSetEnable(3, true);
    SceAtSetEnable(4, true);
    SceAtSetEnable(5, true);
    u32 time = 0;
    for (;;) {
        if (!pWork->boss->checkStatus(EM_STATUS_5)) {
            RSF_ON(pG->room_no, RSF_BOSS_DEAD);
            SndRoomStrStop(3);
            STA_ON(STATUS_FLAG_34);
            EvtMgr.EvtReadExec("event/evd/r119s20.evd", 0, 0);
            EvtMgr.EvtPosSet(120559.0f, 2307.02f, 10776.4f, 2.62251f);
            SceAtSetEnable(3, false);
            SceAtSetEnable(4, false);
            STA_OFF(STATUS_FLAG_34);
            ((cEm2b*)pWork->boss)->setEventDie();
            EstSet(pWork->boss, -1, NULL, NULL, 1, 15, 0, 0, pWork->boss, NULL);
            if (pWork->helper) {
                EmMgr.destroy(pWork->helper);
            }
            Flg_on(pG->door_flag, 0x20);
            Flg_on(pG->door_flag, 0x25);
            Flg_on(pG->door_flag, 0x2C);
            Flg_on(pG->door_flag, 0x2D);
            openGate();
            break;
        }
        cPlayer* pl = pPL;
        time++;
        if (SCF_CK(SCENARIO_FLAG_0C) && !RMF_CK(RMF_HELPER_STARTED)) {
            if (time >= 900) {
                /* not while something flies or lies there that can explode */
                for (cObj* p = ObjMgr.getActiveWork(); p; p = ObjMgr.getNext(p)) {
                    if (p->id == 0x1A || p->id == 0x29 || p->id == 0x2A || (p->id == 0x22 && p->type == 1)) {
                        time = 600;
                    }
                }
            }
            if (time > 900 && pl->checkEvent() == 1 && !(pWork->boss->em_flag & 0x10) && !((cEm2b*)pWork->boss)->ckSit()) {
                RMF_ON(RMF_HELPER_STARTED);
                SceExec(SCE_TASK_ANY, (void*)helperTask, NULL, 0, SCE_PRIORITY_2, NULL);
            }
        }
        if (((cEm2b*)pWork->boss)->ckParasite() && !RMF_CK(RMF_PARASITE_STARTED)) {
            RMF_ON(RMF_PARASITE_STARTED);
            SceExec(SCE_TASK_ANY, (void*)parasiteTask, NULL, 0, SCE_PRIORITY_2, NULL);
        }
        SceSleep(1);
    }
    SceExit();
}

static void parasiteTask()
{
    STA_ON(STATUS_FLAG_34);
    EvtMgr.EvtReadExec("event/evd/r119s30.evd", 0, 0xA0);
    STA_OFF(STATUS_FLAG_34);
    SceExit();
}

static void helperTask()
{
    STA_ON(STATUS_FLAG_34);
    EvtMgr.EvtReadExec("event/evd/r119s10.evd", 0, 0);
    EvtMgr.EvtPosSet(113346.0f, 2301.75f, 7198.34f, -2.42343f);
    STA_OFF(STATUS_FLAG_34);
    pWork->helper = EmSetFromList2(0x29, 0);
    Vec pos;
    Vec ang;
    pos.x = 116292.0f;
    pos.y = 2298.0f;
    pos.z = 4229.0f;
    ((cEm2b*)pWork->boss)->setPos(&pos, -0.47f);
    pos.x = 113872.0f;
    pos.y = 2298.0f;
    pos.z = 8485.0f;
    pPL->setPos(pos);
    ang.x = 0.0f;
    ang.y = 2.77f;
    ang.z = 0.0f;
    pPL->setAng(ang);
    SceExit();
}

/* The boss breaks the huts: at once, or first a part of the wall. */
static void hutTask()
{
    for (;;) {
        if (RMF_CK(RMF_BREAK_HUT_0) && !RSF_CK(pG->room_no, RSF_HUT_BROKEN_0)) {
            RSF_ON(pG->room_no, RSF_HUT_BROKEN_0);
            breakHut0();
        } else if (RMF_CK(RMF_CRACK_HUT_0) && !RSF_CK(pG->room_no, RSF_HUT_CRACKED_0) && !RSF_CK(pG->room_no, RSF_HUT_BROKEN_0)) {
            RSF_ON(pG->room_no, RSF_HUT_CRACKED_0);
            crackHut0();
        }
        if (RMF_CK(RMF_BREAK_HUT_1) && !RSF_CK(pG->room_no, RSF_HUT_BROKEN_1)) {
            RSF_ON(pG->room_no, RSF_HUT_BROKEN_1);
            breakHut1();
        } else if (RMF_CK(RMF_CRACK_HUT_1) && !RSF_CK(pG->room_no, RSF_HUT_CRACKED_1) && !RSF_CK(pG->room_no, RSF_HUT_BROKEN_1)) {
            RSF_ON(pG->room_no, RSF_HUT_CRACKED_1);
            crackHut1();
        }
        if (RMF_CK(RMF_BREAK_HUT_2) && !RSF_CK(pG->room_no, RSF_HUT_BROKEN_2)) {
            RSF_ON(pG->room_no, RSF_HUT_BROKEN_2);
            breakHut2();
        } else if (RMF_CK(RMF_CRACK_HUT_2) && !RSF_CK(pG->room_no, RSF_HUT_CRACKED_2) && !RSF_CK(pG->room_no, RSF_HUT_BROKEN_2)) {
            RSF_ON(pG->room_no, RSF_HUT_CRACKED_2);
            crackHut2();
        }
        SceSleep(1);
    }
}

static void breakHut0()
{
    Vec pos = { 113011.0f, 2270.0f, 16997.0f };
    Vec ang = { 0.0f, PI, 0.0f };
    cEmTorch* torch;

    SndCall(8, 0x1B, &pos, 0x2B, 0, NULL);
    if (RSF_CK(pG->room_no, RSF_HUT_CRACKED_0)) {
        EstSet(NULL, -1, &pos, &ang, 1, 5, 0, 0, NULL, NULL);
    } else {
        EstSet(NULL, -1, &pos, &ang, 1, 3, 0, 0, NULL, NULL);
    }
    deleteHut0();
    FlrAtSetOnOff(0, 0);
    if (getRoomEtcTorch(0, &torch, 1)) {
        torch->setBreak();
    }
}

static void breakHut1()
{
    Vec pos = { 117111.0f, 2270.0f, 17477.0f };
    Vec ang = { 0.0f, PI, 0.0f };
    cEmTorch* torch;

    SndCall(8, 0x1B, &pos, 0x2B, 0, NULL);
    if (RSF_CK(pG->room_no, RSF_HUT_CRACKED_1)) {
        EstSet(NULL, -1, &pos, &ang, 1, 5, 0, 0, NULL, NULL);
    } else {
        EstSet(NULL, -1, &pos, &ang, 1, 3, 0, 0, NULL, NULL);
    }
    deleteHut1();
    FlrAtSetOnOff(1, 0);
    if (getRoomEtcTorch(1, &torch, 1)) {
        torch->setBreak();
    }
}

static void breakHut2()
{
    Vec pos = { 121560.0f, 2270.0f, 15877.0f };
    Vec ang = { 0.0f, RAD(130.0f), 0.0f };
    cEmTorch* torch;

    SndCall(8, 0x1B, &pos, 0x2B, 0, NULL);
    if (RSF_CK(pG->room_no, RSF_HUT_CRACKED_2)) {
        EstSet(NULL, -1, &pos, &ang, 1, 5, 0, 0, NULL, NULL);
    } else {
        EstSet(NULL, -1, &pos, &ang, 1, 3, 0, 0, NULL, NULL);
    }
    deleteHut2();
    FlrAtSetOnOff(2, 0);
    if (getRoomEtcTorch(2, &torch, 1)) {
        torch->setBreak();
    }
}

static void crackHut0()
{
    Vec pos = { 113011.0f, 2270.0f, 16997.0f };
    Vec ang = { 0.0f, PI, 0.0f };

    SndCall(8, 0x1B, &pos, 0x2B, 0, NULL);
    EstSet(NULL, -1, &pos, &ang, 1, 4, 0, 0, NULL, NULL);
    setCrack0();
}

static void crackHut1()
{
    Vec pos = { 117111.0f, 2270.0f, 17477.0f };
    Vec ang = { 0.0f, PI, 0.0f };

    SndCall(8, 0x1B, &pos, 0x2B, 0, NULL);
    EstSet(NULL, -1, &pos, &ang, 1, 4, 0, 0, NULL, NULL);
    setCrack1();
}

static void crackHut2()
{
    Vec pos = { 121560.0f, 2270.0f, 15877.0f };
    Vec ang = { 0.0f, RAD(130.0f), 0.0f };

    SndCall(8, 0x1B, &pos, 0x2B, 0, NULL);
    EstSet(NULL, -1, &pos, &ang, 1, 4, 0, 0, NULL, NULL);
    setCrack2();
}

static void deleteHut0()
{
    SatMgr.destroy(pWork->sat[0]);
    EatMgr.destroy(pWork->eat[0]);
    SmdSetTrans(1, 0);
    SmdSetTrans(4, 0);
    SmdSetTrans(5, 0);
    SmdSetTrans(0x27, 0);
    SmdSetTrans(0x26, 0);
    SceAtSetEnable(0x98, false);
    SceAtSetEnable(0x99, false);
    SceAtSetEnable(0xA3, true);
    SceAtSetEnable(0xA4, true);
}

static void hideHut1()
{
    SmdSetTrans(2, 0);
    SmdSetTrans(6, 0);
    SmdSetTrans(7, 0);
    SmdSetTrans(0x29, 0);
    SmdSetTrans(0x28, 0);
}

static void deleteHut1()
{
    SatMgr.destroy(pWork->sat[1]);
    EatMgr.destroy(pWork->eat[1]);
    hideHut1();
    SceAtSetEnable(0x97, false);
    SceAtSetEnable(0xA2, true);
}

static void deleteHut2()
{
    SatMgr.destroy(pWork->sat[2]);
    EatMgr.destroy(pWork->eat[2]);
    SmdSetTrans(3, 0);
    SmdSetTrans(8, 0);
    SmdSetTrans(9, 0);
    SmdSetTrans(0x2B, 0);
    SmdSetTrans(0x2A, 0);
    SceAtSetEnable(0x93, false);
    SceAtSetEnable(0x94, false);
    SceAtSetEnable(0x95, false);
    SceAtSetEnable(0x9F, true);
    SceAtSetEnable(0xA0, true);
    SceAtSetEnable(0xA1, true);
}

static void setCrack0()
{
    EatMgr.destroy(pWork->eat[0]);
    pWork->eat[0] = EatMgr.create(DataAdr(pG->room_data, 33), 0, &hut_pos[0], &hut_ang[0], 0);
    SmdSetTrans(4, 0);
    SmdSetTrans(5, 0);
    SmdSetTrans(0x27, 1);
    SmdSetTrans(0x26, 1);
}

static void setCrackWall1()
{
    EatMgr.destroy(pWork->eat[1]);
    pWork->eat[1] = EatMgr.create(DataAdr(pG->room_data, 33), 0, &hut_pos[1], &hut_ang[1], 0);
    SmdSetTrans(6, 0);
    SmdSetTrans(7, 0);
    SmdSetTrans(0x29, 1);
    SmdSetTrans(0x28, 1);
}

static void setCrack1()
{
    setCrackWall1();
}

static void setCrack2()
{
    EatMgr.destroy(pWork->eat[2]);
    pWork->eat[2] = EatMgr.create(DataAdr(pG->room_data, 33), 0, &hut_pos[2], &hut_ang[2], 0);
    SmdSetTrans(8, 0);
    SmdSetTrans(9, 0);
    SmdSetTrans(0x2B, 1);
    SmdSetTrans(0x2A, 1);
}

/* All huts as they are at first */
static void setHutSmd()
{
    SmdSetTrans(1, 1);
    SmdSetTrans(4, 1);
    SmdSetTrans(5, 1);
    SmdSetTrans(0x27, 0);
    SmdSetTrans(0x26, 0);
    SmdSetTrans(2, 1);
    SmdSetTrans(6, 1);
    SmdSetTrans(7, 1);
    SmdSetTrans(0x29, 0);
    SmdSetTrans(0x28, 0);
    SmdSetTrans(3, 1);
    SmdSetTrans(8, 1);
    SmdSetTrans(9, 1);
    SmdSetTrans(0x2B, 0);
    SmdSetTrans(0x2A, 0);
}

void Evt_R119S00_Func(Event* evt, u32 no)
{
}

void Evt_R119S10_Func(Event* evt, u32 no)
{
}

void Evt_R119S20_Func(Event* evt, u32 no)
{
    if (evt->func_no == EVT_FUNC_END) {
        openGate();
    }
}
