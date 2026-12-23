/* Room 208: the hall with the bridge: two switches in the floor, and the handles that Ashley turns while the player
   protects her */
#include "flag_rsf.h"
#include "EtcModel.h"
#include "act_btn.h"
#include "at_eff_info.h"
#include "atari.h"
#include "atari_info.h"
#include "cam_ctrl.h"
#include "em.h"
#include "em10.h"
#include "em_barred.h"
#include "em_set.h"
#include "em_wrap.h"
#include "esp.h"
#include "est.h"
#include "game.h"
#include "global.h"
#include "light.h"
#include "main.h"
#include "main_mem.h"
#include "math.h"
#include "mes.h"
#include "model.h"
#include "motion.h"
#include "pad.h"
#include "pl_npc.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2snd.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "st2.h"
#include "sub.h"
#include "vu0math.h"
#include "vu0rot.h"

/* What the game remembers of this room. */
enum R208_SAVE_FLAG {
    RSF_SWITCH_EM_SET = 1,
    RSF_BACK_EM_SET = 2,
    RSF_BRIDGE_EM_SET = 3,
    RSF_GATE_EM_SET = 4,
    RSF_SWITCHES_DOWN = 5,
    RSF_BRIDGE_DOWN = 6,
    RSF_DOORS_OPEN = 9,
    RSF_DOOR_OPEN_0 = 10,
    RSF_DOOR_OPEN_1 = 11,
    RSF_SAVED = 12,
    RSF_ASHLEY_UP = 13,
    RSF_DOORS_SEEN = 14,
    RSF_SEND_COUNT_1 = 15,           /* how many have been sent, bit by bit */
    RSF_SEND_COUNT_2 = 16,
    RSF_SEND_COUNT_4 = 17,
    RSF_SEND_COUNT_8 = 18,
    RSF_SEND_COUNT_16 = 19
};

/* What holds until the player leaves. */
enum R208_ROOM_FLAG {
    RMF_AT_DOOR_0 = 0,               /* Ashley's next handle is the one of the first door */
    RMF_DOOR_DONE_0 = 1,
    RMF_DOOR_DONE_1 = 2,
    RMF_BGM_ON = 3,
    RMF_AT_BRIDGE = 4,
    RMF_HANDLE_TURNS = 5,
    RMF_SWITCH_DOWN_0 = 6,
    RMF_SWITCH_DOWN_1 = 7,
    RMF_GATE_EVENT_ON = 8,
    RMF_ASHLEY_LOOK = 10,
    RMF_GUARD_SEND_0 = 11,           /* the next one is to come, when there is a place for him */
    RMF_GUARD_SEND_1 = 12,
    RMF_GUARD_SEND_2 = 13,
    RMF_GUARD_SEND_3 = 14
};

enum { R208_EM_MAX = 32, R208_GUARD_MAX = 20, R208_SET_MAX = 40 };

struct R208_WORK {
    u8 field_0x00[0x10];             /* 0x00 */
    cEmWrap em[R208_EM_MAX];         /* 0x10 */
    cObj* handle;                    /* 0x190: the one that is turned just now */
    u8 field_0x194[0x4];             /* 0x194 */
    int send_wait;                   /* 0x198: until the next enemy comes */
    int is_back;                     /* 0x19C: they come from two places in turn */
    int is_front;                    /* 0x1A0 */
    int goto_wait;                   /* 0x1A4: until the one farthest away is sent somewhere else */
    u32 goto_no;                     /* 0x1A8 */
    u32 door_time[2];                /* 0x1AC: how long Ashley has turned the handle of each door */
    float switch_y[2];               /* 0x1B4: how far the two switches in the floor are down */
    cEmWrap guard[R208_GUARD_MAX];   /* 0x1BC: those who come while she turns */
    u32 guard_num;                   /* 0x2AC */
    cSat* bridge;                    /* 0x2B0 */
    int is_str;                      /* 0x2B4: the music plays */
    u8 field_0x2b8[0x4];             /* 0x2B8 */
    int is_changed;                  /* 0x2BC: the other music */
    int time;                        /* 0x2C0 */
    u32 se_time;                     /* 0x2C4: of the noise of the bridge */
    u32 se_handle;                   /* 0x2C8 */
    u32 se_door[2];                  /* 0x2CC */
    cEmWrap set_em[R208_SET_MAX];    /* 0x2D4 */
    int set_num;                     /* 0x4B4 */
    int set_wait;                    /* 0x4B8 */
    u8 field_0x4bc[0x4];             /* 0x4BC */
    u32 high_max;                    /* 0x4C0: how many may be up there */
    int field_0x4c4;                 /* 0x4C4 */
};

static R208_WORK* pWork;

static void setSendCount(int count);
static u32 getSendCount();
static void addSendCount();
static void deleteEmTask();
static void handleStopTask();
static void ashleyHandle(cSubChar* sub);
static void ashleyLook(cSubChar* sub);
static void ashleyPoint(cSubChar* sub);
static void doorEvent();
static void startEmTask();
static void enterBack();
static void enterSide();
static void enterGate();
static void setSwitchEm();
static void setBackEm();
static void setSideEm();
static void setBridgeEm();
static void setGateEm();
static void bridgeEvent();
static void handleEventEnd();
static void handleEvent();
static void lookHandle();
static void handleTask();
static u32 getGuardAlive();
static void addGuard();
static void guardTask();
static void doorTask();
static void throwEvent();
static void moveBgm();
static void door0EventEnd();
static void door0Event();
static void door1EventEnd();
static void door1Event();
static void ashleyTask();
static void saveGame();
static void destroyEms();
static int countHighEm(int id, int id_end);
cEm* getMostFarEm(float dis_max);
cEm* R208_setEm(u32 no);
cEm* R208_EmSetEvent(EM_LIST* list);

static Vec bridge_pos = { 0.0f, 7000.0f, -40900.0f };
static Vec pos_zero = { 0.0f, 0.0f, 0.0f };

/* Where an enemy goes who is far away: for each part of the room the player can be in */
static Vec goto_pos[9][3] = {
    { { 0.0f, 4000.0f, -4530.0f }, { 0.0f, 4000.0f, -19860.0f }, { 10779.0f, 4000.0f, -31260.0f } },
    { { -10779.0f, 4000.0f, -8344.0f }, { 10779.0f, 4000.0f, -8344.0f }, { 10779.0f, 4000.0f, -31260.0f } },
    { { 0.0f, 4000.0f, -4530.0f }, { 0.0f, 4000.0f, -19860.0f }, { -10779.0f, 4000.0f, -31260.0f } },
    { { 0.0f, 4000.0f, -4530.0f }, { 0.0f, 4000.0f, -19860.0f }, { 10779.0f, 0.0f, -50252.0f } },
    { { 0.0f, 4000.0f, -4530.0f }, { -10779.0f, 4000.0f, -28060.0f }, { 10779.0f, 4000.0f, -28060.0f } },
    { { 0.0f, 4000.0f, -4530.0f }, { 0.0f, 4000.0f, -19860.0f }, { -10779.0f, 0.0f, -50252.0f } },
    { { 10779.0f, 4000.0f, -31260.0f }, { 0.0f, 4000.0f, -19860.0f }, { -7309.0f, 0.0f, -50252.0f } },
    { { -10779.0f, 4000.0f, -31260.0f }, { 10779.0f, 4000.0f, -31260.0f }, { 0.0f, 4000.0f, -19860.0f } },
    { { -10779.0f, 4000.0f, -31260.0f }, { 0.0f, 4000.0f, -19860.0f }, { 7300.0f, 0.0f, -50252.0f } },
};
static int goto_time = 750;
static u32 door_time0 = 1050;
static u32 door_time1 = 1350;
static Vec start_pos0 = { 10278.0f, 4000.0f, -10008.0f };
static Vec start_pos1 = { -10278.0f, 4000.0f, -10088.0f };
static Vec start_pos2 = { 1023.0f, 4000.0f, -7747.0f };
static Vec start_pos3 = { -1023.0f, 4000.0f, -7747.0f };
static Vec start_pos4 = { 10278.0f, 4000.0f, -27181.0f };
static Vec start_pos5 = { -10278.0f, 4000.0f, -27181.0f };
static Vec start_pos6 = { 10278.0f, 0.0f, -44181.0f };
static Vec start_pos7 = { -10278.0f, 0.0f, -44181.0f };
static Vec gate_pos0 = { 10278.0f, 4000.0f, -29000.0f };
static Vec gate_pos1 = { -10278.0f, 4000.0f, -29000.0f };

/* Lines of the list of enemies */
static int guard_no[16] = { 66, 65, 66, 64, 66, 65, 66, 64, 64, 64, 64, 64, 66, 64, 66, 64 };

