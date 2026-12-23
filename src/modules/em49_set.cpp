#include "angle.h"
#include "em10.h"
#include "global.h"

void Em49Init(cEm* em);
void Em49Set(cEm* em);
void Em49WeaponSet(cEm* em);

extern "C" void _prolog()
{
    EmInitFunc = Em49Init;
    Em10_set_func = Em49Set;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em49Init(cEm* em)
{
    em = EmMgr.cknew<cEm10>(em);
}

/* The models of its kinds and the sounds that go with them. */
void Em49Set(cEm* em)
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
        wk->field_0x118 = DataAdr(em->motion_data, 473);
        wk->field_0x110 = DataAdr(em->motion_data, 475);
        wk->field_0x114 = DataAdr(em->motion_data, 475);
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
    case 12:
        em->type = 12;
        wk->field_0x104 = DataAdr(em->motion_data, 462);
        wk->field_0x108 = DataAdr(em->motion_data, 461);
        wk->field_0x10c = DataAdr(em->motion_data, 463);
        wk->field_0x110 = DataAdr(em->motion_data, 464);
        wk->field_0x114 = DataAdr(em->motion_data, 464);
        wk->field_0x118 = DataAdr(em->motion_data, 462);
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
        wk->field_0x160 = DataAdr(em->motion_data, 467);
        wk->field_0x164 = DataAdr(em->motion_data, 468);
        wk->field_0x168 = DataAdr(em->motion_data, 469);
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
    case 11:
        em->type = 11;
        wk->field_0x104 = DataAdr(em->motion_data, 458);
        wk->field_0x108 = DataAdr(em->motion_data, 457);
        wk->field_0x10c = DataAdr(em->motion_data, 459);
        wk->field_0x110 = DataAdr(em->motion_data, 460);
        wk->field_0x114 = DataAdr(em->motion_data, 460);
        wk->field_0x118 = DataAdr(em->motion_data, 458);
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
        wk->field_0x158 = DataAdr(em->motion_data, 465);
        wk->field_0x15c = DataAdr(em->motion_data, 466);
        wk->field_0x160 = DataAdr(em->motion_data, 467);
        wk->field_0x164 = DataAdr(em->motion_data, 468);
        wk->field_0x168 = DataAdr(em->motion_data, 469);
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
    }
    wk->field_0x3fb = 0;
    Em49WeaponSet(em);
}

/* The models of the weapons that it can have. */
void Em49WeaponSet(cEm* em)
{
    EM10_WORK* wk = &((cEm10*)em)->wk;

    wk->field_0x1a8 = DataAdr(em->motion_data, 596);
    wk->field_0x1ac = DataAdr(em->motion_data, 597);
    wk->field_0x1b0 = 0;
    wk->field_0x1b4 = 0;
    wk->field_0x1b8 = 0;
    wk->field_0x1bc = 0;
    wk->field_0x1c0 = 0;
    wk->field_0x1c4 = 0;
    wk->field_0x1c8 = 0;
    wk->field_0x1cc = 0;
    wk->field_0x1d0 = 0;
    wk->field_0x1d4 = DataAdr(em->motion_data, 607);
    wk->field_0x1d8 = DataAdr(em->motion_data, 608);
    wk->field_0x1dc = DataAdr(em->motion_data, 609);
    wk->field_0x1e0 = 0;
    wk->field_0x1e4 = 0;
    wk->field_0x1e8 = 0;
    wk->field_0x1ec = DataAdr(em->motion_data, 613);
    wk->field_0x1f0 = DataAdr(em->motion_data, 614);
    wk->field_0x1f4 = DataAdr(em->motion_data, 615);
    wk->field_0x1f8 = DataAdr(em->motion_data, 616);
    wk->field_0x1fc = DataAdr(em->motion_data, 617);
    wk->field_0x200 = DataAdr(em->motion_data, 618);
    wk->field_0x204 = DataAdr(em->motion_data, 619);
    wk->field_0x208 = DataAdr(em->motion_data, 620);
    wk->field_0x20c = DataAdr(em->motion_data, 621);
    wk->field_0x210 = DataAdr(em->motion_data, 260);
    wk->field_0x214 = DataAdr(em->motion_data, 261);
    wk->field_0x218 = 0;
    wk->field_0x21c = 0;
    wk->field_0x220 = DataAdr(em->motion_data, 624);
    wk->field_0x224 = DataAdr(em->motion_data, 625);
    wk->field_0x228 = 0;
    wk->field_0x22c = 0;
    wk->field_0x230 = 0;
    wk->field_0x234 = 0;
    wk->field_0x238 = DataAdr(em->motion_data, 470);
    wk->field_0x23c = DataAdr(em->motion_data, 471);
}
