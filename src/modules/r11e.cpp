/* Room 11e: the giants (em2b), the two rocks that a shot lets fall, the walls and doors that break */
#include "new.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "at_check.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "eff_sys.h"
#include "em.h"
#include "em_door.h"
#include "em_hit.h"
#include "em_rock.h"
#include "em_set.h"
#include "em_wrap.h"
#include "est.h"
#include "flr_at.h"
#include "giant_room.h"
#include "game.h"
#include "global.h"
#include "item.h"
#include "light.h"
#include "main_mem.h"
#include "math.h"
#include "mes.h"
#include "model.h"
#include "pl_npc.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2snd.h"
#include "read.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"
#include "st1.h"
#include "sub.h"

/* What the game remembers of this room. */
enum R11E_SAVE_FLAG {
    RSF_WALL_BROKEN_0 = 0,
    RSF_WALL_BROKEN_1 = 1,
    RSF_DOOR_BROKEN_0 = 2,
    RSF_DOOR_BROKEN_1 = 3,
    RSF_ROCK_FALLEN_0 = 4,
    RSF_ROCK_FALLEN_1 = 5,
    RSF_SCENE_DONE = 6
};

struct R11E_WORK {
    cEmRock* rock[2];                /* 0x00 */
    cSat* sat[4];                    /* 0x08 */
    cSat* eat[4];                    /* 0x18 */
    cEmWrap em;                      /* 0x28 */
    u32 str_id;                      /* 0x34: the speech of the scene */
};

static R11E_WORK* pWork;

/* The walls that break: two in the middle, a door on each side */
static Vec wall_pos[4] = {
    { 13389.0f, -56.0f, 38152.0f }, { 20505.0f, -56.0f, 36293.0f }, { 1579.0f, 0.0f, 35259.0f }, { 44737.0f, 0.0f, 37383.0f }
};
static Vec wall_ang[4] = {
    { 0.0f, -3.2183871f, 0.0f }, { 0.0f, -2.9024825f, 0.0f }, { 0.0f, 0.77736968f, 0.0f }, { 0.0f, 1.5707964f, 0.0f }
};
/* Where Ashley looks */
static Vec look_pos = { -5734.0f, 11312.0f, 23207.0f };
static Vec break_pos[2] = { { -40.0f, 1500.0f, 33133.0f }, { 42462.0f, 1500.0f, 37512.0f } };
static Vec eff_pos0 = { -5776.0f, 10062.0f, 21841.0f };
static Vec eff_ang0 = { 0.0f, 0.0f, 0.0f };
static Vec eff_pos1 = { 32079.0f, 10069.0f, 32556.0f };
static Vec eff_ang1 = { 0.0f, -1.5707964f, 0.0f };

void funcAshley(cSubChar* sub);
static void breakTask();
static void breakWall0();
static void breakWall1();
static void deleteWall0();
static void deleteWall1();
static void breakDoor0();
static void breakDoor1();
static void deleteDoor0();
static void deleteDoor1();
static void rockTask();
static void sceneEnd();
static void sceneTask();
static void bgmTask();
static void keyTask();
static void lockTask();

