/* Room 207: the door that opens when both halves are in their places */
#include "fade_white.h"
#include "flag_rsf.h"
#include "cam_ctrl.h"
#include "em.h"
#include "em_wrap.h"
#include "est.h"
#include "game.h"
#include "global.h"
#include "item.h"
#include "item_model.h"
#include "light.h"
#include "main_mem.h"
#include "obj00.h"
#include "pad.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2snd.h"
#include "rnd.h"
#include "room.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"
#include "sscrn.h"
#include "vu0math.h"

/* What the game remembers of this room. */
enum R207_SAVE_FLAG {
    RSF_STARTED = 0,
    RSF_DOOR_OPEN = 1,
    RSF_BOX_OPEN_0 = 2,
    RSF_BOX_OPEN_1 = 3,
    RSF_HALF_0_LEFT = 4,             /* right: the first half on the left, the second on the right */
    RSF_HALF_0_RIGHT = 5,
    RSF_HALF_1_LEFT = 6,
    RSF_HALF_1_RIGHT = 7,
    RSF_TERM_OPENED = 10,
    RSF_AMBUSH_DONE = 11
};

/* What holds until the player leaves. */
enum R207_ROOM_FLAG {
    RMF_CANCEL_AMBUSH = 1            /* the player has skipped the scene */
};

enum { R207_EM_MAX = 10, R207_AREA_MAX = 4 };

struct R207_EM {
    int is_move;                     /* 0x00: on his way around */
    u32 route;                       /* 0x04 */
    cEmWrap em;                      /* 0x08 */
};

/* Who stands in an area: bit 0 the player, from bit 4 on the enemies */
struct R207_AREA {
    u16 now;                         /* 0x00 */
    u16 old;                         /* 0x02 */
    u16 in;                          /* 0x04: just come in */
    u16 out;                         /* 0x06: just gone */
};

struct R207_WORK {
    R207_EM em[R207_EM_MAX];         /* 0x000 */
    R207_AREA area[R207_AREA_MAX];   /* 0x0C8 */
    int wait;                        /* 0x0E8: until the next one is sent around */
    cObj* obj_left;                  /* 0x0EC: the two halves in the door */
    cObj* obj_right;                 /* 0x0F0 */
    u8 field_0x0f4[0xC];             /* 0x0F4 */
    Vec right_pos;                   /* 0x100: seen from the door */
    cPlayer* sub;                    /* 0x110: the companion while he is switched off */
};

static R207_WORK* pWork;

static void operatorTask();
static void moveEnemy();
static int searchEnemy();
static u32 countEnemy();
static void routeTask(R207_EM* em);
static void routeGoto(R207_EM* em, int no);
static void ambushTask();
static void ambushEnd();
static void takeTask(int at);
static void lockTask(int at);
static void putTask();
static void putItem(int kind, int at);
static void doorTask();
static void doorEnd();
static void setItem(cModel* model, int at);
static void openBox(int no);
static void setOpenedBox(int no);
static void strTask();

static Vec route_pos[5] = {
    { -7120.0f, 4149.0f, -1240.0f },
    { -8910.0f, 4149.0f, -11320.0f },
    { 342.0f, 4149.0f, -935.0f },
    { 1110.0f, 4149.0f, -11430.0f },
    { -5230.0f, 4149.0f, -12065.0f },
};
static Vec item_pos[2] = { { 890.0f, 2050.0f, -8194.0f }, { -10600.0f, 5200.0f, -10950.0f } };
static Vec item_ang[2] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, -PI / 2.0f, 0.0f } };

