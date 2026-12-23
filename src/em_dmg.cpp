#include "em_dmg.h"
#include "em.h"
#include "global.h"
#include "player.h"

/* How much each weapon takes, for each kind of enemy */
int Dmg_tbl_em10[WEP_NUM] = {
    0, 150, 150, 150, 150, 150, 150, 150, 150, 150,
    150, 210, 150, 9999, 0, 150, 200, 150, 9999, 2500,
    200, 500, 0, 0, 100, 0, 200, 150, 150, 150,
    150, 0, 0, 150, 0, 0, 400, 2000, 150, 150,
    150, 2500, 0, 150, 150, 2500, 250, 250, 150,
};

int Dmg_tbl_em31[WEP_NUM] = {
    0, 15, 15, 15, 15, 15, 15, 15, 15, 15,
    15, 12, 15, 4000, 0, 15, 15, 15, 1000, 125,
    15, 100, 0, 0, 0, 0, 15, 15, 15, 15,
    15, 0, 0, 15, 0, 0, 30, 60, 15, 15,
    15, 250, 0, 15, 15, 125, 29999, 29999, 15,
};

int Dmg_tbl_em36[WEP_NUM] = {
    0, 20, 20, 20, 20, 20, 20, 20, 20, 20,
    20, 20, 20, 9999, 0, 20, 60, 20, 9999, 500,
    20, 100, 0, 0, 0, 0, 60, 20, 20, 20,
    20, 0, 0, 20, 0, 0, 120, 240, 20, 20,
    20, 500, 0, 20, 20, 500, 250, 250, 20,
};

int Dmg_tbl_em39[WEP_NUM] = {
    0, 15, 15, 15, 15, 15, 15, 15, 15, 15,
    15, 12, 15, 4000, 0, 15, 400, 15, 1000, 250,
    15, 50, 0, 0, 0, 0, 400, 15, 15, 15,
    15, 0, 0, 15, 0, 0, 30, 60, 15, 15,
    15, 250, 0, 15, 15, 250, 400, 400, 15,
};

int Dmg_tbl_em3c[WEP_NUM] = {
    0, 15, 15, 15, 15, 15, 15, 15, 15, 15,
    15, 15, 15, 9999, 0, 15, 15, 15, 2500, 250,
    15, 50, 0, 0, 0, 0, 15, 15, 15, 15,
    15, 0, 0, 15, 0, 0, 30, 60, 15, 15,
    15, 250, 0, 15, 15, 250, 250, 250, 15,
};

int Dmg_tbl_em35[WEP_NUM] = {
    0, 15, 15, 15, 15, 15, 15, 15, 15, 15,
    15, 12, 15, 9999, 0, 15, 30, 15, 2500, 250,
    15, 50, 0, 0, 0, 0, 30, 15, 15, 15,
    15, 0, 0, 15, 0, 0, 30, 60, 15, 15,
    15, 250, 0, 15, 15, 250, 29999, 29999, 15,
};

int Dmg_tbl_em2b[WEP_NUM] = {
    0, 30, 30, 30, 30, 30, 30, 30, 30, 30,
    30, 30, 25, 9999, 0, 30, 60, 30, 2500, 600,
    20, 100, 0, 600, 0, 0, 30, 30, 30, 30,
    30, 0, 0, 30, 0, 0, 40, 80, 30, 30,
    30, 600, 0, 30, 30, 600, 250, 250, 30,
};

int Dmg_tbl_em2c[WEP_NUM] = {
    0, 25, 25, 25, 25, 25, 25, 25, 25, 25,
    25, 25, 25, 9999, 0, 25, 50, 25, 2500, 750,
    200, 25, 0, 0, 25, 0, 50, 25, 25, 25,
    25, 0, 0, 25, 0, 0, 400, 800, 25, 25,
    25, 750, 0, 25, 25, 750, 29999, 29999, 25,
};