void R11eInit()
{
    cEmDoor* door;

    pWork = (R11E_WORK*)mem_calloc(sizeof(R11E_WORK), NULL, 0, true, 13, 16);
    EmReadSearch(0x2B, NULL, 0);
    if (!Flg_ck(pG->door_flag, 12)) {
        SceAtDataSet_exec(1, SCE_LEVEL_ANY, 0, (void*)lockTask, NULL, 1);
        SceExec(SCE_TASK_ANY, (void*)keyTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    SceExec(SCE_TASK_ANY, (void*)breakTask, NULL, 0, SCE_PRIORITY_2, NULL);
    pWork->sat[0] = SatMgr.create(DataAdr(pG->room_data, 40), 0, &wall_pos[0], &wall_ang[0], 0);
    pWork->sat[1] = SatMgr.create(DataAdr(pG->room_data, 40), 0, &wall_pos[1], &wall_ang[1], 0);
    pWork->sat[2] = SatMgr.create(DataAdr(pG->room_data, 42), 0, &wall_pos[2], &wall_ang[2], 0);
    pWork->sat[3] = SatMgr.create(DataAdr(pG->room_data, 42), 0, &wall_pos[3], &wall_ang[3], 0);
    pWork->eat[0] = EatMgr.create(DataAdr(pG->room_data, 41), 0, &wall_pos[0], &wall_ang[0], 0);
    pWork->eat[1] = EatMgr.create(DataAdr(pG->room_data, 41), 0, &wall_pos[1], &wall_ang[1], 0);
    pWork->eat[2] = EatMgr.create(DataAdr(pG->room_data, 42), 0, &wall_pos[2], &wall_ang[2], 0);
    pWork->eat[3] = EatMgr.create(DataAdr(pG->room_data, 42), 0, &wall_pos[3], &wall_ang[3], 0);
    getRoomEtcDoor(14, &door, 1);
    getRoomEtcDoor(15, &door, 1);
    if (RSF_CK(pG->room_no, RSF_WALL_BROKEN_0)) {
        deleteWall0();
    } else {
        SceAtSetEnable(0xA0, false);
        SceAtSetEnable(0xA1, false);
        SceAtSetEnable(0xA2, false);
        SceAtSetEnable(0xA3, false);
        SceAtSetEnable(0xA4, false);
    }
    if (RSF_CK(pG->room_no, RSF_WALL_BROKEN_1)) {
        deleteWall1();
    } else {
        SceAtSetEnable(0xA5, false);
        SceAtSetEnable(0xA6, false);
        SceAtSetEnable(0xA7, false);
        SceAtSetEnable(0xA8, false);
        SceAtSetEnable(0xA9, false);
        SceAtSetEnable(0xAA, false);
        SceAtSetEnable(0xAB, false);
    }
    if (RSF_CK(pG->room_no, RSF_DOOR_BROKEN_0)) {
        deleteDoor0();
    }
    if (RSF_CK(pG->room_no, RSF_DOOR_BROKEN_1)) {
        deleteDoor1();
    }
    SceExec(SCE_TASK_ANY, (void*)rockTask, NULL, 0, SCE_PRIORITY_2, NULL);
    if (!RSF_CK(pG->room_no, RSF_SCENE_DONE)) {
        pWork->str_id = SndStrReq(1, 0x4C, 0x80000001, 0, 0, 0.0f);
        SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)sceneTask, NULL, 1);
    }
    SceExec(SCE_TASK_ANY, (void*)bgmTask, NULL, 2, SCE_PRIORITY_2, NULL);
}

/* Ashley sees the rock above her. */
void funcAshley(cSubChar* sub)
{
    switch (sub->r_no[2]) {
    case 0:
        SubCharSetHand(3);
        sub->motionSet(DataAdr(pG->room_data, 43), 10, 0, 1, 0);
        sub->r_no[2] = 1;
    case 1:
        if (sub->motionMove()) {
            sub->r_no[2] = 2;
        }
        break;
    case 2:
        sub->motionSet(DataAdr(pG->room_data, 44), 10, 0, 1, 0);
        sub->r_no[2] = 3;
    case 3:
        if (sub->motionMove()) {
            sub->r_no[2] = 4;
        }
        break;
    case 4:
        sub->motionSet(DataAdr(pG->room_data, 45), 10, 0, 1, 0);
        sub->r_no[2] = 5;
    default:
        if (sub->motionMove()) {
            sub->r_no[0] = SUB_R0_CORE;
            sub->r_no[1] = SUB_R1_FOOTWORK;
            sub->r_no[2] = 0;
            sub->r_no[3] = 0;
            SubCharSetHand(0);
        }
        break;
    }
    sub->ang.y += Muku(&sub->pos, &look_pos, sub->ang.y, PI / 5.0f);
}

void R11eMain()
{
    if (RSF_CK(pG->room_no, RSF_SCENE_DONE) && !SceCountEmAlive(0x2B, -1)) {
        CamCtrl.AreaOnOff(1, 0, 0);
    }
}

