#ifndef DATACTRL_H
#define DATACTRL_H

#include "types.h"

enum DATA_COMMAND { DATA_COMMAND_0 };

enum DATA_CONDITION { DATA_CONDITION_0 };

class cDataUnit {
public:
    s32 field_0x00;                  /* 0x00 */
    s32 field_0x04;                  /* 0x04 */
    s32 field_0x08;                  /* 0x08 */
    u8 field_0x0c;                   /* 0x0C */
    u8 field_0x0d;                   /* 0x0D */
    u8 field_0x0e;                   /* 0x0E */
    u8 field_0x0f;                   /* 0x0F */
    s32 field_0x10;                  /* 0x10 */
    s32 field_0x14;                  /* 0x14 */
    s32 field_0x18;                  /* 0x18 */
    s32 field_0x1c;                  /* 0x1C */
    s32 field_0x20;                  /* 0x20 ? */
    s32 field_0x24;                  /* 0x24 */
    u8 field_0x28[0x4];              /* 0x28 */
    char field_0x2c;                 /* 0x2C */
    u8 field_0x2d[0x1f];             /* 0x2D */
    s32 field_0x4c;                  /* 0x4C */
    /* size 0x50 or more */

    void setCommand(DATA_COMMAND, void*, u8);
    int getCommand();
    void setCondition(DATA_CONDITION);
    int getCondition();
    void checkMallocRelease();
    void setMallocInfo(bool, void*);
    void fixMramAddr(void*);
    int isUseOk();
    int waitUseOk();
    int isLoadOk();
    int waitLoadOk();
    void setLoadToMram();
    void setLoadToAram();
    int setClear();
    int setDelete();
    void checkLoadToMram();
    void checkLoadToAram();
    void checkAramToMram();
    void checkMramToAram();
    void checkAramToAram();
    void checkMramToMram();
    void checkCommand();
    void checkCondition();
};

class cDataCtrl {
public:
    cDataUnit field_0x00;            /* 0x00 */
    cDataUnit field_0x50[31];        /* 0x50 */
    s32 field_0xa00;                 /* 0xA00 ? */
    s32 field_0xa04;                 /* 0xA04 ? */
    s32 field_0xa08;                 /* 0xA08 */
    s32 field_0xa0c;                 /* 0xA0C */
    /* size 0xA10 or more */

    int getAramFree(u32);
    void init();
    void initDataUnit();
    void deleteAll();
    cDataCtrl* setData(const char*);
    cDataCtrl* getNewUnit();
    void setAramSort(bool);
    int checkAramSort();
    void check();
};

#endif