int Dmg_tbl_em2d[WEP_NUM] = {
    0, 50, 50, 50, 50, 50, 50, 50, 50, 50,
    50, 50, 50, 9999, 0, 50, 100, 50, 9999, 750,
    100, 50, 0, 0, 25, 0, 100, 50, 50, 50,
    50, 0, 0, 50, 0, 0, 200, 400, 50, 50,
    50, 750, 0, 50, 50, 750, 29999, 29999, 50,
};

int Dmg_tbl_em3f[WEP_NUM] = {
    0, 15, 15, 15, 15, 15, 15, 15, 15, 15,
    15, 12, 15, 4000, 0, 15, 400, 15, 1000, 250,
    15, 50, 0, 0, 0, 0, 400, 15, 15, 15,
    15, 0, 0, 15, 0, 0, 30, 60, 15, 15,
    15, 250, 0, 15, 15, 250, 250, 250, 15,
};

int Dmg_tbl_sml[WEP_NUM] = {
    9999, 9999, 9999, 9999, 9999, 9999, 9999, 9999, 9999, 9999,
    9999, 9999, 9999, 9999, 9999, 9999, 9999, 9999, 9999, 9999,
    9999, 9999, 9999, 9999, 9999, 9999, 9999, 9999, 9999, 9999,
    9999, 9999, 9999, 9999, 9999, 9999, 9999, 9999, 9999, 9999,
    9999, 9999, 9999, 9999, 9999, 9999, 29999, 29999, 9999,
};

int Dmg_tbl_em4e[WEP_NUM] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 1000, 0, 10, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* By how much, with each level of the weapon */
float WeaponLevelTbl[WEP_NUM][7] = {
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 0.9f, 1.1f, 1.3f, 1.5f, 1.7f, 1.9f, 1.9f },
    { 1.0f, 1.2f, 1.4f, 1.6f, 1.8f, 2.0f, 2.0f },
    { 1.6f, 1.8f, 2.1f, 2.5f, 3.0f, 3.7f, 6.5f },
    { 1.6f, 1.8f, 2.0f, 2.3f, 2.7f, 3.2f, 4.5f },
    { 13.0f, 15.0f, 17.0f, 20.0f, 24.0f, 28.0f, 50.0f },
    { 25.0f, 30.0f, 35.0f, 35.0f, 35.0f, 35.0f, 35.0f },
    { 4.0f, 4.5f, 5.0f, 6.0f, 7.0f, 8.0f, 8.0f },
    { 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 12.0f, 12.0f },
    { 4.0f, 5.0f, 6.0f, 8.0f, 10.0f, 12.0f, 30.0f },
    { 7.0f, 8.0f, 9.0f, 11.0f, 13.0f, 15.0f, 15.0f },
    { 0.4f, 0.5f, 0.6f, 0.8f, 1.0f, 1.2f, 1.8f },
    { 10.0f, 10.0f, 10.0f, 10.0f, 10.0f, 10.0f, 10.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 30.0f, 35.0f, 40.0f, 45.0f, 50.0f, 60.0f, 99.9f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 1.5f, 1.7f, 1.9f, 2.1f, 2.3f, 2.5f, 2.5f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 10.0f, 10.0f, 10.0f, 10.0f, 10.0f, 10.0f, 10.0f },
    { 5.0f, 10.0f, 15.0f, 20.0f, 25.0f, 50.0f, 50.0f },
    { 10.0f, 10.0f, 10.0f, 10.0f, 10.0f, 10.0f, 10.0f },
    { 1.0f, 1.2f, 1.4f, 1.6f, 2.0f, 4.0f, 4.0f },
    { 7.0f, 8.0f, 9.0f, 12.0f, 16.0f, 32.0f, 32.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 5.0f, 5.5f, 6.0f, 6.5f, 7.0f, 8.0f, 10.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 4.0f, 5.0f, 6.0f, 8.0f, 10.0f, 12.0f, 18.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 25.0f, 30.0f, 35.0f, 35.0f, 35.0f, 35.0f, 35.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 16.6f, 16.6f, 16.6f, 16.6f, 16.6f, 16.6f, 16.6f },
};