static const AtEffInfo eff_info0 = { 1, 1, 0x2C, 1, 0x2F, 1, 0x2E, 1, 0x2D, 1, 0x20, 1, 0x20, 1, 0x2B, 1, 0x2F };
static const AtEffInfo eff_info1 = { 1, 1, 0x12, 1, 0x15, 1, 0x14, 1, 0x13, 1, 0x10, 1, 0x10, 1, 0x11, 1, 0x15 };

/* How many enemies have been sent after the player, 0 to 31, kept in five flags of the saved game */
static void setSendCount(int count)
{
    if (count & 1) {
        RSF_ON(pG->room_no, RSF_SEND_COUNT_1);
    } else {
        RSF_OFF(pG->room_no, RSF_SEND_COUNT_1);
    }
    if (count & 2) {
        RSF_ON(pG->room_no, RSF_SEND_COUNT_2);
    } else {
        RSF_OFF(pG->room_no, RSF_SEND_COUNT_2);
    }
    if (count & 4) {
        RSF_ON(pG->room_no, RSF_SEND_COUNT_4);
    } else {
        RSF_OFF(pG->room_no, RSF_SEND_COUNT_4);
    }
    if (count & 8) {
        RSF_ON(pG->room_no, RSF_SEND_COUNT_8);
    } else {
        RSF_OFF(pG->room_no, RSF_SEND_COUNT_8);
    }
    if (count & 0x10) {
        RSF_ON(pG->room_no, RSF_SEND_COUNT_16);
    } else {
        RSF_OFF(pG->room_no, RSF_SEND_COUNT_16);
    }
}

static u32 getSendCount()
{
    int count = 0;

    if (RSF_CK(pG->room_no, RSF_SEND_COUNT_1)) {
        count += 1;
    }
    if (RSF_CK(pG->room_no, RSF_SEND_COUNT_2)) {
        count += 2;
    }
    if (RSF_CK(pG->room_no, RSF_SEND_COUNT_4)) {
        count += 4;
    }
    if (RSF_CK(pG->room_no, RSF_SEND_COUNT_8)) {
        count += 8;
    }
    if (RSF_CK(pG->room_no, RSF_SEND_COUNT_16)) {
        count += 0x10;
    }
    return count;
}

static void addSendCount()
{
    if (getSendCount() != 31) {
        setSendCount(getSendCount() + 1);
    }
}

