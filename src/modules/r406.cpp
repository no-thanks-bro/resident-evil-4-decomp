/* Room 406: with Ada: a wall that only an explosion breaks */
#include "flag_rsf.h"
#include "EtcModel.h"
#include "at_check.h"
#include "atari.h"
#include "em.h"
#include "em_barrel.h"
#include "em_hit.h"
#include "em_set.h"
#include "em_wrap.h"
#include "est.h"
#include "global.h"
#include "main_mem.h"
#include "model.h"
#include "pl_sub.h"
#include "ps2snd.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_obj.h"
#include "sce_sys.h"
#include "scr_smd.h"

/* What the game remembers of this room. */
enum R406_SAVE_FLAG {
    RSF_ITEM_EM_SET = 0,
    RSF_EM_SET = 1,                  /* setEnemy */
    RSF_ENEMIES_SET = 2,             /* setEnemies */
    RSF_WALL_BROKEN = 3,
    RSF_BOX_OPEN = 4,
    RSF_AREA_EM_SET = 5,             /* the one of area 8 */
    RSF_FIND2_DONE = 6,              /* nothing sets this one and the next */
    RSF_FIND_DONE = 7,
    RSF_OBJ1_BROKEN = 9,             /* object 1 has been shot, its effect is gone */
};

/* What holds until the player leaves. */
enum R406_ROOM_FLAG {
    RMF_MORE_COME = 0,               /* nothing in the code sets it: an area of the room does */
    RMF_EM_CHANGED = 1,
};

struct R406_WORK {
    u8 field_0x00[0x10];             /* 0x00 */
    cSceObj lid;                     /* 0x10 */
    cEmWrap em[2];                   /* 0x150: they come one after the other */
    cEmWrap em2[2];                  /* 0x168 */
    u32 set_num;                     /* 0x180: how many of em have come */
    cEmHit* hit;                     /* 0x184: takes the shots at object 1 */
};

static R406_WORK* pWork;

static const AtEffInfo eff_info = {
    1, 1, 0x2C, 1, 0x2F, 1, 0x2E, 1, 0x2D, 1, 0x20, 1, 0x20, 1, 0x2B, 1, 0x2F
};

static void openBox(int no);
static void setOpenedBox(int no);
static void blastTask();
static void findPlayer2();
static void findPlayer();
static void setEnemiesItem();
static void setEnemy();
static void setEnemies();
static void setEnemyAt();
static void setEnemiesTask();
static void changeEnemies();

void R406Init()
{
    pWork = (R406_WORK*)mem_calloc(sizeof(R406_WORK), NULL, 0, true, 13, 16);
    if (pG->pl_type == 2) {
        PlRegistMotion(DataAdr(pG->room_data, 37), DataAdr(pG->room_data, 38), DataAdr(pG->room_data, 43),
                       DataAdr(pG->room_data, 44), DataAdr(pG->room_data, 45), DataAdr(pG->room_data, 46), 0, 0,
                       DataAdr(pG->room_data, 39), DataAdr(pG->room_data, 40), DataAdr(pG->room_data, 41), DataAdr(pG->room_data, 42));
    } else {
        PlRegistMotion(DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), 0, 0, 0, 0, 0, 0,
                       DataAdr(pG->room_data, 33), DataAdr(pG->room_data, 34), DataAdr(pG->room_data, 35), DataAdr(pG->room_data, 36));
    }
    EatMgr.registEffInfo(EAT_EFFECT_TYPE_WATER, &eff_info);
    if (!RSF_CK(pG->room_no, RSF_ITEM_EM_SET)) {
        SceExec(SCE_TASK_ANY, (void*)setEnemiesItem, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    if (!RSF_CK(pG->room_no, RSF_EM_SET)) {
        SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)setEnemy, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_ENEMIES_SET)) {
        SceAtDataSet_exec(3, SCE_LEVEL_ANY, 0, (void*)setEnemies, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_FIND2_DONE)) {
        SceAtDataSet_exec(0xB, SCE_LEVEL_ANY, 0, (void*)findPlayer2, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_FIND_DONE)) {
        SceAtDataSet_exec(0xC, SCE_LEVEL_ANY, 0, (void*)findPlayer, NULL, 1);
    }
    if (!RSF_CK(pG->room_no, RSF_AREA_EM_SET)) {
        SceExec(SCE_TASK_ANY, (void*)setEnemyAt, NULL, 0, SCE_PRIORITY_2, NULL);
    }
    if (!RSF_CK(pG->room_no, RSF_WALL_BROKEN)) {
        SceExec(SCE_TASK_ANY, (void*)blastTask, NULL, 0, SCE_PRIORITY_2, NULL);
    } else {
        SceAtSetEnable(5, false);
        cObj* wall = SmdGetObjPtr(0x2D);
        if (wall) {
            wall->be_flag &= ~BE_TRANS;
        }
    }
    cObj* obj = SmdGetObjPtr(0x3C);
    if (!obj) {
        return;
    }
    Vec move = { 0.0f, 3270.0f, 0.0f };
    pWork->lid.initMove1_pos(obj, 90, move, 20.0f, 0.0f);
    pWork->lid.setEndPos();
    SceSetItemEvent(6, 0x82, RSF_BOX_OPEN, 5, (void*)openBox, (void*)setOpenedBox, NULL, false);
    pWork->set_num = 0;
    SceExec(SCE_TASK_ANY, (void*)setEnemiesTask, NULL, 0, SCE_PRIORITY_2, NULL);
    SceAtDataSet_exec(0xE, SCE_LEVEL_ANY, 0, (void*)changeEnemies, NULL, 1);
    if (!RSF_CK(pG->room_no, RSF_OBJ1_BROKEN)) {
        EstSet(SmdGetObjPtr(1), -1, NULL, NULL, 1, 1, 1, 2, NULL, NULL);
        pWork->hit = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &SmdGetObjPtr(1)->pos, &SmdGetObjPtr(1)->ang, 0);
        YarareInitCube(pWork->hit, 0.0f, -250.0f, 0.0f, 450.0f, 450.0f, 450.0f, 0, 1);
    }
}

