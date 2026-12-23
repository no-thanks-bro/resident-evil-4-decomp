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

/* A lift: a part of the room that the player rides on */
struct ElevatorParam {
    s32 type;                        /* 0x00: 0 = arrives from below, 1 = leaves upwards, 2 = arrives from above, 3 = leaves
                                        downwards */
    s32 obj_no;                      /* 0x04 */
    u8 field_0x08[0x8];              /* 0x08 */
    Vec pos;                         /* 0x10: where the lift stands */
    Vec pl_pos;                      /* 0x20 */
    Vec pl_ang;                      /* 0x30 */
    s32 cut_no;                      /* 0x40: the camera, -1 = none */
    u16 se_move;                     /* 0x44 */
    u8 field_0x46[0x2];              /* 0x46 */
    u16 se_stop;                     /* 0x48 */
    u8 field_0x4a[0x6];              /* 0x4A */
    Vec next_pos;                    /* 0x50: in the room where it goes */
    Vec next_ang;                    /* 0x60 */
    u16 next_room;                   /* 0x70 */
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
u32 SceCountEmAliveGanado();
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
