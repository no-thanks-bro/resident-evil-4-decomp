//@ frameIn__9LifeMeter CancelSet__5Event CalNextPacket__5Event SetBin__8EventMgrPCcUiUiSc GetBin__8EventMgrPUiPCci setCk__8IDSystem8ID_CLASS dispSw__8IDSystem8ID_CLASSb move__7Cockpit setParent__9cEmShieldP3cEmUiUi GetEmWindowFcv__8EventMgrPUiN21 frameIn__9CountDown
#include "sample.h"
/* functions of the units cockpit, event, id_sys and em_shield, which lie between -O2 units */
enum ID_CLASS { ID_CLASS_0, ID_CLASS_10 = 0x10, ID_CLASS_21 = 0x21, ID_CLASS_23 = 0x23, ID_CLASS_255 = 0xff };
struct ID_UNIT { u8 flag; u8 pad[0xb1]; u8 disp; };
inline bool BitCk(u32 *tbl, u8 no) { return (tbl[no >> 5] & (0x80000000 >> (no & 0x1f))) != 0; }
inline void BitOn(u32 *tbl, u8 no) { tbl[no >> 5] |= 0x80000000 >> (no & 0x1f); }
inline void BitOff(u32 *tbl, u8 no) { tbl[no >> 5] &= ~(0x80000000 >> (no & 0x1f)); }
class IDSystem {
public:
    u8 pad[0xc]; u32 use[8]; u32 stop[8];
    bool setCk(ID_CLASS id);
    void dispSw(ID_CLASS id, bool sw);
    ID_UNIT *unitPtr(u8 no, ID_CLASS id);
    void setTime(ID_UNIT *u, s16 t);
};
extern IDSystem IdSys;
bool IDSystem::setCk(ID_CLASS id) { return BitCk(use, id); }
void IDSystem::dispSw(ID_CLASS id, bool sw)
{
    switch (sw) {
    case false:
        BitOn(stop, id);
        break;
    case true:
        BitOff(stop, id);
        break;
    }
}
class LifeMeter { public: u8 pad[0x6c]; void frameIn(); void move(); };
class BulletInfo { public: u8 pad[0x34]; void move(); };
class CountDown { public: u8 pad[0x28]; void frameIn(); void move(); };
class ActionButton { public: void move(); };
class Cockpit { public: LifeMeter life; BulletInfo bullet; CountDown count; ActionButton button; void move(); };
void Cockpit::move()
{
    if (IdSys.setCk(ID_CLASS_21)) {
        life.move();
        bullet.move();
        button.move();
        count.move();
    }
}
void LifeMeter::frameIn()
{
    ID_UNIT *u = IdSys.unitPtr(0, ID_CLASS_21);
    u->disp |= 0xf;
    u->flag |= 8;
}
void CountDown::frameIn()
{
    ID_UNIT *u = IdSys.unitPtr(0x10, ID_CLASS_23);
    u->flag |= 8;
    u->disp &= 0xf0;
    IdSys.setTime(u, 30);
}
struct EVT_PACKET { u8 pad[8]; s16 cut; s16 pad2; s16 size; };
struct EVT_HEAD { u8 pad[0x40]; int ofs; int size; };
class Event { public: u8 pad[0x38]; EVT_HEAD *head; EVT_PACKET *next; EVT_PACKET *cur; u32 status; void CancelSet(); void CalNextPacket(); };
void Event::CancelSet()
{
    status |= 0x4000;
    status &= ~0x4000000;
    status &= ~0x10000000;
    status &= ~0x2000000;
}
void Event::CalNextPacket()
{
    cur = next;
    next = (EVT_PACKET *)((u8 *)cur + cur->size);
    if ((u32)next >= (u32)((u8 *)head + head->ofs + head->size))
        status |= 0x800000;
}
class DatTbl { public: u8 pad[0x20]; bool SetDat(const char *n, u32 a, u8 b, u32 c, u8 d, int *no); bool GetDat(u32 *a, u8 *b, const char *n, int *no); };
class EventMgr {
public:
    u8 pad[0x12c]; u32 win, fcv, x; u8 pad2[8]; DatTbl tbl;
    bool SetBin(const char *n, u32 a, u32 b, s8 c);
    bool GetBin(u32 *a, const char *n, int no);
    void GetEmWindowFcv(u32 *a, u32 *b, u32 *c);
};
bool EventMgr::SetBin(const char *n, u32 a, u32 b, s8 c) { return tbl.SetDat(n, a, 7, b, c, 0) != 0; }
bool EventMgr::GetBin(u32 *a, const char *n, int no)
{
    u32 adr;
    u8 type;
    if (a == 0)
        return false;
    *a = 0;
    tbl.GetDat(&adr, &type, n, 0);
    *a = adr;
    return true;
}
void EventMgr::GetEmWindowFcv(u32 *a, u32 *b, u32 *c)
{
    if (a) *a = win;
    if (b) *b = fcv;
    if (c) *c = x;
}
class cEm;
struct SHIELD_PARENT { u32 flag; u8 pad[0x24]; cEm *em; u32 pad2; u32 parts; };
class cEmShield { public: u8 pad[0x118]; u8 r0, r1, r2, r3; u8 pad2[0x4d0 - 0x11c]; SHIELD_PARENT parent; void setParent(cEm *em, u32 parts, u32 on); };
void cEmShield::setParent(cEm *em, u32 parts, u32 on)
{
    SHIELD_PARENT *p = &parent;
    p->em = em;
    p->parts = parts;
    if (on) parent.flag |= 1;
    else p->flag &= ~1;
    r0 = 1;
    r1 = 3;
    r2 = 0;
    r3 = 0;
}
