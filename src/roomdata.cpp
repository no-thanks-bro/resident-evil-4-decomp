#include "roomdata.h"
#include "dvd.h"
#include "libc.h"
#include "main_mem.h"
#include "main_sub.h"
#include "ps2dvd.h"
#include "ps2os.h"
#include "ps2scheduler.h"
#include "read.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/roomdata.cpp"

enum { STAGE_NUM = 10 };

cRoomData RoomData;

ROOM_DATA_TBL Room_data_tbl[STAGE_NUM] = {
    { St0_data_tbl, 67 },
    { St1_data_tbl, 33 },
    { St2_data_tbl, 46 },
    { St3_data_tbl, 53 },
    { St4_data_tbl, 18 },
    { St5_data_tbl, 64 },
    { St6_data_tbl, 32 },
    { St7_data_tbl, 64 }
};

/* Counts the rooms and makes the block that holds what the game remembers of each. */
void cRoomData::init()
{
    u32 i;
    u32 j;

    rel = NULL;
    bss = NULL;
    rel_no = 0;
    room_num = 0;
    for (i = 0; i < STAGE_NUM; i++) {
        if (Room_data_tbl[i].room) {
            room_num += Room_data_tbl[i].num;
        }
    }
    save_num = 0;
    leon_num = 0;
    ada_num = 0;
    for (i = 0; i < STAGE_NUM; i++) {
        for (j = 0; checkRoomRange(i, j) == true; j++) {
            if (Room_data_tbl[i].room[j].save == true) {
                if (i >= 1 && i <= 3) {
                    if (leon_num == 0) {
                        leon_top = save_num;
                    }
                    leon_num++;
                } else if (i == 5) {
                    if (ada_num == 0) {
                        ada_top = save_num;
                    }
                    ada_num++;
                }
                save_num++;
            }
        }
    }
    head = (ROOM_SAVE_HEAD*)mem_calloc(save_num * sizeof(ROOM_SAVE) + sizeof(ROOM_SAVE_HEAD), NULL, 0, true, 13, 0x10);
    head->size = save_num * sizeof(ROOM_SAVE) + sizeof(ROOM_SAVE_HEAD);
    head->num = save_num;
    save_data = (ROOM_SAVE*)(head + 1);

    u32 no = 0;
    for (i = 0; i < STAGE_NUM; i++) {
        for (j = 0; checkRoomRange(i, j) == true; j++) {
            if (Room_data_tbl[i].room[j].save == true) {
                save_data[no].stage = i;
                save_data[no].room = j;
                no++;
            }
        }
    }
}

void cRoomData::initRoomSet()
{
}

void cRoomData::save(ROOM_SAVE_HEAD* to)
{
    memcpy(to, head, save_num * sizeof(ROOM_SAVE) + sizeof(ROOM_SAVE_HEAD));
}

void cRoomData::load(ROOM_SAVE_HEAD* from)
{
    ROOM_SAVE* data = (ROOM_SAVE*)(from + 1);

    for (u32 i = 0; i < from->num; i++, data++) {
        for (int j = 0; j < save_num; j++) {
            if (data->room_no == save_data[j].room_no) {
                save_data[j] = *data;
                break;
            }
        }
    }
}

void cRoomData::clear(ROOM_SAVE_HEAD* from)
{
    ROOM_SAVE* data = (ROOM_SAVE*)(from + 1);

    for (u32 i = 0; i < from->num; i++, data++) {
        for (int j = 0; j < save_num; j++) {
            if (data->room_no == save_data[j].room_no) {
                u16 room_no = save_data[j].room_no;
                memset(&save_data[j], 0, sizeof(ROOM_SAVE));
                save_data[j].room_no = room_no;
                break;
            }
        }
    }
}

