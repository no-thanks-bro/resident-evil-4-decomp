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
class cSat;
struct tagVec;

/* How the picture goes away between two rooms */
enum DOOR_EFF_TYPE {
    DOOR_EFF_BLUR,                   /* what moves leaves a trail while the picture gets dark */
    DOOR_EFF_FADE,
    DOOR_EFF_CUT                     /* black at once */
};

/* The color of the text beside the button */
enum SCEAT_ACT_COL { SCEAT_ACT_COL_NORMAL, SCEAT_ACT_COL_GREEN, SCEAT_ACT_COL_RED };

/* The task in which the function of a place runs, as for SceExec() */
enum SCE_LEVEL { SCE_LEVEL_0, SCE_LEVEL_ANY = 20 };

/* What lies behind the common part of a SCE_AT_DATA, by its type. */

/* 1: a door into another room */
struct SCE_AT_DATA_DOOR {
    Vec pos;                         /* 0x00: where the player starts there; w is his angle */
    union {
        u8 room[2];                  /* 0x10: stage, room */
        u16 room_no;
    };
    u8 lock_type;                    /* 0x12: 1 = locked, 2 = opens from this side, 0 = open */
    u8 flag_no;                      /* 0x13: its flag in door_flag */
    void* func;                      /* 0x14 */
    u8 part;                         /* 0x18: the part of the room there */
    u8 se_no;                        /* 0x19 */
    u8 dse_no;                       /* 0x1A: GLOBAL_WORK::dse_no */
    u8 eff_type;                     /* 0x1B: DOOR_EFF_TYPE */
    void* arg;                       /* 0x1C */
};

/* 3: an item that lies there */
struct SCE_AT_DATA_ITEM {
    Vec pos;                         /* 0x00 */
    Vec eff_ofs;                     /* 0x10: where its light is, from pos */
    cModel* model;                   /* 0x20 */
    u16 id;                          /* 0x24 */
    u16 flag_no;                     /* 0x26: its flag in item_flag */
    u16 num;                         /* 0x28 */
    u16 room_flag_no;                /* 0x2A: its flag in the memory of the room */
    u8 eff_type;                     /* 0x2C: the kind of its light, 0 = none */
    u8 eff_core_kind;                /* 0x2D: EspPullCoreKind: the number to delete the light with */
    u8 pl_bit;                       /* 0x2E: whom it is there for: 1 = Leon, 2 = the others, 0 = all */
    u8 model_flag;                   /* 0x2F: 0x2 = the model was loaded to look at it, 0x4 = it was hidden before, 0x8 = the one of the room waits in pShotItem */
    u8 flag;                         /* 0x30 */
    u8 time;                         /* 0x31: seconds until it goes away */
    s16 save_no;                     /* 0x32: its place in save_item */
    float area_r;                    /* 0x34: for SceAtItemAutoArea, 0 = 1500 */
    float ang_x;                     /* 0x38: how the model lies, if SCE_AT_ITEM::ang_on is over 0 */
    float ang_y;                     /* 0x3C */
};

/* The same with what only the items of a room's file have */
struct SCE_AT_DATA_ITEM_EX : public SCE_AT_DATA_ITEM {
    float ang_on;                    /* 0x40: over 0 = ang_x and ang_y are set */
    u8 se_no;                        /* 0x44: the sound when it lands */
    u8 se_no_fall;                   /* 0x45: the sound when it begins to fall */
    u8 field_0x46[0xa];              /* 0x46 */
};

/* 5: a message */
struct SCE_AT_DATA_MES {
    s16 room_mes;                    /* 0x00: 0 = a message of the game, else of the room */
    s16 mes_no;                      /* 0x02 */
    u8 cut_no;                       /* 0x04: the camera looks there meanwhile */
    u8 se_bank;                      /* 0x05 */
    u16 se_no;                       /* 0x06 */
    u8 flag;                         /* 0x08: UP_CUT_ATTR */
    u8 field_0x09[0x3];              /* 0x09 */
};

/* 11: a wall or a floor */
struct SCE_AT_DATA_SCR_AT {
    cSat* sat;                       /* 0x00 */
    cSat* eat;                       /* 0x04 */
    u8 made;                         /* 0x08 */
    u8 field_0x09[0x3];              /* 0x09 */
    u32 sat_attr;                    /* 0x0C */
    u32 eat_attr;                    /* 0x10 */
    u32 flag;                        /* 0x14: 0x1 = not in EatMgr, 0x2 = not in SatMgr */
    u32 shape;                       /* 0x18: for cSatMgr::create: 0x100 = a box, 0x200 = a floor, else a wall */
};

/* 15: a function that is called with a key */
struct SCE_AT_DATA_EXEC {
    void* arg;                       /* 0x00 */
    void* func;                      /* 0x04 */
    u8 level;                        /* 0x08 */
    u8 priority;                     /* 0x09 */
};

/* 16: a ladder */
struct SCE_AT_DATA_LADDER {
    Vec pos;                         /* 0x00 */
    float ang;                       /* 0x10 */
    s8 step;                         /* 0x14 */
    u8 field_0x15[0x2];              /* 0x15 */
    u8 cut_no[3];                    /* 0x17: the camera on the way */
};

/* 4: switches a flag */
struct SCE_AT_DATA_FLAG {
    u8 kind;                         /* 0x00: 0 = room_flag, 1 = of the memory of the room, 2 = scenario_flag */
    u8 off;                          /* 0x01 */
    u16 no;                          /* 0x02 */
};

/* 10: hurts who comes in */
struct SCE_AT_DATA_DAMAGE {
    u32 time;                        /* 0x00: in frames */
    u8 type;                         /* 0x04: DMG_TYPE */
    u8 flag;                         /* 0x05: 0x2 = from the direction ang */
    u8 field_0x06[0x2];              /* 0x06 */
    u32 point;                       /* 0x08 */
    float ang;                       /* 0x0C */
};

