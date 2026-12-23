/* Room 205: the water that a lever lets off, enemies one after the other, and the blades */
#include "new.h"
#include "light.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "angle.h"
#include "at_check.h"
#include "atari.h"
#include "cam_ctrl.h"
#include "camera.h"
#include "em_atck.h"
#include "em_door.h"
#include "em_hit.h"
#include "em_wrap.h"
#include "est.h"
#include "game.h"
#include "global.h"
#include "main_mem.h"
#include "motion.h"
#include "obj.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2snd.h"
#include "read.h"
#include "room.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "vu0math.h"

/* What the game remembers of this room. */
enum R205_SAVE_FLAG {
    RSF_WATER_OFF = 0,
    RSF_EM_SET_0 = 1,
    RSF_EM_SET_1 = 2,
    RSF_EM_SET_2 = 3,
    RSF_EM_SET_3 = 4,
    RSF_EM_SET_4 = 6,
    RSF_EM_SET_5 = 7,
    RSF_LAST_EM_SET = 8,
    RSF_SE_DONE = 10,
    RSF_BOX_OPEN = 11,
    RSF_SAVED = 12
};

/* What holds until the player leaves. */
enum R205_ROOM_FLAG {
    RMF_BLADE_HIT = 1
};

/* A blade that swings through the corridor */
struct R205_BLADE {
    cObj* obj;                       /* 0x00 */
    float old_ang;                   /* 0x04 */
    float ang;                       /* 0x08 */
};

struct R205_EM {
    int dead;                        /* 0x00: not there, or he has seen nobody and is gone */
    cEmWrap em;                      /* 0x04 */
};

enum { BLADE_MAX = 4, R205_EM_MAX = 9 };

struct R205_WORK {
    u8 field_0x00[0x8];              /* 0x00 */
    R205_BLADE blade[BLADE_MAX];     /* 0x08 */
    cObj* blood[BLADE_MAX];          /* 0x38: moves with the blade */
    cEmHit* hit[BLADE_MAX];          /* 0x48 */
    R205_EM em[R205_EM_MAX];         /* 0x58 */
    cEmDoor* door[2];                /* 0xE8 */
};

static R205_WORK* pWork;

static void enemy1();
static void enemy2();
static void enemy3();
static void enemy4();
static void enemy5();
static void lastEnemy();
static u32 countEnemy(int at0, int at1);
static void bladeTask();
static void bladeHit(R205_BLADE* blade);
static void drainWater();
static void drainWaterEnd();
static void strTask();
static void changeBgm();
static void openBox(int no);
static void setOpenedBox(int no);
static void saveGame();

/* The enemies that are there again when the player comes back: the flag, his line in the list, his place */
static int again_flag[7] = {
    RSF_EM_SET_0, RSF_EM_SET_1, RSF_EM_SET_2, RSF_EM_SET_3, RSF_EM_SET_4, RSF_EM_SET_5, RSF_LAST_EM_SET
};
static int again_no[7] = { 0x68, 0x69, 0x6A, 0x6B, 0x6E, 0x6F, 0x58 };
static int again_em[7] = { 0, 1, 2, 3, 4, 5, 0 };

static Vec se_pos = { 11600.0f, 1000.0f, 730.0f };
static int look_parts = 2;

static const AtEffInfo eff_info = {
    1, 0xD6, 0x2C, 0xD6, 0x2F, 0xD6, 0x2E, 0xD6, 0x2D, 0xD6, 0x20, 0xD6, 0x20, 0xD6, 0, 0xD6, 0
};

inline u32 isAgain(GLOBAL_WORK* g, int no)
{
    return RSF_CK(g->room_no, no);
}