/* Waits until something breaks one of the walls. */
static void breakTask()
{
    for (;;) {
        if (RMF_CK(RMF_BREAK_WALL_0) && !RSF_CK(pG->room_no, RSF_WALL_BROKEN_0)) {
            RSF_ON(pG->room_no, RSF_WALL_BROKEN_0);
            breakWall0();
        }
        if (RMF_CK(RMF_BREAK_WALL_1) && !RSF_CK(pG->room_no, RSF_WALL_BROKEN_1)) {
            RSF_ON(pG->room_no, RSF_WALL_BROKEN_1);
            breakWall1();
        }
        if (RMF_CK(RMF_BREAK_DOOR_0) && !RSF_CK(pG->room_no, RSF_DOOR_BROKEN_0)) {
            RSF_ON(pG->room_no, RSF_DOOR_BROKEN_0);
            breakDoor0();
        }
        if (RMF_CK(RMF_BREAK_DOOR_1) && !RSF_CK(pG->room_no, RSF_DOOR_BROKEN_1)) {
            RSF_ON(pG->room_no, RSF_DOOR_BROKEN_1);
            breakDoor1();
        }
        SceSleep(1);
    }
}

static void breakWall0()
{
    Vec pos = { 13370.0f, -70.0f, 38135.0f };
    Vec ang = { 0.0f, 3.054326f, 0.0f };

    SndCall(8, 0x1B, &pos, 0x2B, 0, NULL);
    EstSet(NULL, -1, &pos, &ang, 1, 5, 0, 0, NULL, NULL);
    deleteWall0();
}

static void breakWall1()
{
    Vec pos = { 20500.0f, -60.0f, 36273.0f };
    Vec ang = { 0.0f, 3.3684855f, 0.0f };

    SndCall(8, 0x1B, &pos, 0x2B, 0, NULL);
    EstSet(NULL, -1, &pos, &ang, 1, 5, 0, 0, NULL, NULL);
    deleteWall1();
}

static void deleteWall0()
{
    SatMgr.destroy(pWork->sat[0]);
    EatMgr.destroy(pWork->eat[0]);
    SmdSetTrans(4, 0);
    SmdSetTrans(5, 0);
    FlrAtSetOnOff(0, 0);
    FlrAtSetOnOff(2, 0);
    SceAtSetEnable(0x80, false);
    SceAtSetEnable(0x81, false);
    SceAtSetEnable(0x82, false);
    SceAtSetEnable(0x83, false);
    SceAtSetEnable(0x84, false);
    SceAtSetEnable(0xA0, true);
    SceAtSetEnable(0xA1, true);
    SceAtSetEnable(0xA2, true);
    SceAtSetEnable(0xA3, true);
    SceAtSetEnable(0xA4, true);
}

static void deleteWall1()
{
    SatMgr.destroy(pWork->sat[1]);
    EatMgr.destroy(pWork->eat[1]);
    SmdSetTrans(6, 0);
    SmdSetTrans(7, 0);
    FlrAtSetOnOff(1, 0);
    FlrAtSetOnOff(3, 0);
    SceAtSetEnable(0x85, false);
    SceAtSetEnable(0x86, false);
    SceAtSetEnable(0x87, false);
    SceAtSetEnable(0x88, false);
    SceAtSetEnable(0x89, false);
    SceAtSetEnable(0x8A, false);
    SceAtSetEnable(0x8B, false);
    SceAtSetEnable(0xA5, true);
    SceAtSetEnable(0xA6, true);
    SceAtSetEnable(0xA7, true);
    SceAtSetEnable(0xA8, true);
    SceAtSetEnable(0xA9, true);
    SceAtSetEnable(0xAA, true);
    SceAtSetEnable(0xAB, true);
}

static void breakDoor0()
{
    Vec pos = { 1329.0f, 0.0f, 35360.0f };
    Vec ang = { 0.0f, RAD(-135.0f), 0.0f };
    cEmDoor* door;

    SndCall(8, 0x1B, &pos, 0x2B, 0, NULL);
    EstSet(NULL, -1, &pos, &ang, 1, 3, 0, 0, NULL, NULL);
    if (getRoomEtcDoor(14, &door, 1)) {
        door->setBreak(&break_pos[0]);
    }
    deleteDoor0();
}

