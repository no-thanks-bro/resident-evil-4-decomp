//@ getAttachModel__13CameraControlP6cModel HoldBinocular__13CameraControlUiUiP6tagVecT3 func_001100E0
#include "sample.h"
class cModel;
struct GLOBAL { u32 p0[24]; u32 f60; u8 pad[0x7eb8-0x64]; u16 room; u8 pad2[0x7f50-0x7eba]; u32 f7f50; };
extern GLOBAL *pG;
class CameraBinocular { public: u8 pad[0x144]; CameraBinocular(tagVec *, tagVec *, u32, u32); };
inline void *operator new(unsigned int, void *p) { return p; }
class CameraControl { public: u8 pad0[0x10]; cModel *attach[3]; u8 pad1[0x34-0x1c]; u8 mode; u8 pad2[0x5f0-0x35]; u8 buf[0x870-0x5f0]; CameraBinocular *push;
 cModel *getAttachModel(cModel *); void HoldBinocular(u32, u32, tagVec *, tagVec *); void AreaCheckOnOff(int); };
inline void FlagOn(u32 &flag, u32 bit) { flag |= bit; }
cModel *CameraControl::getAttachModel(cModel *m)
{
    if (m == 0) {
        for (int i = 0; i < 3; i++) {
            if (attach[i])
                return attach[i];
        }
    } else {
        for (int i = 0; i < 3; i++) {
            if (m == attach[i])
                return m;
        }
    }
    return 0;
}
void CameraControl::HoldBinocular(u32 a, u32 b, tagVec *p, tagVec *q)
{
    FlagOn(pG->f7f50, 0x400);
    FlagOn(pG->f7f50, 0x8000);
    push = new (buf) CameraBinocular(p, q, a, b);
    mode = 12;
    FlagOn(pG->f60, 0x40000000);
    AreaCheckOnOff(0);
}
struct ETC { u8 pad[0x162]; u8 no; };
class cObj { public: u32 flag; u8 pad[0x116]; u8 rno; u8 pad2[0x4b0-0x11b]; s16 h4b0; u8 pad3[0x4d0-0x4b2]; ETC etc; };
u16 *GetEtcFlgPtr(u32, u16);
extern "C" void func_001100E0(cObj *o)
{
    ETC *etc = &o->etc;
    if (o->rno == 0) {
        u16 *p = GetEtcFlgPtr(etc->no, pG->room);
        if (p) *p |= 1;
        o->h4b0 = 0;
        o->flag &= ~2;
        o->rno++;
    }
    o->flag |= 0x4000;
}