void R208Init()
{
    pWork = (R208_WORK*)mem_calloc(sizeof(R208_WORK), NULL, 0, true, 13, 16);
    pWork->goto_wait = 900;
    pWork->set_num = 0;
    EatMgr.registEffInfo(EAT_EFFECT_TYPE_4, &eff_info0);
    EatMgr.registEffInfo(EAT_EFFECT_TYPE_5, &eff_info1);
    if (pG->rank >= 7) {
        pWork->em[1].setEm(3, 2, false, true, true);
        pWork->em[3].setEm(0x5F, 2, false, true, true);
        pWork->em[4].setEm(0x60, 2, false, true, true);
        pWork->em[5].setEm(7, 2, false, true, true);
        pWork->em[7].setEm(0x61, 2, false, true, true);
        pWork->em[8].setEm(0x5E, 2, false, true, true);
    } else {
        pWork->em[1].setEm(3, 2, false, true, true);
        pWork->em[3].setEm(5, 2, false, true, true);
        pWork->em[4].setEm(6, 2, false, true, true);
        pWork->em[5].setEm(7, 2, false, true, true);
        pWork->em[7].setEm(1, 2, false, true, true);
        pWork->em[8].setEm(0x11, 2, false, true, true);
    }
    SceAtDataSet_exec(6, SCE_LEVEL_ANY, 0, (void*)enterBack, NULL, 1);
    SceAtDataSet_exec(7, SCE_LEVEL_ANY, 0, (void*)enterBack, NULL, 1);
    SceAtDataSet_exec(8, SCE_LEVEL_ANY, 0, (void*)enterSide, NULL, 1);
    SceAtDataSet_exec(9, SCE_LEVEL_ANY, 0, (void*)enterSide, NULL, 1);
    SceAtDataSet_exec(0x15, SCE_LEVEL_ANY, 0, (void*)enterGate, NULL, 1);
    if (!RSF_CK(pG->room_no, RSF_DOORS_SEEN)) {
        SceAtDataSet_exec(0x10, SCE_LEVEL_ANY, 0, (void*)doorEvent, NULL, 1);
    }
    pWork->bridge = EatMgr.create(DataAdr(pG->room_data, 5), 0, &bridge_pos, &pos_zero, 3);
    if (RSF_CK(pG->room_no, RSF_SWITCHES_DOWN)) {
        SmdSetTrans(0x4E, 1);
        SmdSetTrans(0x4F, 1);
        SceAtSetEnable(0xD, true);
        if (!RSF_CK(pG->room_no, RSF_BRIDGE_DOWN)) {
            SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)lookHandle, NULL, 1);
        } else {
            SmdGetObjPtr(0x21)->be_flag |= BE_MOVE;
            SmdGetObjPtr(0x21)->ang.x = RAD(120.0f);
            pWork->bridge->setCoord(bridge_pos, SmdGetObjPtr(0x21)->ang);
            SceAtSetEnable(3, false);
        }
    } else {
        SmdSetTrans(0x4E, 0);
        SmdSetTrans(0x4F, 0);
        SceAtSetEnable(0xD, false);
        SceExec(SCE_TASK_ANY, (void*)startEmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    if (!RSF_CK(pG->room_no, RSF_DOORS_OPEN)) {
        SceAtDataSet_exec(0xE, SCE_LEVEL_ANY, 0, (void*)doorTask, NULL, 1);
        SceAtDataSet_exec(0x16, SCE_LEVEL_ANY, 0, (void*)doorTask, NULL, 1);
        RMF_ON(RMF_BGM_ON);
    } else {
        SceAtSetEnable(0x1D, false);
        SceAtSetEnable(0x1E, false);
    }
    SmdGetObjPtr(0x57)->be_flag |= BE_MOVE;
    SmdGetObjPtr(0x58)->be_flag |= BE_MOVE;
    if (!RSF_CK(pG->room_no, RSF_DOOR_OPEN_0)) {
        SmdGetObjPtr(0x57)->pos.y = 2900.0f;
    } else {
        SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos_zero, &pos_zero, 1);
        EatMgr.create(DataAdr(pG->room_data, 5), 0, &pos_zero, &pos_zero, 5);
    }
    if (!RSF_CK(pG->room_no, RSF_DOOR_OPEN_1)) {
        SmdGetObjPtr(0x58)->pos.y = 2900.0f;
    } else {
        SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos_zero, &pos_zero, 2);
        EatMgr.create(DataAdr(pG->room_data, 5), 0, &pos_zero, &pos_zero, 4);
    }
    cEmBarred* gate0;
    cEmBarred* gate1;
    if (getRoomEtcBarred(0xE, &gate0, 1) == 1 && getRoomEtcBarred(0xF, &gate1, 1) == 1) {
        gate0->setClosed();
        gate1->setClosed();
    }
    if (RSF_CK(pG->room_no, RSF_SAVED) && SYS_CK(SYSTEM_FLAG_0C)) {
        pWork->em[22].setEm(0xAA, 2, false, true, true);
        pWork->em[23].setEm(0xAB, 2, false, true, true);
        pWork->em[24].setEm(0xAC, 2, false, true, true);
        pWork->em[25].setEm(0xAD, 2, false, true, true);
        pWork->em[26].setEm(0xAE, 2, false, true, true);
    }
    if (RSF_CK(pG->room_no, RSF_SAVED)) {
        SceExec(SCE_TASK_ANY, (void*)deleteEmTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    SceExec(SCE_TASK_ANY, (void*)handleStopTask, NULL, 4, SCE_PRIORITY_2, NULL);
    EstSet(NULL, -1, NULL, NULL, 1, 7, 0xC01, 0, NULL, NULL);
}

static void deleteEmTask()
{
    SceSleep(1);
    SceDestroyEm(0x10, 0x20);
    SceExit();
}

void R208Main()
{
    moveBgm();
    if (!RSF_CK(pG->room_no, RSF_SWITCHES_DOWN)) {
        if ((RMF_CK(RMF_SWITCH_DOWN_0) && RMF_CK(RMF_SWITCH_DOWN_1)) || DebugTrg(0)) {
            RSF_ON(pG->room_no, RSF_SWITCHES_DOWN);
            SceExec(SCE_TASK_ANY, (void*)handleEvent, NULL, 0, SCE_PRIORITY_2, NULL);
        }
    }
    /* The gates are open as long as somebody stands in front of them. */
    if (!RMF_CK(RMF_GATE_EVENT_ON)) {
        cEmBarred* gate0;
        cEmBarred* gate1;

        if (getRoomEtcBarred(0xE, &gate0, 1) == 1 && getRoomEtcBarred(0xF, &gate1, 1) == 1) {
            if (Flg_ck(pG->loop_flag, 4)) {
                int closed = 2;
                if (gate0->ckStatus() == closed) {
                    gate0->setOpen(0);
                }
            } else if (gate0->ckStatus() == 1) {
                gate0->setClose(0);
            }
            if (Flg_ck(pG->loop_flag, 5)) {
                int closed = 2;
                if (gate1->ckStatus() == closed) {
                    gate1->setOpen(0);
                }
            } else if (gate1->ckStatus() == 1) {
                gate1->setClose(0);
            }
        }
    }

    u32 num = SceCountEmAlive(0x10, 0x20);

    /* One enemy after the other comes from the side where the player is. */
    if (RSF_CK(pG->room_no, RSF_GATE_EM_SET) && !RSF_CK(pG->room_no, RSF_BRIDGE_DOWN)) {
        if (pWork->send_wait == 0) {
            if ((!RSF_CK(pG->room_no, RSF_SWITCHES_DOWN) && getSendCount() < 2) ||
                (pG->level >= 4 && RSF_CK(pG->room_no, RSF_SWITCHES_DOWN) && getSendCount() < 9)) {
                if (RSF_CK(pG->room_no, RSF_SWITCHES_DOWN)) {
                    pWork->send_wait = 300;
                } else {
                    pWork->send_wait = 190;
                }
                if (num < 6) {
                    int no;

                    if (pPL->pos.z < -30000.0f) {
                        if (getSendCount() == 0) {
                            no = 0x51;
                        } else if (getSendCount() == 3) {
                            no = 0x50;
                        } else if (getSendCount() == 5) {
                            no = 0x51;
                        } else if (pWork->is_back == 0) {
                            pWork->is_back = 1;
                            no = 0x41;
                        } else {
                            pWork->is_back = 0;
                            no = 0x40;
                        }
                    } else {
                        if (getSendCount() == 0) {
                            no = 0x50;
                        } else if (getSendCount() == 5) {
                            no = 0x50;
                        } else if (pWork->is_front == 0) {
                            pWork->is_front = 1;
                            no = 0x28;
                        } else {
                            pWork->is_front = 0;
                            no = 0x14;
                        }
                    }
                    cEm10* em = (cEm10*)R208_EmSetEvent(&pG->em_list[no]);
                    em->setFindPL();
                    pG->em_list[no].flag |= 2;
                    addSendCount();
                }
            }
        } else {
            pWork->send_wait--;
        }
    }
    /* When there are many, the one who is farthest away goes somewhere else. */
    if (!RSF_CK(pG->room_no, RSF_BRIDGE_DOWN) && num >= 6) {
        if (pWork->goto_wait == 0) {
            cEm10* em = (cEm10*)getMostFarEm(10000.0f);
            int area = 0;
            if (em) {
                if (pPL->pos.z > -38000.0f) {
                    if (pPL->pos.z > -12000.0f) {
                        if (pPL->pos.x > 5000.0f) {
                            area = 0;
                        } else if (pPL->pos.x < -5000.0f) {
                            area = 2;
                        } else {
                            area = 1;
                        }
                    } else {
                        if (pPL->pos.x > 5000.0f) {
                            area = 3;
                        } else if (pPL->pos.x < -5000.0f) {
                            area = 5;
                        } else {
                            area = 4;
                        }
                    }
                } else {
                    if (pPL->pos.x > 5000.0f) {
                        area = 6;
                    } else if (pPL->pos.x < -5000.0f) {
                        area = 8;
                    } else {
                        area = 7;
                    }
                }
                em->setGoto(&goto_pos[area][pWork->goto_no], 12);
                pWork->goto_no++;
                if (pWork->goto_no >= 3) {
                    pWork->goto_no = 0;
                }
                pWork->goto_wait = goto_time;
            }
        } else {
            pWork->goto_wait--;
        }
    }
    for (u32 i = 0; i < R208_EM_MAX; i++) {
        if (pWork->em[i].isAlive() == true && pWork->em[i].ckResetEnable()) {
            pWork->em[i].destroy();
        }
    }
    if (!RSF_CK(pG->room_no, RSF_ASHLEY_UP) && pSUB && pSUB->pos.z < -58000.0f && pSUB->pos.x > 5000.0f && pSUB->pos.y > 1000.0f &&
        CheckAshleyActive()) {
        SceAtSetEnable(0xE, true);
    } else {
        SceAtSetEnable(0xE, false);
    }
    if (!RSF_CK(pG->room_no, RSF_ASHLEY_UP) && pSUB && pSUB->pos.z < -58000.0f && pSUB->pos.x < -5000.0f && pSUB->pos.y > 1000.0f &&
        CheckAshleyActive()) {
        SceAtSetEnable(0x16, true);
    } else {
        SceAtSetEnable(0x16, false);
    }
    /* The two switches in the floor */
    if (Flg_ck(pG->loop_flag, 0) || RSF_CK(pG->room_no, RSF_SWITCHES_DOWN)) {
        pWork->switch_y[0] += 15.0f;
    }
    if (!Flg_ck(pG->loop_flag, 0) && !RSF_CK(pG->room_no, RSF_SWITCHES_DOWN)) {
        pWork->switch_y[0] -= 15.0f;
    }
    if (Flg_ck(pG->loop_flag, 1) || RSF_CK(pG->room_no, RSF_SWITCHES_DOWN)) {
        pWork->switch_y[1] += 15.0f;
    }
    if (!Flg_ck(pG->loop_flag, 1) && !RSF_CK(pG->room_no, RSF_SWITCHES_DOWN)) {
        pWork->switch_y[1] -= 15.0f;
    }
    if (pWork->switch_y[0] < 0.0f) {
        pWork->switch_y[0] = 0.0f;
    }
    if (pWork->switch_y[1] < 0.0f) {
        pWork->switch_y[1] = 0.0f;
    }
    if (pWork->switch_y[0] > 150.0f) {
        if (!RMF_CK(RMF_SWITCH_DOWN_0)) {
            SndCall(6, 8, &SmdGetObjPtr(0x5A)->pos, 0, 0, NULL);
        }
        RMF_ON(RMF_SWITCH_DOWN_0);
        pWork->switch_y[0] = 150.0f;
    } else {
        if (RMF_CK(RMF_SWITCH_DOWN_0)) {
            SndCall(6, 9, &SmdGetObjPtr(0x5A)->pos, 0, 0, NULL);
        }
        RMF_OFF(RMF_SWITCH_DOWN_0);
    }
    if (pWork->switch_y[1] > 150.0f) {
        if (!RMF_CK(RMF_SWITCH_DOWN_1)) {
            SndCall(6, 8, &SmdGetObjPtr(0x59)->pos, 0, 0, NULL);
        }
        RMF_ON(RMF_SWITCH_DOWN_1);
        pWork->switch_y[1] = 150.0f;
    } else {
        if (RMF_CK(RMF_SWITCH_DOWN_1)) {
            SndCall(6, 9, &SmdGetObjPtr(0x59)->pos, 0, 0, NULL);
        }
        RMF_OFF(RMF_SWITCH_DOWN_1);
    }
    SmdGetObjPtr(0x59)->be_flag |= BE_MOVE;
    SmdGetObjPtr(0x5A)->be_flag |= BE_MOVE;
    SmdGetObjPtr(0x5A)->pos.y = -pWork->switch_y[0];
    SmdGetObjPtr(0x59)->pos.y = -pWork->switch_y[1];
    Vec pos;
    cSat* sat = SceAtPtr(0x1B)->scr_at.sat;
    pos.x = -5700.79f;
    pos.y = 124.796f;
    pos.z = -67214.7f;
    pos.y -= pWork->switch_y[1];
    sat->setCoord(pos, vecZero);
    sat = SceAtPtr(0x1C)->scr_at.sat;
    pos.x = 3425.79f;
    pos.y = 124.796f;
    pos.z = -67283.7f;
    pos.y -= pWork->switch_y[0];
    sat->setCoord(pos, vecZero);
    if (RMF_CK(RMF_ASHLEY_LOOK) && (SubCharGetStatus() & 0x800000)) {
        if (pSUB) {
            pSUB->dmg_info.set(0, 0x80);
        }
        SetSubAux(ashleyLook, NULL);
        RMF_OFF(RMF_ASHLEY_LOOK);
    }
    if (pWork->se_time >= 60) {
        pWork->se_time = 0;
        SndCall(6, 2, &SmdGetObjPtr(0x21)->pos, 0, 0, NULL);
    }
}

/* The handles stand still when nobody turns them. */
static void handleStopTask()
{
    for (;;) {
        if (!RMF_CK(RMF_HANDLE_TURNS) && !(SubCharGetStatus() & 0x1000000)) {
            SmdGetObjPtr(0x4E)->motion.flag |= 8;
            SmdGetObjPtr(0x50)->motion.flag |= 8;
            SmdGetObjPtr(0x52)->motion.flag |= 8;
            if (pSUB) {
                pSUB->atari_info.setPriority(cAtariInfo::PRIORITY_0);
            }
        }
        SceSleep(1);
    }
}

/* The enemy who is farthest from the player, up to a distance; NULL when there are less than two. */
cEm* getMostFarEm(float dis_max)
{
    int id = 0x10;
    int id_end = 0x20;
    float dis_far = 0.0f;
    cEm* em_far = NULL;
    u32 num = 0;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* em = EmMgr.fastAt(i);
        if (((cEm10*)em)->wk.wep_type == 8) {
            continue;
        }
        if (id_end == -1) {
            id_end = id;
        }
        if (em->id >= id && em->id <= id_end) {
            if (SceCheckEmAlive(em) == 1) {
                Vec d;

                PSVECSubtract(&pPL->pos, &em->pos, &d);
                float dis = PSVECMag(&d);
                if (dis < dis_max && dis > dis_far) {
                    dis_far = dis;
                    em_far = em;
                    num++;
                }
            }
        }
    }
    if (num < 2) {
        em_far = NULL;
    }
    return em_far;
}

