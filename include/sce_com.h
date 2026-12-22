#ifndef SCE_COM_H
#define SCE_COM_H

#include "types.h"
#include "vec.h"

class cEm;
struct tagVec;

enum CHAPTER_NO { CHAPTER_NO_0 };

enum OpenBoxType { OpenBoxType_0 };

enum SAVE_FREE_WORK { SAVE_FREE_WORK_0 };

enum UP_CUT_ATTR { UP_CUT_ATTR_0 };

struct ElevatorParam {
    s32 field_0x00;                  /* 0x00 */
    s32 field_0x04;                  /* 0x04 */
    u8 field_0x08[0x8];              /* 0x08 */
    Vec field_0x10;                  /* 0x10 */
    Vec field_0x20;                  /* 0x20 */
    Vec field_0x30;                  /* 0x30 */
    s32 field_0x40;                  /* 0x40 ? */
    u16 field_0x44;                  /* 0x44 */
    u8 field_0x46[0x2];              /* 0x46 */
    u16 field_0x48;                  /* 0x48 */
    u8 field_0x4a[0x6];              /* 0x4A */
    Vec field_0x50;                  /* 0x50 */
    Vec field_0x60;                  /* 0x60 */
    u16 field_0x70;                  /* 0x70 */
    /* size 0x80 or more */
};

void SceEventStart(bool);
void SceEventEnd(u32);
void SceUpCutStart();
void SceUpCutEnd();
int SceCheckEventStart();
void SceSetRoomExitFunc(void*, void*);
void SetFree(SAVE_FREE_WORK, u32);
int GetFree(SAVE_FREE_WORK);
void SceMesSet(u32, u32, s8, int, int);
void SceMesCamSndSet(int, int, int, UP_CUT_ATTR);
void SceUpCut(int, int, int, UP_CUT_ATTR);
int SceMesGetSelection();
void SceMesWait();
void SceSndCallThunder();
int SceCheckEmAlive(cEm*);
int SceCountEmAlive(int, int);
int SceCountEmAliveGanado();
void SceDestroyEm(int, int);
void SceInitItemEvent();
void SceSetItemEvent(int, int, u32, int, void*, void*, void*, bool);
void getChapterSection(CHAPTER_NO, int&, int&);
void SceChapterEnd();
void SceSetChapterEnd(CHAPTER_NO, int);
void SceCamMove(tagVec*, tagVec*, float);
void OpenBoxMain(OpenBoxType, bool, short, int, int, int);
void SceElevator(ElevatorParam*);
int DebugTrg(u32);
void MovieStartWait();
void SceMissionEnd();
void SceSetMissionEnd(CHAPTER_NO, int);

#endif
