#ifndef DATACTRL_H
#define DATACTRL_H

#include "types.h"

enum DATA_COMMAND {
    DATA_COMMAND_NONE,
    DATA_COMMAND_LOAD_TO_MRAM,
    DATA_COMMAND_LOAD_TO_ARAM,
    DATA_COMMAND_CLEAR,
    DATA_COMMAND_DELETE
};

/* Where the data is, or on which way (MRAM = main memory, ARAM = memory of the sound processor) */
enum DATA_CONDITION {
    DATA_CONDITION_NONE,
    DATA_CONDITION_LOAD_TO_MRAM,
    DATA_CONDITION_ON_MRAM,
    DATA_CONDITION_LOAD_TO_ARAM,
    DATA_CONDITION_ON_ARAM,
    DATA_CONDITION_ARAM_TO_MRAM,
    DATA_CONDITION_MRAM_TO_ARAM,
    DATA_CONDITION_ARAM_TO_ARAM,
    DATA_CONDITION_MRAM_TO_MRAM
};

enum DATA_ERROR {
    DATA_ERROR_NONE,
    DATA_ERROR_NO_MRAM,
    DATA_ERROR_DVD,
    DATA_ERROR_ARAM_DMA,
    DATA_ERROR_NO_ARAM,
    DATA_ERROR_NO_COMMAND
};

enum { DATA_UNIT_NUM = 32, DATA_NAME_SIZE = 32 };

/* cDataUnit::be_flag */
enum {
    DATA_BE_ALIVE = 0x1,             /* in use */
    DATA_BE_ALLOC = 0x2              /* its memory was allocated here */
};

/* One file, that is moved between the disc and the two memories */
class cDataUnit {
public:
    DATA_CONDITION condition;  /* 0x00 */
    DATA_COMMAND command;      /* 0x04 */
    DATA_ERROR error;          /* 0x08 */
    u8 be_flag;                /* 0x0C: DATA_BE_... */
    u8 mode;                   /* 0x0D: 1 = at once */
    u8 wait;                   /* 0x0E: 1 = the next check waits for the end */
    u8 heap;                   /* 0x0F: of the allocated memory */
    u32 addr;                  /* 0x10: where the data is */
    u32 to_addr;               /* 0x14: where the command wants it */
    void* alloc_addr;          /* 0x18 */
    u32 dest_addr;             /* 0x1C: where it is on the way to */
    u32 fix_addr;              /* 0x20: place in main memory that never changes */
    u32 size;                  /* 0x24 */
    int field_0x28;            /* 0x28 */
    char name[DATA_NAME_SIZE]; /* 0x2C */
    int request;               /* 0x4C: number of the transfer */

    cDataUnit() {}
    ~cDataUnit() {}
    bool isUsed()
    {
        if (be_flag & DATA_BE_ALIVE) {
            return true;
        }
        return false;
    }
    bool isMalloc()
    {
        if (be_flag & DATA_BE_ALLOC) {
            return true;
        }
        return false;
    }
    void setName(const char* file);

    void setCommand(DATA_COMMAND, void*, u8);
    DATA_COMMAND getCommand();
    void setCondition(DATA_CONDITION);
    DATA_CONDITION getCondition();
    void checkMallocRelease();
    void setMallocInfo(bool, void*);
    void fixMramAddr(void*);
    bool isUseOk();
    bool waitUseOk();
    bool isLoadOk();
    bool waitLoadOk();
    void setLoadToMram();
    void setLoadToAram();
    bool setClear();
    bool setDelete();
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
    cDataUnit unit[DATA_UNIT_NUM]; /* 0x000 */
    u32 aram_end;                  /* 0xA00: first free address behind the data */
    bool aram_sort;                /* 0xA04 */
    bool active;                   /* 0xA08 */
    bool stop;                     /* 0xA0C */

    u32 getAramFree(u32);
    void init();
    void initDataUnit();
    void deleteAll();
    cDataUnit* setData(const char*);
    cDataUnit* getNewUnit();
    void setAramSort(bool);
    bool checkAramSort();
    void check();
};

extern cDataCtrl DC;

#endif
