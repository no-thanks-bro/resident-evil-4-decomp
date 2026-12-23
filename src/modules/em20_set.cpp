#include "angle.h"
#include "em10.h"
#include "eff_sys.h"
#include "light.h"
#include "new.h"

void Em20Init(cEm* em);
void Em20Set(cEm* em);
void Em20WeaponSet(cEm* em);

extern "C" void _prolog()
{
    EmInitFunc = Em20Init;
    Em10_set_func = Em20Set;
}

extern "C" void _epilog()
{
}

extern "C" void _unresolved()
{
}

void Em20Init(cEm* em)
{
    em = EmMgr.cknew<cEm10>(em);
}

/* The models of its kinds and the sounds that go with them. */
void Em20Set(cEm* em)
{
    EM10_WORK* wk = &((cEm10*)em)->wk;

    switch (em->field_0x11d) {
    default:
    case 14:
    case 18:
        if (em->field_0x11d == 18) {
            wk->field_0x104 = DataAdr(em->field_0x480, 584);
            wk->field_0x108 = DataAdr(em->field_0x480, 583);
        } else {
            wk->field_0x104 = DataAdr(em->field_0x480, 560);
            wk->field_0x108 = DataAdr(em->field_0x480, 559);
            em->field_0x11d = 14;
        }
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
    case 15:
    case 19:
        if (em->field_0x11d == 15) {
            wk->field_0x104 = DataAdr(em->field_0x480, 560);
            wk->field_0x108 = DataAdr(em->field_0x480, 559);
        } else {
            wk->field_0x104 = DataAdr(em->field_0x480, 584);
            wk->field_0x108 = DataAdr(em->field_0x480, 583);
        }
        wk->field_0x10c = DataAdr(em->field_0x480, 585);
        wk->field_0x110 = DataAdr(em->field_0x480, 563);
        wk->field_0x114 = DataAdr(em->field_0x480, 563);
        wk->field_0x118 = DataAdr(em->field_0x480, 586);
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
        Em10SetSeTbl(em, 2);
        break;
    case 16:
    case 20:
        if (em->field_0x11d == 16) {
            wk->field_0x104 = DataAdr(em->field_0x480, 560);
            wk->field_0x108 = DataAdr(em->field_0x480, 559);
        } else {
            wk->field_0x104 = DataAdr(em->field_0x480, 584);
            wk->field_0x108 = DataAdr(em->field_0x480, 583);
        }
        wk->field_0x10c = DataAdr(em->field_0x480, 587);
        wk->field_0x110 = DataAdr(em->field_0x480, 563);
        wk->field_0x114 = DataAdr(em->field_0x480, 563);
        wk->field_0x118 = DataAdr(em->field_0x480, 588);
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
        Em10SetSeTbl(em, 3);
        break;
    case 17:
    case 21:
        if (em->field_0x11d == 17) {
            wk->field_0x104 = DataAdr(em->field_0x480, 560);
            wk->field_0x108 = DataAdr(em->field_0x480, 559);
        } else {
            wk->field_0x104 = DataAdr(em->field_0x480, 584);
            wk->field_0x108 = DataAdr(em->field_0x480, 583);
        }
        wk->field_0x10c = DataAdr(em->field_0x480, 589);
        wk->field_0x110 = DataAdr(em->field_0x480, 563);
        wk->field_0x114 = DataAdr(em->field_0x480, 563);
        wk->field_0x118 = DataAdr(em->field_0x480, 590);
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
        Em10SetSeTbl(em, 2);
        break;
    case 22:
        wk->field_0x104 = DataAdr(em->field_0x480, 481);
        wk->field_0x108 = DataAdr(em->field_0x480, 480);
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
        em->field_0x4ac |= 0x10000000;
        Em10SetSeTbl(em, 1);
        break;
    }
    wk->field_0x3fb = 2;
    Em20WeaponSet(em);
    EspDataLoad(DataAdr(em->field_0x480, 632), 0xD1, ESP_DATALOAD_FLG_0);
}

/* The models of the weapons that it can have. */
void Em20WeaponSet(cEm* em)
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
    wk->field_0x200 = DataAdr(em->field_0x480, 620);
    wk->field_0x204 = DataAdr(em->field_0x480, 621);
    wk->field_0x208 = DataAdr(em->field_0x480, 630);
    wk->field_0x20c = DataAdr(em->field_0x480, 631);
    wk->field_0x210 = DataAdr(em->field_0x480, 260);
    wk->field_0x214 = DataAdr(em->field_0x480, 261);
    wk->field_0x218 = DataAdr(em->field_0x480, 618);
    wk->field_0x21c = DataAdr(em->field_0x480, 619);
    wk->field_0x220 = DataAdr(em->field_0x480, 624);
    wk->field_0x224 = DataAdr(em->field_0x480, 625);
    wk->field_0x228 = DataAdr(em->field_0x480, 626);
    wk->field_0x22c = DataAdr(em->field_0x480, 627);
    wk->field_0x230 = DataAdr(em->field_0x480, 628);
    wk->field_0x234 = DataAdr(em->field_0x480, 629);
    wk->field_0x238 = 0;
    wk->field_0x23c = 0;
}
