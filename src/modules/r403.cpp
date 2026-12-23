/* Room 403: a place of The Mercenaries, with a rope */
#include "noname.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "atari_info.h"
#include "em10.h"
#include "em_set.h"
#include "em_window.h"
#include "em_wrap.h"
#include "event.h"
#include "global.h"
#include "libc.h"
#include "main_mem.h"
#include "mercenaries.h"
#include "model.h"
#include "motion.h"
#include "obj13.h"
#include "pl_sub.h"
#include "pl_wep.h"
#include "player.h"
#include "ps2snd.h"
#include "rnd.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"

/* What the game remembers of this room. */
enum R403_SAVE_FLAG {
    RSF_BOX0_OPEN = 4,
    RSF_BOX1_OPEN = 5,
    RSF_BOX2_OPEN = 6,
};

/* What holds until the player leaves. */
enum R403_ROOM_FLAG {
    RMF_EM_COUNTED = 0,
    RMF_STRONG1_SET = 1,             /* 20 are dead */
    RMF_STRONG2_SET = 2,             /* 45 are dead */
    RMF_OBJ_HIDDEN = 3,              /* what stands between the camera and the player */
};

struct R403_WORK {
    cObj* rope;                      /* 0x00 */
    u32 em_num;                      /* 0x04: enemies in the room now */
    u8 field_0x08[0x4];              /* 0x08 */
    u32 em_total;                    /* 0x0C: all that have come */
    u32 delete_time;                 /* 0x10: frames since the last deleteEnemies */
    u8 field_0x14[0x1C];             /* 0x14 */
    u32 em_max;                      /* 0x30: so many at the same time */
};

static R403_WORK* pWork;

static Vec start_pos[3] = {
    { 31558.0f, 8314.0f, 38823.0f }, { 49963.0f, 20536.0f, 17277.0f }, { 51563.0f, 11411.0f, -5610.0f }
};
static Vec start_ang[3] = { { 0.0f, 2.345f, 0.0f }, { 0.0f, -0.9f, 0.0f }, { 0.0f, 1.25f, 0.0f } };

static void openBox(int no);
static void setOpenedBox(int no);
static void slideRope();
static void setLadder(u32 no);

void R403Init()
{
    pWork = (R403_WORK*)mem_calloc(sizeof(R403_WORK), NULL, 0, true, 13, 16);
    pWork->em_max = 8;
    STA_ON(STATUS_FLAG_53);
    setLadder(0);
    setLadder(0x1D);

    cEmWindow* window;
    if (getRoomEtcWindow(0x1E, &window, 1)) {
        window->SetBreakModel();
        window->be_flag &= ~BE_TRANS;
    }
    EvtMgr.SetEmWindowFcv(DataAdr(pG->room_data, 54), DataAdr(pG->room_data, 55), DataAdr(pG->room_data, 56));
    {
        Vec pos = { 0.0f, 0.0f, 0.0f };
        Vec ang = { 0.0f, 0.0f, 0.0f };
        pWork->rope = SetObjSmd(DataAdr(pG->room_data, 42), DataAdr(pG->room_data, 43), pos, ang, 0x10, true);
    }
    if (pG->pl_type == 2) {
        pWork->rope->motionSet(DataAdr(pG->room_data, 45), 0, 0, 1, 0);
    } else {
        pWork->rope->motionSet(DataAdr(pG->room_data, 44), 0, 0, 1, 0);
    }
    pWork->rope->motion.seq_speed = 0.0f;
    pWork->rope->be_flag |= BE_NO_CLIP;
    pWork->rope->setNoSuspend(0);
    SceAtDataSet_exec(0xB, SCE_LEVEL_ANY, 0, (void*)slideRope, NULL, 1);

    MercSysInitWork init;
    memset(&init, 0, sizeof(init));
    u8 no = Rnd() % 3;
    init.pos = start_pos[no];
    init.ang = start_ang[no];
    init.field_0x20 = 0;
    init.camera_motion = (void*)DataAdr(pG->room_data, 46);
    init.field_0x28 = 30000;
    init.start_mes = 1;
    init.extra_mes = 12;
    init.all_extra_mes = 13;
    init.field_0x60 = 14;
    init.player_mes[0] = 2;
    init.player_mes[1] = 3;
    init.player_mes[2] = 4;
    init.player_mes[3] = 5;
    init.player_mes[4] = 6;
    init.get_mes[0] = 7;
    init.get_mes[1] = 8;
    init.get_mes[2] = 9;
    init.get_mes[3] = 10;
    init.complete_mes = 11;

    u8 em_no[3][8] = {
        { 0x01, 0x02, 0x03, 0x04, 0x05, 0x11, 0x17, 0x1D },
        { 0x8D, 0x8E, 0x8F, 0x91, 0x92, 0x93, 0x94, 0x95 },
        { 0x97, 0x98, 0x99, 0x9A, 0x9B, 0x9C, 0x9D, 0x9E }
    };
    cEmWrap em;
    int num[3] = { 7, 8, 8 };
    for (int i = 0; i < num[no]; i++) {
        em.setPtr(setEm(em_no[no][i], -1, true, true, true), true);
        em.setFindPL();
        em.setCharacter(0);
    }
    MercSysInitRoom(&init);
    SceSetItemEvent(0x2A, 0x80, RSF_BOX0_OPEN, -1, (void*)openBox, (void*)setOpenedBox, (void*)0x15, false);
    SceSetItemEvent(0x2B, 0x82, RSF_BOX1_OPEN, -1, (void*)openBox, (void*)setOpenedBox, (void*)0x14, false);
    SceSetItemEvent(0x2C, 0x83, RSF_BOX2_OPEN, -1, (void*)openBox, (void*)setOpenedBox, (void*)0x17, false);
}

