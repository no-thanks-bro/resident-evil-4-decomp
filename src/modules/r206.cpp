/* Room 206: Ashley chained to the wall: the shots that free her, and her way out while the player protects her */
#include "fade_white.h"
#include "noname.h"
#include "flag_rsf.h"
#include "light.h"
#include "EtcModel.h"
#include "TexRender.h"
#include "at_check.h"
#include "cam_ctrl.h"
#include "dmg.h"
#include "eff_sys.h"
#include "em.h"
#include "em_barred.h"
#include "em_hit.h"
#include "em_set.h"
#include "em_wrap.h"
#include "est.h"
#include "event.h"
#include "global.h"
#include "item.h"
#include "main_mem.h"
#include "mes.h"
#include "model.h"
#include "motion.h"
#include "obj00.h"
#include "pl_npc.h"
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
#include "vu0vec.h"

/* What the game remembers of this room. */
enum R206_SAVE_FLAG {
    RSF_ASHLEY_AWAY = 0,             /* she has gone through the door */
    RSF_SHACKLE_BROKEN_0 = 1,
    RSF_SHACKLE_BROKEN_1 = 2,
    RSF_SHACKLE_BROKEN_2 = 3,
    RSF_EVENT_S20_DONE = 4,
    RSF_EVENT_S00_DONE = 5,
    RSF_CALL_DONE = 6,
    RSF_TERM_OPENED = 7,
    RSF_BOX_OPEN = 8,
    RSF_PLAYER_CHANGED = 9           /* Leon plays again */
};

/* What holds until the player leaves. */
enum R206_ROOM_FLAG {
    RMF_EM_DEAD = 0
};

enum { R206_EM_NUM = 14, R206_TAR_NUM = 5 };

struct R206_WORK {
    cEmWrap em[R206_EM_NUM];         /* 0x00 */
    cObj* key;                       /* 0xA8: what the last enemy carries */
    u8 key_eff;                      /* 0xAC: the kind of its effects */
    u8 field_0xad[0x3];              /* 0xAD */
    u32 voice_id;                    /* 0xB0: what Ashley calls */
    s32 voice_wait;                  /* 0xB4: frames until she calls again */
    u32 free_time;                   /* 0xB8: frames since both hands are free */
    u32 free_motion_time;            /* 0xBC */
    u32 aux_time;                    /* 0xC0 */
    u32 voice_num;                   /* 0xC4 */
    u32 tar_no;                      /* 0xC8: where in tar_pos the enemies go */
    TexRenderMng* tex_render;        /* 0xCC */
    u8 field_0xd0[0x460];            /* 0xD0 */
};

static R206_WORK* pWork;

static void event00();
static void event20Task();
static void changePlayer();
static void openTerm();
static SCE_AT_DATA* getKeyAt();
static void barredTask();
static void Evt_R206S00_Func(Event* evt, u32 arg1);
static void Evt_R206S10_Func(Event* evt, u32 arg1);
static void Evt_R206S20_Func(Event* evt, u32 arg1);
static void ashleyDoor(cSubChar* pl);
static void ashleyLook(cSubChar* pl);
static void ashleyTake(cSubChar* pl);
static int countEnemy();
static void keyTask();
static int isAshleyHit();
static void ashleyTask();
static void carrierTask();
static void mesEnd();
static void mesDoor();
static void ashleyCallEnd();
static void ashleyCall();
static void mesShackle();
static void shackleSet();
static void boxMain(int no, bool is_open);
static void openBox(int no);
static void setOpenedBox(int no);
static void keyAtOff();

static Vec door_pos = { 5529.0f, 0.0f, -19612.0f };
Vec tar_pos[R206_TAR_NUM] = {
    { 9498.0f, 0.0f, -11899.0f },
    { -7546.0f, 0.0f, -6617.0f },
    { 10381.0f, 0.0f, -2735.0f },
    { -8495.0f, 0.0f, -17240.0f },
    { 8995.0f, 0.0f, -17216.0f },
};
Vec tar_pos2[2] = { { 7570.0f, 0.0f, -12074.0f }, { 8693.0f, 0.0f, -9459.0f } };

/* The three shackles that hold Ashley, and how large the place is where each one can be hit. */
static Vec hit_pos0 = { 0.0f, 1266.0f, 961.0f };
static Vec hit_pos1 = { 0.0f, 937.0f, 940.0f };
static Vec hit_pos2 = { 0.0f, 608.0f, 913.0f };
static Vec hit_ang = { 0.0f, 0.0f, 0.0f };
static float shackle_w = 390.0f;
static float shackle_h = 120.0f;
static float shackle_d = 180.0f;
static float shackle_y = -40.0f;
static float shackle_z = -30.0f;

