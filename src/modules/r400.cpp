#include "noname.h"
#include "flag_rsf.h"
#include "EtcModel.h"
#include "em10.h"
#include "em_door.h"
#include "em_set.h"
#include "em_window.h"
#include "em_wrap.h"
#include "event.h"
#include "game.h"
#include "global.h"
#include "libc.h"
#include "light.h"
#include "main_mem.h"
#include "mercenaries.h"
#include "obj13.h"
#include "player.h"
#include "rnd.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "scr_smd.h"

struct R400_WORK {
    u32 em_num;                      /* 0x00: enemies in the room now */
    u8 field_0x04[0x4];              /* 0x04 */
    u32 em_total;                    /* 0x08: all that have come */
    u32 delete_time;                 /* 0x0C: frames since the last deleteEnemies */
    u32 time;                        /* 0x10 */
};

static R400_WORK* pWork;

static Vec start_pos[3] = {
    { -12400.0f, 2576.0f, 31080.0f }, { -7526.0f, 4232.0f, -8319.0f }, { 25337.0f, 1110.0f, -704.0f }
};
static Vec start_ang[3] = { { 0.0f, 2.486f, 0.0f }, { 0.0f, 0.63f, 0.0f }, { 0.0f, -1.66f, 0.0f } };

static void openBox(int no);
static void setBoxOpen(int no);
static void setLadder(u32 no);
static void resetEnemy(u32 no, int second);
static int setEnemy(u32 no, int limit);
static void deleteEnemies();

void R400Init()
{
    pWork = (R400_WORK*)mem_calloc(sizeof(R400_WORK), NULL, 0, true, 13, 16);
    STA_ON(STATUS_FLAG_53);
    setLadder(5);
    setLadder(6);
    setLadder(7);
    setLadder(0x24);
    EvtMgr.SetEmWindowFcv(DataAdr(pG->room_data, 46), DataAdr(pG->room_data, 47), DataAdr(pG->room_data, 48));

    cEmWindow* window;
    if (getRoomEtcWindow(0, &window, 1)) {
        window->SetBreakModel();
    }
    MercSysInitStage();

    MercSysInitWork init;
    memset(&init, 0, sizeof(init));
    u32 no = Rnd() % 3;
    init.pos = start_pos[no];
    init.ang = start_ang[no];
    init.field_0x20 = 0;
    init.camera_motion = (void*)DataAdr(pG->room_data, 49);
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
    SceSetItemEvent(0xB, 0x98, 3, -1, (void*)openBox, (void*)setBoxOpen, (void*)0x46, false);
    SceSetItemEvent(0xD, 0x9A, 4, -1, (void*)openBox, (void*)setBoxOpen, (void*)0x47, false);
    SceSetItemEvent(0xE, 0x9B, 5, -1, (void*)openBox, (void*)setBoxOpen, (void*)0x48, false);

    cEmDoor* door;
    cEmDoor* door2;
    if (getRoomEtcDoor(0x25, &door, 1) && getRoomEtcDoor(0x26, &door2, 1)) {
        door->setDoor(door2);
    }
}

static void openBox(int no)
{
    OpenBoxMain((OpenBoxType)3, false, 0x5B, no, -1, -1);
}

static void setBoxOpen(int no)
{
    OpenBoxMain((OpenBoxType)3, true, 0x5B, no, -1, -1);
    SceExit();
}

static void setEnemies0()
{
    setEnemy(0xB, 1);
    setEnemy(0xC, 1);
    setEnemy(0x40, 1);
    setEnemy(0x41, 1);
    setEnemy(0xD, 1);
    setEnemy(0x42, 1);
    setEnemy(0x43, 1);
    setEnemy(0xE, 1);
    setEnemy(0x44, 1);
    setEnemy(0xF, 1);
    setEnemy(2, 1);
    setEnemy(3, 1);
    setEnemy(4, 1);
    setEnemy(0xA, 1);
    setEnemy(0x10, 1);
    setEnemy(0x13, 1);
}

static void setEnemies1()
{
    setEnemy(0x24, 1);
    setEnemy(0x25, 1);
    setEnemy(0x26, 1);
    setEnemy(0x27, 1);
    setEnemy(0x19, 1);
    setEnemy(0x1F, 1);
    setEnemy(0x23, 1);
    setEnemy(0x2B, 1);
    setEnemy(0x34, 1);
    setEnemy(0x3A, 1);
    setEnemy(0x3B, 1);
    setEnemy(0x3F, 1);
}

