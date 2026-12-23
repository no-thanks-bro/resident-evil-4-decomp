#include "angle.h"
#include "em10.h"

void Em1cInit(cEm* em);
void Em1cSet(cEm* em);
void Em1cWeaponSet(cEm* em);

extern "C" void _prolog()
{
    EmInitFunc = Em1cInit;
    Em10_set_func = Em1cSet;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em1cInit(cEm* em)
{
    em = EmMgr.cknew<cEm10>(em);
}

/* The models of its kinds and the sounds that go with them. */
void Em1cSet(cEm* em)
{
    EM10_WORK* wk = &((cEm10*)em)->wk;

    switch (em->field_0x11d) {
    default:
    case 7:
        em->field_0x11d = 7;
        wk->field_0x104 = DataAdr(em->field_0x480, 509);
        wk->field_0x108 = DataAdr(em->field_0x480, 508);
        wk->field_0x10c = DataAdr(em->field_0x480, 510);
        wk->field_0x110 = DataAdr(em->field_0x480, 511);
        wk->field_0x114 = DataAdr(em->field_0x480, 512);
        wk->field_0x118 = DataAdr(em->field_0x480, 513);
        wk->field_0x11c = DataAdr(em->field_0x480, 516);
        wk->field_0x120 = DataAdr(em->field_0x480, 517);
        wk->field_0x124 = DataAdr(em->field_0x480, 518);
        wk->field_0x128 = DataAdr(em->field_0x480, 519);
        wk->field_0x12c = DataAdr(em->field_0x480, 519);
        wk->field_0x130 = DataAdr(em->field_0x480, 520);
        wk->field_0x134 = DataAdr(em->field_0x480, 521);
        wk->field_0x138 = DataAdr(em->field_0x480, 522);
        wk->field_0x13c = DataAdr(em->field_0x480, 523);
        wk->field_0x140 = DataAdr(em->field_0x480, 524);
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
        wk->field_0x16c = DataAdr(em->field_0x480, 514);
        wk->field_0x170 = DataAdr(em->field_0x480, 515);
        wk->field_0x174 = DataAdr(em->field_0x480, 525);
        wk->field_0x178 = DataAdr(em->field_0x480, 526);
        wk->field_0x17c = DataAdr(em->field_0x480, 527);
        wk->field_0x180 = DataAdr(em->field_0x480, 528);
        wk->field_0x184 = DataAdr(em->field_0x480, 529);
        wk->field_0x188 = DataAdr(em->field_0x480, 530);
        wk->field_0x18c = DataAdr(em->field_0x480, 531);
        wk->field_0x190 = DataAdr(em->field_0x480, 532);
        wk->field_0x194 = DataAdr(em->field_0x480, 533);
        wk->field_0x198 = DataAdr(em->field_0x480, 534);
        wk->field_0x19c = DataAdr(em->field_0x480, 535);
        wk->field_0x1a0 = DataAdr(em->field_0x480, 536);
        wk->field_0x1a4 = DataAdr(em->field_0x480, 537);
        if (em->list_no & 1) {
            Em10SetSeTbl(em, 0);
        } else {
            Em10SetSeTbl(em, 2);
        }
        break;
    case 9:
        wk->field_0x104 = DataAdr(em->field_0x480, 542);
        wk->field_0x108 = DataAdr(em->field_0x480, 541);
        wk->field_0x10c = DataAdr(em->field_0x480, 543);
        wk->field_0x110 = DataAdr(em->field_0x480, 511);
        wk->field_0x114 = DataAdr(em->field_0x480, 512);
        wk->field_0x118 = DataAdr(em->field_0x480, 513);
        wk->field_0x11c = DataAdr(em->field_0x480, 516);
        wk->field_0x120 = DataAdr(em->field_0x480, 517);
        wk->field_0x124 = DataAdr(em->field_0x480, 518);
        wk->field_0x128 = DataAdr(em->field_0x480, 519);
        wk->field_0x12c = DataAdr(em->field_0x480, 519);
        wk->field_0x130 = DataAdr(em->field_0x480, 520);
        wk->field_0x134 = DataAdr(em->field_0x480, 521);
        wk->field_0x138 = DataAdr(em->field_0x480, 522);
        wk->field_0x13c = DataAdr(em->field_0x480, 523);
        wk->field_0x140 = DataAdr(em->field_0x480, 524);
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
        wk->field_0x16c = DataAdr(em->field_0x480, 514);
        wk->field_0x170 = DataAdr(em->field_0x480, 515);
        wk->field_0x174 = DataAdr(em->field_0x480, 525);
        wk->field_0x178 = DataAdr(em->field_0x480, 526);
        wk->field_0x17c = DataAdr(em->field_0x480, 527);
        wk->field_0x180 = DataAdr(em->field_0x480, 528);
        wk->field_0x184 = DataAdr(em->field_0x480, 529);
        wk->field_0x188 = DataAdr(em->field_0x480, 530);
        wk->field_0x18c = DataAdr(em->field_0x480, 531);
        wk->field_0x190 = DataAdr(em->field_0x480, 532);
        wk->field_0x194 = DataAdr(em->field_0x480, 533);
        wk->field_0x198 = DataAdr(em->field_0x480, 534);
        wk->field_0x19c = DataAdr(em->field_0x480, 535);
        wk->field_0x1a0 = DataAdr(em->field_0x480, 536);
        wk->field_0x1a4 = DataAdr(em->field_0x480, 537);
        if (em->list_no & 1) {
            Em10SetSeTbl(em, 0);
        } else {
            Em10SetSeTbl(em, 2);
        }
        break;
    case 10:
        wk->field_0x104 = DataAdr(em->field_0x480, 546);
        wk->field_0x108 = DataAdr(em->field_0x480, 545);
        wk->field_0x10c = 0;
        wk->field_0x110 = 0;
        wk->field_0x114 = 0;
        wk->field_0x118 = 0;
        wk->field_0x11c = 0;
        wk->field_0x120 = 0;
        wk->field_0x124 = 0;
        wk->field_0x128 = 0;
        wk->field_0x12c = 0;
        wk->field_0x130 = 0;
        wk->field_0x134 = 0;
        wk->field_0x138 = 0;
        wk->field_0x13c = 0;
        wk->field_0x140 = 0;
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
        wk->field_0x16c = DataAdr(em->field_0x480, 514);
        wk->field_0x170 = DataAdr(em->field_0x480, 515);
        wk->field_0x174 = DataAdr(em->field_0x480, 525);
        wk->field_0x178 = DataAdr(em->field_0x480, 526);
        wk->field_0x17c = DataAdr(em->field_0x480, 527);
        wk->field_0x180 = DataAdr(em->field_0x480, 528);
        wk->field_0x184 = DataAdr(em->field_0x480, 529);
        wk->field_0x188 = DataAdr(em->field_0x480, 530);
        wk->field_0x18c = DataAdr(em->field_0x480, 531);
        wk->field_0x190 = DataAdr(em->field_0x480, 532);
        wk->field_0x194 = DataAdr(em->field_0x480, 533);
        wk->field_0x198 = DataAdr(em->field_0x480, 534);
        wk->field_0x19c = DataAdr(em->field_0x480, 535);
        wk->field_0x1a0 = DataAdr(em->field_0x480, 536);
        wk->field_0x1a4 = DataAdr(em->field_0x480, 537);
        Em10SetSeTbl(em, 1);
        break;
    case 13:
        wk->field_0x104 = DataAdr(em->field_0x480, 548);
        wk->field_0x108 = DataAdr(em->field_0x480, 547);
        wk->field_0x10c = 0;
        wk->field_0x110 = 0;
        wk->field_0x114 = 0;
        wk->field_0x118 = 0;
        wk->field_0x11c = 0;
        wk->field_0x120 = 0;
        wk->field_0x124 = 0;
        wk->field_0x128 = 0;
        wk->field_0x130 = 0;
        wk->field_0x134 = 0;
        wk->field_0x138 = 0;
        wk->field_0x13c = 0;
        wk->field_0x140 = 0;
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
        wk->field_0x16c = DataAdr(em->field_0x480, 514);
        wk->field_0x170 = DataAdr(em->field_0x480, 515);
        wk->field_0x174 = DataAdr(em->field_0x480, 525);
        wk->field_0x178 = DataAdr(em->field_0x480, 526);
        wk->field_0x17c = DataAdr(em->field_0x480, 527);
        wk->field_0x180 = DataAdr(em->field_0x480, 528);
        wk->field_0x184 = DataAdr(em->field_0x480, 529);
        wk->field_0x188 = DataAdr(em->field_0x480, 530);
        wk->field_0x18c = DataAdr(em->field_0x480, 531);
        wk->field_0x190 = DataAdr(em->field_0x480, 532);
        wk->field_0x194 = DataAdr(em->field_0x480, 533);
        wk->field_0x198 = DataAdr(em->field_0x480, 534);
        wk->field_0x19c = DataAdr(em->field_0x480, 535);
        wk->field_0x1a0 = DataAdr(em->field_0x480, 536);
        wk->field_0x1a4 = DataAdr(em->field_0x480, 537);
        Em10SetSeTbl(em, 1);
        break;
    }
    wk->field_0x3fb = 1;
    Em1cWeaponSet(em);
}

/* The models of the weapons that it can have. */
void Em1cWeaponSet(cEm* em)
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
    wk->field_0x208 = DataAdr(em->field_0x480, 630);
    wk->field_0x20c = DataAdr(em->field_0x480, 631);
    wk->field_0x210 = 0;
    wk->field_0x214 = 0;
    wk->field_0x218 = DataAdr(em->field_0x480, 622);
    wk->field_0x21c = DataAdr(em->field_0x480, 623);
    wk->field_0x220 = DataAdr(em->field_0x480, 624);
    wk->field_0x224 = DataAdr(em->field_0x480, 625);
    wk->field_0x228 = DataAdr(em->field_0x480, 626);
    wk->field_0x22c = DataAdr(em->field_0x480, 627);
    wk->field_0x230 = DataAdr(em->field_0x480, 628);
    wk->field_0x234 = DataAdr(em->field_0x480, 629);
    wk->field_0x238 = 0;
    wk->field_0x23c = 0;
}