void R205Init()
{
    u32 i;

    STA_ON(STATUS_FLAG_35);
    pWork = (R205_WORK*)mem_calloc(sizeof(R205_WORK), NULL, 0, true, 13, 16);
    if (!RSF_CK(pG->room_no, RSF_SAVED)) {
        SceAtDataSet_exec(0x1C, SCE_LEVEL_ANY, 0, (void*)saveGame, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_WATER_OFF)) {
        SceAtDataSet_exec(8, SCE_LEVEL_ANY, 0, (void*)drainWater, NULL, 1);
        SetSstDispFlag(0xC, 1);
        SetSstDispFlag(0xD, 0);
        SceAtSetEnable(0x11, false);
        EatMgr.registEffInfo(EAT_EFFECT_TYPE_WATER, &eff_info);
    } else {
        SceAtSetEnable(8, false);
        SceAtSetEnable(7, false);
        SetSstDispFlag(0xC, 0);
        SetSstDispFlag(0xD, 1);
        SceAtSetEnable(0x15, false);
    }
    pWork->blade[0].obj = SmdGetObjPtr(5);
    pWork->blade[1].obj = SmdGetObjPtr(6);
    pWork->blade[2].obj = SmdGetObjPtr(7);
    pWork->blade[3].obj = SmdGetObjPtr(8);
    pWork->blood[0] = SmdGetObjPtr(0x6B);
    pWork->blood[1] = NULL;
    pWork->blood[2] = SmdGetObjPtr(0x6C);
    pWork->blood[3] = SmdGetObjPtr(0x6D);
    SceExec(SCE_TASK_ANY, (void*)bladeTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceAtDataSet_exec(6, SCE_LEVEL_ANY, 0, (void*)bladeHit, &pWork->blade[0], 1);
    SceAtDataSet_exec(10, SCE_LEVEL_ANY, 0, (void*)bladeHit, &pWork->blade[1], 1);
    SceAtDataSet_exec(11, SCE_LEVEL_ANY, 0, (void*)bladeHit, &pWork->blade[2], 1);
    SceAtDataSet_exec(18, SCE_LEVEL_ANY, 0, (void*)bladeHit, &pWork->blade[3], 1);
    EmReadSearch(0x2D, NULL, 0);
    if (!pWork->em[6].em.setEm(0x6C, -1, false, true, true)) {
        pWork->em[6].dead = true;
    }
    if (!isEasy()) {
        if (!pWork->em[7].em.setEm(0x6D, -1, false, true, true)) {
            pWork->em[7].dead = true;
        }
        if (!pWork->em[8].em.setEm(0x57, -1, false, true, true)) {
            pWork->em[8].dead = true;
        }
    }
    for (i = 0; i < 6; i++) {
        if (isAgain(pG, again_flag[i])) {
            if (!pWork->em[again_em[i]].em.setEm(again_no[i], -1, false, true, true)) {
                pWork->em[again_em[i]].dead = true;
            }
        }
    }
    SceAtSetEnable(0x21, false);
    SceAtSetEnable(0x22, false);
    if (getRoomEtcDoor(0x13, &pWork->door[0], 1) && !RSF_CK(pG->room_no, RSF_EM_SET_5)) {
        pWork->door[0]->setCloseLock();
    }
    if (getRoomEtcDoor(0x14, &pWork->door[1], 1) && !RSF_CK(pG->room_no, RSF_EM_SET_1)) {
        pWork->door[1]->setCloseLock();
    }
    SceExec(SCE_TASK_ANY, (void*)strTask, NULL, 0, SCE_PRIORITY_2, NULL);

    Vec pos = { 0.0f, -425.0f, 0.0f };
    for (i = 0; i < BLADE_MAX; i++) {
        pWork->hit[i] = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &pos, NULL, 1);
        pWork->hit[i]->setParent((cEm*)pWork->blade[i].obj, 0, 0);
        YarareInitCube(pWork->hit[i], 0.0f, -400.0f, 0.0f, 1700.0f, 1300.0f, 100.0f, 0, 1);
    }
    SceAtSetDoorFunc(0, (void*)changeBgm, NULL);
    SceSetItemEvent(5, 0x8E, RSF_BOX_OPEN, 0xB, (void*)openBox, (void*)setOpenedBox, (void*)0x8B, false);
}

