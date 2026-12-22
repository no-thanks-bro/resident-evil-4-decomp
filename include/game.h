#ifndef GAME_H
#define GAME_H

#include "types.h"

enum LVADD { LVADD_0 };

struct SAVE_DATA_HEAD {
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