static void openBox(int no)
{
    OpenBoxMain(OPEN_BOX_PARTS_X_MINUS, false, 0x5B, no, -1, -1);
}

static void setOpenedBox(int no)
{
    OpenBoxMain(OPEN_BOX_PARTS_X_MINUS, true, -1, no, -1, -1);
    SceExit();
}

/* An enemy comes and runs to the player; 1 = he did. */
static int setEnemy(u32 no, int limit)
{
    if (limit == 1 && pWork->em_num >= pWork->em_max) {
        return 0;
    }
    if (pG->em_list[no].flag & 0x2) {
        return 0;
    }
    if (PlGetStatus() & 0x40000) {
        return 0;
    }

    cEmWrap em;
    em.setEm(no, -1, true, true, true);
    if (Rnd() / 10 & 1) {
        em.setCharacter(6);
    } else {
        em.setCharacter(0);
    }
    em.setGoto(&pPL->pos, 0xF);
    pWork->em_total++;
    pWork->em_num++;
    return 1;
}

static void setEnemies0()
{
    setEnemy(6, 1);
    setEnemy(7, 1);
    setEnemy(8, 1);
    setEnemy(9, 1);
    setEnemy(0xA, 1);
}

static void setEnemies1()
{
    setEnemy(0xC, 1);
    setEnemy(0xD, 1);
    setEnemy(0xE, 1);
    setEnemy(0xF, 1);
    setEnemy(0x10, 1);
}

static void setEnemies2()
{
    setEnemy(0x12, 1);
    setEnemy(0x13, 1);
    setEnemy(0x14, 1);
    setEnemy(0x15, 1);
    setEnemy(0x16, 1);
}

static void setEnemies3()
{
    setEnemy(0x18, 1);
    setEnemy(0x19, 1);
    setEnemy(0x1A, 1);
    setEnemy(0x1B, 1);
    setEnemy(0x1C, 1);
}

static void setEnemies4()
{
    setEnemy(0x1E, 1);
    setEnemy(0x1F, 1);
    setEnemy(0x20, 1);
    setEnemy(0x21, 1);
    setEnemy(0x22, 1);
}

static void setEnemies5()
{
    setEnemy(0x24, 1);
    setEnemy(0x25, 1);
    setEnemy(0x26, 1);
    setEnemy(0x27, 1);
    setEnemy(0x28, 1);
}

static void setEnemies6()
{
    setEnemy(0x2A, 1);
    setEnemy(0x2B, 1);
    setEnemy(0x2C, 1);
    setEnemy(0x2D, 1);
    setEnemy(0x2E, 1);
}

static void setEnemies7()
{
    setEnemy(0x30, 1);
    setEnemy(0x31, 1);
    setEnemy(0x32, 1);
}

static void setEnemies8()
{
    setEnemy(0x34, 1);
    setEnemy(0x35, 1);
    setEnemy(0x36, 1);
    setEnemy(0x37, 1);
    setEnemy(0x38, 1);
}

static void setEnemies9()
{
    setEnemy(0x3A, 1);
    setEnemy(0x3B, 1);
    setEnemy(0x3C, 1);
    setEnemy(0x3D, 1);
    setEnemy(0x3E, 1);
}

static void setEnemies10()
{
    setEnemy(0x40, 1);
    setEnemy(0x40, 1);
    setEnemy(0x42, 1);
    setEnemy(0x43, 1);
}

