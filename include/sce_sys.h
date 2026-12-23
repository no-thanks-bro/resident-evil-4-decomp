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
    SCE_TASK_NUM = 13,
    SCE_TASK_ANY = SCE_TASK_TOP + SCE_TASK_NUM /* for SceExec(): one that is free */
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
    s32 chapter_end;                 /* 0x04: 1 = the screen at the end of a chapter is up, nothing else runs */
    void (*jump_func)(void*);        /* 0x08: called when the player leaves the room */
    void* jump_arg;                  /* 0x0C */
    void (*jump_func2)(void*);       /* 0x10: the same, before jump_func */
    void* jump_arg2;                 /* 0x14 */
    void (*cancel_func)(void*);        /* 0x18 */
    void* cancel_arg;                /* 0x1C */
    u32 ot[16];                      /* 0x20: the tasks by SCE_PRIORITY */
    s32 up_cut_stop_flag;            /* 0x60: GLOBAL_WORK::stop_flag before SceUpCutStart */
    s32 event_system_flag;           /* 0x64: GLOBAL_WORK::system_flag before SceEventStart */
    s32 cancel_stop_flag;            /* 0x68: GLOBAL_WORK::stop_flag before the cancel */
    u8 up_cut;                       /* 0x6C: 1 = between SceUpCutStart and SceUpCutEnd */
    u8 mgr_event;                    /* 0x6D: 1 = EmMgr and ObjMgr take part in the event */
    u8 event_cnt;                    /* 0x6E: how many SceEventStart are open */
    u8 field_0x6f;                   /* 0x6F ? */
    u8 task_attr;                    /* 0x70: the attr of the task before lockTask */
    u8 cancel_on;                    /* 0x71: the player may cancel the event, SceSetEventCancel */
    s8 cancel_flag_no;               /* 0x72: the room_flag that is set then, -1 = none */
    u8 read_wait;                    /* 0x73: a task waits for a file: it goes on in the same frame while a room begins */
    u8 chapter_no;                   /* 0x74: CHAPTER_NO that ends */
    u8 door_eff_type;                /* 0x75: DOOR_EFF_TYPE */
    u8 item_get;                     /* 0x76: 1 = an item is being picked up, nothing else runs */
    u8 field_0x77[0x1];              /* 0x77 */
    s16 chapter_at_no;               /* 0x78: the door the player goes through after the chapter, -1 = none */
    u8 field_0x7a[0x2];              /* 0x7A */
    s32 cancel_stop_snd;             /* 0x7C: 1 = a cancel stops the sound of the event */
    cDmgInfo event_dmg_info;         /* 0x80: the one of the player before the event */
    SCE_TASK task[SCE_TASK_NUM];     /* 0xA0 */
    s32 ladder_task;                 /* 0x13C: SCE_TASK* of the camera on a ladder */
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
