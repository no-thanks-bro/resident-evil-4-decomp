#include "stage.h"
#include "EtcModel.h"
#include "dvd.h"
#include "em_item.h"
#include "global.h"
#include "id_sys.h"
#include "libc.h"
#include "main_mem.h"
#include "merchant.h"
#include "mes.h"
#include "ps2scheduler.h"
#include "roomdata.h"
#include "sce_com.h"
#include "sub.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/stage.cpp"

/* The room files that hold the lists of enemies, by the number of checkEmListNo() */
static int emListFile[] = {
    0x426, 0x427, 0x428, 0x429, 0x42A, 0x42B, 0x42C, 0x42D, 0x42E, 0x42F,
    0x43B, 0x43C, 0x43D, 0x43E, 0x43F, 0x440, 0x441, 0x442, 0x443
};

/* The number of texts in the two tables of names */
static int nameNum[] = { 0x90, 0 };

/* The number of a list by its name.
   GUESS: the game removed this function; known are only the names. */
int getEmListNo(const char* name)
{
    if (strcmp(name, "1st-1") == 0) {
        return 0;
    }
    if (strcmp(name, "1st-2") == 0) {
        return 1;
    }
    if (strcmp(name, "2st-1") == 0) {
        return 2;
    }
    if (strcmp(name, "2st-2") == 0) {
        return 3;
    }
    if (strcmp(name, "2st-3") == 0) {
        return 4;
    }
    if (strcmp(name, "2st-4") == 0) {
        return 5;
    }
    if (strcmp(name, "3st-1") == 0) {
        return 6;
    }
    if (strcmp(name, "3st-2") == 0) {
        return 7;
    }
    if (strcmp(name, "dummy") == 0) {
        return 8;
    }
    if (strcmp(name, "biox") == 0) {
        return 9;
    }
    if (strcmp(name, "ada") == 0) {
        return 10;
    }
    if (strcmp(name, "etc") == 0) {
        return 11;
    }
    if (strcmp(name, "etc2") == 0) {
        return 12;
    }
    if (strcmp(name, "ps2-st1") == 0) {
        return 13;
    }
    if (strcmp(name, "ps2-st2") == 0) {
        return 14;
    }
    if (strcmp(name, "ps2-st3") == 0) {
        return 15;
    }
    if (strcmp(name, "ps2-st4") == 0) {
        return 16;
    }
    if (strcmp(name, "ps2-st5") == 0) {
        return 17;
    }
    if (strcmp(name, "ps2-tgs") == 0) {
        return 18;
    }
    return 0;
}

/* The number of the list of enemies for a room, -1 = none */
int checkEmListNo(u16 room)
{
    u32 stage = room >> 8;

    if (SYS_CK(SYSTEM_FLAG_00)) {
        return 10;
    }
    if (SYS_CK(SYSTEM_FLAG_01)) {
        switch (room) {
        default:
            return 11;
        case 0x403:
        case 0x404:
            return 12;
        }
    }
    switch (stage) {
    case 1:
        if (room == 0x120) {
            return 0;
        }
        if (room == 0x10E) {
            if (SYS_CK(SYSTEM_FLAG_12)) {
                return 1;
            }
            return -1;
        }
        if (room < 0x10C) {
            return 0;
        }
        return 1;
    case 2:
        if (room == 0x22B) {
            return -1;
        }
        if (room == 0x22C) {
            return -1;
        }
        if (room == 0x22D) {
            return -1;
        }
        if (room == 0x200) {
            return SCF_CK(SCENARIO_FLAG_28) ? 2 : 1;
        }
        if (room >= 0x21A) {
            if (room == 0x222) {
                return 4;
            }
            return 5;
        }
        if (room >= 0x211) {
            return 4;
        }
        if (!SCF_CK(SCENARIO_FLAG_23)) {
            switch (room) {
            case 0x200:
            case 0x201:
            case 0x202:
            case 0x203:
            case 0x204:
            case 0x207:
            case 0x208:
                return SCF_CK(SCENARIO_FLAG_2D) ? 3 : 2;
            }
            return 3;
        }
        return 4;
    case 3:
        if (room == 0x334) {
            return 6;
        }
        if (room < 0x315) {
            return 6;
        }
        return 7;
    case 4:
        if (room < 0x405) {
            switch (room) {
            default:
                return 11;
            case 0x403:
            case 0x404:
                return 12;
            }
        }
        return 10;
    case 5:
        if (room < 0x504) {
            return 13;
        }
        if (room < 0x50C) {
            return 14;
        }
        if (room < 0x511) {
            return 15;
        }
        if (room < 0x518) {
            return 16;
        }
        if (room < 0x51F) {
            return 17;
        }
        return 18;
    case 6:
        return 18;
    case 7:
        return 9;
    }
    return -1;
}

