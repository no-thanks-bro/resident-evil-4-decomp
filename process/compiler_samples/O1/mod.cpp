//@ setDownDamage__5cEm31 setOpen__9cR216Pole move__7cCtrl12
#include "sample.h"
class cEm31 { public: u8 pad[0x118]; u8 r0, r1, r2, r3, r4, r5; void setDownDamage(); };
void cEm31::setDownDamage()
{
    if (r5 == 1) {
        r0 = 1;
        r1 = 31;
        r2 = 6;
    }
}
class cR216Pole { public: u8 st; u8 st1; u8 pad[0x36]; void *p38; u32 p3c; int mode; void setOpen(); };
void cR216Pole::setOpen()
{
    if (p38 && mode != 1 && st != 1) {
        mode = 2;
        st = 1;
        st1 = 0;
    }
}
struct CTRL12_WORK { s16 timer[13]; u8 pad[12]; s16 t2[1]; };
class cCtrl12 { public: u8 pad[0x14]; CTRL12_WORK work; void move(); };
void cCtrl12::move()
{
    CTRL12_WORK *w = &work;
    u32 i;
    for (i = 0; i < 13; i++) {
        if (w->timer[i])
            w->timer[i]--;
    }
    for (i = 0; i < 1; i++)
        w->t2[i] = 0;
}
