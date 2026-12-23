/* Room 404: a place of The Mercenaries, with a rope */
#include "flag_rsf.h"
#include "EtcModel.h"
#include "atari_info.h"
#include "em_door.h"
#include "em_set.h"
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
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"

/* What the game remembers of this room. */
enum R404_SAVE_FLAG {
    RSF_STRONG_SET = 6,
    RSF_ONCE0_SET = 7,               /* the enemies who come only once, by setOnce0 to setOnce5 */
    RSF_ONCE1_SET = 8,
    RSF_ONCE2_SET = 9,
    RSF_ONCE3_SET = 10,
    RSF_ONCE4_SET = 11,
    RSF_ONCE5_SET = 12,
    RSF_BOX0_OPEN = 13,
    RSF_BOX1_OPEN = 14,
    RSF_BOX2_OPEN = 15,
};

/* What holds until the player leaves. */
enum R404_ROOM_FLAG {
    RMF_OBJ_HIDDEN_0 = 1,
    RMF_OBJ_HIDDEN_1 = 2,
    RMF_OBJ_HIDDEN_2 = 3,
};

struct R404_WORK {
    u32 em_num;                      /* 0x00: enemies in the room now */
    int em_id;                       /* 0x04: the kind that is counted */
    u32 em_total;                    /* 0x08: all that have come */
    u8 field_0x0c[0x4];              /* 0x0C */
    cObj* rope;                      /* 0x10 */
    u32 area_num[7];                 /* 0x14: those that came in each part of the room */
};

static R404_WORK* pWork;

static u32 land_frame = 80; /* the player's feet hit the ground */

static void openBox(int no);
static void setOpenedBox(int no);
static u32 setStart();
static void enemyTask();
static void slideRope();
static void setCharacterRnd(cEmWrap* em);

void R404Init()
{
    pWork = (R404_WORK*)mem_calloc(sizeof(R404_WORK), NULL, 0, true, 13, 16);
    STA_ON(STATUS_FLAG_53);
    pWork->em_id = 0;
    SceExec(SCE_TASK_ANY, (void*)enemyTask, NULL, 0, SCE_PRIORITY_2, NULL);
    {
        Vec pos = { 0.0f, 0.0f, 0.0f };
        Vec ang = { 0.0f, 0.0f, 0.0f };
        pWork->rope = SetObjSmd(DataAdr(pG->room_data, 33), DataAdr(pG->room_data, 34), pos, ang, 0x10, true);
    }
    if (pG->pl_type == 2) {
        pWork->rope->motionSet(DataAdr(pG->room_data, 35), 0, 0, 1, 0);
    } else {
        pWork->rope->motionSet(DataAdr(pG->room_data, 36), 0, 0, 1, 0);
    }
    pWork->rope->motion.seq_speed = 0.0f;
    pWork->rope->be_flag |= BE_NO_CLIP;
    pWork->rope->setNoSuspend(0);
    SceAtDataSet_exec(0, SCE_LEVEL_ANY, 0, (void*)slideRope, NULL, 1);

    u32 no = setStart();
    MercSysInitWork init;
    memset(&init, 0, sizeof(init));
    init.pos = pPL->pos;
    init.ang = pPL->ang;
    init.field_0x20 = 0;
    switch (no) {
    case 0:
    case 1:
    default:
        init.camera_motion = (void*)DataAdr(pG->room_data, 37);
        break;
    case 2:
        init.camera_motion = (void*)DataAdr(pG->room_data, 38);
        break;
    }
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
    MercSysInitRoom(&init);
    SceSetItemEvent(0x19, 0xA5, RSF_BOX0_OPEN, -1, (void*)openBox, (void*)setOpenedBox, (void*)1, false);
    SceSetItemEvent(0x1A, 0xA6, RSF_BOX1_OPEN, -1, (void*)openBox, (void*)setOpenedBox, (void*)2, false);
    SceSetItemEvent(0x1B, 0x93, RSF_BOX2_OPEN, -1, (void*)openBox, (void*)setOpenedBox, (void*)3, false);
}

