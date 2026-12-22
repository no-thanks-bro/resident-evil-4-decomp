#ifndef ROOMDATA_H
#define ROOMDATA_H

#include "types.h"

struct OSModuleHeader;

struct ROOM_SAVE_HEAD {
    u8 field_0x00[0x4];              /* 0x00 */
    s32 field_0x04;                  /* 0x04 */
    u8 field_0x08[0x8];              /* 0x08 */
    u16 field_0x10;                  /* 0x10 */
    u8 field_0x12[0x6];              /* 0x12 */
    long field_0x18;                 /* 0x18 ? */
    long field_0x20;                 /* 0x20 ? */
    long field_0x28;                 /* 0x28 ? */
    long field_0x30;                 /* 0x30 ? */
    long field_0x38;                 /* 0x38 ? */
    long field_0x40;                 /* 0x40 ? */
    long field_0x48;                 /* 0x48 ? */
    /* size 0x50 or more */
};

class cRoomData {
public:
    u16 field_0x00;                  /* 0x00 ? */
    u16 field_0x02;                  /* 0x02 */
    u16 field_0x04;                  /* 0x04 */
    u16 field_0x06;                  /* 0x06 */
    u16 field_0x08;                  /* 0x08 */
    u16 field_0x0a;                  /* 0x0A */
    u16 field_0x0c;                  /* 0x0C */
    u16 field_0x0e;                  /* 0x0E */
    s32 field_0x10;                  /* 0x10 */
    OSModuleHeader* field_0x14;      /* 0x14 */
    s32 field_0x18;                  /* 0x18 */
    u8 field_0x1c[0x4];              /* 0x1C */
    void* field_0x20;                /* 0x20 ? */
    s32 field_0x24;                  /* 0x24 */
    u16 field_0x28;                  /* 0x28 */
    u8 field_0x2a[0x2];              /* 0x2A */
    /* size 0x2C or more */

    void init();
    void initRoomSet();
    void save(ROOM_SAVE_HEAD*);
    void load(ROOM_SAVE_HEAD*);
    void clear(ROOM_SAVE_HEAD*);
    int getRoomSavePtr(u16);
    int getRoomSavePtr2(u16);
    void execInitFunc(u16);
    void execMainFunc(u16);
    int checkRoomRange(u8, u8);
    bool checkRelRead(u16);
    void linkRelData(u16);
    void stopRelData();
    int checkPassed(u16, u8);
    void setPassed(u16, u8);
    void setDefaultPtr(u16);
};

extern cRoomData RoomData;

#endif