static void setEnemies11()
{
    setEnemy(0x46, 1);
    setEnemy(0x47, 1);
    setEnemy(0x48, 1);
    setEnemy(0x49, 1);
    setEnemy(0x4A, 1);
}

static void setEnemies12()
{
    setEnemy(0x4C, 1);
    setEnemy(0x4D, 1);
    setEnemy(0x4E, 1);
    setEnemy(0x4F, 1);
    setEnemy(0x50, 1);
}

static void setEnemies13()
{
    setEnemy(0x52, 1);
    setEnemy(0x53, 1);
    setEnemy(0x54, 1);
    setEnemy(0x55, 1);
}

static void setEnemies14()
{
    setEnemy(0x58, 1);
    setEnemy(0x59, 1);
    setEnemy(0x5A, 1);
    setEnemy(0x5B, 1);
    setEnemy(0x5C, 1);
}

static void setEnemies15()
{
    setEnemy(0x5E, 1);
    setEnemy(0x5F, 1);
    setEnemy(0x60, 1);
    setEnemy(0x61, 1);
    setEnemy(0x62, 1);
}

static void setEnemies16()
{
    setEnemy(0x83, 1);
    setEnemy(0x84, 1);
    setEnemy(0x85, 1);
    setEnemy(0x86, 1);
    setEnemy(0x87, 1);
}

static void setEnemies17()
{
    setEnemy(0x6A, 1);
    setEnemy(0x6B, 1);
    setEnemy(0x6C, 1);
    setEnemy(0x6D, 1);
    setEnemy(0x6E, 1);
    setEnemy(0x6F, 1);
}

static void setEnemies18()
{
    setEnemy(0x64, 1);
    setEnemy(0x65, 1);
    setEnemy(0x66, 1);
    setEnemy(0x67, 1);
}

static void setEnemies19()
{
    setEnemy(0x71, 1);
    setEnemy(0x72, 1);
    setEnemy(0x73, 1);
    setEnemy(0x74, 1);
    setEnemy(0x75, 1);
}

static void setEnemies20()
{
    setEnemy(0x77, 1);
    setEnemy(0x78, 1);
    setEnemy(0x79, 1);
    setEnemy(0x7A, 1);
}

static void setEnemies21()
{
    setEnemy(0x7C, 1);
    setEnemy(0x7D, 1);
    setEnemy(0x7E, 1);
    setEnemy(0x7F, 1);
    setEnemy(0x80, 1);
    setEnemy(0x81, 1);
}

/* Those who are far away and out of sight make room for others. */
static void deleteEnemies()
{
    int id = 0x10;
    int id_end = 0x20;

    for (u32 i = 0; i < EmMgr.getArrayNum(); i++) {
        cEm* em = EmMgr.fastAt(i);
        if (id_end == -1) {
            id_end = id;
        }
        if (em->id >= id && em->id <= id_end) {
            if (em->isAlive() == 1) {
                if (((cEm10*)em)->ckResetEnable()) {
                    EmMgr.destroy(em);
                }
            }
        }
    }
}

/* A strong enemy: he comes at the place that is farther from the player, also when he was dead. */
static void resetEnemy(u32 no)
{
    pG->em_list[no].flag &= ~0x2;
    ClearEmDie(no);

    cEmWrap em;
    em.setEm(no, -1, true, true, true);
    if (em.isActive()) {
        em.setFindPL();
    }

    EM_LIST* list;
    if (Flg_ck(pG->loop_flag, 32)) {
        list = &pG->em_list[0x89];
    } else {
        list = &pG->em_list[0x8A];
    }
    Vec pos;
    pos.x = list->pos_x * 10.0f;
    pos.y = list->pos_y * 10.0f;
    pos.z = list->pos_z * 10.0f;
    float ang_y = list->ang_y * 360 / 32768;
    em.setPos(pos);
    Vec ang;
    ang.x = 0.0f;
    ang.y = ang_y;
    ang.z = 0.0f;
    em.setAng(ang);
}