static void setEnemies2()
{
    setEnemy(0x64, 1);
    setEnemy(0x65, 1);
    setEnemy(0x66, 1);
    setEnemy(0x46, 1);
    setEnemy(0x47, 1);
    setEnemy(0x48, 1);
    setEnemy(0x1A, 1);
    setEnemy(0x1B, 1);
    setEnemy(0x49, 1);
    setEnemy(0x4A, 1);
    setEnemy(0x68, 1);
    setEnemy(0x1C, 1);
    setEnemy(0x1D, 1);
    setEnemy(0x69, 1);
    setEnemy(0x6A, 1);
    setEnemy(0x67, 1);
    setEnemy(0x49, 1);
    setEnemy(0x1E, 1);
    setEnemy(0x6B, 1);
    setEnemy(0x6C, 1);
    setEnemy(0x4B, 1);
    setEnemy(0x1E, 1);
    setEnemy(0x45, 1);
    setEnemy(0x4C, 1);
    setEnemy(0x59, 1);
    setEnemy(0x84, 1);
    setEnemy(0x80, 1);
    setEnemy(0x89, 1);
    setEnemy(0x8F, 1);
    setEnemy(0x92, 1);
    setEnemy(0xA8, 1);
    setEnemy(0xB2, 1);
    setEnemy(0xB6, 1);
    setEnemy(0xBF, 1);
    setEnemy(0xC4, 1);
}

static void setEnemies3()
{
    setEnemy(0x20, 1);
    setEnemy(0x14, 1);
    setEnemy(0x15, 1);
    setEnemy(0x22, 1);
    setEnemy(0x16, 1);
    setEnemy(0x17, 1);
    setEnemy(0x18, 1);
    setEnemy(0x21, 1);
    setEnemy(0x60, 1);
    setEnemy(0x63, 1);
    setEnemy(0x6D, 1);
    setEnemy(0x72, 1);
    setEnemy(0x73, 1);
}

static void setEnemies4()
{
    setEnemy(0x5A, 1);
    setEnemy(0x5B, 1);
    setEnemy(0x5E, 1);
    setEnemy(0x5C, 1);
    setEnemy(0x5D, 1);
    setEnemy(0x5F, 1);
}

static void setEnemies5()
{
    setEnemy(0x55, 1);
    setEnemy(0x57, 1);
    setEnemy(0x53, 1);
    setEnemy(0x4E, 1);
    setEnemy(0x4D, 1);
    setEnemy(0x4F, 1);
    setEnemy(0x54, 1);
    setEnemy(0x58, 1);
    setEnemy(0x56, 1);
    setEnemy(0x52, 1);
    setEnemy(0x50, 1);
    setEnemy(0x51, 1);
    setEnemy(0x74, 1);
    setEnemy(0x75, 1);
}

static void setEnemies6()
{
    setEnemy(0x2C, 1);
    setEnemy(0x2E, 1);
    setEnemy(0x30, 1);
    setEnemy(0x32, 1);
    setEnemy(0x2D, 1);
    setEnemy(0x2F, 1);
    setEnemy(0x31, 1);
    setEnemy(0x33, 1);
}

static void setEnemiesItem0()
{
    setEnemy(0x3C, 1);
    setEnemy(0x3D, 1);
    setEnemy(0x3E, 1);
}

static void setEnemiesItem1()
{
    setEnemy(0x35, 1);
    setEnemy(0x36, 1);
    setEnemy(0x37, 1);
    setEnemy(0x38, 1);
    setEnemy(0x39, 1);
}

static void setEnemiesItem2()
{
    setEnemy(0x28, 1);
    setEnemy(0x29, 1);
    setEnemy(0x2A, 1);
}

