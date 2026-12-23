/* Leon as the partner (module pl10). */
#include "em.h"
#include "global.h"
#include "pl_class.h"
#include "pl_npc.h"
#include "pl_sub.h"

/* Leon as the partner: only the frame of one */
class cSubLeon : public cSubChar {
public:
    cSubLeon();
    virtual void modelSet();
    virtual void setHand(u32);
    virtual void initCloth() { PlClothSetLeon(this, &leonHair, &leonJacket, &leonHolster); }
    virtual void moveCloth() { PlClothMoveLeon(this, &leonHair, &leonJacket, &leonHolster); }

    void equipWeapon();
};

void Pl10Init(cEm* em)
{
    cSubLeon* leon = new (em) cSubLeon;

    leon->modelSet();
    leon->init();
    STA_OFF(STATUS_FLAG_2E);
}

cSubLeon::cSubLeon()
{
}

void cSubLeon::modelSet()
{
}

void cSubLeon::setHand(u32)
{
}

void cSubLeon::equipWeapon()
{
}

extern "C" void _prolog()
{
    EmInitFunc = Pl10Init;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}