void R406Main()
{
    if (!RSF_CK(pG->room_no, RSF_OBJ1_BROKEN)) {
        if (pWork->hit->ckStatus() == 1) {
            pWork->hit->hp = 0;
            RSF_ON(pG->room_no, RSF_OBJ1_BROKEN);
            EffectEspDelete(1, 2, NULL, NULL);
            EffectEspgenDelete(1, 2, NULL);
            EffectEfmDelete(1, 2, NULL);
            EstSet(NULL, -1, &SmdGetObjPtr(1)->pos, &SmdGetObjPtr(1)->ang, 1, 2, 1, 0, NULL, NULL);
            SndCall(6, 8, &SmdGetObjPtr(1)->pos, 0, 0, NULL);
        }
    }
}

static void openBoxMain(int no, bool opened)
{
    switch (no) {
    case 0:
        OpenBoxMain(OPEN_BOX_PARTS_Z_PLUS, opened, 0x5B, 0x2E, -1, -1);
        break;
    }
}

static void openBox(int no)
{
    openBoxMain(no, false);
}

static void setOpenedBox(int no)
{
    openBoxMain(no, true);
    SceExit();
}

/* A wall that only an explosion breaks. */
static void blastTask()
{
    Vec pos = { 9293.0f, -6600.0f, 8202.0f };
    cEmBarrel* dram;

    if (getRoomEtcDram(0x12, &dram, 1)) {
        pos = dram->pos;
    }
    Vec ang = { 0.0f, 0.0f, 0.0f };
    cEmHit* hit = SetEmHit(DataAdr(pG->core_data, 8), DataAdr(pG->core_data, 9), &pos, &ang, 1);
    YarareInit(hit, 0.0f, 0.0f, 0.0f, 100.0f, 100.0f, 0, 0x41);
    SceSleep(1);
    for (;;) {
        if (hit->ckStatus() == 1) {
            u32 weapon = hit->ckDmgWeapon();
            switch (weapon) {
            case WEP_LAUNCHER:
            case WEP_BLAST:
            case WEP_HAND_GRE: {
                RSF_ON(pG->room_no, RSF_WALL_BROKEN);
                SceAtSetEnable(5, false);
                EmMgr.destroy(hit);
                cObj* wall = SmdGetObjPtr(0x2D);
                if (wall) {
                    wall->be_flag &= ~BE_TRANS;
                }
                SndCall(6, 2, &wall->pos, 0, 0, NULL);
                EstSet(NULL, -1, NULL, NULL, 1, 0, 0, 0, NULL, NULL);
                SceExit();
                break;
            }
            }
        }
        SceSleep(1);
    }
}

static void findPlayer2()
{
    cEmWrap em;

    em.setPtr(0x35, -1, true);
    if (em.isActive() == 1) {
        em.setFindPL();
    }
    SceExit();
}