/* Ashley turns a handle: the one of the bridge, or one of the two doors after the other. */
static void ashleyHandle(cSubChar* sub)
{
    pWork->handle = NULL;
    if (pSUB) {
        pSUB->atari_info.setPriority(cAtariInfo::PRIORITY_3);
        if (RMF_CK(RMF_AT_BRIDGE)) {
            pWork->handle = SmdGetObjPtr(0x4E);
        } else if (RMF_CK(RMF_AT_DOOR_0)) {
            pWork->handle = SmdGetObjPtr(0x50);
        } else {
            pWork->handle = SmdGetObjPtr(0x52);
        }
        pWork->handle->be_flag |= BE_MOVE;
        switch (sub->r_no[2]) {
        case 0: {
            sub->motionSet(DataAdr(pG->room_data, 54), 3, 0, 5, DataAdr(pG->room_data, 55));
            pWork->handle->motionSet(DataAdr(pG->room_data, 42), 3, 0, 5, DataAdr(pG->room_data, 43));
            pWork->handle->setNoSuspend(0);
            Vec pos = { 427.81f, 0.0f, 563.42f };
            PSMTXMultVec(pWork->handle->mat, &pos, &pos);
            pos.y = sub->pos.y;
            sub->ang.y = pWork->handle->ang.y - PI / 2.0f;
            setPosAng(sub, pos, sub->ang);
            sub->r_no[2] = 1;
        }
        case 1: {
            u32 time;

            sub->motionMove();
            if (MotionCheckCrossFrame(&sub->motion, 0.0f) == 1 || MotionCheckCrossFrame(&sub->motion, 50.0f) == 1 ||
                MotionCheckCrossFrame(&sub->motion, 100.0f) == 1) {
                SndCall(6, 0x35, &sub->pos, 0, 0, NULL);
            }
            if (RMF_CK(RMF_DOOR_DONE_1) || RMF_CK(RMF_DOOR_DONE_0)) {
                time = door_time1;
            } else {
                time = door_time0;
            }
            if (RMF_CK(RMF_AT_BRIDGE)) {
                pWork->se_time++;
                SmdGetObjPtr(0x21)->be_flag |= BE_MOVE;
                if (SmdGetObjPtr(0x21)->ang.x < 1.0f) {
                    cObj* bridge = SmdGetObjPtr(0x21);
                    float speed = 0.0014f;
                    bridge->ang.x += speed;
                } else {
                    SceExec(SCE_TASK_ANY, (void*)bridgeEvent, NULL, 0, SCE_PRIORITY_2, NULL);
                    RMF_OFF(RMF_AT_BRIDGE);
                    sub->setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
                    SubCharCtrl(SCC_MODE_FOLLOW, 0);
                }
            } else if (RMF_CK(RMF_AT_DOOR_0)) {
                pWork->door_time[0]++;
                if (pWork->door_time[0] > time) {
                    RMF_ON(RMF_DOOR_DONE_0);
                    SceExec(SCE_TASK_ANY, (void*)door0Event, NULL, 0, SCE_PRIORITY_2, NULL);
                    RMF_OFF(RMF_AT_DOOR_0);
                    sub->setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
                    SubCharCtrl(SCC_MODE_FOLLOW, 0);
                    if (RMF_CK(RMF_DOOR_DONE_1)) {
                        RSF_ON(pG->room_no, RSF_DOORS_OPEN);
                        Vec pos;
                        pos.x = 10603.0f;
                        pos.y = 10000.0f;
                        pos.z = -60554.0f;
                        SubCharMoveTo(pos.x, pos.y, pos.z, 193.0f, 0);
                        RMF_ON(RMF_ASHLEY_LOOK);
                    }
                }
            } else {
                pWork->door_time[1]++;
                if (pWork->door_time[1] > time) {
                    RMF_ON(RMF_DOOR_DONE_1);
                    SceExec(SCE_TASK_ANY, (void*)door1Event, NULL, 0, SCE_PRIORITY_2, NULL);
                    RMF_ON(RMF_AT_DOOR_0);
                    sub->setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
                    SubCharCtrl(SCC_MODE_FOLLOW, 0);
                    if (RMF_CK(RMF_DOOR_DONE_0)) {
                        RSF_ON(pG->room_no, RSF_DOORS_OPEN);
                        Vec pos;
                        pos.x = -10603.0f;
                        pos.y = 10000.0f;
                        pos.z = -60554.0f;
                        SubCharMoveTo(pos.x, pos.y, pos.z, 193.0f, 0);
                        RMF_ON(RMF_ASHLEY_LOOK);
                    }
                }
            }
            break;
        }
        }
    }
}

/* She turns to the player and calls him. */
static void ashleyLook(cSubChar* sub)
{
    if (sub->r_no[2] == 0) {
        pSUB->dmg_info.set(0, 0x80);
        pSUB->atari_info.off();
        sub->motionSet(DataAdr(pG->room_data, 67), 25, 0, 1, 0);
        sub->r_no[2] = 1;
        pWork->time = 0;
    }
    sub->ang.y += Muku(&sub->pos, &pPL->pos, sub->ang.y, PI / 32.0f);
    pWork->time++;
    if (pWork->time == 15) {
        SndCall(8, 1, &sub->pos, sub->id, 0, NULL);
    }
    if (sub->motionMove()) {
        sub->setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
        pSUB->dmg_info.clear();
        pSUB->atari_info.on();
        SubCharCtrl(SCC_MODE_FOLLOW, 0);
    }
}

/* She points at the door. */
static void ashleyPoint(cSubChar* sub)
{
    Vec pos = { 15468.0f, 10000.0f, -52881.0f };

    if (sub->r_no[2] == 0) {
        SubCharSetHand(3);
        pSUB->atari_info.off();
        sub->motionSet(DataAdr(pG->room_data, 68), 0, 0, 1, 0);
        sub->r_no[2] = 1;
        pWork->time = 0;
    }
    sub->ang.y += Muku(&sub->pos, &pos, sub->ang.y, PI / 32.0f);
    pWork->time++;
    if (sub->motionMove()) {
        sub->setRno(SUB_R0_CORE, SUB_R1_FOOTWORK, 0, 0);
        pSUB->atari_info.on();
        SubCharSetHand(0);
        SubCharCtrl(SCC_MODE_FOLLOW, 0);
    }
}

/* Ashley sees the two doors up there. */
static void doorEvent()
{
    cPlayer* pl = pPL;

    while (pl->checkEvent() == 0 || CheckDoorJumpWithAshley() == 0) {
        SceSleep(1);
    }
    if (RSF_CK(pG->room_no, RSF_ASHLEY_UP)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_DOORS_SEEN);
    SceEventStart(true);
    SPF_ON(STOP_FLAG_00);
    pSUB->dmg_info.set(0, 0x80);
    pPL->setNoSuspend(1);
    pSUB->setNoSuspend(1);
    pPL->setPos(0.0f, 7000.0f, -52998.0f);
    pPL->setAng(0.0f, 1.58f, 0.0f);
    pSUB->setPos(448.0f, 7000.0f, -51764.0f);
    pSUB->setAng(0.0f, 1.44f, 0.0f);
    pPL->be_flag |= BE_CLOTH_RESET;
    if (pSUB) {
        pSUB->be_flag |= BE_CLOTH_RESET;
    }
    SetSubAux(ashleyPoint, NULL);
    CamCtrl.CutCall(0xF);
    SceSleep(15);
    SndCall(6, 4, NULL, 0, 0, NULL);
    SceMesSet(2, 0xA0, 1, 100, mesBottom());
    while (CamCtrl.IsMotionEnd() == 0) {
        SceSleep(1);
    }
    CamCtrl.CutCall(0x10);
    SceSleep(15);
    SceMesSet(3, 0xA0, 1, 100, mesBottom());
    while (CamCtrl.IsMotionEnd() == 0) {
        SceSleep(1);
    }
    while (SubCharGetStatus() & 0x1000000) {
        SceSleep(1);
    }
    CamCtrl.Comeback(0);
    pSUB->dmg_info.clear();
    SPF_OFF(STOP_FLAG_00);
    SceEventEnd(0);
    pPL->setNoSuspend(0);
    pSUB->setNoSuspend(0);
    saveGame();
}