ROOM_SAVE* cRoomData::getRoomSavePtr(u16 room_no)
{
    u8 stage = room_no >> 8;
    u8 room = room_no;

    if (checkRoomRange(stage, room)) {
        if (Room_data_tbl[stage].room[room].save == 0) {
            return NULL;
        }
        if (now_room == room_no) {
            return now_save;
        }
        u32 no = 0;
        for (u32 i = 0; i < STAGE_NUM; i++) {
            for (u32 j = 0; checkRoomRange(i, j) == true; j++) {
                if (Room_data_tbl[i].room[j].save == true) {
                    if (stage == i && room == j) {
                        return &save_data[no];
                    }
                    no++;
                }
            }
        }
    }
    return NULL;
}

ROOM_SAVE* cRoomData::getRoomSavePtr2(u16 room_no)
{
    u8 stage = room_no >> 8;
    u8 room = room_no;

    if (checkRoomRange(stage, room)) {
        if (Room_data_tbl[stage].room[room].save == 0) {
            return NULL;
        }
        u32 no = 0;
        for (u32 i = 0; i < STAGE_NUM; i++) {
            for (u32 j = 0; checkRoomRange(i, j) == true; j++) {
                if (Room_data_tbl[i].room[j].save == true) {
                    if (stage == i && room == j) {
                        return &save_data[no];
                    }
                    no++;
                }
            }
        }
    }
    return NULL;
}

void cRoomData::execInitFunc(u16 room_no)
{
    u8 room = room_no;
    u8 stage = room_no >> 8;

    if (checkRoomRange(stage, room) == true && Room_data_tbl[stage].room[room].init) {
        Room_data_tbl[stage].room[room].init();
    }
}

void cRoomData::execMainFunc(u16 room_no)
{
    u8 room = room_no;
    u8 stage = room_no >> 8;

    if (checkRoomRange(stage, room) == true && Room_data_tbl[stage].room[room].main) {
        Room_data_tbl[stage].room[room].main();
    }
}

bool cRoomData::checkRoomRange(u8 stage, u8 room)
{
    if (stage < STAGE_NUM && room < Room_data_tbl[stage].num && Room_data_tbl[stage].room) {
        return true;
    }
    return false;
}

/* Does the room need another module than the one that is loaded? */
bool cRoomData::checkRelRead(u16 room_no)
{
    u8 room = room_no;
    u8 stage = room_no >> 8;

    if (checkRoomRange(stage, room) == true) {
        u16 file = Room_data_tbl[stage].room[room].rel_no;
        if (file && file != rel_no) {
            return true;
        }
    }
    return false;
}

void cRoomData::linkRelData(u16 room_no)
{
    u8 room = room_no;
    u8 stage = room_no >> 8;

    if (checkRoomRange(stage, room) == true) {
        u16 file = Room_data_tbl[stage].room[room].rel_no;
        if (file) {
            rel_no = file;
            int id = DvdRead(rel_no, 0, 0, 0, 0, 0x108, SOURCE_FILE, 715);
            while (true) {
                int ret = Dvd.ReadCheck(id, NULL, NULL, (u32*)&rel);
                if (ret == 1) {
                    break;
                }
                if (ret < 0) {
                    DVDIndexToName(rel_no >> 12, rel_no & 0xFFF);
                    rel_no = 0;
                    rel = NULL;
                    return;
                }
                TaskSleep(1);
            }
            flag &= ~1;
            if (rel->bssSize == 0) {
                bss = NULL;
            }
            DLL_Link(rel, bss);
            ((void (*)())rel->prolog)();
        }
    }
}

void cRoomData::stopRelData()
{
    if ((flag & 1) == 0 && rel) {
        flag |= 1;
        DLL_Unlink(rel);
        Mem_free(rel);
        rel = NULL;
    }
}

int cRoomData::checkPassed(u16 room_no, u8 no)
{
    ROOM_SAVE* save = getRoomSavePtr(room_no);

    if (save == NULL) {
        return 0;
    }
    return save->passed & (0x80 >> no);
}

void cRoomData::setPassed(u16 room_no, u8 no)
{
    ROOM_SAVE* save = getRoomSavePtr(room_no);

    if (save) {
        save->passed |= 0x80 >> no;
    }
}

void cRoomData::setDefaultPtr(u16 room_no)
{
    now_room = 0xFFFF;
    now_save = getRoomSavePtr(room_no);
    now_room = room_no;
}
