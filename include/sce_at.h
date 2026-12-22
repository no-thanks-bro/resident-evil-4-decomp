#ifndef SCE_AT_H
#define SCE_AT_H

#include "types.h"
#include "em_window.h"

struct AREA_HIT_DATA;
class cEm;
class cModel;
class cObj;
struct tagVec;

enum DOOR_EFF_TYPE { DOOR_EFF_TYPE_0 };

enum SCEAT_ACT_COL { SCEAT_ACT_COL_0 };

enum SCE_LEVEL { SCE_LEVEL_0 };

struct SCE_AT_DATA {
};

struct SCE_AT_DATA_FIELD_INFO {
};

struct SCE_AT_DATA_MES {
};

struct SCE_AT_HEADER {
};

struct SCE_AT_ITEM {
};

void SceAtInit(SCE_AT_HEADER*, SCE_AT_HEADER*);
int sceAtSetOtStart();
int sceAtGetOtAddr(SCE_AT_DATA*);
void SceAtClearHitFlg();
void SceAtSetHitFlg(u32);
void SceAtClearExecFlg();
void SceAtSetExecFlg(u32);
void SceAtWorkLoopInit();
void SceAtCheck();
int CheckAshleyActive();
int CheckDoorJumpWithAshley();
void SceAtSetMesThred(SCE_AT_DATA_MES*);
void SceAtSetMes(SCE_AT_DATA_MES*);
void SceAtDataSet_hide(u32, void*);
void SceAtStopSemiautoCheck();
void SceAtRoomSet();
void SceAtCheckMoveScrAt();
int SceAtPtr(u32);
void SceAtSetDoorFunc(u32, void*, void*);
void SceAtDataSet_exec(u32, SCE_LEVEL, u32, void*, void*, u8);
void SceAtDataReset(u32);
void SceAtSetEnable(u32, bool);
int SceAtCheckEnable(u32);
int SceAtHitCheck(u32);
void SceAtExecute(u32);
int SceAtCheckHitModel(u32, cModel*);
void SceAtSetActColor(u32, SCEAT_ACT_COL);
void SceAtSetActType(u32, u8);
void SceAtGetCenterPos(tagVec&, u32);
int SceAtSetParent(SCE_AT_DATA*, cModel*, u32);
int SceAtSetParent(u32, cModel*, u32);
int InScreenCheck(const tagVec*);
void SceAtExecRoomJump(u16, const tagVec&, const tagVec&, u8, DOOR_EFF_TYPE);
int SceAtCheckFieldInfo(tagVec&);
int SceAtCheckLadder(cEm*, tagVec&, float&, s8&);
int SceAtSearchLadder(cEm*, tagVec&, float&, s8&);
void SceAtItemEmItemDelete();
void SceAtItemFlgOn(u16, u16);
int SceAtItemFlgCk(u32);
int SceAtItemFindFlgCk(u32);
void SceAtItemFindFlgOn(u16, u16);
int SceAtItemFindFlgCk(u16, u16);
int SceAtDestroy(u32);
int SceAtCreateExecAt(cModel*, tagVec*, float, u8, u8, u8, u8, float, float, u8, SCE_LEVEL, void*, void*, u8);
int SceAtCreateFieldAt(cModel*, tagVec*, float, u8, u8, u8, u8, float, float, u8, FIELD_ID, SCE_AT_DATA_FIELD_INFO**);
int SceAtCreateItemAt(const tagVec&, u16, u32, s8, int, cModel*, short);
void SceAtReserveItemAt(cEm*, const tagVec&, u16, u32, s8, int);
void SceAtCancelItemAt(cEm*);
void SceAtLinkEtcDead(u32, u32, u32);
int SceAtSetEmItem(cEm*, u32);
int SceAtSetEmItem(cEm*, SCE_AT_ITEM*);
void SceAtSetSaveItem();
void SceAtInitSaveItem();
int SceAtCheckSaveItemId(u32, u16);
int SceAtSetItemModel(u32, cObj*);
int SceAtSetItemModel(SCE_AT_ITEM*, cObj*);
int SceAtSetShootDownItem(SCE_AT_ITEM*, u32, u32);
int SceAtItemModelPtr(u32);
int SceAtItemHitCheck(SCE_AT_ITEM*, tagVec*);
int SceAtCheckSystemItemSet(u32, u32&, u32&, const tagVec&, const tagVec&);
void SceAtItemAutoArea(AREA_HIT_DATA&, const tagVec&, float);

#endif
