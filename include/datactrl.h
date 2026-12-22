#ifndef DATACTRL_H
#define DATACTRL_H

#include "types.h"

enum DATA_COMMAND { DATA_COMMAND_0 };

enum DATA_CONDITION { DATA_CONDITION_0 };

class cDataUnit {
public:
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
    int getAramFree(u32);
    void init();
    void initDataUnit();
    void deleteAll();
    int setData(const char*);
    int getNewUnit();
    void setAramSort(bool);
    int checkAramSort();
    void check();
};

#endif