float WeaponLevelTblShotGun[3][7] = {
    { 1.4f, 1.6f, 1.8f, 2.2f, 2.5f, 3.0f, 6.0f },
    { 2.0f, 2.4f, 2.7f, 3.0f, 3.5f, 4.0f, 4.0f },
    { 2.5f, 2.8f, 3.0f, 3.3f, 3.5f, 4.0f, 8.0f },
};

/* How much a weapon takes from an enemy; level: 0 = with the level of the weapon in it */
int GetWepDmVal(cEm* em, u32 kind, u32 level)
{
    int damage;
    if (kind >= WEP_NUM) {
        kind = WEP_RUGER;
    }

    switch (em->id) {
    default:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x10:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x11:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x12:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x13:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x14:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x15:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x16:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x17:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x18:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x19:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x1A:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x1B:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x1C:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x1D:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x1E:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x1F:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x20:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x40:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x41:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x42:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x43:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x44:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x45:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x46:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x47:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x48:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x49:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x4A:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x4B:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x4C:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x4D:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x4E:
        damage = Dmg_tbl_em4e[kind];
        break;
    case 0x4F:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x22:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x25:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x23:
        damage = Dmg_tbl_sml[kind];
        break;
    case 0x24:
        damage = Dmg_tbl_sml[kind];
        break;
    case 0x27:
        damage = Dmg_tbl_sml[kind];
        break;
    case 0x28:
        damage = Dmg_tbl_sml[kind];
        break;
    case 0x29:
        damage = Dmg_tbl_sml[kind];
        break;
    case 0x2A:
        damage = Dmg_tbl_sml[kind];
        break;
    case 0x2B:
        damage = Dmg_tbl_em2b[kind];
        break;
    case 0x2C:
        damage = Dmg_tbl_em2c[kind];
        break;
    case 0x2D:
        damage = Dmg_tbl_em2d[kind];
        break;
    case 0x2E:
        damage = Dmg_tbl_sml[kind];
        break;
    case 0x31:
        damage = Dmg_tbl_em31[kind];
        break;
    case 0x32:
        damage = Dmg_tbl_em35[kind];
        break;
    case 0x35:
        damage = Dmg_tbl_em35[kind];
        break;
    case 0x36:
        damage = Dmg_tbl_em36[kind];
        break;
    case 0x38:
        damage = Dmg_tbl_em35[kind];
        break;
    case 0x39:
        damage = Dmg_tbl_em39[kind];
        break;
    case 0x3C:
        damage = Dmg_tbl_em3c[kind];
        break;
    case 0x3A:
        damage = Dmg_tbl_em10[kind];
        break;
    case 0x3F:
        damage = Dmg_tbl_em3f[kind];
        break;
    }

    u32 lv = pG->power_level;
    if (lv >= 8) {
        lv = 7;
    }
    float rate = WeaponLevelTbl[kind][lv];
    if (level == 0) {
        switch (kind) {
        case WEP_SHOTGUN:
            rate = WeaponLevelTblShotGun[0][lv];
            break;
        case WEP_STRIKER:
            rate = WeaponLevelTblShotGun[1][lv];
            break;
        case WEP_RIOT_GUN:
            rate = WeaponLevelTblShotGun[2][lv];
            break;
        }
    }
    if (pG->pl_type == 4 && kind == WEP_KICK) {
        damage *= 10;
    }
    if (pG->pl_type == 5 && kind == WEP_KICK) {
        damage *= 10;
    }
    if (pG->pl_type == 3 && kind == WEP_KICK) {
        damage *= 5;
    }
    if (pG->pl_type == 2 && kind == WEP_KICK) {
        damage *= 2;
    }
    damage = damage * rate + 0.5f;
    if (kind == WEP_LASER && pPL->laser_full == 1) {
        damage = 29999;
    }
    return damage;
}
