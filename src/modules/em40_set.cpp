#include "angle.h"
#include "em10.h"
#include "global.h"

void Em40Init(cEm* em);
void Em40Set(cEm* em);
void Em40WeaponSet(cEm* em);

extern "C" void _prolog()
{
    EmInitFunc = Em40Init;
    Em10_set_func = Em40Set;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em40Init(cEm* em)
{
    em = EmMgr.cknew<cEm10>(em);
}

/* The models of its kinds and the sounds that go with them. */
void Em40Set(cEm* em)
{
    EM10_WORK* wk = &((cEm10*)em)->wk;

    wk->field_0x3fb = 1;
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
        wk->field_0x3fb = 0;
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
        wk->field_0x3fb = 0;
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
        wk->field_0x3fb = 0;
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
        wk->field_0x3fb = 0;
        Em10SetSeTbl(em, 3);
        break;
    case 7:
        em->type = 7;
        wk->field_0x104 = DataAdr(em->motion_data, 509);
        wk->field_0x108 = DataAdr(em->motion_data, 508);
        wk->field_0x10c = DataAdr(em->motion_data, 510);
        wk->field_0x110 = DataAdr(em->motion_data, 511);
        wk->field_0x114 = DataAdr(em->motion_data, 512);
        wk->field_0x118 = DataAdr(em->motion_data, 513);
        wk->field_0x11c = DataAdr(em->motion_data, 516);
        wk->field_0x120 = DataAdr(em->motion_data, 517);
        wk->field_0x124 = DataAdr(em->motion_data, 518);
        wk->field_0x128 = DataAdr(em->motion_data, 519);
        wk->field_0x12c = DataAdr(em->motion_data, 519);
        wk->field_0x12c = DataAdr(em->motion_data, 519);
        wk->field_0x130 = DataAdr(em->motion_data, 520);
        wk->field_0x134 = DataAdr(em->motion_data, 521);
        wk->field_0x138 = DataAdr(em->motion_data, 522);
        wk->field_0x13c = DataAdr(em->motion_data, 523);
        wk->field_0x140 = DataAdr(em->motion_data, 524);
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
        wk->field_0x16c = DataAdr(em->motion_data, 514);
        wk->field_0x170 = DataAdr(em->motion_data, 515);
        wk->field_0x174 = DataAdr(em->motion_data, 525);
        wk->field_0x178 = DataAdr(em->motion_data, 526);
        wk->field_0x17c = DataAdr(em->motion_data, 527);
        wk->field_0x180 = DataAdr(em->motion_data, 528);
        wk->field_0x184 = DataAdr(em->motion_data, 529);
        wk->field_0x188 = DataAdr(em->motion_data, 530);
        wk->field_0x18c = DataAdr(em->motion_data, 531);
        wk->field_0x190 = DataAdr(em->motion_data, 532);
        wk->field_0x194 = DataAdr(em->motion_data, 533);
        wk->field_0x198 = DataAdr(em->motion_data, 534);
        wk->field_0x19c = DataAdr(em->motion_data, 535);
        wk->field_0x1a0 = DataAdr(em->motion_data, 536);
        wk->field_0x1a4 = DataAdr(em->motion_data, 537);
        wk->field_0x3fb = 1;
        if (em->list_no & 1) {
            Em10SetSeTbl(em, 0);
        } else {
            Em10SetSeTbl(em, 2);
        }
        break;
    case 8:
        em->type = 8;
        wk->field_0x104 = DataAdr(em->motion_data, 538);
        wk->field_0x108 = DataAdr(em->motion_data, 508);
        wk->field_0x10c = DataAdr(em->motion_data, 539);
        wk->field_0x110 = DataAdr(em->motion_data, 511);
        wk->field_0x114 = DataAdr(em->motion_data, 512);
        wk->field_0x118 = DataAdr(em->motion_data, 540);
        wk->field_0x11c = DataAdr(em->motion_data, 516);
        wk->field_0x120 = DataAdr(em->motion_data, 517);
        wk->field_0x124 = DataAdr(em->motion_data, 518);
        wk->field_0x128 = DataAdr(em->motion_data, 519);
        wk->field_0x12c = DataAdr(em->motion_data, 519);
        wk->field_0x12c = DataAdr(em->motion_data, 519);
        wk->field_0x130 = DataAdr(em->motion_data, 520);
        wk->field_0x134 = DataAdr(em->motion_data, 521);
        wk->field_0x138 = DataAdr(em->motion_data, 522);
        wk->field_0x13c = DataAdr(em->motion_data, 523);
        wk->field_0x140 = DataAdr(em->motion_data, 524);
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
        wk->field_0x16c = DataAdr(em->motion_data, 514);
        wk->field_0x170 = DataAdr(em->motion_data, 515);
        wk->field_0x174 = DataAdr(em->motion_data, 525);
        wk->field_0x178 = DataAdr(em->motion_data, 526);
        wk->field_0x17c = DataAdr(em->motion_data, 527);
        wk->field_0x180 = DataAdr(em->motion_data, 528);
        wk->field_0x184 = DataAdr(em->motion_data, 529);
        wk->field_0x188 = DataAdr(em->motion_data, 530);
        wk->field_0x18c = DataAdr(em->motion_data, 531);
        wk->field_0x190 = DataAdr(em->motion_data, 532);
        wk->field_0x194 = DataAdr(em->motion_data, 533);
        wk->field_0x198 = DataAdr(em->motion_data, 534);
        wk->field_0x19c = DataAdr(em->motion_data, 535);
        wk->field_0x1a0 = DataAdr(em->motion_data, 536);
        wk->field_0x1a4 = DataAdr(em->motion_data, 537);
        wk->field_0x3fb = 1;
        Em10SetSeTbl(em, 3);
        break;
    case 9:
        wk->field_0x104 = DataAdr(em->motion_data, 542);
        wk->field_0x108 = DataAdr(em->motion_data, 541);
        wk->field_0x10c = DataAdr(em->motion_data, 543);
        wk->field_0x110 = DataAdr(em->motion_data, 511);
        wk->field_0x114 = DataAdr(em->motion_data, 512);
        wk->field_0x118 = DataAdr(em->motion_data, 513);
        wk->field_0x11c = DataAdr(em->motion_data, 516);
        wk->field_0x120 = DataAdr(em->motion_data, 517);
        wk->field_0x124 = DataAdr(em->motion_data, 518);
        wk->field_0x128 = DataAdr(em->motion_data, 519);
        wk->field_0x12c = DataAdr(em->motion_data, 519);
        wk->field_0x12c = DataAdr(em->motion_data, 519);
        wk->field_0x130 = DataAdr(em->motion_data, 520);
        wk->field_0x134 = DataAdr(em->motion_data, 521);
        wk->field_0x138 = DataAdr(em->motion_data, 522);
        wk->field_0x13c = DataAdr(em->motion_data, 523);
        wk->field_0x140 = DataAdr(em->motion_data, 524);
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
        wk->field_0x16c = DataAdr(em->motion_data, 514);
        wk->field_0x170 = DataAdr(em->motion_data, 515);
        wk->field_0x174 = DataAdr(em->motion_data, 525);
        wk->field_0x178 = DataAdr(em->motion_data, 526);
        wk->field_0x17c = DataAdr(em->motion_data, 527);
        wk->field_0x180 = DataAdr(em->motion_data, 528);
        wk->field_0x184 = DataAdr(em->motion_data, 529);
        wk->field_0x188 = DataAdr(em->motion_data, 530);
        wk->field_0x18c = DataAdr(em->motion_data, 531);
        wk->field_0x190 = DataAdr(em->motion_data, 532);
        wk->field_0x194 = DataAdr(em->motion_data, 533);
        wk->field_0x198 = DataAdr(em->motion_data, 534);
        wk->field_0x19c = DataAdr(em->motion_data, 535);
        wk->field_0x1a0 = DataAdr(em->motion_data, 536);
        wk->field_0x1a4 = DataAdr(em->motion_data, 537);
        wk->field_0x3fb = 1;
        if (em->list_no & 1) {
            Em10SetSeTbl(em, 0);
        } else {
            Em10SetSeTbl(em, 2);
        }
        break;
    }
    Em40WeaponSet(em);
}

/* The models of the weapons that it can have. */
void Em40WeaponSet(cEm* em)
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
    wk->field_0x208 = DataAdr(em->motion_data, 630);
    wk->field_0x20c = DataAdr(em->motion_data, 631);
    wk->field_0x210 = 0;
    wk->field_0x214 = 0;
    wk->field_0x218 = DataAdr(em->motion_data, 622);
    wk->field_0x21c = DataAdr(em->motion_data, 623);
    wk->field_0x220 = DataAdr(em->motion_data, 624);
    wk->field_0x224 = DataAdr(em->motion_data, 625);
    wk->field_0x228 = DataAdr(em->motion_data, 626);
    wk->field_0x22c = DataAdr(em->motion_data, 627);
    wk->field_0x230 = DataAdr(em->motion_data, 628);
    wk->field_0x234 = DataAdr(em->motion_data, 629);
    wk->field_0x238 = 0;
    wk->field_0x23c = 0;
}