void R205Main()
{
    pPL->ot_kind = 5;
    for (u32 i = 0; i < R205_EM_MAX; i++) {
        R205_EM* em = &pWork->em[i];

        if (!em->dead && em->em.isAlive() == true && !em->em.isActive()) {
            em->dead = true;
        }
    }
    if (SceAtHitCheck(12) == 1) {
        Flg_on(pG->loop_flag, 2);
    } else if (SceAtHitCheck(13) == 1) {
        Flg_on(pG->loop_flag, 1);
    } else if (SceAtHitCheck(14) == 1) {
        Flg_on(pG->loop_flag, 1);
    } else if (SceAtHitCheck(15) == 1) {
        Flg_on(pG->loop_flag, 0);
    } else if (SceAtHitCheck(16) == 1) {
        Flg_on(pG->loop_flag, 0);
    }
    enemy1();
    enemy3();
    enemy4();
    if (!isEasy()) {
        enemy2();
        enemy5();
    }
    if (SceAtHitCheck(23) && !pWork->em[6].dead) {
        pWork->em[6].em.setFlag(1);
    }
    if (!RSF_CK(pG->room_no, RSF_SE_DONE) && SceAtHitCheck(22) == 1) {
        RSF_ON(pG->room_no, RSF_SE_DONE);
        RoomSeCall(4, &se_pos, 0, 0, NULL);
    }
}

/* He comes through the door when the first one is dead. */
static void enemy1()
{
    if (!RSF_CK(pG->room_no, RSF_EM_SET_1)) {
        SceAtSetEnable(0x22, true);
        if (pWork->em[6].dead == true) {
            Vec pos;

            RSF_ON(pG->room_no, RSF_EM_SET_1);
            pWork->em[1].em.setEm(0x69, -1, true, true, true);
            pWork->em[1].em.setFlag(1);
            pWork->em[1].em.getPos(pos);
            pWork->door[1]->setOpen(&pos, 0, 0, 0);
            SceAtSetEnable(0x22, false);
        }
    }
}

static void enemy2()
{
    if (!RSF_CK(pG->room_no, RSF_EM_SET_2) && Flg_ck(pG->loop_flag, 0) && pWork->em[0].dead == true && pWork->em[7].dead == true) {
        RSF_ON(pG->room_no, RSF_EM_SET_2);
        pWork->em[2].em.setEm(0x6A, -1, true, true, true);
    }
}

static void enemy3()
{
    if (!RSF_CK(pG->room_no, RSF_EM_SET_3) && Flg_ck(pG->loop_flag, 1) && RSF_CK(pG->room_no, RSF_EM_SET_1) && RSF_CK(pG->room_no, RSF_EM_SET_5)
        && countEnemy(13, 14) < 2) {
        RSF_ON(pG->room_no, RSF_EM_SET_3);
        pWork->em[3].em.setEm(0x6B, -1, true, true, true);
    }
}

static void enemy4()
{
    if (!RSF_CK(pG->room_no, RSF_EM_SET_4) && Flg_ck(pG->loop_flag, 2) && RSF_CK(pG->room_no, RSF_WATER_OFF) && countEnemy(12, -1) < 2) {
        RSF_ON(pG->room_no, RSF_EM_SET_4);
        pWork->em[4].em.setEm(0x6E, -1, true, true, true);
    }
}

static void enemy5()
{
    if (!RSF_CK(pG->room_no, RSF_EM_SET_5)) {
        SceAtSetEnable(0x21, true);
        if (RMF_CK(0) && RSF_CK(pG->room_no, RSF_WATER_OFF) && pWork->em[6].dead == true) {
            Vec pos;

            RSF_ON(pG->room_no, RSF_EM_SET_5);
            pWork->em[5].em.setEm(0x6F, -1, true, true, true);
            pWork->em[5].em.setFlag(1);
            pWork->em[5].em.getPos(pos);
            pWork->door[0]->setOpen(&pos, 0, 0, 0);
            SceAtSetEnable(0x21, false);
        }
    }
}

static void lastEnemy()
{
    RSF_ON(pG->room_no, RSF_LAST_EM_SET);
    pWork->em[5].em.setEm(0x58, -1, true, true, true);
    pWork->em[5].em.setFlag(1);
    SceExit();
}