static void findPlayer()
{
    cEmWrap em;

    em.setPtr(0x34, -1, true);
    if (em.isActive() == 1) {
        em.setFindPL();
        em.setFlag(1);
    }
    SceExit();
}

/* Two more when the player has the item and two of the first three are dead. */
static void setEnemiesItem()
{
    while (SceAtItemFlgCk(0x82) != 1) {
        SceSleep(1);
    }
    RSF_ON(pG->room_no, RSF_ITEM_EM_SET);
    u32 num = 0;
    if (CkEmDie(0x28)) {
        num++;
    }
    if (CkEmDie(0x29)) {
        num++;
    }
    if (CkEmDie(0x2A)) {
        num++;
    }
    if (num >= 2) {
        setEm(0x3A, -1, true, true, true);
        setEm(0x3B, -1, true, true, true);
    }
    SceExit();
}

static void setEnemy()
{
    RSF_ON(pG->room_no, RSF_EM_SET);
    u32 num = 0;
    if (CkEmDie(0x28)) {
        num++;
    }
    if (CkEmDie(0x29)) {
        num++;
    }
    if (CkEmDie(0x2A)) {
        num++;
    }
    if (CkEmDie(0x2B)) {
        num++;
    }
    if (CkEmDie(0x2C)) {
        num++;
    }
    if (CkEmDie(0x2D)) {
        num++;
    }
    cEmWrap em;
    if (num >= 2) {
        Vec pos;

        em.setEm(0x2E, -1, true, true, true);
        SceAtGetCenterPos(pos, 4);
        em.setGoto(&pos, 1);
        while (em.ckGoto()) {
            SceSleep(1);
        }
        em.setFindPL();
    }
    SceExit();
}

static void setEnemies()
{
    RSF_ON(pG->room_no, RSF_ENEMIES_SET);
    u32 num = 0;
    if (CkEmDie(0x2F)) {
        num++;
    }
    if (CkEmDie(0x30)) {
        num++;
    }
    if (CkEmDie(0x31)) {
        num++;
    }
    if (CkEmDie(0x32)) {
        num++;
    }
    if (CkEmDie(0x33)) {
        num++;
    }
    if (CkEmDie(0x34)) {
        num++;
    }
    if (CkEmDie(0x35)) {
        num++;
    }
    if (num >= 3) {
        setEm(0x37, -1, true, true, true);
        setEm(0x38, -1, true, true, true);
        setEm(0x39, -1, true, true, true);
    }
    SceExit();
}

static void setEnemyAt()
{
    cEmWrap em;

    for (;;) {
        if (SceAtHitCheck(8) == 1) {
            u32 num = 0;
            if (CkEmDie(0x28)) {
                num++;
            }
            if (CkEmDie(0x29)) {
                num++;
            }
            if (CkEmDie(0x2A)) {
                num++;
            }
            if (num >= 2) {
                em.setEm(0x36, -1, true, true, true);
                RSF_ON(pG->room_no, RSF_AREA_EM_SET);
                break;
            }
        }
        SceSleep(1);
    }
    Vec pos;
    SceAtGetCenterPos(pos, 9);
    em.setGoto(&pos, 0xB);
    while (em.ckGoto()) {
        SceSleep(1);
    }
    em.setFindPL();
    SceExit();
}

/* Two more, one after the other, as soon as there is room for them. */
static void setEnemiesTask()
{
    for (;;) {
        if (RMF_CK(RMF_MORE_COME) && pWork->set_num < 2) {
            u32 num = SceCountEmAlive(0x10, 0x20);
            u32 no = pWork->set_num;
            if (num < 9) {
                pWork->em[no].setEm(no + 0x2F, -1, true, true, true);
                pWork->set_num++;
            }
        }
        SceSleep(1);
    }
}

/* On the way to the next part the enemies of the first one go and two others come. */
static void changeEnemies()
{
    u8 no[] = { 0x28, 0x29, 0x2A, 0x3A, 0x3B };

    if (RMF_CK(RMF_EM_CHANGED)) {
        SceExit();
    }
    RMF_ON(RMF_EM_CHANGED);
    for (int i = 0; i < 5; i++) {
        cEm* em = GetEmPtrFromList(no[i]);
        if (em && em->isAlive()) {
            EmMgr.destroy(em);
        }
    }
    pWork->em2[0].setEm(0x34, -1, true, true, true);
    pWork->em2[1].setEm(0x35, -1, true, true, true);
    SceExit();
}