/* The first enemies: four of them go round the room before they come. */
static void startEmTask()
{
    SceSleep(30);
    pWork->em[3].setFindPL();
    pWork->em[4].setFindPL();
    SceSleep(30);
    pWork->em[1].setGoto(&pPL->pos, 8);
    SceSleep(45);
    pWork->em[7].setFindPL();
    pWork->em[8].setFindPL();
    pWork->em[2].setFindPL();
    pWork->em[0].setFindPL();
    pWork->em[7].setGoto(&start_pos0, 12);
    pWork->em[8].setGoto(&start_pos1, 12);
    pWork->em[2].setGoto(&start_pos4, 12);
    pWork->em[0].setGoto(&start_pos5, 12);

    bool is_end0 = false;
    bool is_end1 = false;
    bool is_end2 = false;
    bool is_end3 = false;

    for (;;) {
        if (pWork->em[7].isAlive() && !pWork->em[7].ckGoto()) {
            if (!is_end0) {
                is_end0 = true;
                pWork->em[7].setGoto(&start_pos2, 12);
            } else {
                pWork->em[7].setFindPL();
            }
        }
        if (pWork->em[8].isAlive() && !pWork->em[8].ckGoto()) {
            if (!is_end1) {
                is_end1 = true;
                pWork->em[8].setGoto(&start_pos3, 12);
            } else {
                pWork->em[8].setFindPL();
            }
        }
        if (pWork->em[2].isAlive() && !pWork->em[2].ckGoto()) {
            if (!is_end2) {
                is_end2 = true;
                pWork->em[2].setGoto(&start_pos6, 12);
            } else {
                pWork->em[2].setFindPL();
            }
        }
        if (pWork->em[0].isAlive() && !pWork->em[0].ckGoto()) {
            if (!is_end3) {
                is_end3 = true;
                pWork->em[0].setGoto(&start_pos7, 12);
            } else {
                pWork->em[0].setFindPL();
            }
        }
        if (pWork->em[7].isActive() || pWork->em[8].isActive() || pWork->em[2].isActive() || pWork->em[0].isActive()) {
            SceSleep(1);
        } else {
            break;
        }
    }
    SceSleep(1);
    SceExit();
}

static void enterBack()
{
    if ((u32)SceCountEmAlive(0x10, 0x20) < 4 && Flg_ck(pG->loop_flag, 3)) {
        setBackEm();
    }
    SceExit();
}

static void enterSide()
{
    if ((u32)SceCountEmAlive(0x10, 0x20) < 6 && Flg_ck(pG->loop_flag, 2)) {
        setSideEm();
    }
    SceExit();
}

static void enterGate()
{
    if ((u32)SceCountEmAlive(0x10, 0x20) < 5) {
        setGateEm();
    }
    SceExit();
}

static void setSwitchEm()
{
    if (!RSF_CK(pG->room_no, RSF_SWITCH_EM_SET)) {
        RSF_ON(pG->room_no, RSF_SWITCH_EM_SET);
        u32 num = SceCountEmAlive(0x10, 0x20);
        if (num < 4) {
            R208_EmSetEvent(&pG->em_list[0x20]);
            R208_EmSetEvent(&pG->em_list[0x22]);
            pWork->em[11].setEm(0xD, 2, false, true, true);
        }
        if (num == 1) {
            pWork->em[9].setEm(0x3C, 2, false, true, true);
            pWork->em[10].setEm(0x3D, 2, false, true, true);
        }
    }
}

static void setBackEm()
{
    if (!RSF_CK(pG->room_no, RSF_BACK_EM_SET)) {
        RSF_ON(pG->room_no, RSF_BACK_EM_SET);
    }
}

static void setSideEm()
{
    if (!RSF_CK(pG->room_no, RSF_BACK_EM_SET)) {
        RSF_ON(pG->room_no, RSF_BACK_EM_SET);
    }
}

static void setBridgeEm()
{
    if (!RSF_CK(pG->room_no, RSF_BRIDGE_EM_SET)) {
        RSF_ON(pG->room_no, RSF_BRIDGE_EM_SET);
        pWork->em[22].setEm(0xAA, 2, false, true, true);
        pWork->em[23].setEm(0xAB, 2, false, true, true);
        pWork->em[24].setEm(0xAC, 2, false, true, true);
        pWork->em[25].setEm(0xAD, 2, false, true, true);
        pWork->em[26].setEm(0xAE, 2, false, true, true);
    }
}

/* The two gates open and enemies come out. */
static void setGateEm()
{
    if (!RSF_CK(pG->room_no, RSF_GATE_EM_SET)) {
        cEmBarred* gate0;
        cEmBarred* gate1;

        RSF_ON(pG->room_no, RSF_GATE_EM_SET);
        pWork->em[28].setEm(0x23, 2, false, true, true);
        pWork->em[30].setEm(0x25, 2, false, true, true);
        pWork->em[28].setNoSuspend(true);
        pWork->em[29].setNoSuspend(true);
        pWork->em[30].setNoSuspend(true);
        pWork->em[31].setNoSuspend(true);
        SceEventStart(true);
        RMF_ON(RMF_GATE_EVENT_ON);
        CamCtrl.CutCall(0xA);
        SceSleep(1);
        pWork->em[0].setGoto(&gate_pos1, 12);
        pWork->em[2].setGoto(&gate_pos0, 12);
        pWork->em[1].setGoto(&gate_pos1, 12);
        pWork->em[3].setGoto(&gate_pos0, 12);
        if (getRoomEtcBarred(0xE, &gate0, 1) == 1 && getRoomEtcBarred(0xF, &gate1, 1) == 1) {
            gate0->setOpen(0);
            gate1->setOpen(0);
        }
        for (u32 i = 0; i < 65; i++) {
            if (getRoomEtcBarred(0xE, &gate0, 1) == 1 && getRoomEtcBarred(0xF, &gate1, 1) == 1) {
                gate0->setOpen(0);
                gate1->setOpen(0);
            }
            SceSleep(1);
        }
        CamCtrl.CutCall(0xB);
        for (u32 i = 0; i < 45; i++) {
            if (getRoomEtcBarred(0xE, &gate0, 1) == 1 && getRoomEtcBarred(0xF, &gate1, 1) == 1) {
                gate0->setOpen(0);
                gate1->setOpen(0);
            }
            SceSleep(1);
        }
        while (CamCtrl.IsMotionEnd() == 0) {
            SceSleep(1);
            if (getRoomEtcBarred(0xE, &gate0, 1) == 1 && getRoomEtcBarred(0xF, &gate1, 1) == 1) {
                gate0->setOpen(0);
                gate1->setOpen(0);
            }
        }
        CamCtrl.Comeback(0);
        SceEventEnd(0);
        RMF_OFF(RMF_GATE_EVENT_ON);
        pWork->em[28].setNoSuspend(false);
        pWork->em[29].setNoSuspend(false);
        pWork->em[30].setNoSuspend(false);
        pWork->em[31].setNoSuspend(false);
    }
}

