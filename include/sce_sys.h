#ifndef SCE_SYS_H
#define SCE_SYS_H

#include "types.h"
#include "em.h"
#include "act_btn.h"

struct TASK;
class cEm;
class cModel;

struct SCE_TASK {
    u8 field_0x00[0x8];              /* 0x00 */
    TASK* field_0x08;                /* 0x08 */
    /* size 0xC or more */
};

class cSceSys {
public:
    s32 field_0x00;                  /* 0x00 ? */
    s32 field_0x04;                  /* 0x04 */
    s32 field_0x08;                  /* 0x08 */
    s32 field_0x0c;                  /* 0x0C */
    s32 field_0x10;                  /* 0x10 */
    s32 field_0x14;                  /* 0x14 */
    s32 field_0x18;                  /* 0x18 */
    s32 field_0x1c;                  /* 0x1C */
    u8 field_0x20[0x40];             /* 0x20 */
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
    u8 field_0xa0[0x4];              /* 0xA0 */
    u8 field_0xa4;                   /* 0xA4 ? */
    u8 field_0xa5[0xb];              /* 0xA5 */
    u8 field_0xb0;                   /* 0xB0 ? */
    u8 field_0xb1[0xb];              /* 0xB1 */
    u8 field_0xbc[10][0xc];          /* 0xBC ?: u8 first in each */
    u8 field_0x134[0x8];             /* 0x134 */
    s32 field_0x13c;                 /* 0x13C */
    /* size 0x140 */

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
int SceCTask();
void SceExecInitCondition();
void SceExecCheckCondition();
void SceExecLinkCondition(u8, u32, u32, void*, void*, u8);
void SceExecLinkEmDead(cEm*, u32, void*, void*, u8);
int EmMoveActiveCheck(cEm*);
void SceSetEventCancel(bool, void*, void*, int, bool);

#endif