/* How many enemies stand in one of the two areas (-1 = only one area) */
static u32 countEnemy(int at0, int at1)
{
    u32 num = 0;

    for (u32 i = 0; i < R205_EM_MAX; i++) {
        R205_EM* em = &pWork->em[i];

        if (!em->dead && em->em.isAlive() == true) {
            if (SceAtCheckHitModel(at0, em->em.getPtr()) == true) {
                num++;
            } else if (at1 != -1) {
                if (SceAtCheckHitModel(at1, em->em.getPtr()) == true) {
                    num++;
                }
            }
        }
    }
    return num;
}

/* The blades hurt only while they pass the bottom. */
static void bladeTask()
{
    int at_no[BLADE_MAX] = { 6, 10, 11, 18 };
    float base = pWork->blood[0]->pos.x;
    int is_se[BLADE_MAX] = { 0, 0, 0, 0 };

    SceSleep(5);
    for (;;) {
        for (u32 i = 0; i < BLADE_MAX; i++) {
            if (pWork->hit[i]->ckStatus() == 1) {
                switch (pWork->hit[i]->dmg_info.kind) {
                case WEP_SHOTGUN:
                case WEP_STRIKER:
                case WEP_RIOT_GUN:
                    EmDmBloodSet2(pWork->hit[i], 1, 0x13, 0, 0, 0);
                    break;
                case WEP_FN57:
                case WEP_RUGER:
                case WEP_MAUSER:
                case WEP_XD9:
                case WEP_CIVILIAN:
                case WEP_GOVERNMENT:
                case WEP_VP70:
                case WEP_ADA_RUGER:
                case WEP_WESKER_RUGER:
                    EmDmBloodSet2(pWork->hit[i], 1, 0x12, 0, 0, 0);
                    break;
                }
            }

            R205_BLADE* blade = &pWork->blade[i];
            blade->old_ang = blade->ang;
            blade->ang = blade->obj->ang.z;
            float ang = blade->ang;
            if (ABSF(ang) <= 0.8f) {
                if (!is_se[i]) {
                    is_se[i] = 1;
                    RoomSeCall(i + 12, &pWork->hit[i]->parts->world, 0, 0, NULL);
                }
            } else {
                is_se[i] = 0;
            }
            if (ABSF(ang) <= 0.4f) {
                SceAtSetEnable(at_no[i], true);
                if (pWork->blood[i]) {
                    pWork->blood[i]->be_flag |= BE_TRANS;
                    pWork->blood[i]->pos.x = base + ang / 0.1f * 700.0f;
                    pWork->blood[i]->matUpdate();
                }
            } else {
                SceAtSetEnable(at_no[i], false);
                if (pWork->blood[i]) {
                    pWork->blood[i]->be_flag &= ~BE_TRANS;
                }
            }
        }
        SceSleep(1);
    }
}

/* The player is cut in two. */
static void bladeHit(R205_BLADE* blade)
{
    CAMERA cam;
    int flag = 1;

    if (RMF_CK(RMF_BLADE_HIT)) {
        SceExit();
    }
    RMF_ON(RMF_BLADE_HIT);
    SYS_ON(SYSTEM_FLAG_19);
    pPL->beginEvent(0);
    pPL->dmg_info.time = 0x80;

    float speed = blade->ang - blade->old_ang;
    if (pPL->ang.y >= -PI / 2.0f && pPL->ang.y <= PI / 2.0f) {
        pPL->ang.y = 0.0f;
        if (speed > 0.0f) {
            flag |= 0x40;
        }
    } else {
        pPL->ang.y = PI;
        if (speed < 0.0f) {
            flag |= 0x40;
        }
    }
    pPL->cModel::motionSet(DataAdr(pG->room_data, 32), 3, 0, flag, 0);
    Vec* pos = &pPL->getPartsPtr(2)->world;
    RoomSeCall(0, pos, 0, 0, NULL);
    PlSeCall(9, pos, 0, 0, NULL);
    cam = pG->camera;
    cParts* parts = pPL->getPartsPtr(look_parts);
    int time = 0;
    for (;;) {
        if ((MotionGetState(pPL) & 4) || RMF_CK(2)) {
            break;
        }
        if (time == 2) {
            EstSet(pPL, 0xFFFFFFFF, &pPL->getPartsPtr(2)->world, NULL, 1, 0x10, 0, 0, pPL, NULL);
        }
        time++;
        cam.target = parts->world;
        CameraSetOrientationUp(&cam);
        CamCtrl.SetExtraCamera(&cam);
        SceSleep(1);
    }
    RoomSeCall(1, &pPL->getPartsPtr(2)->world, 0, 0, NULL);
    pPL->cModel::motionSet(DataAdr(pG->room_data, 33), 3, 0, flag, 0);
    EstSet(pPL, 0xFFFFFFFF, NULL, NULL, 1, 0x11, 0, 0, pPL, NULL);
    DiedemoExec(0x19, 0);
    CamCtrl.Disable();
    CamCtrl.camera = cam;
    CamCtrl.point = cam.point;
    CamCtrl.interpolation.cnt = 0;
    CamSmth.rate = 0.0f;
    CamCtrl.be_flag |= CAM_BE_STOP;
    SceExit();
}