/* What stands between the camera and the player is not drawn. */
void R404Main()
{
    int smd[] = {
        0x18, 0x19, 0x5A, 0x69, 0x6E, 0x6F, 0x76, 0x78, 0xAD, 0xAF, 0xB0, 0xB1
    };
    int num = sizeof(smd) / sizeof(smd[0]);
    int smd2[] = {
        0x18, 0x19, 0x38, 0x5A, 0x69, 0x6C, 0xA0, 0xA1, 0xA2, 0xA3, 0xA4, 0xA5,
        0xA6, 0xA7, 0xB0, 0xB1
    };
    int num2 = sizeof(smd2) / sizeof(smd2[0]);
    int smd3[] = {
        0x2A, 0x32, 0x42, 0x46, 0x47, 0x48, 0x49, 0x52, 0x53, 0x5B, 0x5E, 0x74,
        0x75, 0xA0, 0xA1, 0xA2, 0xA3, 0xA4, 0xA5, 0xA6, 0xA7, 0xA8, 0xA9, 0xAA,
        0xAB, 0xAD, 0xAE, 0xAF, 0xB0, 0xB1, 0xB2, 0xB3, 0xB4
    };
    int num3 = sizeof(smd3) / sizeof(smd3[0]);
    int i;

    if (Flg_ck(pG->loop_flag, 0)) {
        if (!RMF_CK(RMF_OBJ_HIDDEN_0)) {
            RMF_ON(RMF_OBJ_HIDDEN_0);
            for (i = 0; i < num; i++) {
                SmdSetTrans(smd[i], 0);
            }
        }
    } else {
        if (RMF_CK(RMF_OBJ_HIDDEN_0)) {
            RMF_OFF(RMF_OBJ_HIDDEN_0);
            for (i = 0; i < num; i++) {
                SmdSetTrans(smd[i], 1);
            }
        }
    }
    if (Flg_ck(pG->loop_flag, 1)) {
        if (!RMF_CK(RMF_OBJ_HIDDEN_1)) {
            RMF_ON(RMF_OBJ_HIDDEN_1);
            for (i = 0; i < num2; i++) {
                SmdSetTrans(smd2[i], 0);
            }
        }
    } else {
        if (RMF_CK(RMF_OBJ_HIDDEN_1)) {
            RMF_OFF(RMF_OBJ_HIDDEN_1);
            for (i = 0; i < num2; i++) {
                SmdSetTrans(smd2[i], 1);
            }
        }
    }
    if (Flg_ck(pG->loop_flag, 2)) {
        if (!RMF_CK(RMF_OBJ_HIDDEN_2)) {
            RMF_ON(RMF_OBJ_HIDDEN_2);
            for (i = 0; i < num3; i++) {
                SmdSetTrans(smd3[i], 0);
            }
        }
    } else {
        if (RMF_CK(RMF_OBJ_HIDDEN_2)) {
            RMF_OFF(RMF_OBJ_HIDDEN_2);
            for (i = 0; i < num3; i++) {
                SmdSetTrans(smd3[i], 1);
            }
        }
    }
}

static void openBoxMain(u32 no, bool opened)
{
    switch (no) {
    case 1:
        OpenBoxMain(OPEN_BOX_PARTS_X_MINUS, opened, 0x5B, 0x74, -1, -1);
        break;
    case 2:
        OpenBoxMain(OPEN_BOX_PARTS_Z_PLUS, opened, 0x5B, 0x75, -1, -1);
        break;
    case 3:
        OpenBoxMain(OPEN_BOX_PARTS_X_PLUS, opened, 0x5B, 0x76, -1, -1);
        break;
    }
}

static void setOpenedBox(int no)
{
    openBoxMain(no, true);
    SceExit();
}

static void openBox(int no)
{
    openBoxMain(no, false);
}

