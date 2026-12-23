//@ isEffJpn__Fv@em40:0x7e3e0 setSwitch__5cEm10P9cEmSwitch@em40:0x6e620 Em1fClothMove__FP3cEmP10CLOTH_INFO@em40:0x7dad8 DBG_OFF__F10DEBUG_FLAG@em40:0x7ea48 ckBombFire__5cEm10@em40:0x6e060
#include "sample.h"
struct SYS { u8 pad[9]; u8 lang; };
extern SYS *pSys;
struct GLOBAL { u32 p0[0x1a]; u32 dbg[4]; };
extern GLOBAL *pG;
class cEmSwitch;
struct CLOTH_INFO;
struct EM10W { u8 pad[0x2a0]; cEmSwitch *sw; u8 p2[0x370-0x2a4]; void *bomb; };
class cEm { public: u32 flag; u8 pad[0x4cc]; };
class cEm10 : public cEm { public: EM10W w; void setSwitch(cEmSwitch *); bool ckBombFire(); };
enum DEBUG_FLAG { DBG0 };
void PenClothMove(cEm *, CLOTH_INFO *);
void Flg_off(u32 *, u32);
inline void DBG_OFF(DEBUG_FLAG f) { Flg_off(pG->dbg, f); }
void cEm10::setSwitch(cEmSwitch *s)
{
    cEm10 *e = this;
    EM10W *p = &e->w;
    p->sw = s;
}
bool cEm10::ckBombFire()
{
    cEm10 *e = this;
    EM10W *p = &e->w;
    if (p->bomb) {
        return true;
    }
    return false;
}
inline int Same(int a) { return a; }
bool isEffJpn() { return pSys->lang == 0; }
void Em1fClothMove(cEm *e, CLOTH_INFO *c)
{
    PenClothMove(e, c);
    e->flag &= ~0x00c00000;
    e->flag &= ~0x00200000;
}
void user(cEm *e, CLOTH_INFO *c) { if (isEffJpn()) DBG_OFF(DBG0); Em1fClothMove(e, c); }