static int getEmListFile(int no)
{
    return emListFile[no];
}

/* A text for a number, for the tests of the programmers.
   GUESS: the game removed this function; known are only its two texts and nameNum. */
const char* StageGetName(const char** tbl, int kind, int no)
{
    if (tbl == NULL) {
        return "...no string";
    }
    if (no >= 0 && no < nameNum[kind]) {
        return tbl[no];
    }
    return "?????";
}

void StageSet()
{
    bool change = false;

    if (SYS_CK(SYSTEM_FLAG_12) || SYS_CK(SYSTEM_FLAG_17) || SYS_CK(SYSTEM_FLAG_0C) || pG->stage_old != pG->stage) {
        change = true;
    }
    if (change == true) {
        RoomData.stopRelData();
        MemReplaceHeap(1, 2);
        MemSetCurrentHeap(2);
        if (pG->stage == 1) {
            SCF_ON(SCENARIO_FLAG_1D);
        }
        TaskSleep(1);
    }
    bool read = RoomData.checkRelRead(pG->room_no) == true;
    if (read == true || change == true) {
        RoomData.stopRelData();
        RoomData.rel_no = 0;
        MemDestroyHeap(4);
        if (change == true) {
            cMes.stageInit();
        }
        MemReplaceHeap(2, 3);
        MemSetCurrentHeap(3);
        RoomData.linkRelData(pG->room_no);
    }
    readEmList(1);
}

void readEmList(u32 mode)
{
    int file = -1;
    int no = checkEmListNo(pG->room_no);

    if (no >= 0) {
        if (pG->em_list_no < no || SYS_CK(SYSTEM_FLAG_12) || pG->save_type == 3
            || (DBG_CK(DEBUG_FLAG_40) && pG->em_list_no != no)) {
            file = getEmListFile(no);
            pG->em_list_no = no;
        }
    }
    if (file != -1) {
        int id = DvdRead(file, (u32)pG->em_list, 0, 0, 0, mode, SOURCE_FILE, 413);
        u32 size;

        while (Dvd.ReadCheck(id, &size, NULL, NULL) != 1) {
            TaskSleep(1);
        }
        if (size == 0) {
            memset(pG->em_list, 0, sizeof(pG->em_list));
        }
    }
}

struct SUB_MISSION_TARGET {
    u16 room;       /* 0x0 */
    u16 room_night; /* 0x2: the same place later in the game */
    u16 no;         /* 0x4 */
};

SUB_MISSION_TARGET st1_target_tbl[] = {
    { 0x103, 0x113, 15 },
    { 0x103, 0x113, 16 },
    { 0x103, 0x113, 17 },
    { 0x103, 0x113, 18 },
    { 0x103, 0x113, 20 },
    { 0x103, 0x113, 19 },
    { 0x103, 0x113, 21 },
    { 0x108, 0x118, 4 },
    { 0x108, 0x118, 5 },
    { 0x108, 0x118, 6 },
    { 0x108, 0x118, 7 },
    { 0x108, 0x118, 9 },
    { 0x108, 0x118, 8 },
    { 0x108, 0x118, 10 },
    { 0x108, 0x118, 11 }
};

