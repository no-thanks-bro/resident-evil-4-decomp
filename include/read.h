#ifndef READ_H
#define READ_H

#include "types.h"

struct OSModuleHeader;

struct EMD_READ_SET {
    u16 field_0x00;                  /* 0x00 ? */
    u8 field_0x02[0x2];              /* 0x02 */
    u16 field_0x04;                  /* 0x04 ? */
    u8 field_0x06[0x2];              /* 0x06 */
    /* size 0x8 or more */
};

/* A module that is loaded */
struct MODULE_DAT {
    u8 field_0x00[0x80];             /* 0x00 */
    u16 field_0x80;                  /* 0x80 */
    u16 field_0x82;                  /* 0x82 */
    u32* data;                       /* 0x84: its data file */
    OSModuleHeader* field_0x88;      /* 0x88 */
    s32 field_0x8c;                  /* 0x8C */
    s32 field_0x90;                  /* 0x90 ? */
    s32 field_0x94;                  /* 0x94 ? */
    /* size 0x98 */
};

void ReadAreaData();
void CoreDataRead();
void OptionDataRead();
void InitModule(MODULE_DAT*);
int readEm(u32, void*, u32);
void EmReadInit();
void* EmReadSearch(u8, void*, u32);
MODULE_DAT* SearchEmModule(u8);
void ReadPlayerData(u8, u8);
void ReleasePlData();
void ReleaseWepData();
void ClearOldWepId();
void ReadWepData(u32, u32);
int GetDataExt(u32*, char*, u32);
int GetFnoLowCheck(EMD_READ_SET*);
void ReadMemcardData(u32, u32*);
int GetOPDataHeaderSize();
void ReadOPData(u32, u32*);

struct ROOM_DATA;

/* The rooms of the stages */
extern ROOM_DATA St0_data_tbl[];
extern ROOM_DATA St1_data_tbl[];
extern ROOM_DATA St2_data_tbl[];
extern ROOM_DATA St3_data_tbl[];
extern ROOM_DATA St4_data_tbl[];
extern ROOM_DATA St5_data_tbl[];
extern ROOM_DATA St6_data_tbl[];
extern ROOM_DATA St7_data_tbl[];

#endif
