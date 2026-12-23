/* Room 10a: the water with the rock that rolls, and enemies in three groups, the next when few are left */
#include "new.h"
#include "flag_rsf.h"
#include "atari.h"
#include "eff_sys.h"
#include "em_rock.h"
#include "em_set.h"
#include "em_wrap.h"
#include "esp_call.h"
#include "global.h"
#include "light.h"
#include "main_mem.h"
#include "ps2snd.h"
#include "roomdata.h"
#include "sce_at.h"
#include "sce_sys.h"

/* What the game remembers of this room. */
enum R10A_SAVE_FLAG {
    RSF_EM_SET_1 = 0,
    RSF_EM_SET_2 = 1,
    RSF_ROCK_ROLLED = 2
};

/* What holds until the player leaves. */
enum R10A_ROOM_FLAG {
    RMF_BGM_TASK_ON = 0
};

struct R10A_WORK {
    u32 field_0x00;                  /* 0x00 */
    cEmWrap em0[10];                 /* 0x04 */
    cEmWrap em1[5];                  /* 0x7C */
    cEmWrap em2[5];                  /* 0xB8 */
    cEmRock* rock;                   /* 0xF4 */
};

static R10A_WORK* pWork;

static void setEm0();
static void setEm1();
static void setEm2();
static void bgmTask();
static void setEmTask();

static const AtEffInfo eff_info = {
    1, 1, 0x2C, 1, 0x2F, 1, 0x2E, 1, 0x2D, 1, 0x20, 1, 0x20, 1, 0x2B, 1, 0x2F
};

static void setEm0()
{
    pWork->em0[0].setEm(0xB1, 0, false, true, true);
    pWork->em0[1].setEm(0xB2, 0, false, true, true);
    pWork->em0[2].setEm(0xB3, 0, false, true, true);
    pWork->em0[3].setEm(0xB4, 0, false, true, true);
    pWork->em0[4].setEm(0xB5, 0, false, true, true);
    pWork->em0[5].setEm(0xB6, 0, false, true, true);
    pWork->em0[6].setEm(0xB7, 0, false, true, true);
    pWork->em0[7].setEm(0xB8, 0, false, true, true);
    pWork->em0[8].setEm(0xB9, 0, false, true, true);
    pWork->em0[9].setEm(0xBA, 0, false, true, true);
}

static void setEm1()
{
    pWork->em1[0].setEm(0xAE, 0, false, true, true);
    pWork->em1[1].setEm(0xC4, 0, false, true, true);
    pWork->em1[2].setEm(0xC5, 0, false, true, true);
    pWork->em1[3].setEm(0xC6, 0, false, true, true);
    pWork->em1[4].setEm(0xC7, 0, false, true, true);
}

static void setEm2()
{
    pWork->em2[0].setEm(0x72, 0, false, true, true);
    pWork->em2[1].setEm(0x73, 0, false, true, true);
    pWork->em2[2].setEm(0x85, 0, false, true, true);
    pWork->em2[3].setEm(0x86, 0, false, true, true);
    pWork->em2[4].setEm(0x9F, 0, false, true, true);
}