/* One of three places for the player, with the enemies who are there. */
static u32 setStart()
{
    u8 no = Rnd() % 3;
    Vec pos[3] = { { -640.0f, 0.0f, -15890.0f }, { 2734.0f, 8000.0f, -26577.0f }, { 26356.0f, 3000.0f, -32655.0f } };
    Vec ang[3] = { { 0.0f, 3.13f, 0.0f }, { 0.0f, -2.18f, 0.0f }, { 0.0f, -3.06f, 0.0f } };

    setPosAng(pPL, pos[no], ang[no]);

    u8 em_no[3][8] = {
        { 0xC8, 0xCA, 0xCB, 0xCD, 0xCE, 0xCF, 0xD0, 0xD1 },
        { 0xA0, 0xA1, 0xA2, 0xA3, 0xA5, 0xA6, 0xA7, 0xA8 },
        { 0xAC, 0xAD, 0xAE, 0xB8, 0xBB, 0xBF, 0xC3, 0xC6 }
    };
    cEmWrap em;
    for (int i = 0; i < 8; i++) {
        em.setPtr(setEm(em_no[no][i], -1, true, true, true), true);
        em.setFindPL();
        setCharacterRnd(&em);
    }
    return no;
}

/* An enemy comes, or one who is far away starts again; 1 = he did. */
static int setEnemy(u32 no, int always)
{
    if (always == 0 && pWork->em_num >= 8) {
        return 0;
    }
    if (PlGetStatus() & 0x40000) {
        return 0;
    }

    cEmWrap em;
    if (!(pG->em_list[no].flag & 0x2)) {
        em.setEm(no, -1, true, true, true);
    } else {
        em.setPtr(no, -1, true);
        if (!em.ckResetEnable()) {
            return 0;
        }
        em.setReset();
    }
    if (no % 5 != 0) {
        em.setGoto(&pPL->pos, 0xF);
    } else {
        em.setFindPL();
    }
    if (no != 0xF5 && no != 0xFB) {
        setCharacterRnd(&em);
    }
    pWork->em_total++;
    pWork->em_num++;
    return 1;
}

static void setAreaEnemies0()
{
    if (setEnemy(0xF0, 0) == 1) {
        pWork->area_num[0]++;
    }
    if (setEnemy(0xF1, 0) == 1) {
        pWork->area_num[0]++;
    }
    if (setEnemy(0xF2, 0) == 1) {
        pWork->area_num[0]++;
    }
    if (setEnemy(0xE6, 0) == 1) {
        pWork->area_num[0]++;
    }
    if (setEnemy(0xE7, 0) == 1) {
        pWork->area_num[0]++;
    }
}

static void setAreaEnemies1()
{
    if (setEnemy(0xDC, 0) == 1) {
        pWork->area_num[1]++;
    }
    if (setEnemy(0xDD, 0) == 1) {
        pWork->area_num[1]++;
    }
    if (setEnemy(0xDE, 0) == 1) {
        pWork->area_num[1]++;
    }
    if (setEnemy(0xEB, 0) == 1) {
        pWork->area_num[1]++;
    }
    if (setEnemy(0xEC, 0) == 1) {
        pWork->area_num[1]++;
    }
}

static void setAreaEnemies2()
{
    if (setEnemy(0xF6, 0) == 1) {
        pWork->area_num[2]++;
    }
    if (setEnemy(0xF7, 0) == 1) {
        pWork->area_num[2]++;
    }
    if (setEnemy(0xF8, 0) == 1) {
        pWork->area_num[2]++;
    }
    if (setEnemy(0xF9, 0) == 1) {
        pWork->area_num[2]++;
    }
    if (setEnemy(0xFA, 0) == 1) {
        pWork->area_num[2]++;
    }
}

static void setAreaEnemies3()
{
    if (setEnemy(0xE1, 0) == 1) {
        pWork->area_num[3]++;
    }
    if (setEnemy(0xE2, 0) == 1) {
        pWork->area_num[3]++;
    }
    if (setEnemy(0xE3, 0) == 1) {
        pWork->area_num[3]++;
    }
    if (setEnemy(0xE4, 0) == 1) {
        pWork->area_num[3]++;
    }
    if (setEnemy(0xE5, 0) == 1) {
        pWork->area_num[3]++;
    }
}

static void setAreaEnemies4()
{
    if (setEnemy(0xAF, 0) == 1) {
        pWork->area_num[4]++;
    }
    if (setEnemy(0xB0, 0) == 1) {
        pWork->area_num[4]++;
    }
    if (setEnemy(0xB1, 0) == 1) {
        pWork->area_num[4]++;
    }
    if (setEnemy(0xB2, 0) == 1) {
        pWork->area_num[4]++;
    }
    if (setEnemy(0xB3, 0) == 1) {
        pWork->area_num[4]++;
    }
}

