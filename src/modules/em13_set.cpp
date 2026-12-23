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

    switch (em->type) {
    default:
    case 0:
        em->type = 0;
        wk->field_0x104 = DataAdr(em->motion_data, 445);
        wk->field_0x108 = DataAdr(em->motion_data, 444);
        wk->field_0x10c = DataAdr(em->motion_data, 446);
        wk->field_0x110 = DataAdr(em->motion_data, 447);
        wk->field_0x114 = DataAdr(em->motion_data, 447);
        wk->field_0x118 = DataAdr(em->motion_data, 445);
        wk->field_0x11c = DataAdr(em->motion_data, 448);
        wk->field_0x120 = DataAdr(em->motion_data, 449);
        wk->field_0x124 = DataAdr(em->motion_data, 450);
        wk->field_0x128 = DataAdr(em->motion_data, 451);
        wk->field_0x12c = DataAdr(em->motion_data, 452);
        wk->field_0x130 = DataAdr(em->motion_data, 453);
        wk->field_0x134 = DataAdr(em->motion_data, 454);
        wk->field_0x138 = DataAdr(em->motion_data, 455);
        wk->field_0x13c = DataAdr(em->motion_data, 456);
        wk->field_0x140 = DataAdr(em->motion_data, 456);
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
        wk->field_0x104 = DataAdr(em->motion_data, 473);
        wk->field_0x108 = DataAdr(em->motion_data, 472);
        wk->field_0x10c = DataAdr(em->motion_data, 474);
        wk->field_0x110 = DataAdr(em->motion_data, 475);
        wk->field_0x114 = DataAdr(em->motion_data, 475);
        wk->field_0x118 = DataAdr(em->motion_data, 473);
        wk->field_0x11c = DataAdr(em->motion_data, 448);
        wk->field_0x120 = DataAdr(em->motion_data, 449);
        wk->field_0x124 = DataAdr(em->motion_data, 450);
        wk->field_0x128 = DataAdr(em->motion_data, 451);
        wk->field_0x12c = DataAdr(em->motion_data, 452);
        wk->field_0x130 = DataAdr(em->motion_data, 453);
        wk->field_0x134 = DataAdr(em->motion_data, 454);
        wk->field_0x138 = DataAdr(em->motion_data, 455);
        wk->field_0x13c = DataAdr(em->motion_data, 456);
        wk->field_0x140 = DataAdr(em->motion_data, 456);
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
        wk->field_0x104 = DataAdr(em->motion_data, 477);
        wk->field_0x108 = DataAdr(em->motion_data, 476);
        wk->field_0x10c = DataAdr(em->motion_data, 478);
        wk->field_0x110 = DataAdr(em->motion_data, 479);
        wk->field_0x114 = DataAdr(em->motion_data, 479);
        wk->field_0x118 = DataAdr(em->motion_data, 477);
        wk->field_0x11c = DataAdr(em->motion_data, 448);
        wk->field_0x120 = DataAdr(em->motion_data, 449);
        wk->field_0x124 = DataAdr(em->motion_data, 450);
        wk->field_0x128 = DataAdr(em->motion_data, 451);
        wk->field_0x12c = DataAdr(em->motion_data, 452);
        wk->field_0x130 = DataAdr(em->motion_data, 453);
        wk->field_0x134 = DataAdr(em->motion_data, 454);
        wk->field_0x138 = DataAdr(em->motion_data, 455);
        wk->field_0x13c = DataAdr(em->motion_data, 456);
        wk->field_0x140 = DataAdr(em->motion_data, 456);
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
        wk->field_0x104 = DataAdr(em->motion_data, 481);
        wk->field_0x108 = DataAdr(em->motion_data, 480);
        wk->field_0x10c = DataAdr(em->motion_data, 482);
        wk->field_0x110 = DataAdr(em->motion_data, 483);
        wk->field_0x114 = DataAdr(em->motion_data, 483);
        wk->field_0x118 = DataAdr(em->motion_data, 481);
        wk->field_0x11c = DataAdr(em->motion_data, 448);
        wk->field_0x120 = DataAdr(em->motion_data, 449);
        wk->field_0x124 = DataAdr(em->motion_data, 450);
        wk->field_0x128 = DataAdr(em->motion_data, 451);
        wk->field_0x12c = DataAdr(em->motion_data, 452);
        wk->field_0x130 = DataAdr(em->motion_data, 453);
        wk->field_0x134 = DataAdr(em->motion_data, 454);
        wk->field_0x138 = DataAdr(em->motion_data, 455);
        wk->field_0x13c = DataAdr(em->motion_data, 456);
        wk->field_0x140 = DataAdr(em->motion_data, 456);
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
        wk->field_0x104 = DataAdr(em->motion_data, 488);
        wk->field_0x108 = DataAdr(em->motion_data, 487);
        wk->field_0x10c = DataAdr(em->motion_data, 489);
        wk->field_0x110 = DataAdr(em->motion_data, 489);
        wk->field_0x114 = DataAdr(em->motion_data, 489);
        wk->field_0x144 = DataAdr(em->motion_data, 496);
        wk->field_0x118 = DataAdr(em->motion_data, 490);
        wk->field_0x148 = DataAdr(em->motion_data, 497);
        wk->field_0x11c = DataAdr(em->motion_data, 500);
        wk->field_0x120 = DataAdr(em->motion_data, 501);
        wk->field_0x124 = DataAdr(em->motion_data, 502);
        wk->field_0x128 = DataAdr(em->motion_data, 503);
        wk->field_0x12c = DataAdr(em->motion_data, 503);
        wk->field_0x130 = DataAdr(em->motion_data, 504);
        wk->field_0x134 = DataAdr(em->motion_data, 505);
        wk->field_0x138 = DataAdr(em->motion_data, 506);
        wk->field_0x13c = DataAdr(em->motion_data, 507);
        wk->field_0x140 = DataAdr(em->motion_data, 507);
        wk->field_0x14c = DataAdr(em->motion_data, 493);
        wk->field_0x150 = DataAdr(em->motion_data, 494);
        wk->field_0x154 = DataAdr(em->motion_data, 495);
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

    wk->field_0x1a8 = DataAdr(em->motion_data, 596);
    wk->field_0x1ac = DataAdr(em->motion_data, 597);
    wk->field_0x1b0 = DataAdr(em->motion_data, 598);
    wk->field_0x1b4 = DataAdr(em->motion_data, 599);
    wk->field_0x1b8 = DataAdr(em->motion_data, 600);
    wk->field_0x1bc = DataAdr(em->motion_data, 601);
    wk->field_0x1c0 = DataAdr(em->motion_data, 602);
    wk->field_0x1c4 = DataAdr(em->motion_data, 603);
    wk->field_0x1c8 = DataAdr(em->motion_data, 604);
    wk->field_0x1cc = DataAdr(em->motion_data, 605);
    wk->field_0x1d0 = DataAdr(em->motion_data, 606);
    wk->field_0x1d4 = DataAdr(em->motion_data, 607);
    wk->field_0x1d8 = DataAdr(em->motion_data, 608);
    wk->field_0x1dc = DataAdr(em->motion_data, 609);
    wk->field_0x1e0 = DataAdr(em->motion_data, 610);
    wk->field_0x1e4 = DataAdr(em->motion_data, 611);
    wk->field_0x1e8 = DataAdr(em->motion_data, 612);
    wk->field_0x1ec = DataAdr(em->motion_data, 613);
    wk->field_0x1f0 = DataAdr(em->motion_data, 614);
    wk->field_0x1f4 = DataAdr(em->motion_data, 615);
    wk->field_0x1f8 = DataAdr(em->motion_data, 616);
    wk->field_0x1fc = DataAdr(em->motion_data, 617);
    wk->field_0x200 = DataAdr(em->motion_data, 618);
    wk->field_0x204 = DataAdr(em->motion_data, 619);
    wk->field_0x208 = DataAdr(em->motion_data, 620);
    wk->field_0x20c = DataAdr(em->motion_data, 621);
    wk->field_0x210 = 0;
    wk->field_0x214 = 0;
    wk->field_0x218 = 0;
    wk->field_0x21c = 0;
    wk->field_0x220 = DataAdr(em->motion_data, 624);
    wk->field_0x224 = DataAdr(em->motion_data, 625);
    wk->field_0x228 = 0;
    wk->field_0x22c = 0;
    wk->field_0x230 = 0;
    wk->field_0x234 = 0;
    wk->field_0x238 = 0;
    wk->field_0x23c = 0;
}
