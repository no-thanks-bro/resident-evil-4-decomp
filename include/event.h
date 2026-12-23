#ifndef EVENT_H
#define EVENT_H

#include "types.h"
#include "act_btn.h"
#include "manager.h"
#include "unit.h"

class Event;
class cModel;
struct tagVec;

/* Event::func_no */
enum EVT_FUNC { EVT_FUNC_BEGIN, EVT_FUNC_MOVE, EVT_FUNC_END };

class Event : public cUnit {
public:
    u8 field_0x0c[0x9c];             /* 0x0C */
    int frame;                       /* 0xA8: of the cut */
    int max_frame;                   /* 0xAC: of the cut */
    int cut;                         /* 0xB0 */
    u8 field_0xb4[0x4c];             /* 0xB4 */
    int func_no;                     /* 0x100: what the function of the event is called for, EVT_FUNC_... */

    struct DatFocus;
    struct DatFog;
    enum EvtFuncType { EvtFuncType_0 };
    enum EvtStatusFlag { EvtStatusFlag_0 };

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
    void FlgOnStatus(EvtStatusFlag);    // inline
};

class DatTbl {
public:
    s32 field_0x00;                  /* 0x00 */
    s32 field_0x04;                  /* 0x04 */
    /* size 0x8 or more */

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

class EventMgr : public cManager<Event> {
public:
    char field_0x1c;                 /* 0x1C */
    u8 field_0x1d[0x2f];             /* 0x1D */
    u8 field_0x4c;                   /* 0x4C */
    u8 field_0x4d;                   /* 0x4D */
    u8 field_0x4e[0x3e];             /* 0x4E */
    s32 field_0x8c;                  /* 0x8C ? */
    u8 field_0x90[0x9c];             /* 0x90 */
    s32 field_0x12c;                 /* 0x12C */
    s32 field_0x130;                 /* 0x130 */
    s32 field_0x134;                 /* 0x134 */
    DatTbl field_0x138;              /* 0x138 */
    DatTbl field_0x140;              /* 0x140 */
    DatTbl field_0x148;              /* 0x148 */
    DatTbl field_0x150;              /* 0x150 */
    /* size 0x158 or more */

    enum AliveEvtType { AliveEvtType_0 };
    enum EvtReadBlockType { EvtReadBlockType_0 };
    enum EvtReadLoadType { EvtReadLoadType_0 };
    enum EvtTsfFlag { EvtTsfFlag_0 };

    EventMgr();
    virtual ~EventMgr();
    virtual void* memAlloc(u32);    // inline
    virtual void memFree(void*);    // inline
    virtual void memClear(void*, u32);    // inline
    virtual int construct(Event*, u32);

    int init();
    int myRoomInit();
    int DelAll();
    int Run();
    int IsAliveEvt(const char*, Event**, AliveEvtType);
    int EvtReadMram(const char*, u8, u32*, EvtReadBlockType, u32);
    int NameChange(const char*);
    int EvtReadSub(const char*, EvtReadLoadType, u8, u32*, EvtReadBlockType, u32);
    int EvtReadExec(const char*, u8, u32);
    int EvtFree(const char*);
    void DivEvent(bool);
    int SetEvt(u32, Event**);
    int SetEvt(const char*, Event**);
    int GetEvt(const char*, Event**);
    int DelEvt(Event*, bool);
    int SetBin(const char*, u32, u32, s8);
    int GetBin(u32*, const char*, int);
    int DelBin(const char*);
    int SetEvd(const char*, u32, u32, s8);
    int GetEvd(u32*, const char*, int);
    int DelEvd(const char*);
    int SetFunc(const char*, u32);
    int GetFunc(u32*, const char*);
    int SetRead(const char*, u32*, u32);
    int GetRead(u32*, u32*, const char*);
    int DelRead(const char*);
    int SetEvs(u32);
    int EvtSndStrStop(const char*, int, EvtTsfFlag);
    void EvtSndStrPlay(const char*, int, int, EvtTsfFlag, float);
    int GetZeroPartsWorldPos(cModel*, tagVec*, tagVec*);
    int EvtPosSet(float, float, float, float);
    void ClearEmWindowFcv();
    void SetEmWindowFcv(u32, u32, u32);
    void GetEmWindowFcv(u32*, u32*, u32*);
};

int SndStrPlayBlock(int, int, float);
void SndStrStopBlock(u32);

extern EventMgr EvtMgr;

#endif