static void breakDoor1()
{
    Vec pos = { 44629.0f, 0.0f, 37658.0f };
    Vec ang = { 0.0f, RAD(-90.0f), 0.0f };
    cEmDoor* door;

    SndCall(8, 0x1B, &pos, 0x2B, 0, NULL);
    EstSet(NULL, -1, &pos, &ang, 1, 3, 0, 0, NULL, NULL);
    if (getRoomEtcDoor(15, &door, 1)) {
        door->setBreak(&break_pos[1]);
    }
    deleteDoor1();
}

static void deleteDoor0()
{
    SatMgr.destroy(pWork->sat[2]);
    EatMgr.destroy(pWork->eat[2]);
    SmdSetTrans(14, 0);
    SmdSetTrans(15, 0);
    SmdSetTrans(16, 0);
}

static void deleteDoor1()
{
    SatMgr.destroy(pWork->sat[3]);
    EatMgr.destroy(pWork->eat[3]);
    SmdSetTrans(18, 0);
    SmdSetTrans(17, 0);
    SmdSetTrans(19, 0);
}

/* Makes what holds a rock an enemy that can be shot. */
inline void setStay(cEmHit** em, cObj* stay)
{
    *em = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &stay->pos, &stay->ang, 0);
    stay->be_flag |= BE_MOVE;
    YarareInitCube(*em, 0.0f, 0.0f, 0.0f, 2000.0f, 800.0f, 2000.0f, 0, 1);
}

/* The two rocks that fall when what holds them is shot */
static void rockTask()
{
    cObj* stay0 = SmdGetObjPtr(0x23);
    cObj* stay1 = SmdGetObjPtr(0x24);
    Vec pos;
    Vec ang;
    u32 tpl;
    cEmHit* em0 = NULL;
    cEmHit* em1 = NULL;

    EspDataLoad(DataAdr(pG->room_data, 34), 0xCC, ESP_DATALOAD_FLG_0);
    if (!EspGetEfmTplAddr(0x20, &tpl)) {
        SceExit();
    }
    if (!RSF_CK(pG->room_no, RSF_ROCK_FALLEN_0)) {
        setStay(&em0, stay0);
        pos.x = -8182.04f;
        pos.y = 0.0f;
        pos.z = 21888.12f;
        ang.x = 0.0f;
        ang.y = PI / 2.0f;
        ang.z = 0.0f;
        pWork->rock[0] = SetRock(DataAdr(pG->room_data, 35), tpl, &pos, &ang, 3);
        if (pWork->rock[0]) {
            pWork->rock[0]->setDropMot(DataAdr(pG->room_data, 36), DataAdr(pG->room_data, 37), DataAdr(pG->room_data, 38),
                                       DataAdr(pG->room_data, 39));
            pWork->rock[0]->setNoSuspend(1);
        }
    } else {
        stay0->be_flag &= ~BE_TRANS;
    }
    if (!RSF_CK(pG->room_no, RSF_ROCK_FALLEN_1)) {
        setStay(&em1, stay1);
        pos.x = 31737.52f;
        pos.y = 0.0f;
        pos.z = 28681.43f;
        ang.x = 0.0f;
        ang.y = 0.0f;
        ang.z = 0.0f;
        pWork->rock[1] = SetRock(DataAdr(pG->room_data, 35), tpl, &pos, &ang, 3);
        if (pWork->rock[1]) {
            pWork->rock[1]->setDropMot(DataAdr(pG->room_data, 36), DataAdr(pG->room_data, 37), DataAdr(pG->room_data, 38),
                                       DataAdr(pG->room_data, 39));
            pWork->rock[1]->setNoSuspend(1);
        }
    } else {
        stay1->be_flag &= ~BE_TRANS;
    }
    for (;;) {
        if (!RSF_CK(pG->room_no, RSF_ROCK_FALLEN_0) && em0->ckStatus() == 1) {
            RSF_ON(pG->room_no, RSF_ROCK_FALLEN_0);
            EstSet(NULL, -1, &eff_pos0, &eff_ang0, 1, 0, 0, 0, NULL, NULL);
            stay0->be_flag &= ~BE_TRANS;
            pWork->rock[0]->em_flag |= 1;
        }
        if (!RSF_CK(pG->room_no, RSF_ROCK_FALLEN_1) && em1->ckStatus() == 1) {
            RSF_ON(pG->room_no, RSF_ROCK_FALLEN_1);
            EstSet(NULL, -1, &eff_pos1, &eff_ang1, 1, 0, 0, 0, NULL, NULL);
            stay1->be_flag &= ~BE_TRANS;
            pWork->rock[1]->em_flag |= 1;
        }
        SceSleep(1);
    }
}

