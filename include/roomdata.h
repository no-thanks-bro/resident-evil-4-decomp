#ifndef ROOMDATA_H
#define ROOMDATA_H

#include "types.h"
#include "flag.h"
#include "global_data.h"

struct OSModuleHeader;

/* A room: its module, and its functions if they are in the main program */
struct ROOM_DATA {
    u8 save;         /* 0x0: 1 = the game remembers its state */
    u16 rel_no;      /* 0x2: the file of the module */
    void (*init)();  /* 0x4 */
    void (*main)();  /* 0x8 */
};

/* The rooms of a stage */
struct ROOM_DATA_TBL {
    ROOM_DATA* room;
    u16 num; /* 0x4 */
};

/* What the game remembers of a room */
struct ROOM_SAVE {
    union {
        u16 room_no;
        struct {
            u8 room;
            u8 stage;
        };
    };
    u8 passed; /* 0x2: a bit for each part of the room */
    u8 field_0x03;
    u32 flag[1];         /* 0x4 */
    u32 item_flag[4];    /* 0x8 */
    u32 item_find_flag[4]; /* 0x18 */
    u16 etc_flag[64];    /* 0x28: for each model of EtcModel */
    u32 bgm[6];          /* 0xA8: SND_WORK::bgm_tbl */
    u32 str[6];          /* 0xC0: SND_WORK::str_tbl */
    /* size 0xD8 */
};

struct ROOM_SAVE_HEAD {
    u32 size;
    u32 num;             /* 0x4 */
    u32 field_0x08[2];   /* 0x8 */
};

struct ROOM_SAVE_DATA {
    ROOM_SAVE_HEAD head;
    ROOM_SAVE room[1]; /* 0x10: head.num of them */
};

class cRoomData {
public:
    u16 room_num;         /* 0x00 */
    u16 save_num;         /* 0x02 */
    u16 leon_num;         /* 0x04: rooms of stage 1 to 3 */
    u16 ada_num;          /* 0x06: rooms of stage 5 */
    u16 leon_top;         /* 0x08 */
    u16 ada_top;          /* 0x0A */
    u16 flag;             /* 0x0C: 0x1 = the module is not linked */
    u16 now_room;         /* 0x0E */
    ROOM_SAVE* now_save;  /* 0x10 */
    OSModuleHeader* rel;  /* 0x14 */
    void* bss;            /* 0x18 */
    u8 field_0x1c[0x4];   /* 0x1C */
    ROOM_SAVE_HEAD* head; /* 0x20 */
    ROOM_SAVE* save_data; /* 0x24 */
    u16 rel_no;           /* 0x28 */

    cRoomData() { flag = 0; }
    ~cRoomData() {}

    void init();
    void initRoomSet();
    void save(ROOM_SAVE_HEAD*);
    void load(ROOM_SAVE_HEAD*);
    void clear(ROOM_SAVE_HEAD*);
    ROOM_SAVE* getRoomSavePtr(u16);
    ROOM_SAVE* getRoomSavePtr2(u16);
    void execInitFunc(u16);
    void execMainFunc(u16);
    bool checkRoomRange(u8, u8);
    bool checkRelRead(u16);
    void linkRelData(u16);
    void stopRelData();
    int checkPassed(u16, u8);
    void setPassed(u16, u8);
    void setDefaultPtr(u16);
};

extern cRoomData RoomData;
extern ROOM_DATA_TBL Room_data_tbl[];

/* The flags of a room, cleared when another one begins. */
inline void RMF_ON(u32 no) { Flg_on(pG->room_flag, no); }
inline void RMF_OFF(u32 no) { Flg_off(pG->room_flag, no); }
inline void RMF_REV(u32 no) { Flg_rev(pG->room_flag, no); }
inline u32 RMF_CK(u32 no) { return Flg_ck(pG->room_flag, no); }

#endif