void R403Main()
{
    if (Flg_ck(pG->loop_flag, 0) || Flg_ck(pG->loop_flag, 3) || Flg_ck(pG->loop_flag, 16) || Flg_ck(pG->loop_flag, 17) ||
        Flg_ck(pG->loop_flag, 19) || Flg_ck(pG->loop_flag, 21)) {
        pWork->em_max = 7;
    } else {
        pWork->em_max = 8;
    }
    if (!STA_CK(STATUS_FLAG_13)) {
        if (pWork->delete_time == 1 && !RMF_CK(RMF_EM_COUNTED)) {
            pWork->em_total = pWork->em_num;
            RMF_ON(RMF_EM_COUNTED);
        }
        pWork->delete_time++;
        if (pWork->delete_time > 300) {
            pWork->delete_time = 1;
            deleteEnemies();
        }
        pWork->em_num = SceCountEmAlive(0x10, 0x20);

        bool strong = false;
        int strong_no = 0;
        if (pWork->em_total != 0) {
            if (!RMF_CK(RMF_STRONG1_SET) && pWork->em_total - pWork->em_num >= 20) {
                strong = true;
                strong_no = 1;
            }
            if (!RMF_CK(RMF_STRONG2_SET) && pWork->em_total - pWork->em_num >= 45) {
                strong = true;
                strong_no = 2;
            }
        }
        if (strong) {
            if (pWork->em_num <= pWork->em_max - 1) {
                if (strong_no == 1) {
                    if (!RMF_CK(RMF_STRONG1_SET)) {
                        RMF_ON(RMF_STRONG1_SET);
                        resetEnemy(0x89);
                    }
                } else {
                    if (!RMF_CK(RMF_STRONG2_SET)) {
                        RMF_ON(RMF_STRONG2_SET);
                        resetEnemy(0x8A);
                    }
                }
            }
        } else {
            if (Flg_ck(pG->loop_flag, 0)) {
                setEnemies0();
            }
            if (Flg_ck(pG->loop_flag, 1)) {
                setEnemies1();
            }
            if (Flg_ck(pG->loop_flag, 2)) {
                setEnemies2();
            }
            if (Flg_ck(pG->loop_flag, 3)) {
                setEnemies3();
            }
            if (Flg_ck(pG->loop_flag, 4)) {
                setEnemies4();
            }
            if (Flg_ck(pG->loop_flag, 5)) {
                setEnemies5();
            }
            if (Flg_ck(pG->loop_flag, 6)) {
                setEnemies6();
            }
            if (Flg_ck(pG->loop_flag, 7)) {
                setEnemies7();
            }
            if (Flg_ck(pG->loop_flag, 8)) {
                setEnemies8();
            }
            if (Flg_ck(pG->loop_flag, 9)) {
                setEnemies9();
            }
            if (Flg_ck(pG->loop_flag, 10)) {
                setEnemies10();
            }
            if (Flg_ck(pG->loop_flag, 11)) {
                setEnemies11();
            }
            if (Flg_ck(pG->loop_flag, 12)) {
                setEnemies12();
            }
            if (Flg_ck(pG->loop_flag, 13)) {
                setEnemies13();
            }
            if (Flg_ck(pG->loop_flag, 14)) {
                setEnemies14();
            }
            if (Flg_ck(pG->loop_flag, 15)) {
                setEnemies15();
            }
            if (Flg_ck(pG->loop_flag, 16)) {
                setEnemies16();
            }
            if (Flg_ck(pG->loop_flag, 17)) {
                setEnemies17();
            }
            if (Flg_ck(pG->loop_flag, 18)) {
                setEnemies18();
            }
            if (Flg_ck(pG->loop_flag, 19)) {
                setEnemies19();
            }
            if (Flg_ck(pG->loop_flag, 20)) {
                setEnemies20();
            }
            if (Flg_ck(pG->loop_flag, 21)) {
                setEnemies21();
            }
        }
    }
    if (Flg_ck(pG->loop_flag, 22)) {
        if (!RMF_CK(RMF_OBJ_HIDDEN)) {
            RMF_ON(RMF_OBJ_HIDDEN);
            SmdSetTrans(0x96, 0);
            SmdSetTrans(0x97, 0);
            SmdSetTrans(0x98, 0);
            SmdSetTrans(0x99, 0);
            SmdSetTrans(0x9A, 0);
            SmdSetTrans(0x9B, 0);
            SmdSetTrans(0x9C, 0);
            SmdSetTrans(0x9D, 0);
            SmdSetTrans(0x9E, 0);
            SmdSetTrans(0x9F, 0);
            SmdSetTrans(0xA0, 0);
            SmdSetTrans(0xA1, 0);
            SmdSetTrans(0xA2, 0);
        }
    } else {
        if (RMF_CK(RMF_OBJ_HIDDEN)) {
            RMF_OFF(RMF_OBJ_HIDDEN);
            SmdSetTrans(0x96, 1);
            SmdSetTrans(0x97, 1);
            SmdSetTrans(0x98, 1);
            SmdSetTrans(0x99, 1);
            SmdSetTrans(0x9A, 1);
            SmdSetTrans(0x9B, 1);
            SmdSetTrans(0x9C, 1);
            SmdSetTrans(0x9D, 1);
            SmdSetTrans(0x9E, 1);
            SmdSetTrans(0x9F, 1);
            SmdSetTrans(0xA0, 1);
            SmdSetTrans(0xA1, 1);
            SmdSetTrans(0xA2, 1);
        }
    }
}

