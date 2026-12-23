#ifndef EVENT_H
#define EVENT_H

#include "types.h"
#include "act_btn.h"
#include "flag.h"
#include "libc.h"
#include "main_mem.h"
#include "manager.h"
#include "unit.h"

class Event;
class cModel;
struct tagVec;

/* Event::func_no */
enum EVT_FUNC { EVT_FUNC_BEGIN, EVT_FUNC_MOVE, EVT_FUNC_END };

/* The head of an event file. */
struct EVD_HEAD {
    u32 id;                          /* 0x00: "even" */
    char id2;                        /* 0x04: "t" */
    u8 field_0x05[0x1b];             /* 0x05 */
    char name[2][8];                 /* 0x20: the parts of the name of its function */
    u8 field_0x30[0x10];             /* 0x30 */
    u32 packet;                      /* 0x40: offset of the packets */
    u32 packet_size;                 /* 0x44 */
    int bin_num;                     /* 0x48 */
    u32 bin;                         /* 0x4C: offset of the list of the files in it */
};

struct EVD_BIN {
    char name[0x30];                 /* 0x00 */
    u32 data;                        /* 0x30: offset */
    u8 field_0x34[0xc];              /* 0x34 */
};

/* A command of an event. */
struct EVT_PACKET {
    int kind;                        /* 0x00: EVT_PACKET_... */
    u32 flag;                        /* 0x04 */
    s16 cut;                         /* 0x08: when it is carried out */
    s16 frame;                       /* 0x0A */
    s16 size;                        /* 0x0C: up to the next one */
    u8 field_0x0e[2];                /* 0x0E */
    union {                          /* 0x10 */
        int no[4];
        char name[2][0xc];
    };
};

enum { EVT_PACKET_CAM = 6, EVT_PACKET_POS = 8, EVT_PACKET_END = 0x1B, EVT_PACKET_MAX = 0x21 };

struct DAT_TBL_WK {
    char name[0x30];                 /* 0x00 */
    u8 flag;                         /* 0x30: 1 = in use, 2 = its memory is freed with it */
    u8 kind;                         /* 0x31 */
    s16 count;                       /* 0x32: how often it was set */
    u32 dat;                         /* 0x34 */
    u32 mem;                         /* 0x38 */
};

/* A table of data with names. */
class DatTbl {
public:
    int num;                         /* 0x00 */
    DAT_TBL_WK* tbl;                 /* 0x04 */
    /* size 0x8 */

    DatTbl();
    ~DatTbl();
    int init(int);
    int end();
    int SetDat(const char*, u32, u8, u32, u8, int*);
    int GetDat(u32*, u8*, const char*, int*);
    int ChkDat(const char*);
    int GetWkNo(u32*, const char*);
    int GetNumDat();
    int GetDatWkNo(u32*, u8*, int);
    int ChkDatWkNoName(int, const char*);
    int DelDatWkNo(int);
    int DelDat(const char*);
    int DelAll(bool);
};

/* The button an event asks for. */
struct EVT_ACT_BTN {
    int on;                          /* 0x0 */
    int count;                       /* 0x4: how often it was pressed */
    ACTION_TYPE type;                /* 0x8 */
};

class Event : public cUnit {
public:
    s8 field_0x0c;                   /* 0x0C */
    s8 end_state;                    /* 0x0D */
    s8 end_wait;                     /* 0x0E */
    s8 field_0x0f;                   /* 0x0F */
    u8 id;                           /* 0x10 */
    int no;                          /* 0x14: in the array of the manager */
    char name[0x20];                 /* 0x18 */
    EVD_HEAD* evd;                   /* 0x38 */
    EVT_PACKET* packet;              /* 0x3C */
    EVT_PACKET* old_packet;          /* 0x40 */
    u32 status[1];                   /* 0x44: EvtStatusFlag */
    DatTbl mod;                      /* 0x48: the models */
    u8 field_0x50[0x40];             /* 0x50 */
    cModel* field_0x90;              /* 0x90 */
    int field_0x94;                  /* 0x94 */
    u8 field_0x98[4];                /* 0x98 */
    void (**func)(Event*, int);      /* 0x9C */
    int total_frame;                 /* 0xA0 */
    int max_total_frame;             /* 0xA4 */
    int frame;                       /* 0xA8: of the cut */
    int max_frame;                   /* 0xAC: of the cut */
    int cut;                         /* 0xB0 */
    int max_cut;                     /* 0xB4 */
    u8 field_0xb8[0x18];             /* 0xB8 */
    int str_no[2];                   /* 0xD0 */
    int str_id[2];                   /* 0xD8 */
    int cancel_cut;                  /* 0xE0 */
    int mes_time;                    /* 0xE4 */
    u8 field_0xe8[0xc];              /* 0xE8 */
    EVT_ACT_BTN act_btn;             /* 0xF4 */
    int func_no;                     /* 0x100: what the function of the event is called for, EVT_FUNC_... */
    u32 esp_mod_num;                 /* 0x104 */

