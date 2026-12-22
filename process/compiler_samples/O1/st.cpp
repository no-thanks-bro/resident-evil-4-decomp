//@ setEm__FUiibN22 func_00009E78@st1_3:0x9e78 func_00013740@st2_1:0x13740 func_00011360@st3_2:0x11360 func_00011308@st5_0:0x11308
#include "sample.h"
class cEm;
class cEmWrap { public: void *p[4]; cEmWrap(); bool setEm(u32, int, bool, bool, bool); cEm *getPtr(); };
cEm *setEm(u32 a, int b, bool c, bool d, bool e)
{
    cEmWrap w;
    if (w.setEm(a, b, c, d, e) == true)
        return w.getPtr();
    return 0;
}
struct SW { u32 a, b, snd; };
extern SW *D_0001E5B8;
void SndStrReq(u32, int, int, int); void SceAtDataReset(u32); void SceAtExecute(u32); void SceSleep(u32); void SceEventEnd(u32); void SceExit();
extern "C" void func_00009E78()
{
    if (D_0001E5B8->snd != 0xffffffff)
        SndStrReq(D_0001E5B8->snd, 8, 0, 0);
    SceAtDataReset(2);
    SceAtExecute(2);
    SceSleep(1);
    SceEventEnd(0);
    SceExit();
}
enum OpenBoxType { OB0 };
void OpenBoxMain(OpenBoxType, bool, s16, int, int, int);
extern "C" void func_00013740(int no)
{
    switch (no) {
    case 0x21: OpenBoxMain((OpenBoxType)8, true, 0x5b, no, -1, -1); break;
    case 0x23: case 0x26: case 0x27: OpenBoxMain((OpenBoxType)9, true, 0x5b, no, -1, -1); break;
    case 0x2a: OpenBoxMain((OpenBoxType)15, true, 0x1b, no, -1, -1); break;
    }
    SceExit();
}
extern "C" void func_000113D0(int, int, int);
extern "C" void func_00011360(int no)
{
    if (no == 0) func_000113D0(0, 2, 900);
    if (no == 1) func_000113D0(1, 5, 900);
    if (no == 2) func_000113D0(2, 8, 900);
}
struct GLOBAL { u8 pad[0x1d0]; u32 flag; };
extern GLOBAL *pG;
void SeAtSetOnOff(u32, u8);
extern "C" void func_00011308()
{
    u32 old = 0;
    for (;;) {
        u32 now = pG->flag & 0x80000000;
        if (now != old) {
            if (now) SeAtSetOnOff(0, 0);
            else SeAtSetOnOff(0, 1);
        }
        old = pG->flag & 0x80000000;
        SceSleep(1);
    }
}