/* Ashley herself: two boxes. */
static float body0_w = 130.0f;
static float body0_h = 1400.0f;
static float body0_d = 70.0f;
static float body0_y = 0.0f;
static float body0_z = 0.0f;
static float body1_w = 60.0f;
static float body1_h = 1600.0f;
static float body1_d = 70.0f;
static float body1_y = 0.0f;
static float body1_z = 0.0f;
static Vec wait_pos = { 5250.0f, 0.0f, -19342.0f };

void R206Init()
{
    pWork = (R206_WORK*)mem_calloc(sizeof(R206_WORK), NULL, 0, true, 13, 16);
    SceSetItemEvent(9, 0x80, RSF_BOX_OPEN, 10, (void*)openBox, (void*)setOpenedBox, NULL, false);
    SceAtPtr(9)->act_type = ACTION_TYPE_CHECK;
    EmReadSearch(GetEmIdFromList(0x60), NULL, 0);
    SceAtSetEnable(0xB, false);
    if (!RSF_CK(pG->room_no, RSF_ASHLEY_AWAY)) {
        Vec pos = { 0.0f, 0.0f, 900.0f };

        SubCharInit(1, pos, -3.14f);
        SceExec(SCE_TASK_ANY, (void*)ashleyTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SceExec(SCE_TASK_ANY, (void*)barredTask, NULL, 0, SCE_PRIORITY_2, NULL);
    } else {
        shackleSet();
    }
    if (RSF_CK(pG->room_no, RSF_EVENT_S20_DONE) && !RSF_CK(pG->room_no, RSF_PLAYER_CHANGED)) {
        FadeOut(1, 0);
        SceExec(SCE_TASK_ANY, (void*)changePlayer, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    if (pG->room_no_old == 0x20D && !RSF_CK(pG->room_no, RSF_EVENT_S20_DONE)) {
        RSF_ON(pG->room_no, RSF_EVENT_S20_DONE);
        SceExec(SCE_TASK_ANY, (void*)event20Task, NULL, 0, SCE_PRIORITY_2, NULL);
        SCF_ON(SCENARIO_FLAG_23);
        STA_ON(STATUS_FLAG_65);
    }
    EvtMgr.SetFunc("evt_r206s00_func", (u32)Evt_R206S00_Func);
    EvtMgr.SetFunc("evt_r206s10_func", (u32)Evt_R206S10_Func);
    EvtMgr.SetFunc("evt_r206s20_func", (u32)Evt_R206S20_Func);
    SmdSetTrans(8, 0);
    SceAtDataSet_exec(7, SCE_LEVEL_ANY, 0, (void*)mesEnd, NULL, 1);
    if (!RSF_CK(pG->room_no, RSF_EVENT_S20_DONE)) {
        SceAtDataSet_exec(7, SCE_LEVEL_ANY, 0, (void*)mesDoor, NULL, 1);
    }
    if (RSF_CK(pG->room_no, RSF_EVENT_S20_DONE)) {
        SceAtDataSet_exec(6, SCE_LEVEL_ANY, 0, (void*)mesShackle, NULL, 1);
        SmdSetTrans(0xC, 0);
        SmdSetTrans(0xD, 0);
        SmdSetTrans(0xE, 0);
        SceExec(SCE_TASK_ANY, (void*)keyAtOff, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    if (!RSF_CK(pG->room_no, RSF_CALL_DONE)) {
        SceAtDataSet_exec(8, SCE_LEVEL_ANY, 0, (void*)ashleyCall, NULL, 1);
    }
    TexRenderInit(&pWork->tex_render, 0, RTX_REPTYPE_2);
}

void R206Main()
{
}

static void event00()
{
    EvtMgr.EvtReadExec("event/evd/r206s00.evd", 0, 0);
    EvtMgr.EvtPosSet(-8693.65f, 7999.99f, -9546.19f, 0.81035f);
    SceSetChapterEnd(CHAPTER_3_3, -1);
}

static void event20Task()
{
    Flg_on(pG->door_flag, 65);
    Flg_on(pG->door_flag, 66);
    SceSleep(1);
    EvtMgr.EvtReadExec("event/evd/r206s20.evd", 0, 0);
    EvtMgr.EvtPosSet(-129.028f, 8000.0f, -19090.3f, 1.2882f);
    SceSetChapterEnd(CHAPTER_3_4, -1);
    FadeOut(1, 0);
    SceExec(SCE_TASK_ANY, (void*)changePlayer, NULL, 0, SCE_PRIORITY_2, NULL);
    SceExit();
}

inline void fadeInHold(u32 no, u32 time)
{
    FadeSet(no, (_GXColor){ 0, 0, 0, 0xFF }, (_GXColor){ 0, 0, 0, 0 }, time, 0, 0x80000002);
}

/* Leon plays again: he takes over what Ashley has found. */
static void changePlayer()
{
    RSF_ON(pG->room_no, RSF_PLAYER_CHANGED);
    pG->money += pG->other_money;
    pG->other_money = 0;
    if (ItemMgr.takeOver()) {
        SubScreenOpen(SS_OPEN_CASE, SS_ATTR_MESSAGE);
        SceSleep(1);
    } else {
        FadeKillAll();
        fadeInHold(0, 3);
    }

    Vec pos = { 266.479f, 8000.0f, -19078.8f };

    if (pSUB) {
        pSUB->setPos(pos);
    }
    openTerm();
    SceExit();
}

static void openTerm()
{
    RSF_ON(pG->room_no, RSF_TERM_OPENED);
    OpeSetOpenTerm((OpeMdtNo)0x10, 0, 0.0f, 0.0f, 0.0f, 0.0f);
}

/* The place where the key lies. */
static SCE_AT_DATA* getKeyAt()
{
    SCE_AT_DATA* at = sceAtSetOtStart();

    do {
        at = sceAtGetOtAddr(at);
        if (at == NULL) {
            break;
        }
        if (at->type == 3 && at->item.id == 0xA3) {
            return at;
        }
    } while (1);
    return NULL;
}

/* The two gratings follow the flags of the room. */
static void barredTask()
{
    cEmBarred* barred0;
    cEmBarred* barred1;

    if (getRoomEtcBarred(0x10, &barred0, 1) == true && getRoomEtcBarred(0x11, &barred1, 1) == true) {
        barred0->setClosed();
        barred1->setClosed();
        for (;;) {
            u32* flag = pG->loop_flag;
            int closed0 = 2;

            if (Flg_ck(flag, 0)) {
                if (barred0->ckStatus() == closed0) {
                    barred0->setOpen(0);
                }
            } else {
                if (barred0->ckStatus() == 1) {
                    barred0->setClose(0);
                }
            }
            flag = pG->loop_flag;
            int closed1 = 2;

            if (Flg_ck(flag, 1)) {
                if (barred1->ckStatus() == closed1) {
                    barred1->setOpen(0);
                }
            } else {
                if (barred1->ckStatus() == 1) {
                    barred1->setClose(0);
                }
            }
            SceSleep(1);
        }
    }
    SceExit();
}

static void Evt_R206S00_Func(Event* evt, u32 arg1)
{
}

static void Evt_R206S10_Func(Event* evt, u32 arg1)
{
}

static void Evt_R206S20_Func(Event* evt, u32 arg1)
{
}

/* Ashley goes to the door and tries to open it. */
static void ashleyDoor(cSubChar* pl)
{
    Vec d;

    PSVECSubtract(&door_pos, &pSUB->pos, &d);
    PSVECScale(&d, &d, 0.15f);
    PSVECAdd(&pSUB->pos, &d, &d);
    pSUB->setPos(d);
    switch (pl->r_no[2]) {
    case 0:
        pSUB->atari_info.off();
        pl->motionSet(DataAdr(pG->room_data, 33), 10, 0, 1, 0);
        SndCall(6, 13, &pSUB->pos, 0, 0, NULL);
        pl->r_no[2] = 1;
    case 1:
        if (pl->motionMove()) {
            pl->r_no[2] = 2;
        }
        break;
    case 2:
        pl->motionSet(DataAdr(pG->room_data, 34), 10, 0, 1, 0);
        pl->r_no[2] = 3;
    case 3:
        if (pl->motionMove()) {
            pl->r_no[2] = 4;
        }
        break;
    case 4:
        pl->motionSet(DataAdr(pG->room_data, 35), 10, 0, 1, 0);
        pl->r_no[2] = 5;
    default:
        if (pl->motionMove()) {
            pl->setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
            pSUB->atari_info.on();
            SubCharCtrl(SCC_MODE_STAY, 0);
        }
        break;
    }
    pl->ang.y = 2.35f;
}

static void ashleyLook(cSubChar* pl)
{
    if (pl->r_no[2] == 0) {
        pSUB->atari_info.off();
        if (pG->sub_costume == 2) {
            pl->motionSet(DataAdr(pG->room_data, 52), 25, 0, 1, 0);
        } else {
            pl->motionSet(DataAdr(pG->room_data, 39), 25, 0, 1, 0);
        }
        pl->r_no[2] = 1;
    }
    if (pl->motionMove()) {
        pl->setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
        pSUB->atari_info.on();
        SubCharCtrl(SCC_MODE_STAY, 0);
    }
}

/* Ashley picks up the key. */
static void ashleyTake(cSubChar* pl)
{
    switch (pl->r_no[2]) {
    case 0:
        pSUB->atari_info.off();
        pl->motionSet(DataAdr(pG->room_data, 49), 25, 0, 1, 0);
        pWork->aux_time = 0;
        pl->r_no[2] = 1;
    case 1:
        if (pl->motionMove()) {
            pl->r_no[2] = 2;
        }
        break;
    case 2:
        pWork->aux_time++;
        if (pWork->aux_time > 30) {
            pl->r_no[2] = 3;
        }
        break;
    default:
        pl->setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
        pSUB->atari_info.on();
        SubCharCtrl(SCC_MODE_STAY, 0);
        break;
    }
}

/* How many enemies have the status 5. */
static int countEnemy()
{
    int num = 0;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* em = EmMgr.fastAt(i);

        if (em->id >= 0x10 && em->id <= 0x20) {
            if (em->checkStatus(EM_STATUS_5) && em->isAlive()) {
                num++;
            }
        }
    }
    return num;
}

/* The key that the last enemy carries disappears when the item is taken. */
static void keyTask()
{
    while (!SceAtItemFlgCk(0x82)) {
        SceSleep(1);
    }
    pWork->key->be_flag &= ~BE_TRANS;
    EffectEspDelete(0, pWork->key_eff, NULL, NULL);
    EffectEspgenDelete(0, pWork->key_eff, NULL);
    EffectEfmDelete(0, pWork->key_eff, NULL);
    SceExit();
}

static int isAshleyHit()
{
    Vec center;
    int type = DmgMgr.hitCheck(&pSUB->pos, &center);

    if (type != 1 && type != 7) {
        return 0;
    }
    return 1;
}

/* Ashley is freed with shots, then opens the way while the player protects her. */
static void ashleyTask()
{
    cObj* shackle0 = SmdGetObjPtr(0xC);
    cObj* shackle1 = SmdGetObjPtr(0xD);
    cObj* shackle2 = SmdGetObjPtr(0xE);
    cEmHit* hit0 = NULL;
    cEmHit* hit1 = NULL;
    cEmHit* hit2 = NULL;
    cEmHit* body0;
    cEmHit* body1;

    SCF_ON(SCENARIO_FLAG_18);
    if (!RSF_CK(pG->room_no, RSF_SHACKLE_BROKEN_0)) {
        hit0 = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &hit_pos0, &hit_ang, 0);
        shackle0->be_flag |= BE_MOVE;
        YarareInitCube(hit0, 0.0f, shackle_y, shackle_z, shackle_w, shackle_h, shackle_d, 0, 1);
    } else {
        shackle0->be_flag &= ~BE_TRANS;
    }
    if (!RSF_CK(pG->room_no, RSF_SHACKLE_BROKEN_1)) {
        hit1 = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &hit_pos1, &hit_ang, 0);
        shackle1->be_flag |= BE_MOVE;
        YarareInitCube(hit1, 0.0f, shackle_y, shackle_z, shackle_w, shackle_h, shackle_d, 0, 1);
    } else {
        shackle1->be_flag &= ~BE_TRANS;
    }
    if (!RSF_CK(pG->room_no, RSF_SHACKLE_BROKEN_2)) {
        hit2 = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &hit_pos2, &hit_ang, 0);
        shackle2->be_flag |= BE_MOVE;
        YarareInitCube(hit2, 0.0f, shackle_y, shackle_z, shackle_w, shackle_h, shackle_d, 0, 1);
    } else {
        shackle2->be_flag &= ~BE_TRANS;
    }
    body0 = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &pSUB->pos, &hit_ang, 1);
    YarareInitCube(body0, 0.0f, body0_y, body0_z, body0_w, body0_h, body0_d, 0, 1);
    body1 = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &pSUB->pos, &hit_ang, 1);
    YarareInitCube(body1, 0.0f, body1_y, body1_z, body1_w, body1_h, body1_d, 0, 1);
    SceSleep(1);
    if (!RSF_CK(pG->room_no, RSF_EVENT_S00_DONE)) {
        RSF_ON(pG->room_no, RSF_EVENT_S00_DONE);
        event00();
    }
    shackleSet();
    SubCharCtrl(SCC_MODE_EVENT, 0);
    pSUB->cModel::motionSet(DataAdr(pG->room_data, 32), 0, 0, 5, 0);
    pSUB->dmg_info.time = 0x80;
    {
        Vec pos = { 0.0f, 0.0f, 900.0f };

        pSUB->setPos(pos);
    }
    pWork->voice_wait = 240;
    for (;;) {
        pWork->voice_wait--;
        if (pWork->voice_wait == 0) {
            pWork->voice_wait = (u32)(fRand0_1() * 60.0f) + 60;
            if (RSF_CK(pG->room_no, RSF_CALL_DONE)) {
                pWork->voice_num++;
            }
            if (pWork->voice_num > 8) {
                pWork->voice_num = 0;
                pWork->voice_id = SndCall(6, 5, &pSUB->pos, 0, 0, NULL);
            } else {
                pWork->voice_id = SndCall(6, 6, &pSUB->pos, 0, 0, NULL);
            }
        }

        int old_num = 0;
        int new_num;
        u32 cut_num;

        if (RSF_CK(pG->room_no, RSF_SHACKLE_BROKEN_0)) {
            old_num++;
        }
        if (RSF_CK(pG->room_no, RSF_SHACKLE_BROKEN_1)) {
            old_num++;
        }
        if (RSF_CK(pG->room_no, RSF_SHACKLE_BROKEN_2)) {
            old_num++;
        }
        new_num = 0;
        cut_num = 0;
        if (!RSF_CK(pG->room_no, RSF_SHACKLE_BROKEN_0)) {
            if (hit0->ckStatus() == 1) {
                RSF_ON(pG->room_no, RSF_SHACKLE_BROKEN_0);
                EstSet(NULL, -1, &hit_pos0, &hit_ang, 1, 0, 0, 0, NULL, NULL);
                shackle0->be_flag &= ~BE_TRANS;
                if (pWork->voice_id) {
                    SndStop(pWork->voice_id, 0);
                }
                SndCall(6, 4, &shackle0->pos, 0, 0, NULL);
                if (new_num == 0 && old_num != 2) {
                    SndCall(6, 10, &shackle0->pos, 0, 0, NULL);
                }
                pWork->voice_wait = 90;
                new_num++;
            }
        } else {
            cut_num++;
        }
        if (!RSF_CK(pG->room_no, RSF_SHACKLE_BROKEN_1)) {
            if (hit1->ckStatus() == 1) {
                RSF_ON(pG->room_no, RSF_SHACKLE_BROKEN_1);
                EstSet(NULL, -1, &hit_pos1, &hit_ang, 1, 0, 0, 0, NULL, NULL);
                shackle1->be_flag &= ~BE_TRANS;
                if (pWork->voice_id) {
                    SndStop(pWork->voice_id, 0);
                }
                SndCall(6, 4, &shackle1->pos, 0, 0, NULL);
                if (new_num == 0 && old_num != 2) {
                    SndCall(6, 10, &shackle1->pos, 0, 0, NULL);
                }
                pWork->voice_wait = 90;
                new_num++;
            }
        } else {
            cut_num++;
        }
        if (!RSF_CK(pG->room_no, RSF_SHACKLE_BROKEN_2)) {
            if (hit2->ckStatus() == 1) {
                RSF_ON(pG->room_no, RSF_SHACKLE_BROKEN_2);
                EstSet(NULL, -1, &hit_pos2, &hit_ang, 1, 0, 0, 0, NULL, NULL);
                shackle2->be_flag &= ~BE_TRANS;
                if (pWork->voice_id) {
                    SndStop(pWork->voice_id, 0);
                }
                SndCall(6, 4, &shackle2->pos, 0, 0, NULL);
                if (new_num == 0 && old_num != 2) {
                    SndCall(6, 10, &shackle2->pos, 0, 0, NULL);
                }
                pWork->voice_wait = 90;
                new_num++;
            }
        } else {
            cut_num++;
        }
        if (RSF_CK(pG->room_no, RSF_SHACKLE_BROKEN_0) && RSF_CK(pG->room_no, RSF_SHACKLE_BROKEN_1)) {
            if (pWork->free_time == 0) {
                pSUB->cModel::motionSet(DataAdr(pG->room_data, 37), 0, 0, 1, 0);
                pWork->free_motion_time = (u32)MotionGetMaxFrame(&pSUB->motion);
                YarareInitCube(body0, 0.0f, body0_y, body0_z, body0_w, body0_h * 0.85f, body0_d, 0, 1);
                YarareInitCube(body1, 0.0f, body1_y, body1_z, body1_w, body1_h * 0.7f, body1_d, 0, 1);
            } else if (pWork->free_time == pWork->free_motion_time) {
                pSUB->cModel::motionSet(DataAdr(pG->room_data, 38), 0, 0, 5, 0);
            }
            pWork->free_time++;
        }
        if (pG->sub_costume != 2 && (isAshleyHit() == 1 || body0->ckStatus() == 1 || body1->ckStatus() == 1)) {
            pG->sub_life = -1;
            if (RSF_CK(pG->room_no, RSF_SHACKLE_BROKEN_0) && RSF_CK(pG->room_no, RSF_SHACKLE_BROKEN_1)) {
                pSUB->cModel::motionSet(DataAdr(pG->room_data, 46), 0, 0, 1, 0);
            } else {
                pSUB->cModel::motionSet(DataAdr(pG->room_data, 36), 0, 0, 1, 0);
            }
        }
        if (pG->sub_life != -1 && cut_num >= 3) {
            pSUB->setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
            break;
        }
        SceSleep(1);
    }
    SceSleep(1);
    EvtMgr.EvtReadExec("event/evd/r206s10.evd", 0, 0);
    EvtMgr.EvtPosSet(138.406f, 6499.99f, -11483.8f, -0.43981f);
    FadeIn(2, 30);
    {
        Vec pos = { 0.0f, 0.0f, -1000.0f };

        pSUB->setPos(pos);
    }
    SceAtSetEnable(8, false);
    RSF_ON(pG->room_no, RSF_CALL_DONE);
    pSUB->dmg_info.clear();
    SubCharMoveTo(0.0f, 0.0f, -2000.0f, 193.0f, 1);
    pWork->em[0].setEm(0x60, -1, true, true, true);
    pWork->em[1].setEm(0x61, -1, true, true, true);
    pWork->em[2].setEm(0x62, -1, true, true, true);
    pWork->em[0].setBeFlag(BE_NO_ITEM, true);
    pWork->em[1].setBeFlag(BE_NO_ITEM, true);
    pWork->em[2].setBeFlag(BE_NO_ITEM, true);
    SceAtDataSet_exec(5, SCE_LEVEL_ANY, 0, (void*)mesDoor, NULL, 1);
    SceSleep(1);
    while (countEnemy()) {
        SceSleep(1);
    }
    if (!RMF_CK(RMF_EM_DEAD)) {
        RMF_ON(RMF_EM_DEAD);
    }
    SetSubAux(ashleyLook, NULL);
    SceSleep(1);
    while (SubCharGetStatus() & 0x1000000) {
        SceSleep(1);
    }
    SubCharMoveTo(4316.0f, 0.0f, -6652.0f, 193.0f, 1);
    while (!(SubCharGetStatus() & 0x800000)) {
        SceSleep(1);
    }
    SubCharMoveTo(0.0f, 0.0f, -2300.0f, 193.0f, 0);
    SubCharMoveTo(wait_pos.x, wait_pos.y, wait_pos.z, 193.0f, 0);
    SceSleep(1);
    while (!(SubCharGetStatus() & 0x800000)) {
        SceSleep(1);
    }
    SetSubAux(ashleyDoor, NULL);
    pSUB->setNoSuspend(1);
    SceEventStart(true);
    SPF_OFF(STOP_FLAG_02);
    CamCtrl.CutCall(3);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSleep(50);
    SndCall(6, 11, NULL, 0, 0, NULL);
    cMes.MesSet(2, 100, mesBottom(), 0x02000052, 0, 0, 4);
    SceSleep(10);
    SceSleep(55);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    pSUB->setNoSuspend(0);
    pWork->tar_no = 0;
    pWork->em[4].setEm(0x64, -1, true, true, true);
    pWork->em[5].setEm(0x65, -1, true, true, true);
    pWork->em[6].setEm(0x66, -1, true, true, true);
    pWork->em[7].setEm(0x67, -1, true, true, true);
    pWork->em[4].setBeFlag(BE_NO_ITEM, true);
    pWork->em[5].setBeFlag(BE_NO_ITEM, true);
    pWork->em[6].setBeFlag(BE_NO_ITEM, true);
    if (pWork->em[7].isAlive() == true) {
        Vec pos = { 0.0f, -2.0f, 180.0f };
        Vec ang = { 0.0f, 0.0f, 0.0f };

        pWork->key = SetObj00(DataAdr(pG->room_data, 47), DataAdr(pG->room_data, 48), &pos, &ang);
        pWork->key->setNoSuspend(1);
        OyaSetObj00(pWork->key, pWork->em[7].getPtr(), 2);
        pWork->key_eff = EspPullCoreKind();
        SceExec(SCE_TASK_ANY, (void*)keyTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    pWork->em[4].setNoSuspend(true);
    pWork->em[5].setNoSuspend(true);
    pWork->em[7].setNoSuspend(true);

    cEmBarred* barred;

    if (getRoomEtcBarred(0x11, &barred, 1) == 1) {
        barred->setNoSuspend(1);
        barred->setOpen(0);
    }
    SceEventStart(true);
    CamCtrl.CutCall(4);
    pWork->em[7].setGoto(&tar_pos[pWork->tar_no], 1);
    while (pWork->em[7].ckGoto()) {
        SceSleep(1);
    }
    pWork->em[7].setGoto(&tar_pos[pWork->tar_no], 8);
    pWork->em[4].setGoto(&tar_pos[pWork->tar_no], 1);
    pWork->em[5].setGoto(&tar_pos2[0], 1);
    pWork->em[6].setGoto(&tar_pos2[0], 1);
    pWork->em[5].setFindPL();
    pWork->em[6].setFindPL();
    SceSleep(55);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    pWork->em[4].setNoSuspend(false);
    pWork->em[5].setNoSuspend(false);
    pWork->em[6].setNoSuspend(false);
    pWork->em[7].setNoSuspend(false);
    SceExec(SCE_TASK_ANY, (void*)carrierTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SubCharMoveTo(4316.0f, 0.0f, -6652.0f, 193.0f, 0);

    int is_back = false;
    int wave = 1;

    do {
        if (!is_back && !(SubCharGetStatus() & 0x800000)) {
            is_back = true;
            SubCharMoveTo(0.0f, 0.0f, -2300.0f, 193.0f, 0);
        }
        bool active = pWork->em[7].isActive();
        if (!active) {
            break;
        }
        if ((u32)SceCountEmAlive(0x10, 0x20) < 3) {
            pWork->em[7].setGoto(&pSUB->pos, 8);
            if (wave == 0) {
                pWork->em[8].setEm(0x5A, -1, true, true, true);
                pWork->em[9].setEm(0x5B, -1, true, true, true);
                pWork->em[8].setFindPL();
                pWork->em[9].setFindPL();
                pWork->em[8].setBeFlag(BE_NO_ITEM, true);
                pWork->em[9].setBeFlag(BE_NO_ITEM, true);
            } else if (wave == 1) {
                pWork->em[10].setEm(0x5C, -1, true, true, true);
                pWork->em[11].setEm(0x5D, -1, true, true, true);
                pWork->em[10].setFindPL();
                pWork->em[11].setFindPL();
                pWork->em[10].setBeFlag(BE_NO_ITEM, true);
                pWork->em[11].setBeFlag(BE_NO_ITEM, true);
            } else if (wave == 2) {
                pWork->em[12].setEm(0x5E, -1, true, true, true);
                pWork->em[13].setEm(0x5F, -1, true, true, true);
                pWork->em[12].setFindPL();
                pWork->em[13].setFindPL();
                pWork->em[12].setBeFlag(BE_NO_ITEM, true);
                pWork->em[13].setBeFlag(BE_NO_ITEM, true);
                break;
            }
            wave++;
        }
        SceSleep(1);
    } while (1);
    do {
        if (!is_back && !(SubCharGetStatus() & 0x800000)) {
            is_back = true;
            SubCharMoveTo(0.0f, 0.0f, -2300.0f, 193.0f, 0);
        }
        if (SceCountEmAlive(0x10, 0x20) == 0) {
            break;
        }
        SceSleep(1);
    } while (1);

    SCE_AT_DATA* at = getKeyAt();

    if (at) {
        SubCharMoveTo(at->item.pos.x, at->item.pos.y, at->item.pos.z, 193.0f, 0);
    }
    while (!(SubCharGetStatus() & 0x800000)) {
        SceSleep(1);
    }
    SetSubAux(ashleyTake, NULL);
    SceSleep(10);
    if (at) {
        SceAtSetEnable(at->id, false);
    }
    SceSleep(15);
    SndCall(6, 12, NULL, 0, 0, NULL);
    cMes.MesSet(4, 100, mesBottom(), 0x02000052, 0, 0, 4);
    while (SubCharGetStatus() & 0x1000000) {
        SceSleep(1);
    }
    SubCharMoveTo(5316.0f, 0.0f, -18975.0f, 2.27f, 0);
    while (!(SubCharGetStatus() & 0x800000)) {
        SceSleep(1);
    }
    pSUB->setNoSuspend(1);
    SceEventStart(false);
    pSUB->setPos(5669.0f, 0.0f, -19307.0f);
    if (pSUB) {
        pSUB->be_flag |= BE_CLOTH_RESET;
    }
    CamCtrl.CutCall(3);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSleep(1);
    SndCall(6, 3, NULL, 0, 0, NULL);
    SceMesSet(5, 2, 1, 100, mesBottom());
    if (pSUB) {
        STA_OFF(STATUS_FLAG_65);
    }
    SCF_ON(SCENARIO_FLAG_44);
    PlSelect(1);
    SceAtExecute(0);
    RSF_ON(pG->room_no, RSF_ASHLEY_AWAY);
    SceEventEnd(0);
    SceExit();
}

/* The one who carries the key runs from place to place. */
static void carrierTask()
{
    int wait = 0;
    u32 time = 0;
    int is_near = false;

    for (;;) {
        if (!pWork->em[7].isActive()) {
            break;
        }
        time++;

        cEm* em = pWork->em[7].getPtr();

        if (em) {
            Vec d;
            float dist;

            PSVECSubtract(&em->pos, &tar_pos[pWork->tar_no], &d);
            dist = PSVECMag(&d);
            if (dist < 2500.0f) {
                if (dist < 1000.0f && !is_near) {
                    is_near = true;
                    pWork->em[7].setGoto(&pSUB->pos, 8);
                }
                if ((pWork->tar_no == 0 && time == 420) ||
                    (time >= 600 && em->isAlive() == true && em->checkStatus(EM_STATUS_5) == true &&
                     em->dmg_info.isDamage())) {
                    wait = 90;
                }
                if (wait) {
                    wait--;
                }
                if (wait == 1) {
                    pWork->tar_no++;
                    if (pWork->tar_no >= R206_TAR_NUM) {
                        pWork->tar_no = 0;
                    }
                    pWork->em[7].setGoto(&tar_pos[pWork->tar_no], 1);
                    pWork->em[4].setGoto(&tar_pos[pWork->tar_no], 1);
                    pWork->em[6].setGoto(&tar_pos[pWork->tar_no], 1);
                    is_near = false;
                }
            } else {
                pWork->em[7].setGoto(&tar_pos[pWork->tar_no], 1);
            }

            int num = SceCountEmAlive(0x10, 0x20);

            if (num == 0) {
                break;
            }
            if (num == 1) {
                if (pWork->em[7].getPtr()) {
                    pWork->em[7].getPtr()->character = 0;
                }
                pWork->em[7].setGoto(&pSUB->pos, 1);
                if (em->hp > 700) {
                    em->hp = 700;
                }
                break;
            }
        }
        SceSleep(1);
    }
    for (;;) {
        int num = SceCountEmAlive(0x10, 0x20);

        if (num == 1) {
            if (pWork->em[4].isActive()) {
                pWork->em[4].getPtr()->em_flag |= 0x40;
            }
            if (pWork->em[6].isActive()) {
                pWork->em[6].getPtr()->em_flag |= 0x40;
            }
            pWork->em[4].setGoto(&pSUB->pos, 1);
            pWork->em[6].setGoto(&pSUB->pos, 1);
            SceSleep(360);
        }
        if (num == 2 && pWork->em[4].isActive() && pWork->em[6].isActive()) {
            if (pWork->em[4].isActive()) {
                pWork->em[4].getPtr()->em_flag |= 0x40;
            }
            pWork->em[4].setGoto(&pSUB->pos, 1);
            SceSleep(360);
        }
        SceSleep(1);
    }
}

static void mesEnd()
{
    SceAtDataReset(7);
    SceAtExecute(7);
    SceExit();
}

static void mesDoor()
{
    cMes.MesSet(0x76, 100, mesBottom(), 1, 0, 0, 4);
    SceExit();
}

static void ashleyCallEnd()
{
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    if (pSUB) {
        pSUB->setNoSuspend(0);
    }
    RSF_ON(pG->room_no, RSF_CALL_DONE);
    SceExit();
}

/* Shows Ashley, who calls for help. */
static void ashleyCall()
{
    pWork->voice_wait = 90;
    SndStop(pWork->voice_id, 0);
    if (pSUB) {
        pSUB->setNoSuspend(1);
    }
    SceEventStart(true);
    pWork->voice_id = SndCall(6, 5, &pSUB->pos, 0, 0, NULL);
    CamCtrl.CutCall(9);
    SceSetEventCancel(true, (void*)ashleyCallEnd, NULL, -1, true);
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    ashleyCallEnd();
}

static void mesShackle()
{
    SceMesSet(6, 0, 1, 100, mesBottom());
    SceExit();
}

static void shackleSet()
{
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec ang = { 0.0f, 0.0f, 0.0f };
    cObj* obj = SetObjSmd(DataAdr(pG->room_data, 50), DataAdr(pG->room_data, 51), pos, ang, 0x10, true);

    obj->be_flag |= BE_NO_CLIP;
    obj->setNoSuspend(1);
    obj->light_info.flag = 4;
    obj->be_flag |= BE_FOOT_SHADOW;
    EstSet(obj, -1, NULL, NULL, 1, 3, 1, 0, NULL, NULL);
    SceAtSetEnable(0xB, true);
}

static void boxMain(int no, bool is_open)
{
    OpenBoxMain(OPEN_BOX_FALL_TILT, is_open, 0x15, 9, -1, -1);

    cObj* obj = SmdGetObjPtr(9);

    if (obj) {
        obj->pos.x = -401.0f;
        obj->pos.y = 8028.0f;
        obj->pos.z = -4054.0f;
        obj->ang.x = 1.5592f;
        obj->ang.y = 1.42932f;
        obj->ang.z = 0.0f;
        obj->parts->ang.x = 0.0f;
        obj->parts->ang.y = 0.0f;
        obj->parts->ang.z = 0.0f;
        setPosAng(obj, obj->pos, obj->ang);
    }
}

static void openBox(int no)
{
    boxMain(no, false);
}

static void setOpenedBox(int no)
{
    boxMain(no, true);
    SceExit();
}

static void keyAtOff()
{
    SceSleep(1);

    SCE_AT_DATA* at = getKeyAt();

    if (at) {
        SceAtSetEnable(at->id, false);
    }
    SceExit();
}
