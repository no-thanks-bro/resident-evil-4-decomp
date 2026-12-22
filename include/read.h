#ifndef READ_H
#define READ_H

#include "types.h"

struct OSModuleHeader;
class cEm;

/* The files of an enemy or a weapon; 0 = none */
struct EMD_READ_SET {
    u16 dat;        /* 0x0 */
    u16 rel;        /* 0x2: its module */
    u16 dat_low;    /* 0x4: used instead of dat with STATUS_FLAG_53 */
    u16 field_0x06; /* 0x6 */
};

/* A module that is loaded */
struct MODULE_DAT {
    u8 field_0x00[0x80];
    u16 no;                 /* 0x80: number of the enemy, or of the file */
    u16 flag;               /* 0x82: MODULE_... */
    u32* data;              /* 0x84: its data file */
    OSModuleHeader* module; /* 0x88 */
    u32 data_size;          /* 0x8C */
    u32 module_size;        /* 0x90 */
    void (*init)(cEm*);     /* 0x94 */

    MODULE_DAT() { flag = 0; }
};

enum {
    MODULE_ALLOC = 1,     /* the memory of the module belongs to it */
    MODULE_LINK = 2,      /* the module is linked */
    MODULE_DATA_ALLOC = 4,
    MODULE_DATA_DEBUG = 8 /* the data is in the memory for debugging */
};

void ReadAreaData();
void CoreDataRead();
void OptionDataRead();
void InitModule(MODULE_DAT*);
u32* readEm(u32, void*, u32);
void EmReadInit();
u32* EmReadSearch(u8, void*, u32);
MODULE_DAT* SearchEmModule(u8);
void ReadPlayerData(u8, u8);
void ReleasePlData();
void ReleaseWepData();
void ClearOldWepId();
void ReadWepData(u32, u32);
u32 GetDataExt(u32*, char*, u32);
int GetFnoLowCheck(EMD_READ_SET*);
void ReadMemcardData(u32, u32*);
int GetOPDataHeaderSize();
void ReadOPData(u32, u32*);

struct ROOM_DATA;

enum { EM_READ_NUM = 4, EM_FILE_NUM = 80, WEP_FILE_NUM = 49 };

extern MODULE_DAT EmReadModule[EM_READ_NUM];
extern MODULE_DAT PlReadModule;
extern MODULE_DAT WepReadModule;

extern EMD_READ_SET EmFileTbl[EM_FILE_NUM];
extern EMD_READ_SET EmFileTbl_Ada[EM_FILE_NUM];
extern EMD_READ_SET EmFileTbl_Wesker[EM_FILE_NUM];
extern EMD_READ_SET EmFileTbl_Klauser[EM_FILE_NUM];
extern EMD_READ_SET wep_data_leon[WEP_FILE_NUM];
extern EMD_READ_SET wep_data_ada[WEP_FILE_NUM];
extern EMD_READ_SET wep_data_hunk[WEP_FILE_NUM];
extern EMD_READ_SET wep_data_wesker[WEP_FILE_NUM];
extern EMD_READ_SET wep_data_klauser[WEP_FILE_NUM];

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
