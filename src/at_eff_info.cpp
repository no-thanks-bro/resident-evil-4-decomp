#include "at_eff_info.h"

/* The effect of a hit with a weapon: the file and its number in it. false = the weapon has none. */
int AtEffInfo::getWepEff(u8 wep, u32& file, u32& no) const
{
    bool ret = true;

    switch (wep) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 15:
    case 17:
    case 33:
        file = field_0x24;
        no = field_0x28;
        break;
    case 19:
        file = field_0x0c;
        no = field_0x10;
        break;
    case 22:
        file = field_0x14;
        no = field_0x18;
        break;
    case 23:
        file = field_0x1c;
        no = field_0x20;
        break;
    case 13:
        file = field_0x3c;
        no = field_0x40;
        /* falls through: the two are never used */
    case 46:
        file = EST_NONE;
        no = 1;
        break;
    default:
        ret = false;
        break;
    }
    return ret;
}
