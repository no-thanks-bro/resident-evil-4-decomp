#ifndef EM_WINDOW_H
#define EM_WINDOW_H

#include "types.h"
#include "vec.h"
#include "em_obj.h"

class cEmWindow;
class cModel;
struct tagVec;

enum FIELD_ID { FIELD_ID_0 };

class cEmWindow : public cEmObj {
public:
    s32 field_0x7d0;                 /* 0x7D0 */
    s32 field_0x7d4[3];              /* 0x7D4 */
    s32 field_0x7e0;                 /* 0x7E0 ? */
    s32 field_0x7e4;                 /* 0x7E4 ? */
    u8 field_0x7e8[0x30];            /* 0x7E8 */
    s32 field_0x818;                 /* 0x818 */
    u8 field_0x81c[0x4];             /* 0x81C */
    Vec field_0x820;                 /* 0x820 ? */
    u8 field_0x830;                  /* 0x830 */
    u8 field_0x831;                  /* 0x831 ? */
    /* size 0x840 or more */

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
