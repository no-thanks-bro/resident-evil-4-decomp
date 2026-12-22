//@ QuakeMove__Fv QuakeInit__Fv QuakeKill__FUi FlrAtSetOnOff__FUiUc FlrAtSetDefVal__FUcUcUc SetPrimBuffPtr__Fv FadeKillAll__Fv pullWork__13cActionButton
#include "sample.h"
/* functions of units whose level was open or weak: quake, flr_at, trans, fade, act_btn */
struct QUAKE { u8 flag; u8 id; u16 time; u16 cnt; u16 pad; f32 pow; u8 type; u8 pad2[3]; };
struct QUAKE_SYS { int num; u32 pad; QUAKE q[16]; u8 stop; };
extern QUAKE_SYS Quake;
extern "C" { void func_00261DD0(); void func_00261E90(); }
void QuakeMove()
{
    func_00261DD0();
    if (Quake.num)
        func_00261E90();
}
void QuakeInit()
{
    QUAKE *q = Quake.q;
    int i;
    for (i = 0; i < 16; i++, q++) {
        q->flag = 0;
        q->id = 0;
        q->time = 0;
        q->cnt = 0;
        *(int *)&q->pow = 0;
        q->type = 0;
    }
    Quake.stop = 0;
}
void QuakeKill(u32 id)
{
    QUAKE *q = Quake.q;
    u32 i;
    for (i = 0; i < 16; i++, q++) {
        if ((q->flag & 1) && q->id == id) {
            q->flag = 0;
            q->id = 0;
            q->time = 0;
            q->cnt = 0;
            *(int *)&q->pow = 0;
        }
    }
}
struct FLR_AT { u8 flag; };
struct FLR_SYS { void *a, *b; u8 pad; u8 v0[0x41]; u8 v1[0x41]; };
extern FLR_SYS *pFlrSys;
FLR_AT *GetFlrAtPtr(u32 no);
bool FlrAtSetOnOff(u32 no, u8 on)
{
    FLR_AT *p = GetFlrAtPtr(no);
    if (p == 0)
        return false;
    if (on == 1)
        p->flag |= 1;
    else
        p->flag &= ~1;
    return true;
}
bool FlrAtSetDefVal(u8 no, u8 a, u8 b)
{
    if (no != 0xff && no >= 0x40)
        return false;
    if (no == 0xff)
        no = 0x40;
    pFlrSys->v0[no] = a;
    pFlrSys->v1[no] = b;
    return true;
}
struct GLOBAL { u8 pad[0x1c]; u32 flip; };
extern GLOBAL *pG;
class PS2VIF1 { public: static void VIF1Flip(); };
class PS2TEX { public: static void TEXReset(); };
void SetPrimBuffPtr()
{
    pG->flip ^= 1;
    PS2VIF1::VIF1Flip();
    PS2TEX::TEXReset();
}
enum FADE_NO { FADE_NO_0, FADE_NO_MAX = 4 };
void FadeKill(FADE_NO no);
void FadeKillAll()
{
    for (u32 i = 0; i < FADE_NO_MAX; i++)
        FadeKill((FADE_NO)i);
}
struct ACT_WORK { u8 pad[24]; };
class cActionButton { public: u8 pad[0x40]; u8 num; u8 pad2[3]; ACT_WORK work[8]; ACT_WORK *pullWork(); };
ACT_WORK *cActionButton::pullWork()
{
    if (num >= 8)
        return 0;
    return &work[num++];
}
