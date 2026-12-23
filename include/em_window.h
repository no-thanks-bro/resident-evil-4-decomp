#ifndef EM_WINDOW_H
#define EM_WINDOW_H

#include "types.h"
#include "vec.h"
#include "em_obj.h"

class cEmWindow;
class cModel;
struct tagVec;

/* What kind of window: the player can go through one of kind 1, enemies through both. */
enum FIELD_ID { FIELD_ID_0, FIELD_ID_WINDOW };

class cEmWindow : public cEmObj {
public:
    enum EnableFenceFlag { ENABLE_FENCE_ALL, ENABLE_FENCE_PLAYER, ENABLE_FENCE_ENEMY };
    enum EspBreakType { EspBreakType_0, EspBreakType_1 };
    enum EtfWindow { ETF_NO_DAMAGE, ETF_NO_PLAYER, ETF_NO_ENEMY, ETF_NO_BREAK };

    virtual void move();

    bool init(u32, u32, tagVec*, tagVec*, u8, u8, u32);
    void DmCk();
    static int ExeWindowEvent(cEmWindow*);
    void CalFloor();
    int GetFloor();
    int ChkBreakDir(tagVec*);
    int ChkStatus();
    void SetStatus(u16);
    int SetShake();
    int ckObj();
    int SetBreakAll(tagVec*, int, EspBreakType);
    int SetBreakModel();
    bool SetChangeModel(u32, u32);
    int SetAtariOff();
    void SetBreakEsp(int, int, EspBreakType);
    void SetEnableDamage(bool);
    bool ChkEnableDamage();
    void SetEtcFlag(EtfWindow, bool);
    bool ChkEtcFlag(EtfWindow);
    int SetEnableFence(bool, EnableFenceFlag);
    int ChkEnableFence(EnableFenceFlag);
};

cEmWindow* SetWindow(u32, u32, tagVec*, tagVec*, u8, u8, u32);
int GetWindowSize(tagVec*, cEmWindow*);
int ChkWindow(cModel*, tagVec*, tagVec*, FIELD_ID, u16*, tagVec*, tagVec*, cEmWindow**);

#endif
