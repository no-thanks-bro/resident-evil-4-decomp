#ifndef SCE_SYS_H
#define SCE_SYS_H

#include "types.h"
#include "em.h"
#include "act_btn.h"

struct TASK;
class cEm;
class cModel;

enum {
    SCE_TASK_TOP = 7,                /* the numbers of these tasks in Task[] */
    SCE_TASK_NUM = 13
};

/* A task of a scene: a part of the game that waits with SceSleep */
struct SCE_TASK {
    u32 tag;                         /* 0x00: the next one, as in an ordering table */
    u8 done;                         /* 0x04: it has run in this frame, or is not to run */
    u8 cancel;                       /* 0x05: the player may cancel it */
    TASK* task;                      /* 0x08 */
};

class cSceSys {
public:
    s32 field_0x00;                  /* 0x00 ? */
    s32 field_0x04;                  /* 0x04 */
    void (*jump_func)(void*);        /* 0x08: called when the player leaves the room */
    void* jump_arg;                  /* 0x0C */
    void (*jump_func2)(void*);       /* 0x10: the same, before jump_func */
    void* jump_arg2;                 /* 0x14 */
    void (*cancel_func)(void*);        /* 0x18 */
    void* cancel_arg;                /* 0x1C */
    u32 ot[16];                      /* 0x20: the tasks by SCE_PRIORITY */
    s32 field_0x60;                  /* 0x60 */
    s32 field_0x64;                  /* 0x64 ? */
    s32 field_0x68;                  /* 0x68 */
    u8 field_0x6c;                   /* 0x6C */
    u8 field_0x6d;                   /* 0x6D */
    u8 field_0x6e;                   /* 0x6E */
    u8 field_0x6f;                   /* 0x6F ? */
    u8 field_0x70;                   /* 0x70 */
    u8 field_0x71;                   /* 0x71 */
    s8 field_0x72;                   /* 0x72 */
    u8 field_0x73;                   /* 0x73 */
    u8 field_0x74;                   /* 0x74 */
    u8 field_0x75;                   /* 0x75 */
    u8 field_0x76;                   /* 0x76 */
    u8 field_0x77[0x1];              /* 0x77 */
    s16 field_0x78;                  /* 0x78 */
    u8 field_0x7a[0x2];              /* 0x7A */
    s32 field_0x7c;                  /* 0x7C */
    cDmgInfo field_0x80;             /* 0x80 */
    SCE_TASK task[SCE_TASK_NUM];     /* 0xA0 */
    s32 field_0x13c;                 /* 0x13C */
    /* size 0x140 */

    SCE_TASK& getTask(u32 no) { return task[no - SCE_TASK_TOP]; }
    void scheduler();
    int checkCTaskRange();
};

extern cSceSys SceSys;

void ScenarioInit();
void ScenarioRoomInit();
void ScenarioTaskAllOff();
void ScenarioMove();
SCE_TASK* SceExec(u32, void*, void*, u8, SCE_PRIORITY, cModel*);
void SceSleep(u32);
void SceExit();
void SceKill(u32);
void SceKill(SCE_TASK*);
void SceKill(TASK*);
void SceKill(void*(*)(void*));
SCE_TASK* SceCTask();
void SceExecInitCondition();
void SceExecCheckCondition();
void SceExecLinkCondition(u8, u32, u32, void*, void*, u8);
void SceExecLinkEmDead(cEm*, u32, void*, void*, u8);
int EmMoveActiveCheck(cEm*);
void SceSetEventCancel(bool, void*, void*, int, bool);

#endif