void R400Main()
{
    if (!STA_CK(STATUS_FLAG_13)) {
        pWork->em_num = SceCountEmAlive(0x10, 0x20);
        if (pWork->delete_time == 1 && !RMF_CK(0)) {
            pWork->em_total = pWork->em_num;
            RMF_ON(0);
        }
        pWork->delete_time++;
        if (pWork->delete_time > 300) {
            pWork->delete_time = 1;
            deleteEnemies();
        }
        if (!isJapanese()) {
            GameAddPoint((LVADD)14);
        }
        pWork->time++;
        if (pWork->time > 450) {
            RMF_ON(1);
        }
        if (RMF_CK(1)) {
            if (Flg_ck(pG->field_0x1d0, 0)) {
                setEnemies0();
            }
            if (Flg_ck(pG->field_0x1d0, 1)) {
                setEnemies1();
            }
            if (Flg_ck(pG->field_0x1d0, 2)) {
                setEnemies2();
            }
            if (Flg_ck(pG->field_0x1d0, 3)) {
                setEnemies3();
            }
            if (Flg_ck(pG->field_0x1d0, 4)) {
                setEnemies4();
            }
            if (Flg_ck(pG->field_0x1d0, 5)) {
                setEnemies5();
            }
            if (Flg_ck(pG->field_0x1d0, 6)) {
                setEnemies6();
            }
            if (RMF_CK(16) && pWork->em_num < 7) {
                resetEnemy(0x11, 0);
                resetEnemy(0x12, 1);
                RMF_OFF(16);
            }
            if (RMF_CK(17) && pWork->em_num < 7) {
                resetEnemy(0x61, 0);
                resetEnemy(0x62, 1);
                RMF_OFF(17);
            }
            if (RMF_CK(18) && pWork->em_num < 7) {
                resetEnemy(0x76, 0);
                resetEnemy(0x77, 1);
                RMF_OFF(18);
            }
            if (SceAtItemFlgCk(0x80) == 1 && !RSF_CK(pG->room_no, 0) && Flg_ck(pG->field_0x1d0, 8)) {
                RSF_ON(pG->room_no, 0);
                setEnemiesItem0();
            }
            if (SceAtItemFlgCk(0x81) == 1 && !RSF_CK(pG->room_no, 1) && Flg_ck(pG->field_0x1d0, 9)) {
                RSF_ON(pG->room_no, 1);
                setEnemiesItem1();
            }
            if (SceAtItemFlgCk(0x82) == 1 && !RSF_CK(pG->room_no, 2) && Flg_ck(pG->field_0x1d0, 10)) {
                RSF_ON(pG->room_no, 2);
                setEnemiesItem2();
            }
            if (pWork->em_total != 0 && pWork->em_total - pWork->em_num >= 10 && !RMF_CK(3)) {
                RMF_ON(3);
                RMF_ON(16);
            }
            if (pWork->em_total != 0 && pWork->em_total - pWork->em_num >= 25 && !RMF_CK(4)) {
                RMF_ON(4);
                RMF_ON(17);
            }
            if (pWork->em_total != 0 && pWork->em_total - pWork->em_num >= 35 && !RMF_CK(5)) {
                RMF_ON(5);
                RMF_ON(18);
            }
        }
    }
    if (Flg_ck(pG->field_0x1d0, 33)) {
        if (!RMF_CK(7)) {
            RMF_ON(7);
            SmdSetTrans(0x1E, 0);
        }
    } else {
        if (RMF_CK(7)) {
            RMF_OFF(7);
            SmdSetTrans(0x1E, 1);
        }
    }
}

/* Ada has motions of her own on a ladder. */
static void setLadder(u32 no)
{
    cObjLadder* ladder;
    u32 das;

    if (getRoomEtcLadder(no, &ladder, 1) && pG->field_0x7eea == 2 && EtcGetDasAddr(6, &das)) {
        u32 motion[20];

        motion[0] = DataAdr(pG->room_data, 39);
        motion[1] = DataAdr(pG->room_data, 40);
        motion[2] = DataAdr(pG->room_data, 41);
        motion[3] = DataAdr(pG->room_data, 42);
        motion[4] = DataAdr(pG->room_data, 43);
        motion[5] = DataAdr(pG->room_data, 44);
        motion[6] = GetEtcAddr(das, "et06000.fcv");
        motion[7] = GetEtcAddr(das, "et06001.fcv");
        motion[8] = GetEtcAddr(das, "et06002.fcv");
        motion[9] = DataAdr(pG->room_data, 45);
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

/* One of the two strong enemies: he comes at the place that is the farthest from the player, also when he was dead. */
static void resetEnemy(u32 no, int second)
{
    pG->em_list[no].flag &= ~0x2;
    ClearEmDie(no);

    cEmWrap em;
    em.setEm(no, -1, true, true, true);
    if (em.isActive()) {
        em.setFindPL();
    }

    EM_LIST* list;
    if (Flg_ck(pG->field_0x1d0, 2)) {
        if (second == 0) {
            list = &pG->em_list[0x11];
        } else {
            list = &pG->em_list[0x12];
        }
    } else if (Flg_ck(pG->field_0x1d0, 32)) {
        if (second == 0) {
            list = &pG->em_list[0x61];
        } else {
            list = &pG->em_list[0x62];
        }
    } else {
        if (second == 0) {
            list = &pG->em_list[0x75];
        } else {
            list = &pG->em_list[0x76];
        }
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

/* An enemy comes and runs to the player; 1 = he did. */
static int setEnemy(u32 no, int limit)
{
    if (RMF_CK(16)) {
        return 0;
    }
    if (RMF_CK(17)) {
        return 0;
    }
    if (RMF_CK(18)) {
        return 0;
    }
    if (limit == 1 && pWork->em_num >= 8) {
        return 0;
    }
    if (pG->em_list[no].flag & 0x2) {
        return 0;
    }

    cEmWrap em;
    em.setEm(no, -1, true, true, true);
    em.setGoto(&pPL->pos, 0xF);
    pWork->em_total++;
    pWork->em_num++;
    return 1;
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