void R10aInit()
{
    pWork = (R10A_WORK*)mem_calloc(sizeof(R10A_WORK), NULL, 0, true, 13, 16);
    EatMgr.registEffInfo(EAT_EFFECT_TYPE_WATER, &eff_info);
    SceAtDataSet_exec(4, SCE_LEVEL_ANY, 0, (void*)bgmTask, NULL, 1);
    SceAtDataSet_exec(5, SCE_LEVEL_ANY, 0, (void*)bgmTask, NULL, 1);
    SceAtDataSet_exec(2, SCE_LEVEL_ANY, 0, (void*)setEmTask, NULL, 1);
    if (!RSF_CK(pG->room_no, RSF_ROCK_ROLLED)) {
        Vec pos;
        Vec ang;
        u32 tpl;

        pos.x = -43779.0f;
        pos.y = 18285.0f;
        pos.z = 67184.0f;
        ang.x = 0.0f;
        ang.y = 0.39f;
        ang.z = 0.0f;
        EspDataLoad(DataAdr(pG->room_data, 46), 0xCC, ESP_DATALOAD_FLG_0);
        if (!EspGetEfmTplAddr(0x20, &tpl)) {
            return;
        }
        cEmRock* rock = SetRock(DataAdr(pG->room_data, 32), tpl, &pos, &ang, 1);
        pWork->rock = rock;
        if (rock) {
            u32 mot[16];

            mot[0] = DataAdr(pG->room_data, 33);
            mot[1] = DataAdr(pG->room_data, 34);
            mot[2] = DataAdr(pG->room_data, 35);
            mot[3] = DataAdr(pG->room_data, 36);
            mot[4] = DataAdr(pG->room_data, 37);
            mot[5] = DataAdr(pG->room_data, 38);
            mot[6] = DataAdr(pG->room_data, 39);
            mot[7] = DataAdr(pG->room_data, 40);
            mot[8] = DataAdr(pG->room_data, 41);
            mot[9] = DataAdr(pG->room_data, 42);
            mot[10] = DataAdr(pG->room_data, 43);
            mot[11] = DataAdr(pG->room_data, 44);
            mot[12] = DataAdr(pG->room_data, 45);
            mot[13] = DataAdr(pG->room_data, 47);
            mot[14] = DataAdr(pG->room_data, 48);
            mot[15] = DataAdr(pG->room_data, 49);
            rock->setPlMotion(mot);
            rock->setScale(4.2f);
        }
        {
            EM_LIST list;

            list.id = 0x12;
            list.type = 1;
            list.set_no = 0x1C;
            list.em_flag = 0;
            list.pos_x = -4451;
            list.pos_y = 1597;
            list.pos_z = 6384;
            list.ang_x = 0;
            list.ang_y = 1001;
            list.ang_z = 0;
            list.hp = 0;
            list.guard_r = 1;
            list.character = 1;
            EmSetEvent(&list);
            list.id = 0x12;
            list.type = 0;
            list.set_no = 0x1C;
            list.em_flag = 0;
            list.pos_x = -4330;
            list.pos_y = 1597;
            list.pos_z = 6371;
            list.ang_x = 0;
            list.ang_y = -1547;
            list.ang_z = 0;
            list.hp = 0;
            list.guard_r = 1;
            list.character = 1;
            EmSetEvent(&list);
            list.id = 0x12;
            list.type = 3;
            list.set_no = 0x1C;
            list.em_flag = 0;
            list.pos_x = -4558;
            list.pos_y = 1597;
            list.pos_z = 6409;
            list.ang_x = 0;
            list.ang_y = 1456;
            list.ang_z = 0;
            list.hp = 0;
            list.guard_r = 1;
            list.character = 1;
            EmSetEvent(&list);
        }
    }
    setEm0();
    if (RSF_CK(pG->room_no, RSF_EM_SET_1)) {
        setEm1();
    }
    if (RSF_CK(pG->room_no, RSF_EM_SET_2)) {
        setEm2();
    }
}

void R10aMain()
{
    setPlWaterOtType();
    if (!RSF_CK(pG->room_no, RSF_ROCK_ROLLED)) {
        if (pWork->rock && (pWork->rock->em_flag & 1)) {
            RSF_ON(pG->room_no, RSF_ROCK_ROLLED);
        }
    }
}

static void bgmTask()
{
    int play = 0;

    if (RMF_CK(RMF_BGM_TASK_ON)) {
        SceExit();
    }
    RMF_ON(RMF_BGM_TASK_ON);
    for (;;) {
        if (SceCkFindPL(NULL) == true) {
            if (play == 0) {
                SndRoomStrStart(1, 0xF, true);
                play = 1;
            }
        } else {
            if (play == 1) {
                SndRoomStrStop(3);
                play = 0;
            }
        }
        SceSleep(1);
    }
}

static void setEmTask()
{
    u32 num = 0;

    if (pWork->em0[0].isActive() == true) {
        num++;
    }
    if (pWork->em0[1].isActive() == true) {
        num++;
    }
    if (pWork->em0[2].isActive() == true) {
        num++;
    }
    if (pWork->em0[3].isActive() == true) {
        num++;
    }
    if (pWork->em0[4].isActive() == true) {
        num++;
    }
    if (pWork->em0[5].isActive() == true) {
        num++;
    }
    if (pWork->em0[6].isActive() == true) {
        num++;
    }
    if (pWork->em0[7].isActive() == true) {
        num++;
    }
    if (pWork->em0[8].isActive() == true) {
        num++;
    }
    if (pWork->em0[9].isActive() == true) {
        num++;
    }
    if (RSF_CK(pG->room_no, RSF_EM_SET_1)) {
        if (pWork->em1[0].isActive() == true) {
            num++;
        }
        if (pWork->em1[1].isActive() == true) {
            num++;
        }
        if (pWork->em1[2].isActive() == true) {
            num++;
        }
        if (pWork->em1[3].isActive() == true) {
            num++;
        }
        if (pWork->em1[4].isActive() == true) {
            num++;
        }
    }
    if (RSF_CK(pG->room_no, RSF_EM_SET_1)) {
        if (!RSF_CK(pG->room_no, RSF_EM_SET_2) && num < 6) {
            RSF_ON(pG->room_no, RSF_EM_SET_2);
            setEm2();
        }
    }
    if (!RSF_CK(pG->room_no, RSF_EM_SET_1) && num < 6) {
        RSF_ON(pG->room_no, RSF_EM_SET_1);
        setEm1();
    }
    SceExit();
}
