//@ SetFreeWork__6cEsp4bP10cEspSeqTblPUi SecToTime__FUiPUiN21 EmListWaitDelete__Fv
#include "sample.h"
struct cAnm { u8 pad[8]; u16 num; };
bool EspGetAnmAddr(u8, cAnm **);
u32 Rnd();
struct cEspSeqTbl { u8 pad[0xc8]; u8 ptn; };
class cEsp4b { public: u8 pad[14]; u8 id; u8 pad2[0xd4-15]; u8 ptn; bool SetFreeWork(cEspSeqTbl *, u32 *); };
bool cEsp4b::SetFreeWork(cEspSeqTbl *t, u32 *)
{
    cAnm *anm;
    if (!EspGetAnmAddr(id, &anm))
        return false;
    u8 no = t->ptn;
    if (no == 0xff) {
        ptn = (int)(Rnd() + Rnd()) % anm->num;
    } else {
        if (no >= anm->num)
            return false;
        ptn = no;
    }
    return true;
}
void SecToTime(u32 sec, u32 *h, u32 *m, u32 *s)
{
    u32 hour = sec / 3600;
    if (h) *h = hour;
    if (m) *m = (sec - hour * 3600) / 60;
    if (s) *s = sec % 60;
}
struct GLOBAL { u8 pad[0x8240]; u32 frame; };
extern GLOBAL *pG;
void EmListWaitDelete()
{
    if (pG->frame % 30 == 0) {
        for (u32 i = 0; i < 256; i++) {
        }
    }
}