static void setAreaEnemies5()
{
    if (setEnemy(0xD3, 0) == 1) {
        pWork->area_num[5]++;
    }
    if (setEnemy(0xD4, 0) == 1) {
        pWork->area_num[5]++;
    }
    if (setEnemy(0xD5, 0) == 1) {
        pWork->area_num[5]++;
    }
    if (setEnemy(0xD6, 0) == 1) {
        pWork->area_num[5]++;
    }
    if (setEnemy(0xD7, 0) == 1) {
        pWork->area_num[5]++;
    }
}

static void setAreaEnemies6()
{
    if (setEnemy(0xD2, 0) == 1) {
        pWork->area_num[6]++;
    }
    if (setEnemy(0xD8, 0) == 1) {
        pWork->area_num[6]++;
    }
    if (setEnemy(0xD9, 0) == 1) {
        pWork->area_num[6]++;
    }
    if (setEnemy(0xDA, 0) == 1) {
        pWork->area_num[6]++;
    }
    if (setEnemy(0xDB, 0) == 1) {
        pWork->area_num[6]++;
    }
}

static void setOnce0()
{
    if (!RSF_CK(pG->room_no, RSF_ONCE0_SET)) {
        RSF_ON(pG->room_no, RSF_ONCE0_SET);
        setEnemy(0xB4, 1);
        setEnemy(0xB5, 1);
        setEnemy(0xB6, 1);
        setEnemy(0xB7, 1);
    }
}

static void setOnce1()
{
    if (!RSF_CK(pG->room_no, RSF_ONCE1_SET)) {
        RSF_ON(pG->room_no, RSF_ONCE1_SET);
        setEnemy(0xBC, 1);
        setEnemy(0xBD, 1);
        setEnemy(0xBE, 1);
    }
}

static void setOnce2()
{
    if (!RSF_CK(pG->room_no, RSF_ONCE2_SET)) {
        RSF_ON(pG->room_no, RSF_ONCE2_SET);

        cEmWrap em;
        cEmWrap em2;
        setEnemy(0xB9, 1);
        setEnemy(0xBA, 1);
        em.setPtr(0xB9, -1, true);
        em2.setPtr(0xBA, -1, true);
        em.setFlag(1);
        em2.setFlag(1);
    }
}

static void setOnce3()
{
    if (!RSF_CK(pG->room_no, RSF_ONCE3_SET)) {
        RSF_ON(pG->room_no, RSF_ONCE3_SET);
        setEnemy(0xFC, 1);
        setEnemy(0xFD, 1);
        setEnemy(0xFE, 1);
    }
}

static void setOnce4()
{
    if (!RSF_CK(pG->room_no, RSF_ONCE4_SET)) {
        RSF_ON(pG->room_no, RSF_ONCE4_SET);
        setEnemy(0xC4, 1);
        setEnemy(0xC5, 1);
    }
}

static void setOnce5()
{
    if (!RSF_CK(pG->room_no, RSF_ONCE5_SET)) {
        RSF_ON(pG->room_no, RSF_ONCE5_SET);
        setEnemy(0xC0, 1);
        setEnemy(0xC1, 1);
        setEnemy(0xC2, 1);
    }
}

/* The strong enemy comes on the side where the player is not. */
static void setStrongEnemy()
{
    if (!RSF_CK(pG->room_no, RSF_STRONG_SET)) {
        RSF_ON(pG->room_no, RSF_STRONG_SET);
        if (pPL->pos.x > 10000.0f) {
            setEnemy(0xF5, 1);
        } else {
            setEnemy(0xFB, 1);
        }
    }
}

static void checkArea3()
{
    if (pWork->area_num[3] < 15 && SceAtHitCheck(8) == 1) {
        setAreaEnemies3();
    }
}

static void checkArea0()
{
    if (pWork->area_num[0] < 15 && SceAtHitCheck(9) == 1) {
        setAreaEnemies0();
    }
}

static void checkArea1()
{
    if (pWork->area_num[1] < 15 && SceAtHitCheck(0xA) == 1) {
        setAreaEnemies1();
    }
}

static void checkArea2()
{
    if (pWork->area_num[2] < 15 && SceAtHitCheck(0xC) == 1) {
        setAreaEnemies2();
    }
}

