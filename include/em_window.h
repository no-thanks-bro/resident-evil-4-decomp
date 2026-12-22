#ifndef EM_WINDOW_H
#define EM_WINDOW_H

#include "types.h"
#include "em_obj.h"

class cEmWindow;
class cModel;
struct tagVec;

enum FIELD_ID { FIELD_ID_0 };

class cEmWindow : public cEmObj {
public:
    enum EnableFenceFlag { EnableFenceFlag_0 };
    enum EspBreakType { EspBreakType_0 };
    enum EtfWindow { EtfWindow_0 };

    virtual void move();

    int init(u32, u32, tagVec*, tagVec*, u8, u8, u32);
    void DmCk();
    int ExeWindowEvent(cEmWindow*);
    void CalFloor();
    int GetFloor();
    int ChkBreakDir(tagVec*);
    int ChkStatus();
    void SetStatus(u16);
    int SetShake();
    int ckObj();
    int SetBreakAll(tagVec*, int, EspBreakType);
    int SetBreakModel();
    int SetChangeModel(u32, u32);
    int SetAtariOff();
    void SetBreakEsp(int, int, EspBreakType);
    void SetEnableDamage(bool);
    int ChkEnableDamage();
    void SetEtcFlag(EtfWindow, bool);
    int ChkEtcFlag(EtfWindow);
    int SetEnableFence(bool, EnableFenceFlag);
    int ChkEnableFence(EnableFenceFlag);
};

cEmWindow* SetWindow(u32, u32, tagVec*, tagVec*, u8, u8, u32);
int GetWindowSize(tagVec*, cEmWindow*);
int ChkWindow(cModel*, tagVec*, tagVec*, FIELD_ID, u16*, tagVec*, tagVec*, cEmWindow**);

#endif