    struct DatFocus;
    struct DatFog;
    enum EvtFuncType { EvtFuncType_0 };
    /* The bits of status, from the highest one. The names are only their numbers. */
    enum EvtStatusFlag {
        EVT_STATUS_05 = 5, EVT_STATUS_06, EVT_STATUS_07, EVT_STATUS_08,
        EVT_STATUS_09, EVT_STATUS_10, EVT_STATUS_11, EVT_STATUS_12, EVT_STATUS_13,
        EVT_STATUS_17 = 17, EVT_STATUS_18,
        EVT_STATUS_23 = 23,
        EVT_STATUS_26 = 26
    };

    DatFog* fog;                     /* 0x108 */
    DatFocus* focus;                 /* 0x10C */
    int mes_no;                      /* 0x110 */
    int wait;                        /* 0x114 */
    int str_frame;                   /* 0x118 */
    int next_cut;                    /* 0x11C */
    u8 field_0x120[0x20];            /* 0x120 */
    /* size 0x140 */

    Event(u32);
    virtual ~Event();

    int init(const char*, u32);
    int Run();
    void EspSetModelPtr(cModel*);
    int RunEvtCancel(u32);
    void CancelSet();
    void CancelNoSet();
    void ControlTransFlag();
    int IsExePacket();
    int ExePacket();
    int ExePacket_BeginEvt(Event*);
    int ExePacket_SetPl(Event*);
    int ExePacket_SetEm(Event*);
    int ExePacket_SetOm(Event*);
    void ExePacket_SetParts(Event*);
    int ExePacket_SetPartsSub(Event*, char*, char*, char*, char*);
    int ExePacket_SetList(Event*);
    int ExePacket_SetEff(Event*);
    int ExePacket_SetMdt(Event*);
    int ExePacket_Cam(Event*);
    int ExePacket_CamPos(Event*);
    int ExePacket_CamDammy(Event*);
    int ExePacket_Pos(Event*);
    int ExePacket_PosPl(Event*);
    int ExePacket_Mot(Event*);
    int ExePacket_Shp(Event*);
    int ExePacket_Esp(Event*);
    int ExePacket_Lit(Event*);
    int ExePacket_Fog(Event*);
    int ExePacket_Focus(Event*);
    int ExePacket_Str(Event*);
    int ExePacket_Se(Event*);
    int ExePacket_Fade(Event*);
    int ExePacket_Mes(Event*);
    int ExePacket_Func(Event*);
    int ExePacket_ParentOn(Event*);
    int ExePacket_ParentOff(Event*);
    int ExePacket_EndPl(Event*);
    int ExePacket_EndEm(Event*);
    int ExePacket_EndOm(Event*);
    int ExePacket_EndParts(Event*);
    int ExePacket_EndList(Event*);
    int ExePacket_EndEvt(Event*);
    int ExePacket_EndPac(Event*);
    void ExeBeginEvt(Event*, u32);
    void ExeEndEvt(Event*, u32);
    int ExeFunc(EvtFuncType, u32);
    void CalNextPacket();
    void CalNextFrame();
    void ChkCutZero();
    int CalMaxCut(int*);
    int CalMaxFrame(int*, int);
    int CalMaxTotalFrame(int*, int*);
    void SetDiedemoExec();
    void BeginActBtn(ACTION_TYPE);
    void EndActBtn();
    int GetActBtnCount();
    void ExecActBtn();
    void MesSet(int, int, int, int);
    void MesClear();
    void FogMove(Event*, DatFog*);
    void FocusMove(Event*, DatFocus*);
    void MotClear();
    void ActBtnInit();
    int SetMod(const char*, u32, u8, u32, u8, int*);
    int GetMod(u32*, const char*, u8*, int*);
    void FlgOnStatus(EvtStatusFlag no);
    /* The event is left out up to a cut. */
    void CancelCut(int cut)
    {
        FlgOnStatus((EvtStatusFlag)3);
        cancel_cut = cut;
        RunEvtCancel(1);
    }
    void FlgOffStatus(EvtStatusFlag no) { Flg_off(status, no); }
    bool FlgCkStatus(EvtStatusFlag no) { return Flg_ck(status, no) != 0; }
};

