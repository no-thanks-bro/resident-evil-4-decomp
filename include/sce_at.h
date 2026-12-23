#ifndef SCE_AT_H
#define SCE_AT_H

#include "types.h"
#include "vec.h"
#include "area.h"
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
    s32 field_0x00;                  /* 0x00 ? */
    union {
        struct {
            u8 field_0x04[0x1];              /* 0x04 */
            u8 field_0x05;                   /* 0x05 ? */
            u8 field_0x06[0x2];              /* 0x06 */
            float field_0x08;                /* 0x08 ? */
            u8 field_0x0c[0x8];              /* 0x0C */
            float field_0x14;                /* 0x14 ? */
            float field_0x18;                /* 0x18 ? */
            float field_0x1c;                /* 0x1C ? */
            float field_0x20;                /* 0x20 ? */
            float field_0x24;                /* 0x24 ? */
            float field_0x28;                /* 0x28 ? */
            float field_0x2c;                /* 0x2C ? */
            float field_0x30;                /* 0x30 ? */
        };
        AREA_HIT_DATA area;          /* 0x04 */
    };
    u8 field_0x34;                   /* 0x34 ? */
    u8 field_0x35;                   /* 0x35 ? */
    u8 field_0x36;                   /* 0x36 */
    u8 field_0x37;                   /* 0x37 */
    u8 field_0x38;                   /* 0x38 */
    u8 field_0x39[0x13];             /* 0x39 */
    cModel* field_0x4c;              /* 0x4C ? */
    u16 field_0x50;                  /* 0x50 ? */
    u8 field_0x52[0xe];              /* 0x52 */
    Vec field_0x60;                  /* 0x60 */
    Vec field_0x70;                  /* 0x70 */
    void* field_0x80;                /* 0x80 ? */
    u8 field_0x84[0x9];              /* 0x84 */
    u8 field_0x8d;                   /* 0x8D ? */
    u8 field_0x8e[0x2];              /* 0x8E */
    float field_0x90;                /* 0x90 ? */
    u8 field_0x94;                   /* 0x94 ? */
    /* size 0xA0 or more */
};

struct SCE_AT_DATA_FIELD_INFO {
};

struct SCE_AT_DATA_MES {
    s16 field_0x00;                  /* 0x00 ? */
    s16 field_0x02;                  /* 0x02 ? */
    u8 field_0x04;                   /* 0x04 ? */
    u8 field_0x05;                   /* 0x05 ? */
    u16 field_0x06;                  /* 0x06 ? */
    u8 field_0x08;                   /* 0x08 ? */
    u8 field_0x09[0x3];              /* 0x09 */
    /* size 0xC or more */
};

struct SCE_AT_HEADER {
    u8 field_0x00[0x4];              /* 0x00 */
    u16 field_0x04;                  /* 0x04 ? */
    u8 field_0x06[0x2];              /* 0x06 */
    /* size 0x8 or more */
};

struct SCE_AT_ITEM {
    u8 field_0x00[0x4];              /* 0x00 */
    AREA_HIT_DATA field_0x04;        /* 0x04 */
    u8 field_0x34;                   /* 0x34 */
    u8 field_0x35;                   /* 0x35 ? */
    u8 field_0x36;                   /* 0x36 ? */
    u8 field_0x37;                   /* 0x37 ? */
    u8 field_0x38;                   /* 0x38 ? */
    u8 field_0x39[0xd];              /* 0x39 */
    u8 field_0x46;                   /* 0x46 */
    u8 field_0x47;                   /* 0x47 ? */
    s8 field_0x48;                   /* 0x48 ? */
    s8 field_0x49;                   /* 0x49 ? */
    u8 field_0x4a;                   /* 0x4A ? */
    u8 field_0x4b[0x1];              /* 0x4B */
    cModel* field_0x4c;              /* 0x4C */
    s16 field_0x50;                  /* 0x50 */
    u8 field_0x52;                   /* 0x52 ? */
    u8 field_0x53[0xd];              /* 0x53 */
    Vec field_0x60;                  /* 0x60 */
    u8 field_0x70[0x10];             /* 0x70 */
    cModel* field_0x80;              /* 0x80 ? */
    u16 field_0x84;                  /* 0x84 ? */
    u16 field_0x86;                  /* 0x86 ? */
    u16 field_0x88;                  /* 0x88 */
    u16 field_0x8a;                  /* 0x8A ? */
    s8 field_0x8c;                   /* 0x8C ? */
    u8 field_0x8d;                   /* 0x8D ? */
    u8 field_0x8e;                   /* 0x8E ? */
    u8 field_0x8f;                   /* 0x8F ? */
    u8 field_0x90;                   /* 0x90 */
    u8 field_0x91[0x3];              /* 0x91 */
    float field_0x94;                /* 0x94 ? */
    float field_0x98;                /* 0x98 */
    float field_0x9c;                /* 0x9C */
    float field_0xa0;                /* 0xA0 */
    /* size 0xB0 or more */
};

void SceAtInit(SCE_AT_HEADER*, SCE_AT_HEADER*);
SCE_AT_DATA* sceAtSetOtStart();
SCE_AT_DATA* sceAtGetOtAddr(SCE_AT_DATA*);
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
cModel* SceAtItemModelPtr(u32);
int SceAtItemHitCheck(SCE_AT_ITEM*, tagVec*);
int SceAtCheckSystemItemSet(u32, u32&, u32&, const tagVec&, const tagVec&);
void SceAtItemAutoArea(AREA_HIT_DATA&, const tagVec&, float);

#endif
