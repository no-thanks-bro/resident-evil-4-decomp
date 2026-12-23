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

/* The part of GLOBAL_WORK that a saved game holds: from 0x7EB0 to its end */
struct SAVE_GLOBAL {
    u8 field_0x00[4];
    u32 game_time;       /* 0x04 */
    u8 room;             /* 0x08 */
    u8 stage;            /* 0x09 */
    u16 save_cnt;        /* 0x0A */
    u16 clear_cnt;       /* 0x0C */
    u8 field_0x0e;       /* 0x0E */
    u8 chapter;          /* 0x0F */
    s32 point;           /* 0x10 */
    u8 rank;             /* 0x14 */
    u8 level;            /* 0x15: the difficulty */
    u8 field_0x16[0xA];
    Vec field_0x20[0x34E];
    s32 save_type;       /* 0x3500: SAVE_... */
    u8 field_0x3504[0xC];
    /* size 0x3510 */
};

/* A saved game. Written to the card, the addresses count from its start and base is 0. */
struct SAVE_DATA_HEAD {
    u32 base;                /* 0x00: its own address */
    u32 size;                /* 0x04 */
    SAVE_GLOBAL* global;     /* 0x08 */
    _ITEM_SAVE_DATA* item;   /* 0x0C */
    ROOM_SAVE_HEAD* room;    /* 0x10 */
    SSCRN_SAVE_DATA* sscrn;  /* 0x14 */
    MERCHANT_DATA* merchant; /* 0x18 */
    u8 field_0x1c[0x24];     /* 0x1C */
};

class cGameSave {
public:
    int load(SAVE_DATA_HEAD*);
    int save(SAVE_DATA_HEAD*, int);
    void checkAddr(SAVE_DATA_HEAD*);
    void calcOffset(SAVE_DATA_HEAD*, u32);
    void calcAddr(SAVE_DATA_HEAD*);
    SAVE_DATA_HEAD* alloc();
};

struct GAME_SYSTEM {
    u32 r_no_old;        /* 0x00: the step of the game before the options were opened */
    u8 field_0x04[0x14];
    u32 wep_data;        /* 0x18: the memory for ReadWepData() */
    /* size 0x1C */
};

extern SAVE_DATA_HEAD* pSaveData;
extern cGameSave GameSave;
extern GAME_SYSTEM Game;
extern u8 pl_type_old; /* the player before the last change */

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
