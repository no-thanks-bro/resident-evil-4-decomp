#include "angle.h"
#include "em10.h"
#include "global.h"

void Em43Init(cEm* em);
void Em43Set(cEm* em);
void Em43WeaponSet(cEm* em);

extern "C" void _prolog()
{
    EmInitFunc = Em43Init;
    Em10_set_func = Em43Set;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em43Init(cEm* em)
{
    em = EmMgr.cknew<cEm10>(em);
}

/* The models of its kinds and the sounds that go with them. */
void Em43Set(cEm* em)
{
    EM10_WORK* wk = &((cEm10*)em)->wk;

    switch (em->field_0x11d) {
    default:
    case 14:
        wk->field_0x104 = DataAdr(em->field_0x480, 560);
        wk->field_0x108 = DataAdr(em->field_0x480, 559);
        em->field_0x11d = 14;
        wk->field_0x10c = DataAdr(em->field_0x480, 561);
        wk->field_0x110 = DataAdr(em->field_0x480, 563);
        wk->field_0x114 = DataAdr(em->field_0x480, 563);
        wk->field_0x118 = DataAdr(em->field_0x480, 562);
        wk->field_0x11c = DataAdr(em->field_0x480, 564);
        wk->field_0x120 = DataAdr(em->field_0x480, 565);
        wk->field_0x124 = DataAdr(em->field_0x480, 566);
        wk->field_0x128 = DataAdr(em->field_0x480, 567);
        wk->field_0x12c = DataAdr(em->field_0x480, 567);
        wk->field_0x130 = DataAdr(em->field_0x480, 568);
        wk->field_0x134 = DataAdr(em->field_0x480, 569);
        wk->field_0x138 = DataAdr(em->field_0x480, 570);
        wk->field_0x13c = DataAdr(em->field_0x480, 571);
        wk->field_0x140 = DataAdr(em->field_0x480, 572);
        wk->field_0x144 = 0;
        wk->field_0x148 = 0;
        wk->field_0x14c = 0;
        wk->field_0x150 = 0;
        wk->field_0x154 = 0;
        wk->field_0x158 = 0;
        wk->field_0x15c = 0;
        wk->field_0x160 = 0;
        wk->field_0x164 = 0;
        wk->field_0x168 = 0;
        wk->field_0x16c = 0;
        wk->field_0x170 = 0;
        wk->field_0x174 = 0;
        wk->field_0x178 = 0;
        wk->field_0x17c = 0;
        wk->field_0x180 = 0;
        wk->field_0x184 = 0;
        wk->field_0x188 = 0;
        wk->field_0x18c = 0;
        wk->field_0x190 = 0;
        wk->field_0x194 = 0;
        wk->field_0x198 = 0;
        wk->field_0x19c = 0;
        wk->field_0x1a0 = 0;
        wk->field_0x1a4 = 0;
        Em10SetSeTbl(em, 0);
        break;
    }
    wk->field_0x3fb = 2;
    Em43WeaponSet(em);
}

/* The models of the weapons that it can have. */
void Em43WeaponSet(cEm* em)
{
    EM10_WORK* wk = &((cEm10*)em)->wk;

    wk->field_0x1a8 = 0;
    wk->field_0x1ac = 0;
    wk->field_0x1b0 = 0;
    wk->field_0x1b4 = 0;
    wk->field_0x1b8 = 0;
    wk->field_0x1bc = 0;
    wk->field_0x1c0 = 0;
    wk->field_0x1c4 = 0;
    wk->field_0x1c8 = 0;
    wk->field_0x1cc = 0;
    wk->field_0x1d0 = 0;
    wk->field_0x1d4 = 0;
    wk->field_0x1d8 = 0;
    wk->field_0x1dc = 0;
    wk->field_0x1e0 = 0;
    wk->field_0x1e4 = 0;
    wk->field_0x1e8 = 0;
    wk->field_0x1ec = 0;
    wk->field_0x1f0 = 0;
    wk->field_0x1f4 = 0;
    wk->field_0x1f8 = 0;
    wk->field_0x1fc = 0;
    wk->field_0x200 = 0;
    wk->field_0x204 = 0;
    wk->field_0x208 = 0;
    wk->field_0x20c = 0;
    wk->field_0x210 = 0;
    wk->field_0x214 = 0;
    wk->field_0x218 = 0;
    wk->field_0x21c = 0;
    wk->field_0x220 = 0;
    wk->field_0x224 = 0;
    wk->field_0x228 = 0;
    wk->field_0x22c = 0;
    wk->field_0x230 = 0;
    wk->field_0x234 = 0;
    wk->field_0x238 = 0;
    wk->field_0x23c = 0;
}
