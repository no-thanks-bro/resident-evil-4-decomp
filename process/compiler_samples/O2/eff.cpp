//@ EffGetAreaState__FUi EffGetToolState__Fv EffCallToolStateCallBack__Fv getCondition__9cDataUnit isUseOk__9cDataUnit
#include "sample.h"
struct ESP_SYS { u8 pad[0x9b45]; u8 tool; u8 pad2[2]; u32 area; u8 pad3[0x9bc0-0x9b4c]; void (*on)(); u8 pad4[28]; void (*off)(); };
extern ESP_SYS *g_pEspSys;
static bool ckArea(u32 no) { return (g_pEspSys->area & (1 << no)) != 0; }
bool EffGetAreaState(u32 no) { return ckArea(no); }
u8 EffGetToolState() { return g_pEspSys->tool; }
void EffCallToolStateCallBack()
{
    ESP_SYS *sys = g_pEspSys;
    if (EffGetToolState() & 3) {
        if (sys->on) sys->on();
    } else {
        if (sys->off) sys->off();
    }
}
class cDataUnit { public: int cond; int type; int err; int getCondition(); bool isUseOk(); };
int cDataUnit::getCondition() { return cond; }
bool cDataUnit::isUseOk()
{
    if (cond == 0 && type == 0) {
        err = 5;
        return false;
    }
    return getCondition() == 2;
}