void R207Init()
{
    cObj* door = SmdGetObjPtr(0x18);

    pWork = (R207_WORK*)mem_calloc(sizeof(R207_WORK), NULL, 0, true, 13, 16);
    if (!RSF_CK(pG->room_no, RSF_STARTED)) {
        RSF_ON(pG->room_no, RSF_STARTED);
        RSF_ON(pG->room_no, RSF_HALF_0_RIGHT);
        RSF_ON(pG->room_no, RSF_HALF_1_LEFT);
    }
    PSVECSubtract(&item_pos[1], &door->pos, &pWork->right_pos);
    if (RSF_CK(pG->room_no, RSF_DOOR_OPEN)) {
        u32 bin;
        u32 tpl;

        SmdGetObjPtr(0x18)->pos.z = -9500.0f;
        SmdGetObjPtr(0x18)->matUpdate();
        SceAtSetEnable(0x80, false);
        SceAtSetEnable(0x87, false);
        pWork->obj_left = NULL;
        if (ItemGetBinTplAddr(ITEM_GOLDEN_SWORD, &bin, &tpl) == true) {
            pWork->obj_left = SetObj00(bin, tpl, &item_pos[0], &item_ang[0]);
            SceSleep(1);
        }
    } else {
        SceExec(SCE_TASK_ANY, (void*)putTask, NULL, 0, SCE_PRIORITY_2, NULL);
        SceAtDataSet_exec(0xF, SCE_LEVEL_ANY, 0, (void*)lockTask, (void*)2, 1);
        SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)lockTask, (void*)3, 1);
        SceAtSetEnable(0xF, false);
        SceAtSetEnable(2, false);
        SceAtDataSet_exec(0xD, SCE_LEVEL_ANY, 0, (void*)takeTask, (void*)2, 1);
        SceAtDataSet_exec(0xE, SCE_LEVEL_ANY, 0, (void*)takeTask, (void*)3, 1);
        SceAtSetEnable(0xD, false);
        SceAtSetEnable(0xE, false);
        if (!ItemMgr.num(ITEM_GOLDEN_SWORD)) {
            Flg_off(pG->item_flag, 11);
            SceAtSetEnable(0x80, true);
            cModel* model = SceAtItemModelPtr(0x80);
            if (RSF_CK(pG->room_no, RSF_HALF_0_LEFT)) {
                setItem(model, 2);
            } else if (RSF_CK(pG->room_no, RSF_HALF_0_RIGHT)) {
                setItem(model, 3);
            }
        }
        if (!ItemMgr.num(ITEM_PLATINUM_SWORD)) {
            Flg_off(pG->item_flag, 12);
            SceAtSetEnable(0x87, true);
            cModel* model = SceAtItemModelPtr(0x87);
            if (RSF_CK(pG->room_no, RSF_HALF_1_LEFT)) {
                setItem(model, 2);
            } else if (RSF_CK(pG->room_no, RSF_HALF_1_RIGHT)) {
                setItem(model, 3);
            }
        }
        if (!RSF_CK(pG->room_no, RSF_HALF_0_LEFT) && !RSF_CK(pG->room_no, RSF_HALF_1_LEFT)) {
            SceAtSetEnable(0xF, true);
            SceAtSetEnable(0xA, true);
            SceAtSetEnable(9, true);
        } else {
            SceAtSetEnable(0xF, false);
            SceAtSetEnable(0xA, false);
            SceAtSetEnable(9, false);
        }
        if (!RSF_CK(pG->room_no, RSF_HALF_0_RIGHT) && !RSF_CK(pG->room_no, RSF_HALF_1_RIGHT)) {
            SceAtSetEnable(2, true);
            SceAtSetEnable(0xC, true);
            SceAtSetEnable(0xB, true);
        } else {
            SceAtSetEnable(2, false);
            SceAtSetEnable(0xC, false);
            SceAtSetEnable(0xB, false);
        }
        SceAtSetEnable(1, false);
        if (!RSF_CK(pG->room_no, RSF_AMBUSH_DONE)) {
            SceExec(SCE_TASK_ANY, (void*)ambushTask, NULL, 0, SCE_PRIORITY_2, NULL);
        }
    }
    pWork->em[7].em.setEm(0xD8, -1, false, true, true);
    pWork->em[8].em.setEm(0xD9, -1, false, true, true);
    pWork->em[9].em.setEm(0xDA, -1, false, true, true);
    SceSetItemEvent(3, 0x83, RSF_BOX_OPEN_0, 5, (void*)openBox, (void*)setOpenedBox, NULL, false);
    SceSetItemEvent(4, 0x84, RSF_BOX_OPEN_1, 6, (void*)openBox, (void*)setOpenedBox, (void*)1, false);
    SceExec(SCE_TASK_ANY, (void*)strTask, NULL, 0, SCE_PRIORITY_2, NULL);
    if (!RSF_CK(pG->room_no, RSF_TERM_OPENED)) {
        SceExec(SCE_TASK_ANY, (void*)operatorTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
}

void R207Main()
{
    const int at_no[R207_AREA_MAX] = { 5, 6, 8, 7 };

    for (u32 i = 0; i < R207_AREA_MAX; i++) {
        pWork->area[i].now = 0;
        if (SceAtCheckHitModel(at_no[i], pPL)) {
            pWork->area[i].now |= 1;
        }
        for (u32 j = 0; j < R207_EM_MAX; j++) {
            if (j == 2) {
                continue;
            }
            if (pWork->em[j].em.isActive() && SceAtCheckHitModel(at_no[i], pWork->em[j].em.getPtr())) {
                pWork->area[i].now |= 1 << (j + 4);
            }
        }
        pWork->area[i].in = (pWork->area[i].old ^ pWork->area[i].now) & pWork->area[i].now;
        pWork->area[i].out = (pWork->area[i].old ^ pWork->area[i].now) & pWork->area[i].old;
        pWork->area[i].old = pWork->area[i].now;
    }
    moveEnemy();
    if (Joy[2].trg & 0x10) {
        SceAtSetEnable(0x80, true);
    }
}

static void operatorTask()
{
    RSF_ON(pG->room_no, RSF_TERM_OPENED);
    OpeSetOpenTerm((OpeMdtNo)13, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    GameSave.save(pSaveData, -1);
    SceExit();
}

/* When the player comes into one of the four areas, the enemy farthest from him goes around and meets him. */
static void moveEnemy()
{
    int no;
    R207_EM* em;

    if (pWork->wait) {
        pWork->wait--;
        return;
    }
    if (countEnemy() < 2) {
        return;
    }
    if (pWork->area[0].in & 1) {
        no = searchEnemy();
        if (no == -1) {
            return;
        }
        em = &pWork->em[no];
        if (pWork->area[1].now & (1 << (no + 4))) {
            em->route = 1;
        } else if (pWork->area[3].now & (1 << (no + 4))) {
            em->route = 0;
        } else if (pWork->area[2].now & (1 << (no + 4))) {
            em->route = (Rnd() & 1) ? 9 : 12;
        } else {
            em->route = 14;
        }
    } else if (pWork->area[1].in & 1) {
        no = searchEnemy();
        if (no == -1) {
            return;
        }
        em = &pWork->em[no];
        if (pWork->area[0].now & (1 << (no + 4))) {
            em->route = 2;
        } else if (pWork->area[2].now & (1 << (no + 4))) {
            em->route = 3;
        } else if (pWork->area[3].now & (1 << (no + 4))) {
            em->route = (Rnd() & 1) ? 11 : 10;
        } else {
            em->route = 14;
        }
    } else if (pWork->area[2].in & 1) {
        no = searchEnemy();
        if (no == -1) {
            return;
        }
        em = &pWork->em[no];
        if (pWork->area[1].now & (1 << (no + 4))) {
            em->route = 5;
        } else if (pWork->area[3].now & (1 << (no + 4))) {
            em->route = 4;
        } else if (pWork->area[0].now & (1 << (no + 4))) {
            em->route = (Rnd() & 1) ? 12 : 9;
        } else {
            em->route = 14;
        }
    } else if (pWork->area[3].in & 1) {
        no = searchEnemy();
        if (no == -1) {
            return;
        }
        em = &pWork->em[no];
        if (pWork->area[0].now & (1 << (no + 4))) {
            em->route = 6;
        } else if (pWork->area[2].now & (1 << (no + 4))) {
            em->route = 7;
        } else if (pWork->area[1].now & (1 << (no + 4))) {
            em->route = (Rnd() & 1) ? 11 : 8;
        } else {
            em->route = 14;
        }
    } else {
        return;
    }
    SceExec(SCE_TASK_ANY, (void*)routeTask, em, 0, SCE_PRIORITY_2, NULL);
    pWork->wait = 150;
}

/* The enemy farthest from the player who is not on his way yet, -1 = none */
static int searchEnemy()
{
    int no = -1;
    float max = 0.0f;

    for (u32 i = 0; i < R207_EM_MAX; i++) {
        if (i == 2) {
            continue;
        }
        if (pWork->em[i].em.isActive() && !pWork->em[i].is_move) {
            Vec pos;

            pWork->em[i].em.getPos(pos);
            float dis = PSVECSquareDistance(&pos, &pPL->pos);
            if (max < dis) {
                max = dis;
                no = i;
            }
        }
    }
    return no;
}

static u32 countEnemy()
{
    u32 num = 0;

    for (u32 i = 0; i < R207_EM_MAX; i++) {
        if (i == 2) {
            continue;
        }
        if (pWork->em[i].em.isActive() == true) {
            num++;
        }
    }
    return num;
}

static void routeTask(R207_EM* em)
{
    em->is_move = 1;
    switch (em->route) {
    case 0:
        routeGoto(em, 2);
        routeGoto(em, 0);
        break;
    case 1:
        routeGoto(em, 2);
        routeGoto(em, 3);
        break;
    case 2:
        routeGoto(em, 3);
        routeGoto(em, 2);
        break;
    case 3:
        routeGoto(em, 3);
        routeGoto(em, 1);
        break;
    case 4:
        routeGoto(em, 1);
        routeGoto(em, 0);
        break;
    case 5:
        routeGoto(em, 1);
        routeGoto(em, 3);
        break;
    case 6:
        routeGoto(em, 0);
        routeGoto(em, 2);
        break;
    case 7:
        routeGoto(em, 0);
        routeGoto(em, 1);
        routeGoto(em, 4);
        break;
    case 8:
        routeGoto(em, 1);
        routeGoto(em, 4);
        break;
    case 9:
        routeGoto(em, 0);
        break;
    case 10:
        routeGoto(em, 1);
        break;
    case 11:
        routeGoto(em, 2);
        break;
    case 12:
        routeGoto(em, 3);
        break;
    case 13:
        routeGoto(em, 4);
        break;
    case 14:
        routeGoto(em, 5);
        break;
    }
    em->is_move = 0;
    SceExit();
}

/* Goes to one of the five places, 5 = to the player. */
static void routeGoto(R207_EM* em, int no)
{
    if (no == 5) {
        em->em.setGoto(&pPL->pos, 13);
    } else {
        em->em.setGoto(&route_pos[no], 13);
    }
    while (em->em.ckGoto() == 13) {
        SceSleep(1);
    }
}

/* When the player has been upstairs for ten seconds, three more come in through the entrance. */
static void ambushTask()
{
    Vec se_pos = { 800.0f, 1200.0f, 700.0f };
    Vec pos = { -1834.0f, 4149.0f, -11795.0f };
    u32 time = 0;

    do {
        time++;
        if (pPL->pos.y <= 4100.0f) {
            time = 0;
        }
        SceSleep(1);
    } while (time <= 300);
    while (PlGetStatus() == 0x80 || PlGetStatus() == 0x1000) {
        SceSleep(1);
    }
    RoomSeCall(2, &se_pos, 0, 0, NULL);
    RSF_ON(pG->room_no, RSF_AMBUSH_DONE);
    SceEventStart(true);
    if (pSUB) {
        pSUB->atari_info.offOba();
        pWork->sub = pSUB;
        pSUB = NULL;
    }
    pWork->em[2].em.setEm(0xD3, -1, false, true, true);
    pWork->em[3].em.setEm(0xD4, -1, false, true, true);
    pWork->em[4].em.setEm(0xD5, -1, false, true, true);
    pWork->em[2].em.setNoSuspend(true);
    pWork->em[3].em.setNoSuspend(true);
    pWork->em[4].em.setNoSuspend(true);
    SceSleep(1);
    CamCtrl.CutCall(7);
    SceSetEventCancel(true, (void*)ambushEnd, NULL, RMF_CANCEL_AMBUSH, true);
    pWork->em[2].em.setGoto(&pos, 8);
    SceSleep(30);
    pWork->em[3].em.setGoto(&pos, 13);
    pWork->em[4].em.setGoto(&pos, 13);
    pWork->em[3].em.setFindPL();
    pWork->em[4].em.setFindPL();
    while (pWork->em[2].em.ckGoto() == 8) {
        SceSleep(1);
    }
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    ambushEnd();
}

/* As long as their leader lives, more of them come, two times two. */
static void ambushEnd()
{
    Vec se_pos = { 800.0f, 1200.0f, 700.0f };
    Vec pos = { -1834.0f, 4149.0f, -11795.0f };
    int is_more = true;

    if (RMF_CK(RMF_CANCEL_AMBUSH)) {
        pWork->em[3].em.setGoto(&pos, 13);
        pWork->em[4].em.setGoto(&pos, 13);
        pWork->em[3].em.setFindPL();
        pWork->em[4].em.setFindPL();
    }
    CamCtrl.Comeback(0);
    pWork->em[2].em.setNoSuspend(false);
    pWork->em[3].em.setNoSuspend(false);
    pWork->em[4].em.setNoSuspend(false);
    if (pWork->sub) {
        pSUB = pWork->sub;
        pSUB->atari_info.onOba();
    }
    SceEventEnd(0);

    u8 step = 0;
    do {
        if (!pWork->em[2].em.isActive()) {
            break;
        }
        if (countEnemy() < 3 && pPL->pos.y >= 4100.0f) {
            SceSleep(((u8)(Rnd() % 3) + 5) * 30);
            RoomSeCall(1, &se_pos, 0, 0, NULL);
            SceSleep(50);
            RoomSeCall(2, &se_pos, 0, 0, NULL);
            switch (step) {
            case 0:
                pWork->em[5].em.setEm(0xD6, -1, false, true, true);
                pWork->em[6].em.setEm(0xD7, -1, false, true, true);
                pWork->em[5].em.setGoto(&pos, 13);
                pWork->em[6].em.setGoto(&pos, 13);
                pWork->em[5].em.setFindPL();
                pWork->em[6].em.setFindPL();
                step++;
                break;
            case 1:
                pWork->em[0].em.setEm(0xD0, -1, false, true, true);
                pWork->em[1].em.setEm(0xD1, -1, false, true, true);
                pWork->em[0].em.setGoto(&pos, 13);
                pWork->em[1].em.setGoto(&pos, 13);
                pWork->em[0].em.setFindPL();
                pWork->em[1].em.setFindPL();
                step++;
                is_more = false;
                break;
            }
        }
        SceSleep(1);
    } while (is_more);
    SceExit();
}

/* Takes a half that lies in the wrong place out again. */
static void takeTask(int at)
{
    u32 item = 0;
    u32 mes = 0;

    switch (at) {
    case 2:
        if (RSF_CK(pG->room_no, RSF_HALF_0_LEFT)) {
            item = 0x80;
            mes = 3;
        } else if (RSF_CK(pG->room_no, RSF_HALF_1_LEFT)) {
            item = 0x87;
            mes = 4;
        }
        break;
    case 3:
        if (RSF_CK(pG->room_no, RSF_HALF_0_RIGHT)) {
            item = 0x80;
            mes = 5;
        } else if (RSF_CK(pG->room_no, RSF_HALF_1_RIGHT)) {
            item = 0x87;
            mes = 6;
        }
        break;
    }
    SceMesSet(mes, 0, 1, 100, mesBottom());
    if (SceMesGetSelection() == 2) {
        SceExit();
    }
    SceAtExecute(item);
    while (!SceAtItemFlgCk(item)) {
        SceSleep(1);
    }
    switch (at) {
    case 2:
        if (RSF_CK(pG->room_no, RSF_HALF_0_LEFT)) {
            RSF_OFF(pG->room_no, RSF_HALF_0_LEFT);
        } else if (RSF_CK(pG->room_no, RSF_HALF_1_LEFT)) {
            RSF_OFF(pG->room_no, RSF_HALF_1_LEFT);
        }
        SceAtSetEnable(0xD, false);
        SceAtSetEnable(0xF, true);
        SceAtSetEnable(9, true);
        SceAtSetEnable(0xA, true);
        break;
    case 3:
        if (RSF_CK(pG->room_no, RSF_HALF_0_RIGHT)) {
            RSF_OFF(pG->room_no, RSF_HALF_0_RIGHT);
        } else if (RSF_CK(pG->room_no, RSF_HALF_1_RIGHT)) {
            RSF_OFF(pG->room_no, RSF_HALF_1_RIGHT);
        }
        SceAtSetEnable(0xE, false);
        SceAtSetEnable(2, true);
        SceAtSetEnable(0xB, true);
        SceAtSetEnable(0xC, true);
        break;
    }
    SceExit();
}

/* The player looks at an empty place. */
static void lockTask(int at)
{
    int cut = 7;

    switch (at) {
    case 2:
        cut = 7;
        break;
    case 3:
        cut = 8;
        break;
    }
    if (isJapanese() == true) {
        SceUpCut(cut, -1, -1, UP_CUT_ATTR_CAMERA_STAYS);
    }
    if (ItemMgr.num(ITEM_GOLDEN_SWORD) || ItemMgr.num(ITEM_PLATINUM_SWORD)) {
        SubScreenOpen(SS_OPEN_ITEM, SS_ATTR_EVENT);
    } else {
        CamCtrl.Comeback(0);
    }
    SceExit();
}

/* Waits until a half is used in one of the two places. */
static void putTask()
{
    int at = 2;
    int kind = 0;

    do {
        int is_put = false;

        if (ItemMgr.check(ITEM_GOLDEN_SWORD)) {
            is_put = true;
            kind = 0;
            at = SceAtHitCheck(9) ? 2 : 3;
        }
        if (ItemMgr.check(ITEM_PLATINUM_SWORD)) {
            is_put = true;
            kind = 1;
            at = SceAtHitCheck(10) ? 2 : 3;
        }
        if (is_put) {
            putItem(kind, at);
        }
        SceSleep(1);
    } while (!RSF_CK(pG->room_no, RSF_DOOR_OPEN));
    SceExit();
}

static void putItem(int kind, int at)
{
    cObj* door = SmdGetObjPtr(0x18);
    u32 item = 0;
    u32 mes = 0;

    switch (at) {
    case 2:
        SceAtSetEnable(0xF, false);
        if (kind == 0) {
            RSF_ON(pG->room_no, RSF_HALF_0_LEFT);
            Flg_off(pG->item_flag, 11);
            item = 0x80;
            mes = 1;
        } else {
            RSF_ON(pG->room_no, RSF_HALF_1_LEFT);
            Flg_off(pG->item_flag, 12);
            item = 0x87;
            mes = 2;
        }
        SceAtSetEnable(9, false);
        SceAtSetEnable(0xA, false);
        break;
    case 3:
        SceAtSetEnable(2, false);
        if (kind == 0) {
            RSF_ON(pG->room_no, RSF_HALF_0_RIGHT);
            Flg_off(pG->item_flag, 11);
            item = 0x80;
            mes = 1;
        } else {
            RSF_ON(pG->room_no, RSF_HALF_1_RIGHT);
            Flg_off(pG->item_flag, 12);
            item = 0x87;
            mes = 2;
        }
        SceAtSetEnable(0xB, false);
        SceAtSetEnable(0xC, false);
        break;
    }
    while (FadeCheck(0)) {
        SceSleep(1);
    }
    SceAtSetEnable(item, true);
    setItem(SceAtItemModelPtr(item), at);
    RoomSeCall(3, &door->pos, 0, 0, NULL);
    if (isJapanese() == true) {
        SceMesSet(mes, 0, 1, 100, mesBottom());
    }
    if (RSF_CK(pG->room_no, RSF_HALF_0_LEFT) && RSF_CK(pG->room_no, RSF_HALF_1_RIGHT)) {
        SceExec(SCE_TASK_ANY, (void*)doorTask, NULL, 0, SCE_PRIORITY_2, NULL);
    }
}

/* Both halves are in their places: the door opens. */
static void doorTask()
{
    u32 bin;
    u32 tpl;
    cObj* door = SmdGetObjPtr(0x18);

    SceEventStart(true);
    SceAtSetEnable(0x80, false);
    SceAtSetEnable(0x87, false);
    SceAtSetEnable(0xD, false);
    SceAtSetEnable(0xE, false);
    pWork->obj_right = NULL;
    if (ItemGetBinTplAddr(ITEM_PLATINUM_SWORD, &bin, &tpl) == true) {
        pWork->obj_right = SetObj00(bin, tpl, &pWork->right_pos, &item_ang[1]);
        OyaSetObj00(pWork->obj_right, (cEm*)door, 0);
        pWork->obj_right->setNoSuspend(1);
        SceSleep(1);
    }
    pWork->obj_left = NULL;
    if (ItemGetBinTplAddr(ITEM_GOLDEN_SWORD, &bin, &tpl) == true) {
        pWork->obj_left = SetObj00(bin, tpl, &item_pos[0], &item_ang[0]);
        SceSleep(1);
    }
    RSF_ON(pG->room_no, RSF_DOOR_OPEN);
    CamCtrl.CutCall(3);
    SceSetEventCancel(true, (void*)doorEnd, NULL, -1, true);
    RoomSeCall(0, &door->pos, 0, 0, door);
    EstSet(NULL, -1, NULL, NULL, 1, 0, 1, 0, NULL, NULL);
    while (door->pos.z < -9500.0f) {
        door->pos.z += 30.0f;
        door->matUpdate();
        SceSleep(1);
    }
    while (!CamCtrl.IsMotionEnd()) {
        SceSleep(1);
    }
    SceSetEventCancel(false, NULL, NULL, -1, true);
    doorEnd();
}

static void doorEnd()
{
    SmdGetObjPtr(0x18)->pos.z = -9500.0f;
    SmdGetObjPtr(0x18)->matUpdate();
    SceAtSetEnable(1, true);
    Flg_on(pG->door_flag, 68);
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}

/* Shows a half in one of the two places. */
static void setItem(cModel* model, int at)
{
    u32 at_no = 0;

    model->ot_kind = 0;
    switch (at) {
    case 2:
        model->pos = item_pos[0];
        model->ang = item_ang[0];
        at_no = 0xD;
        break;
    case 3:
        model->pos = item_pos[1];
        model->ang = item_ang[1];
        at_no = 0xE;
        break;
    }
    model->matUpdate();
    SceAtSetEnable(at_no, true);
}

static void openBox(int no)
{
    switch (no) {
    case 0:
        OpenBoxMain(OPEN_BOX_DOORS, false, 0x1A, 7, 8, -1);
        break;
    case 1:
        OpenBoxMain(OPEN_BOX_DOORS, false, 0x1A, 4, 5, -1);
        break;
    }
}

static void setOpenedBox(int no)
{
    switch (no) {
    case 0:
        OpenBoxMain(OPEN_BOX_DOORS, true, 0x1A, 7, 8, -1);
        break;
    case 1:
        OpenBoxMain(OPEN_BOX_DOORS, true, 0x1A, 4, 5, -1);
        break;
    }
    SceExit();
}

/* The music plays from the first sight of the player until the last enemy is dead. */
static void strTask()
{
    for (;;) {
        while (SceCkFindPL(NULL) != 1) {
            SceSleep(1);
        }
        SndRoomStrStart(1, 0, true);
        while (SceCountEmAlive(0x11, -1)) {
            SceSleep(1);
        }
        SndRoomStrStop(2);
    }
}
