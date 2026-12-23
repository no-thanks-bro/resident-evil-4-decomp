#include "angle.h"
#include "em10.h"

void Em13Init(cEm* em);
void Em13Set(cEm* em);
void Em13WeaponSet(cEm* em);

extern "C" void _prolog()
{
    EmInitFunc = Em13Init;
    Em10_set_func = Em13Set;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em13Init(cEm* em)
{
    em = EmMgr.cknew<cEm10>(em);
}

/* The models of its kinds and the sounds that go with them. */
void Em13Set(cEm* em)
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
    case 1:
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
        Em10SetSeTbl(em, 1);
        break;
    case 3:
        wk->field_0x104 = DataAdr(em->field_0x480, 477);
        wk->field_0x108 = DataAdr(em->field_0x480, 476);
        wk->field_0x10c = DataAdr(em->field_0x480, 478);
        wk->field_0x110 = DataAdr(em->field_0x480, 479);
        wk->field_0x114 = DataAdr(em->field_0x480, 479);
        wk->field_0x118 = DataAdr(em->field_0x480, 477);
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
        Em10SetSeTbl(em, 3);
        break;
    case 6:
        wk->field_0x104 = DataAdr(em->field_0x480, 488);
        wk->field_0x108 = DataAdr(em->field_0x480, 487);
        wk->field_0x10c = DataAdr(em->field_0x480, 489);
        wk->field_0x110 = DataAdr(em->field_0x480, 489);
        wk->field_0x114 = DataAdr(em->field_0x480, 489);
        wk->field_0x144 = DataAdr(em->field_0x480, 496);
        wk->field_0x118 = DataAdr(em->field_0x480, 490);
        wk->field_0x148 = DataAdr(em->field_0x480, 497);
        wk->field_0x11c = DataAdr(em->field_0x480, 500);
        wk->field_0x120 = DataAdr(em->field_0x480, 501);
        wk->field_0x124 = DataAdr(em->field_0x480, 502);
        wk->field_0x128 = DataAdr(em->field_0x480, 503);
        wk->field_0x12c = DataAdr(em->field_0x480, 503);
        wk->field_0x130 = DataAdr(em->field_0x480, 504);
        wk->field_0x134 = DataAdr(em->field_0x480, 505);
        wk->field_0x138 = DataAdr(em->field_0x480, 506);
        wk->field_0x13c = DataAdr(em->field_0x480, 507);
        wk->field_0x140 = DataAdr(em->field_0x480, 507);
        wk->field_0x14c = DataAdr(em->field_0x480, 493);
        wk->field_0x150 = DataAdr(em->field_0x480, 494);
        wk->field_0x154 = DataAdr(em->field_0x480, 495);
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
        Em10SetSeTbl(em, 3);
        break;
    }
    wk->field_0x3fb = 0;
    Em13WeaponSet(em);
}

/* The models of the weapons that it can have. */
void Em13WeaponSet(cEm* em)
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
    wk->field_0x1e0 = DataAdr(em->field_0x480, 610);
    wk->field_0x1e4 = DataAdr(em->field_0x480, 611);
    wk->field_0x1e8 = DataAdr(em->field_0x480, 612);
    wk->field_0x1ec = DataAdr(em->field_0x480, 613);
    wk->field_0x1f0 = DataAdr(em->field_0x480, 614);
    wk->field_0x1f4 = DataAdr(em->field_0x480, 615);
    wk->field_0x1f8 = DataAdr(em->field_0x480, 616);
    wk->field_0x1fc = DataAdr(em->field_0x480, 617);
    wk->field_0x200 = DataAdr(em->field_0x480, 618);
    wk->field_0x204 = DataAdr(em->field_0x480, 619);
    wk->field_0x208 = DataAdr(em->field_0x480, 620);
    wk->field_0x20c = DataAdr(em->field_0x480, 621);
    wk->field_0x210 = 0;
    wk->field_0x214 = 0;
    wk->field_0x218 = 0;
    wk->field_0x21c = 0;
    wk->field_0x220 = DataAdr(em->field_0x480, 624);
    wk->field_0x224 = DataAdr(em->field_0x480, 625);
    wk->field_0x228 = 0;
    wk->field_0x22c = 0;
    wk->field_0x230 = 0;
    wk->field_0x234 = 0;
    wk->field_0x238 = 0;
    wk->field_0x23c = 0;
}
