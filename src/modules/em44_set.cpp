#include "angle.h"
#include "em10.h"
#include "global.h"

void Em44Init(cEm* em);
void Em44Set(cEm* em);
void Em44WeaponSet(cEm* em);

extern "C" void _prolog()
{
    EmInitFunc = Em44Init;
    Em10_set_func = Em44Set;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em44Init(cEm* em)
{
    em = EmMgr.cknew<cEm10>(em);
}

/* The models of its kinds and the sounds that go with them. */
void Em44Set(cEm* em)
{
    EM10_WORK* wk = &((cEm10*)em)->wk;

    switch (em->field_0x11d) {
    default:
    case 0:
        em->field_0x11d = 0;
        wk->field_0x104 = DataAdr(em->field_0x480, 445);
        wk->field_0x108 = DataAdr(em->field_0x480, 444);
        wk->field_0x10c = DataAdr(em->field_0x480, 446);
        wk->field_0x110 = DataAdr(em->field_0x480, 447);
        wk->field_0x114 = DataAdr(em->field_0x480, 447);
        wk->field_0x118 = DataAdr(em->field_0x480, 445);
        wk->field_0x11c = DataAdr(em->field_0x480, 448);
        wk->field_0x120 = DataAdr(em->field_0x480, 449);
        wk->field_0x124 = DataAdr(em->field_0x480, 450);
        wk->field_0x128 = DataAdr(em->field_0x480, 451);
        wk->field_0x12c = DataAdr(em->field_0x480, 452);
        wk->field_0x130 = DataAdr(em->field_0x480, 453);
        wk->field_0x134 = DataAdr(em->field_0x480, 454);
        wk->field_0x138 = DataAdr(em->field_0x480, 455);
        wk->field_0x13c = DataAdr(em->field_0x480, 456);
        wk->field_0x140 = DataAdr(em->field_0x480, 456);
        wk->field_0x144 = 0;
        wk->field_0x148 = 0;
        wk->field_0x14c = 0;
        wk->field_0x150 = 0;
        wk->field_0x154 = 0;
        wk->field_0x158 = DataAdr(em->field_0x480, 484);
        wk->field_0x15c = DataAdr(em->field_0x480, 486);
        wk->field_0x160 = DataAdr(em->field_0x480, 467);
        wk->field_0x164 = DataAdr(em->field_0x480, 468);
        wk->field_0x168 = DataAdr(em->field_0x480, 469);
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
    case 11:
        em->field_0x11d = 11;
        wk->field_0x104 = DataAdr(em->field_0x480, 458);
        wk->field_0x108 = DataAdr(em->field_0x480, 457);
        wk->field_0x10c = DataAdr(em->field_0x480, 459);
        wk->field_0x110 = DataAdr(em->field_0x480, 460);
        wk->field_0x114 = DataAdr(em->field_0x480, 460);
        wk->field_0x118 = DataAdr(em->field_0x480, 458);
        wk->field_0x11c = DataAdr(em->field_0x480, 448);
        wk->field_0x120 = DataAdr(em->field_0x480, 449);
        wk->field_0x124 = DataAdr(em->field_0x480, 450);
        wk->field_0x128 = DataAdr(em->field_0x480, 451);
        wk->field_0x12c = DataAdr(em->field_0x480, 452);
        wk->field_0x130 = DataAdr(em->field_0x480, 453);
        wk->field_0x134 = DataAdr(em->field_0x480, 454);
        wk->field_0x138 = DataAdr(em->field_0x480, 455);
        wk->field_0x13c = DataAdr(em->field_0x480, 456);
        wk->field_0x140 = DataAdr(em->field_0x480, 456);
        wk->field_0x144 = 0;
        wk->field_0x148 = 0;
        wk->field_0x14c = 0;
        wk->field_0x150 = 0;
        wk->field_0x154 = 0;
        wk->field_0x158 = DataAdr(em->field_0x480, 484);
        wk->field_0x15c = DataAdr(em->field_0x480, 486);
        wk->field_0x160 = DataAdr(em->field_0x480, 467);
        wk->field_0x164 = DataAdr(em->field_0x480, 468);
        wk->field_0x168 = DataAdr(em->field_0x480, 469);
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
        Em10SetSeTbl(em, 1);
        break;
    case 26:
        wk->field_0x104 = DataAdr(em->field_0x480, 473);
        wk->field_0x108 = DataAdr(em->field_0x480, 472);
        wk->field_0x10c = DataAdr(em->field_0x480, 474);
        wk->field_0x110 = DataAdr(em->field_0x480, 475);
        wk->field_0x114 = DataAdr(em->field_0x480, 475);
        wk->field_0x118 = DataAdr(em->field_0x480, 473);
        wk->field_0x11c = DataAdr(em->field_0x480, 448);
        wk->field_0x120 = DataAdr(em->field_0x480, 449);
        wk->field_0x124 = DataAdr(em->field_0x480, 450);
        wk->field_0x128 = DataAdr(em->field_0x480, 451);
        wk->field_0x12c = DataAdr(em->field_0x480, 452);
        wk->field_0x130 = DataAdr(em->field_0x480, 453);
        wk->field_0x134 = DataAdr(em->field_0x480, 454);
        wk->field_0x138 = DataAdr(em->field_0x480, 455);
        wk->field_0x13c = DataAdr(em->field_0x480, 456);
        wk->field_0x140 = DataAdr(em->field_0x480, 456);
        wk->field_0x144 = 0;
        wk->field_0x148 = 0;
        wk->field_0x14c = 0;
        wk->field_0x150 = 0;
        wk->field_0x154 = 0;
        wk->field_0x158 = DataAdr(em->field_0x480, 484);
        wk->field_0x15c = DataAdr(em->field_0x480, 486);
        wk->field_0x160 = DataAdr(em->field_0x480, 467);
        wk->field_0x164 = DataAdr(em->field_0x480, 468);
        wk->field_0x168 = DataAdr(em->field_0x480, 469);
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
        Em10SetSeTbl(em, 2);
        break;
    case 4:
        wk->field_0x104 = DataAdr(em->field_0x480, 481);
        wk->field_0x108 = DataAdr(em->field_0x480, 480);
        wk->field_0x10c = DataAdr(em->field_0x480, 482);
        wk->field_0x110 = DataAdr(em->field_0x480, 483);
        wk->field_0x114 = DataAdr(em->field_0x480, 483);
        wk->field_0x118 = DataAdr(em->field_0x480, 481);
        wk->field_0x11c = DataAdr(em->field_0x480, 448);
        wk->field_0x120 = DataAdr(em->field_0x480, 449);
        wk->field_0x124 = DataAdr(em->field_0x480, 450);
        wk->field_0x128 = DataAdr(em->field_0x480, 451);
        wk->field_0x12c = DataAdr(em->field_0x480, 452);
        wk->field_0x130 = DataAdr(em->field_0x480, 453);
        wk->field_0x134 = DataAdr(em->field_0x480, 454);
        wk->field_0x138 = DataAdr(em->field_0x480, 455);
        wk->field_0x13c = DataAdr(em->field_0x480, 456);
        wk->field_0x140 = DataAdr(em->field_0x480, 456);
        wk->field_0x144 = 0;
        wk->field_0x148 = 0;
        wk->field_0x14c = 0;
        wk->field_0x150 = 0;
        wk->field_0x154 = 0;
        wk->field_0x158 = DataAdr(em->field_0x480, 484);
        wk->field_0x15c = DataAdr(em->field_0x480, 485);
        wk->field_0x160 = DataAdr(em->field_0x480, 467);
        wk->field_0x164 = DataAdr(em->field_0x480, 468);
        wk->field_0x168 = DataAdr(em->field_0x480, 469);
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
        Em10SetSeTbl(em, 3);
        break;
    }
    wk->field_0x3fb = 0;
    Em44WeaponSet(em);
}

/* The models of the weapons that it can have. */
void Em44WeaponSet(cEm* em)
{
    EM10_WORK* wk = &((cEm10*)em)->wk;

    wk->field_0x1a8 = DataAdr(em->field_0x480, 596);
    wk->field_0x1ac = DataAdr(em->field_0x480, 597);
    wk->field_0x1b0 = DataAdr(em->field_0x480, 598);
    wk->field_0x1b4 = DataAdr(em->field_0x480, 599);
    wk->field_0x1b8 = DataAdr(em->field_0x480, 600);
    wk->field_0x1bc = DataAdr(em->field_0x480, 601);
    wk->field_0x1c0 = DataAdr(em->field_0x480, 602);
    wk->field_0x1c4 = DataAdr(em->field_0x480, 603);
    wk->field_0x1c8 = DataAdr(em->field_0x480, 604);
    wk->field_0x1cc = DataAdr(em->field_0x480, 605);
    wk->field_0x1d0 = DataAdr(em->field_0x480, 606);
    wk->field_0x1d4 = DataAdr(em->field_0x480, 607);
    wk->field_0x1d8 = DataAdr(em->field_0x480, 608);
    wk->field_0x1dc = DataAdr(em->field_0x480, 609);
    wk->field_0x1e0 = 0;
    wk->field_0x1e4 = 0;
    wk->field_0x1e8 = 0;
    wk->field_0x1ec = DataAdr(em->field_0x480, 613);
    wk->field_0x1f0 = DataAdr(em->field_0x480, 614);
    wk->field_0x1f4 = DataAdr(em->field_0x480, 615);
    wk->field_0x1f8 = DataAdr(em->field_0x480, 616);
    wk->field_0x1fc = DataAdr(em->field_0x480, 617);
    wk->field_0x200 = DataAdr(em->field_0x480, 618);
    wk->field_0x204 = DataAdr(em->field_0x480, 619);
    wk->field_0x208 = DataAdr(em->field_0x480, 620);
    wk->field_0x20c = DataAdr(em->field_0x480, 621);
    if (em->field_0x11d == 4) {
        wk->field_0x210 = DataAdr(em->field_0x480, 260);
    } else {
        wk->field_0x210 = DataAdr(em->field_0x480, 262);
    }
    wk->field_0x214 = DataAdr(em->field_0x480, 261);
    wk->field_0x218 = 0;
    wk->field_0x21c = 0;
    wk->field_0x220 = DataAdr(em->field_0x480, 624);
    wk->field_0x224 = DataAdr(em->field_0x480, 625);
    wk->field_0x228 = 0;
    wk->field_0x22c = 0;
    wk->field_0x230 = 0;
    wk->field_0x234 = 0;
    wk->field_0x238 = DataAdr(em->field_0x480, 470);
    wk->field_0x23c = DataAdr(em->field_0x480, 471);
}