/* The bridge falls down. */
static void bridgeEvent()
{
    RSF_ON(pG->room_no, RSF_GATE_EM_SET);
    SceEventStart(true);
    CamCtrl.CutCall(6);
    SndCall(6, 1, NULL, 0, 0, NULL);
    SmdGetObjPtr(0x4E)->motion.flag |= 8;
    SmdGetObjPtr(0x4E)->setNoSuspend(1);
    RSF_ON(pG->room_no, RSF_BRIDGE_DOWN);
    RMF_ON(RMF_BGM_ON);
    pWork->bridge->setCoord(bridge_pos, SmdGetObjPtr(0x21)->ang);
    Vec pos_old = pPL->pos;
    pPL->setPos(0.0f, -4000.0f, -500.0f);
    bool is_hard = pG->rank >= 7;
    if (is_hard) {
        destroyEms();
        SceSleep(3);
        setBridgeEm();
        pWork->em[22].setNoSuspend(true);
        pWork->em[23].setNoSuspend(true);
        pWork->em[24].setNoSuspend(true);
        pWork->em[25].setNoSuspend(true);
        pWork->em[26].setNoSuspend(true);
    }
    SmdGetObjPtr(0x21)->be_flag |= BE_MOVE;
    float speed = 0.021f;
    while (SmdGetObjPtr(0x21)->ang.x < RAD(120.0f)) {
        SceSleep(1);
        speed += 0.0009f;
        if (speed > 0.065f) {
            speed = 0.065f;
        }
        SmdGetObjPtr(0x21)->ang.x += speed;
    }
    EstSet(NULL, -1, NULL, NULL, 1, 5, 1, 0, NULL, NULL);
    SmdGetObjPtr(0x21)->ang.x = RAD(120.0f);
    pWork->bridge->setCoord(bridge_pos, SmdGetObjPtr(0x21)->ang);
    SceAtSetEnable(3, false);
    while (CamCtrl.IsMotionEnd() == 0) {
        SceSleep(1);
    }
    pPL->setPos(pos_old);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    if (is_hard) {
        pWork->em[22].setNoSuspend(false);
        pWork->em[23].setNoSuspend(false);
        pWork->em[24].setNoSuspend(false);
        pWork->em[25].setNoSuspend(false);
        pWork->em[26].setNoSuspend(false);
    }
    SceExit();
}

static void handleEventEnd()
{
    SmdGetObjPtr(0x4E)->pos.y = 4984.0f;
    SmdGetObjPtr(0x4F)->pos.y = 4000.0f;
    SndStop(pWork->se_handle, 0);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    setSwitchEm();
    SceExit();
}

/* Both switches are down: the handle of the bridge comes up. */
static void handleEvent()
{
    SceEventStart(true);
    CamCtrl.CutCall(8);
    SmdSetTrans(0x4E, 1);
    SmdSetTrans(0x4F, 1);
    SmdGetObjPtr(0x4E)->be_flag |= BE_MOVE;
    SmdGetObjPtr(0x4F)->be_flag |= BE_MOVE;
    SceAtSetEnable(0xD, true);
    SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)lookHandle, NULL, 1);
    SceSetEventCancel(true, (void*)handleEventEnd, NULL, -1, true);
    pWork->se_handle = SndCall(6, 0, &SmdGetObjPtr(0x4E)->pos, 0, 0, NULL);
    for (float y = 2751.0f; y < 4000.0f;) {
        SmdGetObjPtr(0x4E)->pos.y = y + 984.0f;
        SmdGetObjPtr(0x4F)->pos.y = y;
        y += 1249.0f / 60.0f;
        SceSleep(1);
    }
    SceSleep(15);
    while (CamCtrl.IsMotionEnd() == 0) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    handleEventEnd();
}

/* The player turns the handle himself, or Ashley does. */
static void lookHandle()
{
    int sel;

    SceAtSetEnable(2, false);
    if (CheckDoorJumpWithAshley() == 0) {
        sel = 1;
    } else {
        SceMesSet(0, 0, 1, 100, mesBottom());
        sel = SceMesGetSelection();
    }
    if (sel == 1) {
        SceExec(SCE_TASK_ANY, (void*)handleTask, NULL, 4, SCE_PRIORITY_2, NULL);
    } else if (sel == 2) {
        SceExec(SCE_TASK_ANY, (void*)ashleyTask, NULL, 0, SCE_PRIORITY_2, NULL);
    } else {
        SceAtSetEnable(2, true);
    }
    SceExit();
}

/* The player turns the handle and lets the bridge down, the faster the quicker he presses the button. */
static void handleTask()
{
    RMF_ON(RMF_HANDLE_TURNS);

    int power = 0;
    int speed_old = 0;
    int count = 0;

    SmdGetObjPtr(0x4E)->be_flag |= BE_MOVE;
    pWork->handle = SmdGetObjPtr(0x4E);
    pPL->beginEvent(0);
    PlSetHand(1, 0);
    pWork->handle->beginEvent(0);
    pPL->cModel::motionSet(DataAdr(pG->room_data, 31), 3, 0, 5, DataAdr(pG->room_data, 32));
    pWork->handle->motionSet(DataAdr(pG->room_data, 42), 3, 0, 5, DataAdr(pG->room_data, 43));
    CamCtrl.CutCall(9);
    {
        Vec pos = { 500.0f, 4000.0f, -29300.0f };

        pos.y = pPL->pos.y;
        pPL->ang.y = pWork->handle->ang.y - PI / 2.0f;
        setPosAng(pPL, pos, pPL->ang);
    }
    for (;;) {
        if (MotionCheckCrossFrame(&pPL->motion, 0.0f) == 1 || MotionCheckCrossFrame(&pPL->motion, 50.0f) == 1 ||
            MotionCheckCrossFrame(&pPL->motion, 100.0f) == 1) {
            SndCall(6, 0x35, &pPL->pos, 0, 0, NULL);
        }
        if (!(PlGetStatus() & 0x20000) || (Key.trg & 0x40000000)) {
            break;
        }
        count++;
        if (count > 8) {
            count = 8;
            power -= 5;
            if (power < 0) {
                power = 0;
            }
        }
        int speed = power / 20;
        if (speed > 7) {
            speed = 7;
        }
        if (speed != speed_old) {
            u16* seq;
            u32 handle_seq;

            speed_old = speed;
            switch (speed) {
            case 0:
            default:
                seq = (u16*)DataAdr(pG->room_data, 32);
                handle_seq = DataAdr(pG->room_data, 43);
                break;
            case 1:
                seq = (u16*)DataAdr(pG->room_data, 33);
                handle_seq = DataAdr(pG->room_data, 44);
                break;
            case 2:
                seq = (u16*)DataAdr(pG->room_data, 34);
                handle_seq = DataAdr(pG->room_data, 45);
                break;
            case 3:
                seq = (u16*)DataAdr(pG->room_data, 35);
                handle_seq = DataAdr(pG->room_data, 46);
                break;
            case 4:
                seq = (u16*)DataAdr(pG->room_data, 36);
                handle_seq = DataAdr(pG->room_data, 47);
                break;
            case 5:
                seq = (u16*)DataAdr(pG->room_data, 37);
                handle_seq = DataAdr(pG->room_data, 48);
                break;
            case 6:
                seq = (u16*)DataAdr(pG->room_data, 38);
                handle_seq = DataAdr(pG->room_data, 49);
                break;
            case 7:
                seq = (u16*)DataAdr(pG->room_data, 39);
                handle_seq = DataAdr(pG->room_data, 50);
                break;
            }
            float rate = pPL->motion.seq_frame / pPL->motion.seq_max_frame;
            u32 max = *seq;
            u32 frame = (u32)(max * rate) + 1;
            if (frame >= max) {
                frame = 0;
            }
            pPL->cModel::motionSet(DataAdr(pG->room_data, 31), 3, frame, 5, (u32)seq);
            pWork->handle->motionSet(DataAdr(pG->room_data, 42), 3, frame, 5, handle_seq);
        }
        SmdGetObjPtr(0x21)->be_flag |= BE_MOVE;
        pWork->se_time++;
        if (SmdGetObjPtr(0x21)->ang.x < 1.0f) {
            SmdGetObjPtr(0x21)->ang.x += (speed + 1) * 0.00068f;
            pWork->bridge->setCoord(bridge_pos, SmdGetObjPtr(0x21)->ang);
        } else {
            SceExec(SCE_TASK_ANY, (void*)bridgeEvent, NULL, 0, SCE_PRIORITY_2, NULL);
            SceSleep(1);
            break;
        }
        if (Key.trg & 0x10000000000) {
            power += count;
            count = 0;
            if (power > 159) {
                power = 159;
            }
        }
        ActBtn.set(ACTION_TYPE_ROTATE, SCE_PRIORITY_5, NULL, NULL, 2, ActionButton::BTN_A_2, ACTION_FUNC_TYPE_CALL, NULL);
        SceSleep(1);
    }
    pWork->handle->motionPause();
    PlSetHand(0, 0);
    pPL->endEvent(0);
    pWork->handle->endEvent(0);
    if (!RSF_CK(pG->room_no, RSF_BRIDGE_DOWN)) {
        SceAtSetEnable(2, true);
    }
    CamCtrl.Comeback(0);
    RMF_OFF(RMF_HANDLE_TURNS);
    SceExit();
}

cEm* R208_setEm(u32 no)
{
    cEm* ret;

    if ((u32)SceCountEmAlive(0x10, 0x20) < 12) {
        cEm* em = setEm(no, 2, true, true, true);
        pWork->set_em[pWork->set_num].setPtr(em, true);
        pWork->set_num++;
        ret = em;
    } else {
        ret = NULL;
    }
    return ret;
}

cEm* R208_EmSetEvent(EM_LIST* list)
{
    if (pG->em_list_no == 2) {
        cEm* em = EmSetEvent(list);
        pWork->set_em[pWork->set_num].setPtr(em, true);
        pWork->set_num++;
        return em;
    }
    return NULL;
}

