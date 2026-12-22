#include "em.h"
#include "global.h"
#include "pl_npc.h"

/* Ada as the partner */
class cSubAda : public cSubChar {
public:
    cSubAda();
    virtual void modelSet();
};

void Pl12Init(cEm* em)
{
    cSubAda* ada = new (em) cSubAda;

    ada->modelSet();
    ada->init();
    STA_OFF(STATUS_FLAG_2E);
}

cSubAda::cSubAda()
{
    field_0x4b0 = 0x4B0;
    state.setFlag(1);
}

void cSubAda::modelSet()
{
    u32* data = (u32*)field_0x4d0->field_0x480;
    u32 bin = data[4];
    u32 tpl = data[5];

    modelInit(bin + (u32)data, tpl + (u32)data);
    setHand(0);
}

extern "C" void _prolog()
{
    EmInitFunc = Pl12Init;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}