/* Is this target still there? */
int checkSubMissionTarget(u32 stage, u32 no)
{
    if (stage == 1) {
        u16* flag = GetEtcFlgPtr(st1_target_tbl[no].no, st1_target_tbl[no].room);
        u16* flag_night = GetEtcFlgPtr(st1_target_tbl[no].no, st1_target_tbl[no].room_night);

        if (*flag & 1 || *flag_night & 1) {
            return 0;
        }
        return 1;
    }
    return 0;
}

static s16 dispTime = 0;
static float dispHeight = 800.0f;

/* Stage 1: the blue medallions */
static void checkSubMission1()
{
    u32 num = 0;

    for (u32 i = 0; i < 15; i++) {
        u16* flag = GetEtcFlgPtr(st1_target_tbl[i].no, st1_target_tbl[i].room);
        u16* flag_night = GetEtcFlgPtr(st1_target_tbl[i].no, st1_target_tbl[i].room_night);

        if (*flag & 1 || *flag_night & 1) {
            *flag |= 1;
            *flag_night |= 1;
        }
        num += *flag & 1;
        if (pG->field_0x04) {
            cEmItem* em;

            if (pG->room_no == st1_target_tbl[i].room && !(*flag & 1)) {
                if (getRoomEtcItem(st1_target_tbl[i].no, &em, 1)) {
                    em->be_flag &= ~BE_TRANS;
                }
            }
            if (pG->room_no == st1_target_tbl[i].room_night && !(*flag_night & 1)) {
                if (getRoomEtcItem(st1_target_tbl[i].no, &em, 1)) {
                    em->be_flag &= ~BE_TRANS;
                }
            }
        }
    }
    if (GetFree(SAVE_FREE_WORK_MEDALLIONS) != num) {
        dispTime = 300;
        SetFree(SAVE_FREE_WORK_MEDALLIONS, num);
        if (num == 10) {
            SCF_ON(SCENARIO_FLAG_0D);
            dispTime = 600;
            stockDataAdd(merchantData, stock_1st_mission, 1);
            STA_OFF(STATUS_FLAG_4D);
        }
        if (num == 15) {
            SCF_ON(SCENARIO_FLAG_30);
        }

        int digit[2];
        int value = 0;
        u32 id = 0;

        IdSys.kill(0xFF, ID_MEDALLION);
        IdSys.set((_ID_FILE_HEADER*)(DataAdr(pG->core_data, 0x27)), 0xFF, ID_MEDALLION, 13, 5, 0);

        ID_UNIT* unit = IdSys.unitPtr(0, ID_MEDALLION);
        Vec scr;
        Vec pos = pG->pl_pos;

        pos.y -= dispHeight;
        if (GetScreenPos(pos, &scr)) {
            unit->be_flag |= ID_BE_TRANS;
        } else {
            unit->be_flag &= ~ID_BE_TRANS;
        }
        scr.x = (scr.x - 256.0f) * 1.25f;
        scr.y = (scr.y - 224.0f) * -0.8035714f;
        scr.z = 0.0f;
        unit->pos = scr;
        for (int i = 0; i < 2; i++) {
            switch (i) {
            case 0:
                value = num;
                id = 1;
                break;
            case 1:
                value = 15;
                id = 17;
                break;
            }
            for (int j = 0; j < 2; j++) {
                digit[j] = value % 10;
                value /= 10;
            }
            for (int j = 0; j < 2; j++) {
                unit = IdSys.unitPtr(id + j, ID_MEDALLION);
                unit->be_flag |= ID_BE_TRANS;
                unit->anm_flag |= 2;
                unit->ptn_no = digit[j];
            }
        }
    }
    if (dispTime > 0) {
        dispTime--;
        if (dispTime == 0) {
            IdSys.kill(0xFF, ID_MEDALLION);
        }
    }
}

static void checkSubMission2()
{
}

static void checkSubMission3()
{
}

void SubMissionCheck()
{
    switch (pG->stage) {
    case 1:
        checkSubMission1();
        break;
    case 2:
        checkSubMission2();
        break;
    case 3:
        checkSubMission3();
        break;
    }
}
