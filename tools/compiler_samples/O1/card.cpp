//@ workDestroy__5cCard setMsgWindow__5cCardUib
#include "sample.h"
void Mem_free(void *);
class Cockpit { public: void msgWindow(bool); };
extern Cockpit Cckpt;
struct GLOBAL { u32 pad[2]; u32 flag; };
extern GLOBAL *pG;
static void setWin(u32 a, bool b);
class cCard {
public:
    u8 pad0[0x14]; int mode; u8 pad1[0x2d0-0x18]; void *a; void *p2d4; void *d; u8 pad3[0x32c-0x2dc]; void *b; u32 pad4[2]; void *c;
    void workDestroy();
    void setMsgWindow(u32, bool);
};
void cCard::workDestroy()
{
    if (a) Mem_free(a);
    if (b) Mem_free(b);
    if (c) Mem_free(c);
    if (d) Mem_free(d);
}
void func_0010DEB8(u32, bool);
void cCard::setMsgWindow(u32 no, bool sw)
{
    if (mode != 2) {
        if (pG->flag & 0x80)
            Cckpt.msgWindow(sw);
        else
            func_0010DEB8(no, sw);
    }
}