static u32 getGuardAlive()
{
    int num = 0;

    for (u32 i = 0; i < pWork->guard_num; i++) {
        if (pWork->guard[i].isActive()) {
            num++;
        }
    }
    return num;
}

static void addGuard()
{
    pWork->guard_num++;
}

/* The enemies who come while Ashley turns the handles; some of them only in the harder games. */
static void guardTask()
{
    Vec pos = { 0.0f, 7000.0f, -54093.0f };
    u32 i = 0;

    for (;;) {
        /* The same flag twice in the game too; 10 is the one of the other door. */
        if (RSF_CK(pG->room_no, RSF_DOOR_OPEN_1) && RSF_CK(pG->room_no, RSF_DOOR_OPEN_1)) {
            break;
        }
        if (i < pWork->guard_num && getGuardAlive() < 2) {
            if (pG->level >= 4 && (i == 3 || i == 5 || i == 7 || i == 9 || i == 11 || i == 13)) {
                i++;
            } else if (pG->rank < 7 && (i == 3 || i == 7)) {
                i++;
            } else if (pG->rank < 4 && (i == 3 || i == 5 || i == 7)) {
                i++;
            } else {
                if (guard_no[i] != -1) {
                    cEm* em = R208_EmSetEvent(&pG->em_list[guard_no[i]]);
                    if (em) {
                        pWork->guard[i].setPtr(em, false);
                        if (i == 0) {
                            pWork->guard[0].setGoto(&pos, 12);
                        } else {
                            pWork->guard[i].setGoto(&pPL->pos, 12);
                        }
                    }
                }
                i++;
            }
        }
        SceSleep(1);
    }
    SceExit();
}

/* Ashley is up there: she goes to the two handles, and enemies come after both. */
static void doorTask()
{
    Vec pos;

    SceAtSetEnable(0xE, false);
    SceAtSetEnable(0x16, false);
    throwEvent();
    RSF_ON(pG->room_no, RSF_ASHLEY_UP);
    SceExec(SCE_TASK_ANY, (void*)guardTask, NULL, 0, SCE_PRIORITY_2, NULL);
    R208_setEm(0x16);
    R208_setEm(0x19);
    R208_setEm(0x17);
    R208_setEm(0x18);
    pWork->high_max = 4;
    pWork->field_0x4c4 = 2;
    addGuard();

    Vec pos0 = { 15838.0f, 10007.0f, -51919.0f };
    Vec pos1 = { -15838.0f, 10007.0f, -51919.0f };

    if (RMF_CK(RMF_AT_DOOR_0)) {
        pos = pos0;
    } else {
        pos = pos1;
    }
    SubCharMoveTo(pos.x, pos.y, pos.z, 193.0f, 0);
    SceSleep(1);
    for (;;) {
        Vec d;

        if (RMF_CK(RMF_AT_DOOR_0)) {
            pos = pos0;
        } else {
            pos = pos1;
        }
        PSVECSubtract(&pSUB->pos, &pos, &d);
        if (PSVECMag(&d) < 500.0f) {
            if (SubCharGetStatus() & 1) {
                SetSubAux(ashleyHandle, NULL);
            }
        } else if (SubCharGetStatus() & 1) {
            if (RMF_CK(RMF_AT_DOOR_0)) {
                pos = pos0;
            } else {
                pos = pos1;
            }
            SubCharMoveTo(pos.x, pos.y, pos.z, 193.0f, 0);
        }
        if (RMF_CK(RMF_DOOR_DONE_1) && RMF_CK(RMF_DOOR_DONE_0)) {
            SceAtSetEnable(0x1D, false);
            SceAtSetEnable(0x1E, false);
            break;
        }
        if (pWork->door_time[0] == 1) {
            pWork->door_time[0] = 2;
            RMF_ON(RMF_GUARD_SEND_0);
            addGuard();
            if (pG->rank >= 7) {
                addGuard();
            }
        }
        if (pWork->door_time[0] == 300) {
            pWork->door_time[0] = 301;
            addGuard();
        }
        if (pWork->door_time[0] == 600) {
            pWork->door_time[0] = 601;
            RMF_ON(RMF_GUARD_SEND_1);
            addGuard();
        }
        if (pWork->door_time[0] == 750) {
            pWork->door_time[0] = 751;
            if (pG->rank >= 7) {
                addGuard();
            }
        }
        if (pWork->door_time[0] == 1020) {
            pWork->door_time[0] = 1021;
            addGuard();
        }
        if (pWork->door_time[1] == 1) {
            pWork->door_time[1] = 2;
            RMF_ON(RMF_GUARD_SEND_2);
            if (pG->rank >= 7) {
                addGuard();
            }
            addGuard();
        }
        if (pWork->door_time[1] == 300) {
            pWork->door_time[1] = 301;
            addGuard();
        }
        if (pWork->door_time[1] == 600) {
            pWork->door_time[1] = 601;
            RMF_ON(RMF_GUARD_SEND_3);
            addGuard();
        }
        if (pWork->door_time[1] == 750) {
            pWork->door_time[1] = 751;
            if (pG->rank >= 7) {
                addGuard();
            }
        }
        if (pWork->door_time[1] == 1020) {
            pWork->door_time[1] = 1021;
            addGuard();
        }
        if (pWork->set_wait == 0) {
            if ((u32)countHighEm(0x10, 0x20) < pWork->high_max) {
                if (RMF_CK(RMF_GUARD_SEND_0)) {
                    cEm10* em = (cEm10*)R208_EmSetEvent(&pG->em_list[0x19]);
                    if (RMF_CK(RMF_DOOR_DONE_1) && em) {
                        em->setGoto(&pSUB->pos, 12);
                    }
                    RMF_OFF(RMF_GUARD_SEND_0);
                    pWork->set_wait = 60;
                } else if (RMF_CK(RMF_GUARD_SEND_1)) {
                    R208_EmSetEvent(&pG->em_list[0xB0]);
                    RMF_OFF(RMF_GUARD_SEND_1);
                    pWork->set_wait = 60;
                } else if (RMF_CK(RMF_GUARD_SEND_2)) {
                    cEm10* em = (cEm10*)R208_EmSetEvent(&pG->em_list[0xB]);
                    if (RMF_CK(RMF_DOOR_DONE_0) && em) {
                        em->setGoto(&pSUB->pos, 12);
                    }
                    RMF_OFF(RMF_GUARD_SEND_2);
                    pWork->set_wait = 60;
                } else if (RMF_CK(RMF_GUARD_SEND_3)) {
                    R208_EmSetEvent(&pG->em_list[0x1A]);
                    RMF_OFF(RMF_GUARD_SEND_3);
                    pWork->set_wait = 60;
                }
            }
        } else {
            pWork->set_wait--;
        }
        SceSleep(1);
    }
    SceExit();
}

