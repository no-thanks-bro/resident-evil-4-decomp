#ifndef SCE_SYS_H
#define SCE_SYS_H

#include "types.h"
#include "act_btn.h"

struct TASK;
class cEm;
class cModel;

struct SCE_TASK {
};

class cSceSys {
public:
    void scheduler();
    int checkCTaskRange();
};

void ScenarioInit();
void ScenarioRoomInit();
void ScenarioTaskAllOff();
void ScenarioMove();
int SceExec(u32, void*, void*, u8, SCE_PRIORITY, cModel*);
void SceSleep(u32);
void SceExit();
void SceKill(u32);
void SceKill(SCE_TASK*);
void SceKill(TASK*);
void SceKill(void*(*)(void*));
int SceCTask();
void SceExecInitCondition();
void SceExecCheckCondition();
void SceExecLinkCondition(u8, u32, u32, void*, void*, u8);
void SceExecLinkEmDead(cEm*, u32, void*, void*, u8);
int EmMoveActiveCheck(cEm*);
void SceSetEventCancel(bool, void*, void*, int, bool);

#endif