struct EVT_READ {
    u8 em_no;                        /* 0x0 */
    u8 swap;                         /* 0x1: its data are swapped with those of the enemy */
    u8 field_0x02[2];                /* 0x2 */
};

/* FAKE: the rooms call this function, though event.cpp has it as an inline one in this place. */
#ifdef EVENT_CPP
inline void Event::FlgOnStatus(EvtStatusFlag no) { Flg_on(status, no); }
#endif

class EventMgr : public cManager<Event> {
public:
    char name[0x30];                 /* 0x1C */
    EVT_READ read_wk[8];             /* 0x4C */
    char change_name[0x20];          /* 0x6C */
    int field_0x8c[0x20];            /* 0x8C */
    u8 field_0x10c[0x20];            /* 0x10C */
    u32 em_window_fcv[3];            /* 0x12C */
    DatTbl evd;                      /* 0x138 */
    DatTbl bin;                      /* 0x140 */
    DatTbl func;                     /* 0x148 */
    DatTbl read;                     /* 0x150 */
    /* size 0x158 */

    enum AliveEvtType { ALIVE_EVT_RUN, ALIVE_EVT_ALL };
    enum EvtReadBlockType { EvtReadBlockType_0 };
    enum EvtReadLoadType { EvtReadLoadType_0 };
    enum EvtTsfFlag { EvtTsfFlag_0 };

    EventMgr();
    virtual ~EventMgr();
    virtual void* memAlloc(u32 bytes) { return mem_alloc(bytes, NULL, 0, true, 13, 16); }
    virtual void memFree(void* p) { Mem_free(p); }
    virtual void memClear(void* p, u32 bytes) { memset(p, 0, bytes); }
    virtual int construct(Event*, u32);

    int init();
    int myRoomInit();
    int DelAll();
    int Run();
    void setName(const char* evt_name) { strcpy(name, evt_name); }
    int IsAliveEvt(const char*, Event**, AliveEvtType);
    int EvtReadMram(const char*, u8, u32*, EvtReadBlockType, u32);
    const char* NameChange(const char*);
    int EvtReadSub(const char*, EvtReadLoadType, u8, u32*, EvtReadBlockType, u32);
    int EvtReadExec(const char*, u8, u32);
    int EvtFree(const char*);
    void DivEvent(bool);
    int SetEvt(u32, Event**);
    int SetEvt(const char*, Event**);
    int GetEvt(const char*, Event**);
    int DelEvt(Event*, bool);
    bool SetBin(const char*, u32, u32, s8);
    int GetBin(u32*, const char*, int);
    bool DelBin(const char*);
    int SetEvd(const char*, u32, u32, s8);
    int GetEvd(u32*, const char*, int);
    bool DelEvd(const char*);
    bool SetFunc(const char*, u32);
    int GetFunc(u32*, const char*);
    int SetRead(const char*, u32*, u32);
    int GetRead(u32*, u32*, const char*);
    bool DelRead(const char*);
    int SetEvs(u32);
    int EvtSndStrStop(const char*, int, EvtTsfFlag);
    void EvtSndStrPlay(const char*, int, int, EvtTsfFlag, float);
    int GetZeroPartsWorldPos(cModel*, tagVec*, tagVec*);
    int EvtPosSet(float, float, float, float);
    void ClearEmWindowFcv();
    void SetEmWindowFcv(u32, u32, u32);
    void GetEmWindowFcv(u32*, u32*, u32*);
};

u32 SndStrPlayBlock(int, int, float);
void SndStrStopBlock(u32);

extern EventMgr EvtMgr;

#endif