/* A lever lets the water run off. */
static void drainWater()
{
    SceEventStart(false);
    CamCtrl.CutCall(2);
    SceSleep(1);
    SceMesSet(0, 0x20, 1, 100, mesBottom());
    if (SceMesGetSelection() == 1) {
        SndRoomStrVolSet(1, 350);
        RSF_ON(pG->room_no, RSF_WATER_OFF);
        SceAtSetEnable(8, false);
        SceAtSetEnable(7, false);
        CamCtrl.CutCall(7);
        SndStrReq(1, 0, 0x80000003, 0, 0, 0.0f);
        EffectEspDelete(0, 0xE, NULL, NULL);
        EffectEspgenDelete(0, 0xE, NULL);
        EffectEfmDelete(0, 0xE, NULL);
        SetSstDispFlag(0xC, 0);
        SetSstDispFlag(0xD, 1);
        EstSet(NULL, 0xFFFFFFFF, NULL, NULL, 1, 4, 1, 3, NULL, NULL);
        SceSetEventCancel(true, (void*)drainWaterEnd, NULL, -1, true);
        while (!CamCtrl.IsMotionEnd()) {
            SceSleep(1);
        }
        SceSetEventCancel(false, NULL, NULL, -1, true);
        drainWaterEnd();
    } else {
        CamCtrl.Comeback(0);
        SceEventEnd(0);
    }
    SceExit();
}

static void drainWaterEnd()
{
    EffectEspDelete(1, 3, NULL, NULL);
    EffectEspgenDelete(1, 3, NULL);
    EffectEfmDelete(1, 3, NULL);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    RSF_ON(pG->room_no, RSF_EM_SET_0);
    pWork->em[0].em.setEm(0x68, -1, true, true, true);
    SceAtSetEnable(0x11, true);
    SndRoomStrVolReset(350);
    SceAtSetEnable(0x15, false);
    SceAtDataSet_exec(0x1B, SCE_LEVEL_ANY, 0, (void*)lastEnemy, NULL, 1);
    SceExit();
}

/* The music plays as long as an enemy sees the player. */
static void strTask()
{
    cEmWrap em;
    int is_play = 0;

    for (;;) {
        int is_find = SceCkFindPL(NULL);

        if (Flg_ck(pG->loop_flag, 6)) {
            is_find = 0;
        }
        if (is_find == 1) {
            if (is_play == 0) {
                SndRoomStrStart(1, 0, true);
                is_play = 1;
            }
        } else if (is_play == 1) {
            SndRoomStrStop(3);
            is_play = 0;
        }
        SceSleep(1);
    }
}

static void changeBgm()
{
    SndBgmTblSet(0x204, 1);
}

static void openBox(int no)
{
    OpenBoxMain(OPEN_BOX_LID_X_MINUS, false, 0x5B, no, -1, -1);
}

static void setOpenedBox(int no)
{
    OpenBoxMain(OPEN_BOX_LID_X_MINUS, true, 0x5B, no, -1, -1);
    SceExit();
}

static void saveGame()
{
    RSF_ON(pG->room_no, RSF_SAVED);
    GameSave.save(pSaveData, -1);
    SceExit();
}