static void sceneEnd()
{
    EffectEspDelete(1, 0, pWork->em.getPtr(), NULL);
    EffectEspgenDelete(1, 0, pWork->em.getPtr());
    EffectEfmDelete(1, 0, pWork->em.getPtr());
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    pWork->em.setNoSuspend(false);
    pPL->setPos(219.0f, 0.0f, 25932.0f);
    pPL->setAng(0.0f, 3.1f, 0.0f);
    GamePointBossReset();
    pWork->em.destroy();
    cEmWrap em;
    em.setEm(0xF0, -1, true, true, true);
    em.setPos(529.26f, -25.64f, 5624.71f);
    em.setAng(0.0f, -0.3f, 0.0f);
    if (!RSF_CK(pG->room_no, RSF_ROCK_FALLEN_0) && pSUB && (SubCharGetStatus() & 0x20000000)) {
        pSUB->setPos(219.0f, 0.0f, 23932.0f);
        pSUB->setAng(0.0f, 3.1f, 0.0f);
        SetSubAux(funcAshley, NULL);
        SndCall(6, 2, &pSUB->pos, 0, 0, NULL);
    }
    SceExit();
}

static void sceneTask()
{
    RSF_ON(pG->room_no, RSF_SCENE_DONE);
    pWork->em.setEm(0xF1, -1, true, true, true);
    EM_LIST* list = &pG->em_list[0xF0];
    list->pos_x = -165;
    list->pos_y = 8;
    list->pos_z = 3078;
    list->ang_y = 0x3FA4;
    list->flag |= 1;
    list->set_no = 1;
    SceEventStart(false);
    SndStrReq(pWork->str_id, 2, 0, 0);
    pWork->em.setNoSuspend(true);
    SceSetEventCancel(true, (void*)sceneEnd, NULL, -1, true);
    CamCtrl.CutCall(2);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    if (!RSF_CK(pG->room_no, RSF_ROCK_FALLEN_0)) {
        CamCtrl.CutCall(3);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    sceneEnd();
}

/* Other music as long as the giant is there. */
static void bgmTask()
{
    bool play = false;

    for (;;) {
        bool near = false;

        for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
            cEm* em = EmMgr.fastAt(i);

            if (em->id == 0x2B) {
                if (!em->checkStatus(EM_STATUS_5)) {
                    continue;
                }
                if (em->hp <= 0) {
                    continue;
                }
                if (em->isAlive() == true) {
                    near = true;
                }
            }
        }
        if (near == true) {
            if (!play) {
                SndRoomStrStart(1, 0, true);
                play = true;
            }
        } else {
            if (play == true) {
                SndRoomStrStop(3);
                play = false;
            }
        }
        SceSleep(1);
    }
}

/* Waits until the player uses the key. */
static void keyTask()
{
    while (ItemMgr.check(ITEM_OLD_KEY) != 1) {
        SceSleep(1);
    }
    ItemMgr.dump(ITEM_OLD_KEY);
    SndCall(6, 5, NULL, 0, 0, NULL);
    SceMesSet(1, 0, 1, 100, mesBottom());
    Flg_on(pG->door_flag, 12);
    SceAtDataReset(1);
    SceExit();
}

static void lockTask()
{
    if (ItemMgr.num(ITEM_OLD_KEY) == 0) {
        SceUpCut(0, -1, 4, UP_CUT_ATTR_NONE);
    } else {
        SndCall(6, 4, NULL, 0, 0, NULL);
        SubScreenOpen(SS_OPEN_ITEM, SS_ATTR_EVENT);
    }
    SceExit();
}