/* 12: a corner where the camera looks to the side */
struct SCE_AT_DATA_CORNER {
    Vec pos;                         /* 0x00 */
    float ang;                       /* 0x10 */
    u8 field_0x14;                   /* 0x14 */
    u8 type;                         /* 0x15 */
    u8 field_0x16[0x2];              /* 0x16 */
    float r;                         /* 0x18 */
    float r_add;                     /* 0x1C: so much further it stays when it is on */
};

/* 18: a place where Ashley hides */
struct SCE_AT_DATA_HIDE {
    Vec pos;                         /* 0x00 */
    u8 field_0x10[0x3];              /* 0x10 */
    u8 step;                         /* 0x13: of ashleyHideMove */
    u8 field_0x14[0x20];             /* 0x14 */
    void* func;                      /* 0x34 */
    u8 cut_no;                       /* 0x38: the camera when she comes out */
};

/* 19: puts the player somewhere else */
struct SCE_AT_DATA_PL_MOVE {
    Vec pos;                         /* 0x00 */
    float ang;                       /* 0x10 */
};

/* 21: a place where Ada uses her hook */
struct SCE_AT_DATA_WIRE {
    Vec from;                        /* 0x00 */
    Vec to;                          /* 0x10 */
    u8 field_0x20[0x10];             /* 0x20 */
    float ang_y;                     /* 0x30 */
    u8 id;                           /* 0x34: WireIdEnum */
};

/* 13: what one stands on */
struct SCE_AT_DATA_FIELD_INFO {
    int id;                          /* 0x00: FIELD_ID */
    cModel* model;                   /* 0x04 */
};

/* A place in a room where something happens. */
struct SCE_AT_DATA {
    u32 tag;                         /* 0x00: the next one, as in an ordering table */
    AREA_HIT_DATA area;              /* 0x04 */
    u8 flag;                         /* 0x34: 0x1 = on, 0x4 = has its own memory */
    u8 type;                         /* 0x35 */
    u8 id;                           /* 0x36 */
    u8 hit_ck_flag;                  /* 0x37: 0x1 = the point in front of the model counts, 0x2 = only from the direction hit_ang */
    u8 hit_type;                     /* 0x38 */
    u8 who;                          /* 0x39 */
    u8 level;                        /* 0x3A: 0 = the function is called at once, else its task */
    u8 hit_type_old;                 /* 0x3B */
    void* arg;                       /* 0x3C */
    void (*func)(void*);             /* 0x40 */
    u8 priority;                     /* 0x44: the place in the ordering table */
    u8 task_priority;                /* 0x45: SCE_PRIORITY */
    u8 link_type;                    /* 0x46: what switches it: 1 = the death of an enemy, 2 = something that breaks, 0 = nothing */
    u8 link_no;                      /* 0x47: its number: GetEmPtrFromList, getRoomEtcBreak */
    s8 hit_ang;                      /* 0x48: in 2 degrees */
    s8 hit_ang_width;                /* 0x49: to each side, in 2 degrees */
    u8 act_type;                     /* 0x4A: ACTION_TYPE */
    u8 field_0x4b[0x1];              /* 0x4B */
    cModel* parent;                  /* 0x4C */
    s16 parts;                       /* 0x50 */
    u8 mode_off;                     /* 0x52: 0x1 = is not there when GLOBAL_WORK::not_easy, 0x2 = when it is not set */
    u8 act_color;                    /* 0x53: SCEAT_ACT_COL */
    u8 field_0x54[0xc];              /* 0x54 */
    union {
        u8 work[0x40];               /* 0x60 */
        cModel* model[16];           /* 0x60: who is in the area */
        SCE_AT_DATA_DOOR door;
        SCE_AT_DATA_ITEM item;
        SCE_AT_DATA_MES mes;
        SCE_AT_DATA_SCR_AT scr_at;
        SCE_AT_DATA_EXEC exec;
        SCE_AT_DATA_LADDER ladder;
        SCE_AT_DATA_FLAG flg;
        SCE_AT_DATA_DAMAGE damage;
        SCE_AT_DATA_CORNER corner;
        SCE_AT_DATA_HIDE hide;
        SCE_AT_DATA_FIELD_INFO field;
        SCE_AT_DATA_PL_MOVE pl_move;
        SCE_AT_DATA_WIRE wire;
    } __attribute__((aligned(16)));
    /* size 0xA0 */
};

/* The head of a file; the data follow. */
struct SCE_AT_HEADER {
    char id[4];                      /* 0x00 */
    u16 version;                     /* 0x04 */
    u16 num;                         /* 0x06 */
    u8 field_0x08[0x8];              /* 0x08 */
};

/* The same for an item, with room for more */
struct SCE_AT_ITEM : public SCE_AT_DATA {
    float ang_on;                    /* 0xA0: over 0 = ang_x and ang_y are set */
    u8 se_no;                        /* 0xA4: the sound when it lands */
    u8 se_no_fall;                   /* 0xA5: the sound when it begins to fall */
    u8 field_0xa6[0xa];              /* 0xA6 */
    /* size 0xB0 */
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
SCE_AT_DATA* SceAtPtr(u32);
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
SCE_AT_DATA_FIELD_INFO* SceAtCheckFieldInfo(tagVec&);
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

/* The places where Ada uses her hook */
enum WireIdEnum { WireIdEnum_0 };

void WireSetMod(u32, u32);
void WireSetMot(WireIdEnum, u32, u32, u32, u32, u32, u32, u32, u32);
void WireSetMotInit();
void SceAdaHookShot(SCE_AT_DATA*);

#endif