/* The player helps Ashley up. */
static void throwEvent()
{
    if (pSUB) {
        Vec pos;
        Vec pos_up;
        float ang_y;

        SndStrReq(1, 0x31, 0x80000003, 0, 0, 0.0f);
        SceEventStart(false);
        SubCharCtrl(SCC_MODE_EVENT, 0);
        pPL->setNoSuspend(1);
        pSUB->setNoSuspend(1);
        if (pPL->pos.x > 0.0f) {
            pos.x = 8842.0f;
            pos.y = 7000.0f;
            pos.z = -60554.0f;
            ang_y = PI / 2.0f;
            pos_up.x = 10148.0f;
            pos_up.y = 10000.0f;
            pos_up.z = -61054.0f;
            RMF_ON(RMF_AT_DOOR_0);
        } else {
            pos.x = -8842.0f;
            pos.y = 7000.0f;
            pos.z = -60554.0f;
            ang_y = -PI / 2.0f;
            pos_up.x = -10148.0f;
            pos_up.y = 10000.0f;
            pos_up.z = -61054.0f;
            RMF_OFF(RMF_AT_DOOR_0);
        }

        Vec pl_add = { 0.0f, 0.0f, -532.5f };
        Vec sub_add = { 100.49f, 0.0f, -474.38f };
        Vec ang = { 0.0f, -ang_y, 0.0f };
        Vec pl_pos;
        Vec sub_pos;
        Mtx mat;

        low_RotMatrix(mat, ang);
        TransMatrix(mat, pos);
        PSMTXMultVec(mat, &pl_add, &pl_pos);
        setPosAng(pPL, pl_pos, ang_y);
        low_RotMatrix(mat, pPL->ang);
        TransMatrix(mat, pl_pos);
        PSMTXMultVec(mat, &sub_add, &sub_pos);
        setPosAng(pSUB, sub_pos, pPL->ang);
        pPL->cModel::motionSet(DataAdr(pG->room_data, 52), 10, 0, 1, 0);
        pSUB->cModel::motionSet(DataAdr(pG->room_data, 53), 10, 0, 1, 0);
        pSUB->be_flag |= BE_CLOTH_RESET;

        u32 max = (u32)MotionGetMaxFrame(&pSUB->motion);
        int frame = 0;

        for (u32 i = 0; i < max - 70; i++) {
            if (pG->sub_costume == 2) {
                if (frame == 21) {
                    SndCall(8, 0x4B, &pSUB->pos, pSUB->id, 0, NULL);
                }
                if (frame == 42) {
                    SndCall(8, 0x43, &pSUB->pos, pSUB->id, 0, NULL);
                }
                if (frame == 62) {
                    SndCall(8, 0x43, &pSUB->pos, pSUB->id, 0, NULL);
                }
                if (frame == 162) {
                    SndCall(8, 0x4B, &pSUB->pos, pSUB->id, 0, NULL);
                }
                if (frame == 191) {
                    SndCall(8, 0x4B, &pSUB->pos, pSUB->id, 0, NULL);
                }
                if (frame == 224) {
                    SndCall(8, 0x4B, &pSUB->pos, pSUB->id, 0, NULL);
                }
                if (frame == 242) {
                    SndCall(8, 0x43, &pSUB->pos, pSUB->id, 0, NULL);
                }
                if (frame == 259) {
                    SndCall(8, 0x43, &pSUB->pos, pSUB->id, 0, NULL);
                }
                if (frame == 274) {
                    SndCall(8, 0x43, &pSUB->pos, pSUB->id, 0, NULL);
                }
                frame++;
            }
            SceSleep(1);
        }
        SndCall(6, 5, NULL, 0, 0, NULL);
        SceMesSet(1, 0xA0, 1, 100, mesBottom());
        destroyEms();
        SceSleep(25);
        CamCtrl.Comeback(0);
        pPL->setNoSuspend(0);
        pSUB->setNoSuspend(0);
        setPosAng(pSUB, pos_up, pPL->ang);
        SubCharCtrl(SCC_MODE_FOLLOW, 0);
        SceEventEnd(0);
        SubCharIgnorePants(240);
    }
}

/* The music plays while an enemy sees the player, or until both doors are open. */
static void moveBgm()
{
    if (SceCkFindPL(NULL) == 1 || RMF_CK(RMF_BGM_ON)) {
        if (!RSF_CK(pG->room_no, RSF_DOORS_OPEN)) {
            if (RSF_CK(pG->room_no, RSF_ASHLEY_UP)) {
                if (pWork->is_changed == 0 && pWork->is_str == 1) {
                    SndRoomStrStop(3);
                    SndBgmTblSet(0x208, 1);
                    pWork->is_str = 0;
                }
                if (pWork->is_str == 0) {
                    SndRoomStrStart(1, 0, true);
                    pWork->is_str = 1;
                    pWork->is_changed = 1;
                }
            } else if (pWork->is_str == 0) {
                SndRoomStrStart(1, 0, true);
                pWork->is_str = 1;
            }
        }
    } else if (pWork->is_str == 1) {
        SndRoomStrStop(3);
        pWork->is_str = 0;
    }
}

static void door0EventEnd()
{
    SmdGetObjPtr(0x57)->pos.y = 5400.0f;
    SndStop(pWork->se_door[0], 0);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos_zero, &pos_zero, 1);
    EatMgr.create(DataAdr(pG->room_data, 5), 0, &pos_zero, &pos_zero, 5);
    EffectEspDelete(1, 2, NULL, NULL);
    EffectEspgenDelete(1, 2, NULL);
    EffectEfmDelete(1, 2, NULL);
    SceExit();
}

static void door0Event()
{
    RSF_ON(pG->room_no, RSF_DOOR_OPEN_0);
    SceEventStart(true);
    CamCtrl.CutCall(0xE);
    EstSet(NULL, -1, NULL, NULL, 1, 3, 1, 2, NULL, NULL);

    int time = 0;

    SceSetEventCancel(true, (void*)door0EventEnd, NULL, -1, true);
    for (float y = 2900.0f; y < 5400.0f;) {
        SmdGetObjPtr(0x57)->pos.y = y;
        y += 2500.0f / 60.0f;
        SceSleep(1);
        time++;
        if (time == 32) {
            pWork->se_door[0] = SndCall(6, 3, &SmdGetObjPtr(0x57)->pos, 0, 0, NULL);
        }
    }
    while (CamCtrl.IsMotionEnd() == 0) {
        SceSleep(1);
    }
    SceSleep(30);
    SceSetEventCancel(false, NULL, NULL, -1, true);
    door0EventEnd();
}

static void door1EventEnd()
{
    SmdGetObjPtr(0x58)->pos.y = 5400.0f;
    SndStop(pWork->se_door[1], 0);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SatMgr.create(DataAdr(pG->room_data, 5), 0, &pos_zero, &pos_zero, 2);
    EatMgr.create(DataAdr(pG->room_data, 5), 0, &pos_zero, &pos_zero, 4);
    EffectEspDelete(1, 2, NULL, NULL);
    EffectEspgenDelete(1, 2, NULL);
    EffectEfmDelete(1, 2, NULL);
    SceExit();
}

static void door1Event()
{
    RSF_ON(pG->room_no, RSF_DOOR_OPEN_1);
    SceEventStart(true);
    EstSet(NULL, -1, NULL, NULL, 1, 4, 1, 2, NULL, NULL);
    CamCtrl.CutCall(0xE);

    cObj* door = SmdGetObjPtr(0x58);
    float y = 2900.0f;
    door->pos.y = y;
    int time = 0;

    SceSetEventCancel(true, (void*)door1EventEnd, NULL, -1, true);
    while (y < 5400.0f) {
        SmdGetObjPtr(0x58)->pos.y = y;
        y += 2500.0f / 60.0f;
        SceSleep(1);
        time++;
        if (time == 32) {
            pWork->se_door[1] = SndCall(6, 3, &SmdGetObjPtr(0x58)->pos, 0, 0, NULL);
        }
    }
    while (CamCtrl.IsMotionEnd() == 0) {
        SceSleep(1);
    }
    SceSleep(30);
    SceSetEventCancel(false, NULL, NULL, -1, true);
    door1EventEnd();
}

/* Ashley goes to the handle of the bridge and turns it. */
static void ashleyTask()
{
    bool is_there = false;

    if (pSUB) {
        Vec pos = { 447.0f, 4000.0f, -29225.0f };

        RMF_ON(RMF_AT_BRIDGE);
        for (;;) {
            Vec d;

            PSVECSubtract(&pSUB->pos, &pos, &d);
            float dis = PSVECMag(&d);
            if (RSF_CK(pG->room_no, RSF_BRIDGE_DOWN)) {
                break;
            }
            if (dis < 500.0f) {
                if (SubCharGetStatus() & 1) {
                    is_there = true;
                    SetSubAux(ashleyHandle, NULL);
                }
                SceSleep(1);
                continue;
            } else if (!(SubCharGetStatus() & 0x1000000)) {
                if (is_there) {
                    SubCharCtrl(SCC_MODE_FOLLOW, 0);
                    break;
                }
                SubCharMoveTo(pos.x, pos.y, pos.z, 193.0f, 0);
            }
            SceSleep(1);
        }
        RMF_OFF(RMF_AT_BRIDGE);
    }
    if (!RSF_CK(pG->room_no, RSF_BRIDGE_DOWN)) {
        SceAtSetEnable(2, true);
    }
    SceExit();
}

static void saveGame()
{
    RSF_ON(pG->room_no, RSF_SAVED);
    GameSave.save(pSaveData, -1);
    SceExit();
}

/* Removes all enemies but those who carry somebody away. */
static void destroyEms()
{
    int i;

    for (i = 0; i < R208_EM_MAX; i++) {
        if (pWork->em[i].isAlive() && pWork->em[i].getPtr()) {
            if (((cEm10*)pWork->em[i].getPtr())->ckTakeAway() != 1) {
                pWork->em[i].destroy();
            }
        }
    }
    for (i = 0; i < R208_SET_MAX; i++) {
        if (pWork->set_em[i].isAlive() && pWork->set_em[i].getPtr()) {
            if (((cEm10*)pWork->set_em[i].getPtr())->ckTakeAway() != 1) {
                pWork->set_em[i].destroy();
            }
        }
    }
}

/* How many enemies are on the upper floor */
static int countHighEm(int id, int id_end)
{
    int count = 0;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* em = EmMgr.fastAt(i);
        if (id_end == -1) {
            id_end = id;
        }
        if (em->id >= id && em->id <= id_end) {
            if (SceCheckEmAlive(em) == 1) {
                if (em->pos.y >= 9000.0f) {
                    count++;
                }
            }
        }
    }
    return count;
}
