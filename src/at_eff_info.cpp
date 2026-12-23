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
        file = bullet_file;
        no = bullet_no;
        break;
    case 19:
        file = grenade_file;
        no = grenade_no;
        break;
    case 22:
        file = fire_file;
        no = fire_no;
        break;
    case 23:
        file = light_file;
        no = light_no;
        break;
    case 13:
        file = rocket_file;
        no = rocket_no;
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