/* The player slides down the rope and hits those he meets. */
static void slideRope()
{
    cPlayer* pl = pPL;

    pl->beginAction();
    pPL->atari_info.offSca();
    pPL->atari_info.offOba();
    pPL->atari_info.setPriority(cAtariInfo::PRIORITY_1);
    pPL->dmg_info.set(0, 0x80);
    pl->be_flag &= ~BE_FOOT_SHADOW;
    pl->setRightHand(1);
    pl->wep->setTrans(false, 0);
    PlSetHand(1, 0);
    if (pG->pl_type == 2) {
        pPL->setPos(58241.0f, 16600.2f, -11855.78f);
        pPL->setAng(0.0f, -0.18653207f, 0.0f);
        pPL->cModel::motionSet(DataAdr(pG->room_data, 41), 0, 0, 0x201, 0);
        pWork->rope->motionSet(DataAdr(pG->room_data, 45), 0, 0, 1, 0);
    } else {
        pPL->setPos(58200.0f, 16588.34f, -11855.78f);
        pPL->setAng(0.0f, 0.0f, 0.0f);
        pPL->cModel::motionSet(DataAdr(pG->room_data, 40), 0, 0, 0x201, 0);
        pWork->rope->motionSet(DataAdr(pG->room_data, 44), 0, 0, 1, 0);
    }
    pWork->rope->motion.seq_speed = 1.0f;
    SndCall(6, 0x18, NULL, 0, 0, NULL);
    u32 frame_num = (u32)MotionGetMaxFrame(&pPL->motion);
    for (u32 i = 0; i < frame_num; i++) {
        if (i > 60 && i < frame_num - 30) {
            PlWepHitCheck2(NULL, &pPL->pos, &pPL->pos, WEP_HAND_GRE, 2, 1500.0f);
        }
        SceSleep(1);
        if (i == 80) {
            SndCall(6, 0x19, NULL, 0, 0, NULL);
        }
    }
    PlSetHand(0, 0);
    pl->setRightHand(1);
    pl->wep->setTrans(true, 0);
    pl->endAction(5);
    pPL->dmg_info.clear();
    pPL->atari_info.onSca();
    pPL->atari_info.onOba();
    pPL->atari_info.setPriority(cAtariInfo::PRIORITY_0);
    pl->be_flag |= BE_FOOT_SHADOW;
    SceExit();
}

/* Ada has motions of her own on a ladder. */
static void setLadder(u32 no)
{
    cObjLadder* ladder;
    u32 das;

    if (getRoomEtcLadder(no, &ladder, 1) && pG->pl_type == 2 && EtcGetDasAddr(6, &das)) {
        u32 motion[20];

        motion[0] = DataAdr(pG->room_data, 47);
        motion[1] = DataAdr(pG->room_data, 48);
        motion[2] = DataAdr(pG->room_data, 49);
        motion[3] = DataAdr(pG->room_data, 50);
        motion[4] = DataAdr(pG->room_data, 51);
        motion[5] = DataAdr(pG->room_data, 52);
        motion[6] = GetEtcAddr(das, "et06000.fcv");
        motion[7] = GetEtcAddr(das, "et06001.fcv");
        motion[8] = GetEtcAddr(das, "et06002.fcv");
        motion[9] = DataAdr(pG->room_data, 53);
        motion[10] = GetEtcAddr(das, "et06003.fcv");
        motion[11] = GetEtcAddr(das, "et060000.seq");
        motion[12] = GetEtcAddr(das, "et060010.seq");
        motion[13] = GetEtcAddr(das, "et060020.seq");
        motion[14] = GetEtcAddr(das, "et060030.seq");
        motion[15] = GetEtcAddr(das, "et060031.seq");
        motion[16] = GetEtcAddr(das, "pl01106.fcv");
        motion[17] = GetEtcAddr(das, "pl01107.fcv");
        motion[18] = GetEtcAddr(das, "pl01108.fcv");
        motion[19] = GetEtcAddr(das, "pl01118.fcv");
        ladder->setMotion(motion);
    }
}
