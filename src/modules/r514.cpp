/* Room 514: a door that opens when the player looks at it, and enemies */
#include "noname.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "em.h"
#include "em_door.h"
#include "em_wrap.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "pl_sub.h"
#include "player.h"
#include "ps2snd.h"
#include "read.h"
#include "room_sub.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"

/* What the game remembers of this room. */
enum R514_SAVE_FLAG {
    RSF_DOOR_OPEN = 0,
};

struct R514_WORK {
    cEmWrap em[23];                  /* 0x00 */
    cEmDoor* door;                   /* 0x114 */
};

static R514_WORK* pWork;

static void enemyTask0();
static void enemyTask1();
static void enemyTask2();
static void enemyTask3();
static void doorLook();

void R514Init()
{
    pWork = (R514_WORK*)mem_calloc(sizeof(R514_WORK), NULL, 0, true, 13, 16);
    PlRegistMotion(0, 0, 0, 0, 0, 0, 0, 0, DataAdr(pG->room_data, 31), DataAdr(pG->room_data, 32), DataAdr(pG->room_data, 33), DataAdr(pG->room_data, 34));
    EmReadSearch(0x1D, NULL, 0);
    if (!RSF_CK(pG->room_no, RSF_DOOR_OPEN)) {
        getRoomEtcDoor(8, &pWork->door, 1);
        if (pWork->door) {
            pWork->door->setCloseLock();
            SceAtDataSet_exec(10, SCE_LEVEL_ANY, 0, (void*)doorLook, NULL, 1);
        } else {
            SceAtSetEnable(10, false);
        }
    } else {
        SceAtSetEnable(10, false);
    }
    SceAtDataSet_exec(5, SCE_LEVEL_ANY, 0, (void*)enemyTask0, NULL, 1);
    SceAtDataSet_exec(6, SCE_LEVEL_ANY, 0, (void*)enemyTask1, NULL, 1);
    SceAtDataSet_exec(7, SCE_LEVEL_ANY, 0, (void*)enemyTask2, NULL, 1);
    SceAtDataSet_exec(8, SCE_LEVEL_ANY, 0, (void*)enemyTask3, NULL, 1);
    EmSetSub((EM_WRAP_NO)0, (EM_LIST_NO)40, 0, pWork->em);
    EmSetSub((EM_WRAP_NO)1, (EM_LIST_NO)43, 0, pWork->em);
}

void R514Main()
{
}

/* The more enemies are left, the fewer new ones come. */
static void enemyTask0()
{
    EmFarDelete(2, (EM_WRAP_NO)23, 1, pWork->em);
    switch (SceCountEmAlive(0x10, 0x20)) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        EmSetSub((EM_WRAP_NO)5, (EM_LIST_NO)47, 0, pWork->em);
        SceSleep(1);
    case 6:
        EmSetSub((EM_WRAP_NO)4, (EM_LIST_NO)46, 0, pWork->em);
        SceSleep(1);
    case 7:
        EmSetSub((EM_WRAP_NO)3, (EM_LIST_NO)45, 0, pWork->em);
        SceSleep(1);
    case 8:
        EmSetSub((EM_WRAP_NO)2, (EM_LIST_NO)44, 0, pWork->em);
        break;
    }
    SceExit();
}

static void enemyTask1()
{
    EmFarDelete(4, (EM_WRAP_NO)23, 1, pWork->em);
    switch (SceCountEmAlive(0x10, 0x20)) {
    case 0:
    case 1:
    case 2:
        EmSetSub((EM_WRAP_NO)7, (EM_LIST_NO)49, 0, pWork->em);
        SceSleep(1);
    case 3:
        EmSetSub((EM_WRAP_NO)6, (EM_LIST_NO)48, 0, pWork->em);
        SceSleep(1);
    case 4:
        EmSetSub((EM_WRAP_NO)13, (EM_LIST_NO)55, 0, pWork->em);
        SceSleep(1);
    case 5:
        EmSetSub((EM_WRAP_NO)12, (EM_LIST_NO)54, 0, pWork->em);
        SceSleep(1);
    case 6:
        EmSetSub((EM_WRAP_NO)10, (EM_LIST_NO)52, 0, pWork->em);
        SceSleep(1);
    case 7:
        EmSetSub((EM_WRAP_NO)9, (EM_LIST_NO)51, 0, pWork->em);
        SceSleep(1);
    case 8:
        EmSetSub((EM_WRAP_NO)8, (EM_LIST_NO)50, 0, pWork->em);
        break;
    }
    SceExit();
}

static void enemyTask2()
{
    EmFarDelete(3, (EM_WRAP_NO)23, 1, pWork->em);
    switch (SceCountEmAlive(0x10, 0x20)) {
    case 0:
    case 1:
    case 2:
    case 3:
        EmSetSub((EM_WRAP_NO)20, (EM_LIST_NO)62, 0, pWork->em);
        SceSleep(1);
    case 4:
        EmSetSub((EM_WRAP_NO)18, (EM_LIST_NO)60, 0, pWork->em);
        SceSleep(1);
    case 5:
        EmSetSub((EM_WRAP_NO)17, (EM_LIST_NO)59, 0, pWork->em);
        SceSleep(1);
    case 6:
        EmSetSub((EM_WRAP_NO)16, (EM_LIST_NO)58, 0, pWork->em);
        SceSleep(1);
    case 7:
        EmSetSub((EM_WRAP_NO)15, (EM_LIST_NO)57, 0, pWork->em);
        SceSleep(1);
    case 8:
        EmSetSub((EM_WRAP_NO)14, (EM_LIST_NO)56, 0, pWork->em);
        break;
    }
    SceExit();
}

static void enemyTask3()
{
    EmFarDelete(6, (EM_WRAP_NO)23, 1, pWork->em);
    switch (SceCountEmAlive(0x10, 0x20)) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        EmSetSub((EM_WRAP_NO)22, (EM_LIST_NO)64, 0, pWork->em);
        SceSleep(1);
    case 7:
        EmSetSub((EM_WRAP_NO)21, (EM_LIST_NO)63, 0, pWork->em);
        SceSleep(1);
    case 8:
        EmSetSub((EM_WRAP_NO)19, (EM_LIST_NO)61, 0, pWork->em);
        break;
    }
    SceExit();
}

static void doorLook()
{
    if (pPL->pos.x < 5795.16f) {
        SndCall(6, 1, NULL, 0, 0, NULL);
        SceMesSet(0xB3, 1, 1, 100, mesBottom());
        SceAtSetEnable(10, false);
        RSF_ON(pG->room_no, RSF_DOOR_OPEN);
        pWork->door->setNormal();
        Flg_on(pG->door_flag, 151);
    } else {
        SndCall(6, 2, NULL, 0, 0, NULL);
        SceMesSet(0xB2, 1, 1, 100, mesBottom());
    }
    SceExit();
}
