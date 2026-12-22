#ifndef GAME_H
#define GAME_H

#include "types.h"
#include "vec.h"

struct _ITEM_SAVE_DATA;
struct SSCRN_SAVE_DATA;
struct ROOM_SAVE_HEAD;
struct MERCHANT_DATA;

enum LVADD {
    LVADD_0, LVADD_1, LVADD_2, LVADD_3, LVADD_4, LVADD_5, LVADD_6, LVADD_7,
    LVADD_8, LVADD_9, LVADD_10, LVADD_11, LVADD_12, LVADD_13, LVADD_14
};

struct SAVE_DATA_HEAD {
    SAVE_DATA_HEAD* field_0x00;      /* 0x00 ? */
    u8 field_0x04[0x4];              /* 0x04 */
    SAVE_DATA_HEAD* field_0x08;      /* 0x08 ? */
    _ITEM_SAVE_DATA* field_0x0c;     /* 0x0C */
    ROOM_SAVE_HEAD* field_0x10;      /* 0x10 */
    SSCRN_SAVE_DATA* field_0x14;     /* 0x14 */
    MERCHANT_DATA* field_0x18;       /* 0x18 */
    u8 field_0x1c[0x4];              /* 0x1C */
    Vec field_0x20;                  /* 0x20 ? */
    Vec field_0x30;                  /* 0x30 ? */
    /* size 0x40 or more */
};

class cGameSave {
public:
    int load(SAVE_DATA_HEAD*);
    int save(SAVE_DATA_HEAD*, int);
    void checkAddr(SAVE_DATA_HEAD*);
    void calcOffset(SAVE_DATA_HEAD*, u32);
    void calcAddr(SAVE_DATA_HEAD*);
    int alloc();
};

struct GAME_SYSTEM {
    u8 field_0x00[0x18];
    u32 field_0x18; /* 0x18 */
    /* size 0x1C or more */
};

extern GAME_SYSTEM Game;

void DoorFlagInit();
void GameTask();
void GameLoad();
void GameContinue(bool);
void DiedemoExec(int, u32);
void GamePointInit(u32);
void GameAddPoint(LVADD);
void GamePointBossReset();
void primInit();
void primFree();

#endif