static void checkArea4()
{
    if (pWork->area_num[4] < 10 && SceAtHitCheck(0x17) == 1) {
        setAreaEnemies4();
    }
}

static void checkArea5()
{
    if (pWork->area_num[5] < 15 && SceAtHitCheck(0x16) == 1) {
        setAreaEnemies5();
    }
}

static void checkArea6()
{
    if (pWork->area_num[6] < 15 && SceAtHitCheck(0x18) == 1) {
        setAreaEnemies6();
    }
}

static void checkOnce0()
{
    if (pWork->em_num < 5 && SceAtHitCheck(0xF) == 1) {
        setOnce0();
    }
}

static void checkOnce1()
{
    if (pWork->em_num < 6 && SceAtHitCheck(0x10) == 1) {
        setOnce1();
    }
}

static void checkOnce2()
{
    cEmDoor* door;

    getRoomEtcDoor(0x11, &door, 1);
    if (door) {
        if (pWork->em_num < 7) {
            if (SceAtHitCheck(0x11) == 1 || (SceAtHitCheck(0x15) == 1 && door->ckOpen() == 1)) {
                setOnce2();
            }
        }
    }
}

static void checkOnce3()
{
    if (pWork->em_num < 6 && SceAtHitCheck(0x12) == 1) {
        setOnce3();
    }
}

static void checkOnce4()
{
    if (pWork->em_num < 7 && SceAtHitCheck(0x13) == 1) {
        setOnce4();
    }
}

static void checkOnce5()
{
    if (pWork->em_num < 6 && SceAtHitCheck(0x14) == 1) {
        setOnce5();
    }
}

/* Brings the enemies of the part of the room where the player is. */
static void enemyTask()
{
    SceSleep(1);
    pWork->em_id = GetEmIdFromList(0xF5);
    pWork->em_num = pWork->em_total = SceCountEmAlive(pWork->em_id, -1);
    pWork->area_num[0] = 0;
    pWork->area_num[1] = 0;
    pWork->area_num[2] = 0;
    pWork->area_num[3] = 0;
    pWork->area_num[4] = 0;
    pWork->area_num[5] = 0;
    pWork->area_num[6] = 0;
    for (;;) {
        pWork->em_num = SceCountEmAlive(pWork->em_id, -1);
        if (!RSF_CK(pG->room_no, RSF_STRONG_SET) && pWork->em_total - pWork->em_num >= 30) {
            if (pWork->em_num < 8) {
                setStrongEnemy();
            }
        } else {
            checkOnce0();
            checkOnce1();
            checkOnce2();
            checkOnce3();
            checkOnce4();
            checkOnce5();
            checkArea6();
            checkArea5();
            checkArea4();
            checkArea2();
            checkArea1();
            checkArea0();
            checkArea3();
        }
        SceSleep(1);
    }
}

/* The player slides down the rope. */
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
        pPL->setPos(8271.77f, 7622.3f, -56912.93f);
        pPL->setAng(0.0f, -1.5707964f, 0.0f);
        pPL->cModel::motionSet(DataAdr(pG->room_data, 32), 0, 0, 0x201, 0);
        pWork->rope->motionSet(DataAdr(pG->room_data, 35), 0, 0, 1, 0);
    } else {
        pPL->setPos(8349.89f, 7626.05f, -56921.73f);
        pPL->setAng(0.0f, -1.3962634f, 0.0f);
        pPL->cModel::motionSet(DataAdr(pG->room_data, 31), 0, 0, 0x201, 0);
        pWork->rope->motionSet(DataAdr(pG->room_data, 36), 0, 0, 1, 0);
    }
    pWork->rope->motion.seq_speed = 1.0f;
    SndCall(6, 0, NULL, 0, 0, NULL);
    u32 frame_num = (u32)MotionGetMaxFrame(&pPL->motion);
    for (u32 i = 0; i < frame_num; i++) {
        SceSleep(1);
        if (i == land_frame) {
            SndCall(6, 1, NULL, 0, 0, NULL);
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

static void setCharacterRnd(cEmWrap* em)
{
    if (Rnd() / 10 & 1) {
        em->setCharacter(6);
    } else {
        em->setCharacter(0);
    }
}
