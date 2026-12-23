#include "item.h"
#include "em_dmg.h"
#include "global.h"
#include "libc.h"
#include "main_mem.h"
#include "mercenaries.h"
#include "pl_class.h"
#include "pzl.h"

/* The weapons and what they shoot. */
struct WEAPON_TBL {
    u16 id;             /* 0x00 */
    u8 bullet_type;     /* 0x02 */
    u8 no;              /* 0x03: GLOBAL_WORK::field_0x7ee2 */
    u8 type;            /* 0x04: GLOBAL_WORK::field_0x7ee3 */
    u8 field_0x05;      /* 0x05 */
    u16 bullet_id;      /* 0x06 */
    u16 charge_num[7];  /* 0x08: by level, 0x8000 = without end */
};

/* How far a weapon can be made better: power, speed, reload, charge. */
struct WEAPON_LEVEL_MAX {
    u16 id;             /* 0x00 */
    u8 level[4];        /* 0x02 */
};

/* id0 and id1 make id. */
struct ITEM_COMBINE {
    u16 id0;            /* 0x00 */
    u16 id1;            /* 0x02 */
    u16 id;             /* 0x04 */
};

#define WEAPON_TBL_NUM (sizeof(weaponTbl) / sizeof(weaponTbl[0]))
#define WEAPON_LEVEL_NUM (sizeof(weaponLevelMaxTbl) / sizeof(weaponLevelMaxTbl[0]))
#define ITEM_COMBINE_NUM (sizeof(itemCombineTbl) / sizeof(itemCombineTbl[0]))

static const WEAPON_TBL weaponTbl[] = {
    { 0x23, 0, 2, 0, 1, 0x04, { 10, 13, 16, 19, 22, 25, 0 } },
    { 0x24, 0, 2, 1, 1, 0x04, { 10, 13, 16, 19, 22, 25, 0 } },
    { 0x25, 0, 3, 0, 1, 0x04, { 8, 10, 12, 15, 18, 22, 0 } },
    { 0x26, 0, 3, 2, 1, 0x04, { 8, 10, 12, 15, 18, 22, 0 } },
    { 0x03, 0, 17, 0, 0, 0x04, { 15, 18, 21, 24, 27, 30, 100 } },
    { 0x21, 0, 1, 0, 1, 0x04, { 10, 13, 16, 20, 24, 28, 0 } },
    { 0x40, 0, 1, 0, 1, 0x04, { 10, 13, 16, 20, 24, 28, 0 } },
    { 0x27, 0, 4, 0, 1, 0x04, { 15, 18, 21, 25, 30, 35, 0 } },
    { 0x29, 0, 5, 0, 0, 0x00, { 6, 8, 10, 12, 0, 0, 0 } },
    { 0x2C, 0, 7, 0, 0, 0x18, { 6, 8, 10, 12, 15, 18, 0 } },
    { 0x2D, 0, 8, 0, 0, 0x18, { 12, 14, 16, 20, 24, 28, 100 } },
    { 0x2E, 0, 9, 0, 1, 0x07, { 5, 7, 9, 12, 15, 18, 0 } },
    { 0x6B, 0, 9, 1, 1, 0x07, { 5, 7, 9, 12, 15, 18, 0 } },
    { 0x99, 0, 9, 2, 1, 0x07, { 5, 7, 9, 12, 15, 18, 0 } },
    { 0x2F, 0, 10, 0, 1, 0x07, { 10, 12, 14, 17, 20, 24, 0 } },
    { 0x6C, 0, 10, 1, 1, 0x07, { 10, 12, 14, 17, 20, 24, 0 } },
    { 0x51, 0, 10, 2, 1, 0x07, { 10, 12, 14, 17, 20, 24, 0 } },
    { 0x30, 0, 11, 0, 2, 0x20, { 30, 50, 100, 150, 200, 250, 0 } },
    { 0x32, 0, 11, 2, 2, 0x20, { 30, 50, 100, 150, 200, 250, 0 } },
    { 0x36, 0, 14, 0, 1, 0x46, { 5, 7, 10, 0, 0, 0, 0 } },
    { 0xAB, 0, 14, 1, 1, 0x46, { 5, 7, 10, 0, 0, 0, 0 } },
    { 0x2A, 0, 6, 0, 1, 0x00, { 7, 10, 14, 0, 0, 0, 0 } },
    { 0x34, 0, 12, 0, 0, 0x6A, { 20, 25, 30, 35, 40, 50, 32768 } },
    { 0x35, 0, 13, 0, 0, 0xFF, { 1, 1, 1, 0, 0, 0, 0 } },
    { 0x17, 0, 13, 1, 0, 0xFF, { 1, 1, 1, 0, 0, 0, 0 } },
    { 0x6D, 0, 13, 2, 0, 0xFF, { 1, 1, 1, 0, 0, 0, 0 } },
    { 0x37, 0, 15, 0, 0, 0x1A, { 3, 4, 5, 6, 8, 10, 32768 } },
    { 0x38, 0, 16, 0, 0, 0xFF, { 1, 1, 1, 0, 0, 0, 0 } },
    { 0x01, 0, 19, 0, 0, 0xFF, { 1, 1, 1, 0, 0, 0, 0 } },
    { 0x02, 0, 22, 0, 0, 0xFF, { 1, 1, 1, 0, 0, 0, 0 } },
    { 0x0E, 0, 23, 0, 0, 0xFF, { 1, 1, 1, 0, 0, 0, 0 } },
    { 0x800, 0, 0, 0, 0, 0xFF, { 1, 1, 1, 0, 0, 0, 0 } },
    { 0x08, 0, 25, 0, 0, 0xFF, { 1, 1, 1, 0, 0, 0, 0 } },
    { 0x09, 0, 31, 0, 0, 0xFF, { 1, 1, 1, 0, 0, 0, 0 } },
    { 0x0A, 0, 32, 0, 0, 0xFF, { 1, 1, 1, 0, 0, 0, 0 } },
    { 0x94, 0, 33, 0, 0, 0x18, { 7, 9, 11, 13, 15, 17, 0 } },
    { 0x52, 0, 28, 0, 0, 0x72, { 0, 0, 0, 0, 0, 0, 0 } },
    { 0x3E, 0, 11, 0, 0, 0x20, { 30, 50, 100, 150, 200, 250, 0 } },
    { 0x41, 0, 46, 0, 1, 0x46, { 32768, 32768, 0, 0, 0, 0, 0 } },
    { 0x28, 0, 46, 1, 1, 0x46, { 32768, 32768, 0, 0, 0, 0, 0 } },
    { 0x10, 0, 48, 0, 0, 0x11, { 1, 1, 1, 0, 0, 0, 0 } },
    { 0x47, 0, 7, 0, 0, 0x18, { 12, 12, 12, 12, 12, 12, 0 } },
    { 0x53, 0, 12, 0, 0, 0x6A, { 20, 25, 30, 35, 40, 50, 32768 } },
};

static const WEAPON_LEVEL_MAX weaponLevelMaxTbl[] = {
    { 0x23, { 6, 3, 3, 6 } }, { 0x24, { 6, 3, 3, 6 } }, { 0x25, { 6, 3, 3, 6 } }, { 0x26, { 6, 3, 3, 6 } },
    { 0x03, { 6, 1, 3, 6 } }, { 0x21, { 6, 3, 3, 6 } }, { 0x40, { 6, 3, 3, 6 } }, { 0x27, { 6, 3, 3, 6 } },
    { 0x29, { 6, 1, 3, 4 } }, { 0x2C, { 6, 1, 3, 6 } }, { 0x2D, { 6, 1, 3, 6 } }, { 0x94, { 6, 1, 3, 6 } },
    { 0x2E, { 6, 1, 3, 6 } }, { 0x6B, { 6, 1, 3, 6 } }, { 0x99, { 6, 1, 3, 6 } }, { 0x2F, { 6, 1, 3, 6 } },
    { 0x6C, { 6, 1, 3, 6 } }, { 0x51, { 6, 1, 3, 6 } }, { 0x30, { 6, 1, 3, 6 } }, { 0x32, { 6, 1, 3, 6 } },
    { 0x3E, { 6, 1, 3, 6 } }, { 0x36, { 3, 1, 2, 3 } }, { 0xAB, { 3, 1, 2, 3 } }, { 0x34, { 6, 1, 1, 6 } },
    { 0x2A, { 3, 1, 3, 3 } }, { 0x37, { 6, 1, 3, 6 } }, { 0x47, { 6, 1, 1, 6 } }, { 0x53, { 6, 1, 1, 6 } },
    { 0x41, { 1, 1, 1, 1 } }, { 0x28, { 1, 1, 1, 1 } },
};

static const ITEM_COMBINE itemCombineTbl[] = {
    { 0x23, 0x3F, 0x24 }, { 0x25, 0x42, 0x26 }, { 0x30, 0x43, 0x32 }, { 0x2E, 0x44, 0x6B },
    { 0x99, 0x44, 0x6B }, { 0x2E, 0xC5, 0x99 }, { 0x6B, 0xC5, 0x99 }, { 0x2F, 0x45, 0x6C },
    { 0x51, 0x45, 0x6C }, { 0x2F, 0xC5, 0x51 }, { 0x6C, 0xC5, 0x51 }, { 0x36, 0xAA, 0xAB },
    { 0x41, 0x22, 0x28 }, { 0x06, 0x06, 0x12 }, { 0x12, 0x06, 0x13 }, { 0x06, 0x19, 0x14 },
    { 0x06, 0x1C, 0x16 }, { 0x19, 0x1C, 0xA8 }, { 0x14, 0x1C, 0x15 }, { 0x16, 0x19, 0x15 },
    { 0xA8, 0x06, 0x15 }, { 0x5E, 0x5F, 0x62 }, { 0x5E, 0x60, 0x63 }, { 0x5E, 0x61, 0x64 },
    { 0x63, 0x5F, 0x65 }, { 0x64, 0x5F, 0x66 }, { 0x62, 0x60, 0x65 }, { 0x64, 0x60, 0x67 },
    { 0x62, 0x61, 0x66 }, { 0x63, 0x61, 0x67 }, { 0x67, 0x5F, 0x68 }, { 0x66, 0x60, 0x68 },
    { 0x65, 0x61, 0x68 }, { 0x9A, 0x9B, 0x9D }, { 0x9A, 0x9C, 0x9E }, { 0x9D, 0x9C, 0x9F },
    { 0x9E, 0x9B, 0x9F }, { 0xB8, 0xB9, 0xBC }, { 0xB8, 0xBA, 0xBD }, { 0xB8, 0xBB, 0xBE },
    { 0xBD, 0xB9, 0xBF }, { 0xBE, 0xB9, 0xC0 }, { 0xBC, 0xBA, 0xBF }, { 0xBE, 0xBA, 0xC1 },
    { 0xBC, 0xBB, 0xC0 }, { 0xBD, 0xBB, 0xC1 }, { 0xC1, 0xB9, 0xC2 }, { 0xC0, 0xBA, 0xC2 },
    { 0xBF, 0xBB, 0xC2 }, { 0xC6, 0xC7, 0xCA }, { 0xC6, 0xC8, 0xCB }, { 0xC6, 0xC9, 0xCC },
    { 0xCB, 0xC7, 0xCD }, { 0xCC, 0xC7, 0xCE }, { 0xCA, 0xC8, 0xCD }, { 0xCC, 0xC8, 0xCF },
    { 0xCA, 0xC9, 0xCE }, { 0xCB, 0xC9, 0xCF }, { 0xCF, 0xC7, 0xD0 }, { 0xCE, 0xC8, 0xD0 },
    { 0xCD, 0xC9, 0xD0 }, { 0xD1, 0xD2, 0xD5 }, { 0xD1, 0xD3, 0xD6 }, { 0xD1, 0xD4, 0xD7 },
    { 0xD6, 0xD2, 0xD8 }, { 0xD7, 0xD2, 0xD9 }, { 0xD5, 0xD3, 0xD8 }, { 0xD7, 0xD3, 0xDA },
    { 0xD5, 0xD4, 0xD9 }, { 0xD6, 0xD4, 0xDA }, { 0xDA, 0xD2, 0xDB }, { 0xD9, 0xD3, 0xDB },
    { 0xD8, 0xD4, 0xDB }, { 0xA4, 0xA5, 0xA6 }, { 0x3A, 0x69, 0x7A },
};

/* The order in which the lists show the items. */
u16 g_item_order[] = {
    0x7F, 0x7E, 0x7D, 0xFE, 0xA9, 0x04, 0x18, 0x00, 0x07, 0x20, 0x46, 0x0E,
    0x02, 0x01, 0x38, 0x23, 0x25, 0x21, 0x27, 0x03, 0x29, 0x2A, 0x37, 0x2C,
    0x94, 0x2D, 0x2E, 0x2F, 0x30, 0x34, 0x36, 0x35, 0x3F, 0x42, 0x43, 0x44,
    0x45, 0xAA, 0x08, 0x09, 0x0A, 0x95, 0x97, 0x06, 0x19, 0x1C, 0x12, 0x13,
    0x14, 0x16, 0xA8, 0x15, 0x05, 0xA2, 0x57, 0x56, 0xA1, 0x77, 0x58, 0x89,
    0x59, 0x8A, 0x5A, 0x5B, 0x5C, 0x5D, 0x5F, 0x60, 0x61, 0x5E, 0x62, 0x63,
    0x64, 0x65, 0x66, 0x67, 0x68, 0xB9, 0xBA, 0xBB, 0xB8, 0xBC, 0xBD, 0xBE,
    0xBF, 0xC0, 0xC1, 0xC2, 0xC7, 0xC8, 0xC9, 0xC6, 0xCA, 0xCB, 0xCC, 0xCD,
    0xCE, 0xCF, 0xD0, 0x8F, 0x98, 0x70, 0x93, 0x90, 0x91, 0x96, 0x9B, 0x9C,
    0x9A, 0x9D, 0x9E, 0x9F, 0xD2, 0xD3, 0xD4, 0xD1, 0xD5, 0xD6, 0xD7, 0xD8,
    0xD9, 0xDA, 0xDB,
};
int g_item_order_num = sizeof(g_item_order) / sizeof(g_item_order[0]);

/* The first levels of a weapon in Ada's hand. */
WEAPON_LEVEL ada_weapon_level[7] = {
    { 0x00, 1, 1, 1, 1 },
    { 0x30, 6, 1, 2, 3 },
    { 0x2F, 6, 1, 2, 2 },
    { 0x47, 3, 1, 1, 4 },
    { 0x10, 1, 1, 1, 1 },
    { 0x53, 7, 1, 1, 7 },
    { 0x27, 3, 3, 2, 3 },
};

cItemMgr ItemMgr;

static bool itemCombine(u16 id0, u16 id1, u16* id);
static u16 noWeaponId();
static int bulletCharge(cItem* weapon, cItem* bullet, int num_max);

static inline u8 itemNum(u16 id)
{
    ITEM_INFO info;

    itemInfo(id, &info);
    return info.num;
}

static inline u16 itemNumMax(u16 id)
{
    ITEM_INFO info;

    itemInfo(id, &info);
    return info.num_max;
}

/* What a stage, a mode or a test begins with. */
struct ITEM_LIST {
    u16 id;             /* 0x00 */
    u16 num;            /* 0x02 */
};

/* Takes the case away and gives another one, 0 = the small one to 3 = the largest. */
static inline int changeCase(cItemMgr* mgr, int type)
{
    mgr->dump(0x7C);
    mgr->dump(0x7D);
    mgr->dump(0x7E);
    mgr->dump(0x7F);
    switch (type) {
    case 0:
        mgr->get(0x7C, 0);
        break;
    case 1:
        mgr->get(0x7D, 0);
        break;
    case 2:
        mgr->get(0x7E, 0);
        break;
    case 3:
        mgr->get(0x7F, 0);
        break;
    }
    return type;
}

/* Heals the player or the partner; false when there is nothing to heal. */
static bool lifeUp(s16 num)
{
    if (ItemMgr.target == 0) {
        if (pG->pl_life < pG->pl_life_max) {
            pG->pl_life += num;
            if (pG->pl_life > pG->pl_life_max) {
                pG->pl_life = pG->pl_life_max;
            }
            return true;
        }
    } else if (ItemMgr.target == 1) {
        if (pG->sub_life < pG->sub_life_max) {
            pG->sub_life += num;
            if (pG->sub_life > pG->sub_life_max) {
                pG->sub_life = pG->sub_life_max;
            }
            return true;
        }
    }
    return false;
}

/* How many of the steps from base to twice base are done, rounded. */
int lifeLevel(int step, int life_max, int base)
{
    return (int)((float)(step * (life_max - base)) / (float)base + 0.5f);
}

float getPowerRatio(u16 id, int level)
{
    if (itemType(id) != ITEM_TYPE_WEAPON) {
        return 0.0f;
    }
    if (id == 0x36 || id == 0xAB) {
        float ratio;

        switch (level) {
        case 1:
            ratio = 2.0f;
            break;
        case 2:
            ratio = 4.0f;
            break;
        case 3:
        case 4:
            ratio = 6.0f;
            break;
        default:
            ratio = 0.0f;
            break;
        }
        return ratio;
    }
    return WeaponLevelTbl[WeaponId2WeaponNo(id)][level - 1] / WeaponLevelTbl[2][0];
}

/* In seconds. */
float getSpeedRatio(u16 id, int level)
{
    if (itemType(id) != ITEM_TYPE_WEAPON) {
        return 0.0f;
    }
    return PlShotFrameTbl[WeaponId2WeaponNo(id)][level - 1] / 30.0f;
}

/* In seconds. */
float getReloadRatio(u16 id, int level)
{
    if (itemType(id) != ITEM_TYPE_WEAPON) {
        return 0.0f;
    }
    return PlReloadSpeedTbl[WeaponId2WeaponNo(id)][level - 1] / 30.0f;
}

float getBulletRatio(u16 id, int level)
{
    if (itemType(id) != ITEM_TYPE_WEAPON) {
        return 0.0f;
    }
    return WeaponId2ChargeNum(id, level);
}

void cItemMgr::clear()
{
    cItem* p = item;

    for (int i = 0; i < item_num; i++, p++) {
        p->flag = 0;
    }
    flagclear();
    use_id = 0xFFFF;
}

int cItemMgr::set_game(int no)
{
    dump(0x7C);
    dump(0x7D);
    dump(0x7E);
    dump(0x7F);
    get(0x7C, 0);
    get(0x23, 1);
    cItem* p = get_item;
    p->x = 2;
    p->y = 1;
    p->rot = 0;
    p->board = 1;
    arm(p);
    if (pG->field_0x7ec5 < 4) {
        PutInCase(0x2C, 1, 0);
        PutInCase(0x05, 1, 0);
        PutInCase(0x04, 20, 0);
        PutInCase(0x18, 15, 0);
    } else {
        get(0x04, 20);
        p = get_item;
        p->x = 7;
        p->y = 0;
        p->rot = 0;
        p->board = 1;
        get(0x05, 1);
        p = get_item;
        p->x = 6;
        p->y = 3;
        p->rot = 0;
        p->board = 1;
    }
    if (no) {
        ITEM_LIST list[] = {
            { 0x30, 1 }, { 0x20, 100 }, { 0x20, 100 }, { 0x20, 100 }, { 0x20, 100 }, { 0x20, 100 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, 0);
        }
    }
    return 0;
}

int cItemMgr::set_ada(int, int no)
{
    int type = 0;
    cItem* p;

    switch (no) {
    case 0: {
        type = changeCase(this, 0);
        ITEM_LIST list[] = {
            { 0x21, 1 }, { 0x30, 1 }, { 0x2F, 1 }, { 0x45, 1 }, { 0x04, 30 }, { 0x20, 50 },
            { 0x07, 5 }, { 0x01, 1 }, { 0x05, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(0x21);
        p->setPowerLevel(6);
        p->setSpeedLevel(3);
        p->setReloadLevel(2);
        p->setChargeLevel(4);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        p = search(0x30);
        p->setPowerLevel(6);
        p->setSpeedLevel(1);
        p->setReloadLevel(2);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        p = search(0x2F);
        p->setPowerLevel(6);
        p->setSpeedLevel(1);
        p->setReloadLevel(2);
        p->setChargeLevel(2);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        search(0x45)->weapon_no = searchAt(p);
        search(0x45)->attached = 1;
        arm(search(0x21));
        break;
    }
    case 1: {
        type = changeCase(this, 0);
        ITEM_LIST list[] = {
            { 0x27, 1 }, { 0x47, 1 }, { 0x04, 30 }, { 0x18, 15 }, { 0x05, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(0x27);
        p->setPowerLevel(3);
        p->setSpeedLevel(3);
        p->setReloadLevel(2);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        p = search(0x47);
        p->setPowerLevel(3);
        p->setSpeedLevel(1);
        p->setReloadLevel(1);
        p->setChargeLevel(4);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        arm(search(0x27));
        break;
    }
    }
    return type;
}

int cItemMgr::set_char(int no)
{
    int type = 0;
    cItem* p;

    switch (no) {
    case 0: {
        type = changeCase(this, 0);
        ITEM_LIST list[] = {
            { 0x27, 1 }, { 0x94, 1 }, { 0x04, 30 }, { 0x18, 10 }, { 0x05, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(0x27);
        p->setPowerLevel(5);
        p->setSpeedLevel(2);
        p->setReloadLevel(2);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        p = search(0x94);
        p->setPowerLevel(5);
        p->setSpeedLevel(1);
        p->setReloadLevel(3);
        p->setChargeLevel(4);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        arm(search(0x27));
        break;
    }
    case 2: {
        type = changeCase(this, 0);
        ITEM_LIST list[] = {
            { 0x21, 1 }, { 0x30, 1 }, { 0x2F, 1 }, { 0x45, 1 }, { 0x04, 30 }, { 0x20, 100 },
            { 0x07, 5 }, { 0x02, 1 }, { 0x02, 1 }, { 0x02, 1 }, { 0x05, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(0x21);
        p->setPowerLevel(7);
        p->setSpeedLevel(3);
        p->setReloadLevel(2);
        p->setChargeLevel(4);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        p = search(0x30);
        p->setPowerLevel(5);
        p->setSpeedLevel(1);
        p->setReloadLevel(2);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        p = search(0x2F);
        p->setPowerLevel(6);
        p->setSpeedLevel(2);
        p->setReloadLevel(2);
        p->setChargeLevel(2);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        search(0x45)->weapon_no = searchAt(p);
        search(0x45)->attached = 1;
        arm(search(0x21));
        break;
    }
    case 3: {
        type = changeCase(this, 0);
        ITEM_LIST list[] = {
            { 0x3E, 1 }, { 0x20, 50 }, { 0x01, 1 }, { 0x01, 1 }, { 0x01, 1 }, { 0x05, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(0x3E);
        p->setPowerLevel(5);
        p->setSpeedLevel(1);
        p->setReloadLevel(3);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        arm(search(0x3E));
        break;
    }
    case 4: {
        type = changeCase(this, 0);
        ITEM_LIST list[] = {
            { 0x52, 1 }, { 0x72, 20 }, { 0x72, 10 }, { 0x0E, 1 }, { 0x0E, 1 }, { 0x0E, 1 },
            { 0x05, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        arm(search(0x52));
        break;
    }
    case 5: {
        type = changeCase(this, 0);
        ITEM_LIST list[] = {
            { 0x23, 1 }, { 0x2A, 1 }, { 0x2F, 1 }, { 0x3F, 1 }, { 0x01, 1 }, { 0x01, 1 },
            { 0x01, 1 }, { 0x01, 1 }, { 0x0E, 1 }, { 0x0E, 1 }, { 0x0E, 1 }, { 0x02, 1 },
            { 0x05, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(0x23);
        p->setPowerLevel(7);
        p->setSpeedLevel(3);
        p->setReloadLevel(3);
        p->setChargeLevel(6);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        search(0x3F)->weapon_no = searchAt(p);
        search(0x3F)->attached = 1;
        p = search(0x2A);
        p->setPowerLevel(2);
        p->setSpeedLevel(1);
        p->setReloadLevel(2);
        p->setChargeLevel(2);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        p = search(0x2F);
        p->setPowerLevel(6);
        p->setSpeedLevel(2);
        p->setReloadLevel(2);
        p->setChargeLevel(6);
        p->bullet_num = WeaponId2ChargeNum(0x2F, p->chargeLevel());
        arm(search(0x23));
        break;
    }
    }
    return type;
}

int cItemMgr::set_stage1(int no)
{
    int type = 0;
    cItem* p;

    switch (no) {
    case 0: {
        type = changeCase(this, 1);
        ITEM_LIST list[] = {
            { 0x23, 1 }, { 0x2C, 1 }, { 0x2E, 1 }, { 0x30, 1 }, { 0x04, 50 }, { 0x18, 10 },
            { 0x07, 10 }, { 0x20, 100 }, { 0x01, 1 }, { 0x01, 1 }, { 0x01, 1 }, { 0x02, 1 },
            { 0x02, 1 }, { 0x02, 1 }, { 0x0E, 1 }, { 0x0E, 1 }, { 0x0E, 1 }, { 0x15, 1 },
            { 0x05, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        arm(ItemMgr.search(0x23));
        pG->money = 0;
        break;
    }
    case 1: {
        type = changeCase(this, 1);
        ITEM_LIST list[] = {
            { 0x25, 1 }, { 0x2C, 1 }, { 0x2E, 1 }, { 0x30, 1 }, { 0x44, 1 }, { 0x04, 50 },
            { 0x18, 10 }, { 0x07, 10 }, { 0x20, 100 }, { 0x01, 1 }, { 0x01, 1 }, { 0x01, 1 },
            { 0x02, 1 }, { 0x02, 1 }, { 0x02, 1 }, { 0x0E, 1 }, { 0x0E, 1 }, { 0x0E, 1 },
            { 0x15, 1 }, { 0x15, 1 }, { 0x05, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(0x2C);
        p->setPowerLevel(3);
        p->setChargeLevel(2);
        p->bullet_num = WeaponId2ChargeNum(0x2C, 2);
        p = search(0x2E);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(0x2E, 3);
        search(0x44)->weapon_no = searchAt(p);
        search(0x44)->attached = 1;
        search(0x30);
        search(0x25);
        arm(ItemMgr.search(0x25));
        pG->money = 10000;
        break;
    }
    case 2: {
        type = changeCase(this, 1);
        ITEM_LIST list[] = {
            { 0x25, 1 }, { 0x2C, 1 }, { 0x2E, 1 }, { 0x44, 1 }, { 0x04, 50 }, { 0x18, 10 },
            { 0x07, 10 }, { 0x20, 100 }, { 0x01, 1 }, { 0x01, 1 }, { 0x01, 1 }, { 0x02, 1 },
            { 0x02, 1 }, { 0x02, 1 }, { 0x15, 1 }, { 0x15, 1 }, { 0x15, 1 }, { 0x15, 1 },
            { 0x15, 1 }, { 0x15, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(0x2C);
        p->setPowerLevel(3);
        p->setChargeLevel(2);
        p->bullet_num = WeaponId2ChargeNum(0x2C, 2);
        p = search(0x2E);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(0x2E, 3);
        search(0x44)->weapon_no = searchAt(p);
        search(0x44)->attached = 1;
        search(0x30);
        p = search(0x25);
        p->setPowerLevel(3);
        p->setSpeedLevel(2);
        p->setReloadLevel(2);
        p->setChargeLevel(4);
        p->bullet_num = WeaponId2ChargeNum(0x25, 4);
        arm(ItemMgr.search(0x25));
        pG->money = 10000;
        break;
    }
    }
    return type;
}

int cItemMgr::set_stage2(int no)
{
    int type = 0;
    cItem* p;

    switch (no) {
    case 0: {
        type = changeCase(this, 1);
        ITEM_LIST list[] = {
            { 0x25, 1 }, { 0x30, 1 }, { 0x2C, 1 }, { 0x2E, 1 }, { 0x04, 50 }, { 0x20, 100 },
            { 0x18, 10 }, { 0x07, 10 }, { 0x01, 1 }, { 0x02, 1 }, { 0x0E, 1 }, { 0x06, 1 },
            { 0x14, 1 }, { 0x43, 1 }, { 0x44, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(0x25);
        p->setPowerLevel(2);
        p->setSpeedLevel(2);
        p->setReloadLevel(2);
        p->setChargeLevel(2);
        p->bullet_num = WeaponId2ChargeNum(0x25, 2);
        p = search(0x30);
        p->setPowerLevel(3);
        p->setSpeedLevel(1);
        p->setReloadLevel(3);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(0x30, 3);
        search(0x43)->weapon_no = searchAt(p);
        search(0x43)->attached = 1;
        p = search(0x2C);
        p->setPowerLevel(3);
        p->setSpeedLevel(1);
        p->setReloadLevel(2);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(0x2C, 3);
        p = search(0x2E);
        p->setPowerLevel(3);
        p->setSpeedLevel(1);
        p->setReloadLevel(2);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(0x2E, 3);
        search(0x44)->weapon_no = searchAt(p);
        search(0x44)->attached = 1;
        arm(ItemMgr.search(0x25));
        pG->money = 40000;
        break;
    }
    case 1: {
        type = changeCase(this, 2);
        ITEM_LIST list[] = {
            { 0x27, 1 }, { 0x94, 1 }, { 0x2F, 1 }, { 0x30, 1 }, { 0x29, 1 }, { 0x45, 1 },
            { 0x04, 50 }, { 0x18, 10 }, { 0x07, 10 }, { 0x20, 100 }, { 0x00, 10 }, { 0x01, 1 },
            { 0x01, 1 }, { 0x02, 1 }, { 0x02, 1 }, { 0x0E, 1 }, { 0x0E, 1 }, { 0x05, 1 },
            { 0x06, 1 }, { 0x06, 1 }, { 0x15, 1 }, { 0x15, 1 }, { 0x15, 1 }, { 0x15, 1 },
            { 0x15, 1 }, { 0x15, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(0x30);
        p->setPowerLevel(5);
        p->setSpeedLevel(1);
        p->setReloadLevel(3);
        p->setChargeLevel(4);
        p->bullet_num = WeaponId2ChargeNum(0x30, 4);
        p = search(0x27);
        p->setPowerLevel(4);
        p->setSpeedLevel(2);
        p->setReloadLevel(2);
        p->setChargeLevel(4);
        p = search(0x2F);
        p->setPowerLevel(4);
        p->setSpeedLevel(1);
        p->setReloadLevel(2);
        p->setChargeLevel(4);
        p = search(0x94);
        p->setPowerLevel(4);
        p->setSpeedLevel(1);
        p->setReloadLevel(2);
        p->setChargeLevel(4);
        p->bullet_num = WeaponId2ChargeNum(0x94, 4);
        p = search(0x29);
        p->setPowerLevel(3);
        p->setSpeedLevel(1);
        p->setReloadLevel(2);
        p->setChargeLevel(3);
        arm(ItemMgr.search(0x27));
        pG->money = 20000;
        break;
    }
    case 2: {
        type = changeCase(this, 1);
        ITEM_LIST list[] = {
            { 0x2C, 1 }, { 0x30, 1 }, { 0x01, 1 }, { 0x20, 100 }, { 0x18, 10 }, { 0x18, 10 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(0x30);
        p->setChargeLevel(2);
        p = search(0x2C);
        p->setPowerLevel(1);
        p->setSpeedLevel(1);
        p->setReloadLevel(1);
        p->setChargeLevel(5);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        arm(ItemMgr.search(0x2C));
        break;
    }
    case 3: {
        type = changeCase(this, 1);
        ITEM_LIST list[] = {
            { 0x23, 1 }, { 0x2E, 1 }, { 0x01, 1 }, { 0x04, 50 }, { 0x07, 10 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(0x2E);
        p->setPowerLevel(1);
        p->setSpeedLevel(1);
        p->setReloadLevel(1);
        p->setChargeLevel(5);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        arm(ItemMgr.search(0x23));
        break;
    }
    }
    return type;
}

int cItemMgr::set_stage3(int no)
{
    int type = 0;
    cItem* p;

    switch (no) {
    case 0: {
        type = changeCase(this, 2);
        ITEM_LIST list[] = {
            { 0x27, 1 }, { 0x30, 1 }, { 0x2D, 1 }, { 0x29, 1 }, { 0x2F, 1 }, { 0x04, 50 },
            { 0x20, 100 }, { 0x18, 10 }, { 0x00, 10 }, { 0x07, 10 }, { 0x01, 1 }, { 0x43, 1 },
            { 0x45, 1 }, { 0x05, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(0x27);
        p->setPowerLevel(4);
        p->setSpeedLevel(2);
        p->setReloadLevel(3);
        p->setChargeLevel(4);
        p->bullet_num = WeaponId2ChargeNum(0x27, p->chargeLevel());
        p = search(0x30);
        p->setPowerLevel(6);
        p->setSpeedLevel(3);
        p->setReloadLevel(3);
        p->setChargeLevel(6);
        p->bullet_num = WeaponId2ChargeNum(0x30, p->chargeLevel());
        search(0x43)->weapon_no = searchAt(p);
        search(0x43)->attached = 1;
        p = search(0x2D);
        p->setPowerLevel(3);
        p->setSpeedLevel(1);
        p->setReloadLevel(2);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(0x2D, p->chargeLevel());
        p = search(0x29);
        p->setPowerLevel(5);
        p->setSpeedLevel(1);
        p->setReloadLevel(3);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(0x29, p->chargeLevel());
        p = search(0x2F);
        p->setPowerLevel(5);
        p->setSpeedLevel(1);
        p->setReloadLevel(3);
        p->setChargeLevel(5);
        p->bullet_num = WeaponId2ChargeNum(0x2F, p->chargeLevel());
        search(0x45)->weapon_no = searchAt(p);
        search(0x45)->attached = 1;
        arm(ItemMgr.search(0x27));
        pG->money = 40000;
        break;
    }
    case 1: {
        type = changeCase(this, 2);
        ITEM_LIST list[] = {
            { 0x27, 1 }, { 0x30, 1 }, { 0x2D, 1 }, { 0x29, 1 }, { 0x2F, 1 }, { 0x04, 50 },
            { 0x20, 100 }, { 0x18, 10 }, { 0x00, 10 }, { 0x07, 10 }, { 0x01, 1 }, { 0x43, 1 },
            { 0x45, 1 }, { 0xC5, 1 }, { 0x05, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(0x27);
        p->setPowerLevel(4);
        p->setSpeedLevel(2);
        p->setReloadLevel(3);
        p->setChargeLevel(4);
        p->bullet_num = WeaponId2ChargeNum(0x27, p->chargeLevel());
        p = search(0x30);
        p->setPowerLevel(6);
        p->setSpeedLevel(3);
        p->setReloadLevel(3);
        p->setChargeLevel(6);
        p->bullet_num = WeaponId2ChargeNum(0x30, p->chargeLevel());
        search(0x43)->weapon_no = searchAt(p);
        search(0x43)->attached = 1;
        p = search(0x2D);
        p->setPowerLevel(3);
        p->setSpeedLevel(1);
        p->setReloadLevel(2);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(0x2D, p->chargeLevel());
        p = search(0x29);
        p->setPowerLevel(5);
        p->setSpeedLevel(1);
        p->setReloadLevel(3);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(0x29, p->chargeLevel());
        p = search(0x2F);
        p->setPowerLevel(5);
        p->setSpeedLevel(1);
        p->setReloadLevel(3);
        p->setChargeLevel(5);
        p->bullet_num = WeaponId2ChargeNum(0x2F, p->chargeLevel());
        search(0xC5)->weapon_no = searchAt(p);
        search(0xC5)->attached = 1;
        arm(ItemMgr.search(0x27));
        pG->money = 40000;
        break;
    }
    }
    return type;
}

int cItemMgr::set_range(int no)
{
    int type = 0;
    cItem* p;

    switch (no) {
    case 0: {
        type = changeCase(this, 1);
        ITEM_LIST list[] = {
            { 0x2C, 1 }, { 0x30, 1 }, { 0x01, 1 }, { 0x20, 100 }, { 0x18, 10 }, { 0x18, 10 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(0x2C);
        p->setReloadLevel(2);
        p->setChargeLevel(4);
        p->bullet_num = WeaponId2ChargeNum(0x2C, p->chargeLevel());
        p = search(0x30);
        p->setChargeLevel(2);
        p->bullet_num = WeaponId2ChargeNum(0x30, p->chargeLevel());
        arm(ItemMgr.search(0x2C));
        break;
    }
    case 1: {
        type = changeCase(this, 1);
        ITEM_LIST list[] = {
            { 0x23, 1 }, { 0x2E, 1 }, { 0x01, 1 }, { 0x04, 50 }, { 0x07, 10 }, { 0x07, 10 },
            { 0x07, 10 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(0x23);
        p->setSpeedLevel(3);
        p->setReloadLevel(2);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(0x23, p->chargeLevel());
        p = search(0x2E);
        p->setReloadLevel(2);
        p->setChargeLevel(6);
        p->bullet_num = WeaponId2ChargeNum(0x2E, p->chargeLevel());
        arm(ItemMgr.search(0x23));
        break;
    }
    }
    return type;
}

int cItemMgr::set_debug(int no)
{
    int type = 0;
    cItem* p;

    switch (no) {
    case 0: {
        set_game(0);
        type = changeCase(this, 2);
        ITEM_LIST list[] = {
            { 0x18, 15 }, { 0x00, 10 }, { 0x07, 10 }, { 0x20, 100 }, { 0x46, 5 }, { 0x1A, 10 },
            { 0x0E, 1 }, { 0x02, 1 }, { 0x01, 1 }, { 0x17, 1 }, { 0xC5, 1 }, { 0x08, 1 },
            { 0x09, 1 }, { 0x0A, 1 }, { 0x95, 1 }, { 0x97, 1 }, { 0x06, 1 }, { 0x19, 1 },
            { 0x1C, 1 }, { 0x14, 1 }, { 0x16, 1 }, { 0xA8, 1 }, { 0x15, 1 }, { 0x12, 1 },
            { 0x13, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        arm(ItemMgr.search(0x23));
        break;
    }
    case 1: {
        type = changeCase(this, 3);
        ITEM_LIST list[] = {
            { 0x25, 1 }, { 0x30, 1 }, { 0x2E, 1 }, { 0x2C, 1 }, { 0x36, 1 }, { 0x35, 1 },
            { 0x44, 1 }, { 0xAA, 1 }, { 0x42, 1 }, { 0x43, 1 }, { 0x04, 50 }, { 0x46, 5 },
            { 0x05, 1 }, { 0x01, 1 }, { 0x01, 1 }, { 0x01, 1 }, { 0x01, 1 }, { 0x01, 1 },
            { 0x02, 1 }, { 0x02, 1 }, { 0x02, 1 }, { 0x02, 1 }, { 0x02, 1 }, { 0x0E, 1 },
            { 0x0E, 1 }, { 0x0E, 1 }, { 0x0E, 1 }, { 0x0E, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        arm(ItemMgr.search(0x25));
        break;
    }
    case 2: {
        type = changeCase(this, 2);
        ITEM_LIST list[] = {
            { 0x2D, 1 }, { 0x2F, 1 }, { 0x30, 1 }, { 0x27, 1 }, { 0x29, 1 }, { 0x23, 1 },
            { 0x05, 1 }, { 0x05, 1 }, { 0x18, 10 }, { 0x07, 10 }, { 0x20, 100 }, { 0x04, 50 },
            { 0x00, 10 }, { 0x01, 1 }, { 0x01, 1 }, { 0x01, 1 }, { 0x01, 1 }, { 0x01, 1 },
            { 0x02, 1 }, { 0x02, 1 }, { 0x02, 1 }, { 0x02, 1 }, { 0x02, 1 }, { 0x0E, 1 },
            { 0x0E, 1 }, { 0x0E, 1 }, { 0x0E, 1 }, { 0x0E, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        arm(ItemMgr.search(0x23));
        break;
    }
    case 3: {
        type = changeCase(this, 1);
        ITEM_LIST list[] = {
            { 0x23, 1 }, { 0x03, 1 }, { 0x05, 1 }, { 0x2A, 1 }, { 0x21, 1 }, { 0x25, 1 },
            { 0x27, 1 }, { 0x29, 1 }, { 0x37, 1 }, { 0x04, 50 }, { 0x00, 10 }, { 0x1A, 10 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        arm(ItemMgr.search(0x23));
        break;
    }
    case 4: {
        type = changeCase(this, 3);
        ITEM_LIST list[] = {
            { 0x30, 1 }, { 0x34, 1 }, { 0x2C, 1 }, { 0x2D, 1 }, { 0x94, 1 }, { 0x2E, 1 },
            { 0x2F, 1 }, { 0x20, 100 }, { 0x18, 10 }, { 0x07, 10 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        arm(ItemMgr.search(0x30));
        break;
    }
    case 5: {
        type = changeCase(this, 3);
        ITEM_LIST list[] = {
            { 0x36, 1 }, { 0x17, 1 }, { 0x35, 1 }, { 0x6D, 1 }, { 0x41, 1 }, { 0xAA, 1 },
            { 0x46, 5 }, { 0x46, 5 }, { 0x46, 5 }, { 0x46, 5 }, { 0x46, 5 }, { 0x46, 5 },
            { 0x01, 1 }, { 0x01, 1 }, { 0x01, 1 }, { 0x02, 1 }, { 0x02, 1 }, { 0x02, 1 },
            { 0x0E, 1 }, { 0x0E, 1 }, { 0x0E, 1 }, { 0x08, 1 }, { 0x08, 1 }, { 0x08, 1 },
            { 0x09, 1 }, { 0x09, 1 }, { 0x09, 1 }, { 0x0A, 1 }, { 0x0A, 1 }, { 0x0A, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(0x36);
        p->setPowerLevel(3);
        p->setSpeedLevel(1);
        p->setReloadLevel(2);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(0x36, p->chargeLevel());
        search(0xAA)->weapon_no = searchAt(p);
        search(0xAA)->attached = 1;
        arm(ItemMgr.search(0x36));
        break;
    }
    case 6: {
        type = changeCase(this, 0);
        ITEM_LIST list[] = {
            { 0x04, 50 }, { 0x18, 15 }, { 0x20, 100 }, { 0x07, 10 }, { 0x00, 10 }, { 0x04, 50 },
            { 0x18, 15 }, { 0x20, 100 }, { 0x07, 10 }, { 0x00, 10 }, { 0x04, 50 }, { 0x18, 15 },
            { 0x20, 100 }, { 0x07, 10 }, { 0x00, 10 }, { 0x04, 50 }, { 0x18, 15 }, { 0x20, 100 },
            { 0x07, 10 }, { 0x00, 10 }, { 0x04, 50 }, { 0x18, 15 }, { 0x20, 100 }, { 0x07, 10 },
            { 0x00, 10 }, { 0x04, 50 }, { 0x18, 15 }, { 0x20, 100 }, { 0x07, 10 }, { 0x00, 10 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        arm(NULL);
        break;
    }
    case 7: {
        type = changeCase(this, 0);
        ITEM_LIST list[] = {
            { 0x05, 1 }, { 0x15, 1 }, { 0xA8, 1 }, { 0x16, 1 }, { 0x14, 1 }, { 0x13, 1 },
            { 0x12, 1 }, { 0x1C, 1 }, { 0x19, 1 }, { 0x06, 1 }, { 0x05, 1 }, { 0x15, 1 },
            { 0xA8, 1 }, { 0x16, 1 }, { 0x14, 1 }, { 0x13, 1 }, { 0x12, 1 }, { 0x1C, 1 },
            { 0x19, 1 }, { 0x06, 1 }, { 0x05, 1 }, { 0x15, 1 }, { 0xA8, 1 }, { 0x16, 1 },
            { 0x14, 1 }, { 0x13, 1 }, { 0x12, 1 }, { 0x1C, 1 }, { 0x19, 1 }, { 0x06, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        arm(NULL);
        break;
    }
    case 8: {
        type = changeCase(this, 0);
        ITEM_LIST list[] = {
            { 0x01, 1 }, { 0x01, 1 }, { 0x01, 1 }, { 0x01, 1 }, { 0x01, 1 }, { 0x01, 1 },
            { 0x01, 1 }, { 0x01, 1 }, { 0x01, 1 }, { 0x01, 1 }, { 0x02, 1 }, { 0x02, 1 },
            { 0x02, 1 }, { 0x02, 1 }, { 0x02, 1 }, { 0x02, 1 }, { 0x02, 1 }, { 0x02, 1 },
            { 0x02, 1 }, { 0x02, 1 }, { 0x0E, 1 }, { 0x0E, 1 }, { 0x0E, 1 }, { 0x0E, 1 },
            { 0x0E, 1 }, { 0x0E, 1 }, { 0x0E, 1 }, { 0x0E, 1 }, { 0x0E, 1 }, { 0x0E, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        arm(NULL);
        break;
    }
    case 9: {
        type = changeCase(this, 0);
        ITEM_LIST list[] = {
            { 0x08, 1 }, { 0x08, 1 }, { 0x08, 1 }, { 0x08, 1 }, { 0x08, 1 }, { 0x08, 1 },
            { 0x08, 1 }, { 0x08, 1 }, { 0x08, 1 }, { 0x08, 1 }, { 0x08, 1 }, { 0x08, 1 },
            { 0x08, 1 }, { 0x08, 1 }, { 0x08, 1 }, { 0x08, 1 }, { 0x08, 1 }, { 0x08, 1 },
            { 0x08, 1 }, { 0x08, 1 }, { 0x09, 1 }, { 0x09, 1 }, { 0x09, 1 }, { 0x09, 1 },
            { 0x09, 1 }, { 0x09, 1 }, { 0x09, 1 }, { 0x09, 1 }, { 0x09, 1 }, { 0x09, 1 },
            { 0x09, 1 }, { 0x09, 1 }, { 0x09, 1 }, { 0x09, 1 }, { 0x09, 1 }, { 0x09, 1 },
            { 0x09, 1 }, { 0x09, 1 }, { 0x09, 1 }, { 0x09, 1 }, { 0x0A, 1 }, { 0x0A, 1 },
            { 0x0A, 1 }, { 0x0A, 1 }, { 0x0A, 1 }, { 0x0A, 1 }, { 0x0A, 1 }, { 0x0A, 1 },
            { 0x0A, 1 }, { 0x0A, 1 }, { 0x0A, 1 }, { 0x0A, 1 }, { 0x0A, 1 }, { 0x0A, 1 },
            { 0x0A, 1 }, { 0x0A, 1 }, { 0x0A, 1 }, { 0x0A, 1 }, { 0x0A, 1 }, { 0x0A, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        arm(NULL);
        break;
    }
    case 10: {
        type = changeCase(this, 0);
        ITEM_LIST list[] = {
            { 0x97, 1 }, { 0x97, 1 }, { 0x97, 1 }, { 0x95, 1 }, { 0x95, 1 }, { 0x95, 1 },
            { 0x95, 1 }, { 0x95, 1 }, { 0x95, 1 }, { 0x95, 1 }, { 0x95, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        arm(NULL);
        break;
    }
    case 11: {
        type = changeCase(this, 3);
        ITEM_LIST list[] = {
            { 0x27, 1 }, { 0x30, 1 }, { 0x2F, 1 }, { 0x47, 1 }, { 0x53, 1 }, { 0x10, 1 },
            { 0x04, 30 }, { 0x20, 50 }, { 0x07, 5 }, { 0x18, 10 }, { 0x18, 10 }, { 0x18, 10 },
            { 0x08, 1 }, { 0x01, 1 }, { 0x02, 1 }, { 0x0E, 1 }, { 0x05, 1 }, { 0x15, 1 },
            { 0x15, 1 }, { 0x15, 1 }, { 0x15, 1 }, { 0x15, 1 }, { 0x15, 1 }, { 0x45, 1 },
            { 0x11, 10 }, { 0x09, 1 }, { 0x0A, 1 }, { 0x15, 1 }, { 0x15, 1 }, { 0x15, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(0x27);
        p->setPowerLevel(3);
        p->setSpeedLevel(3);
        p->setReloadLevel(2);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        p = search(0x30);
        p->setPowerLevel(6);
        p->setSpeedLevel(1);
        p->setReloadLevel(2);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        p = search(0x2F);
        p->setPowerLevel(6);
        p->setSpeedLevel(1);
        p->setReloadLevel(2);
        p->setChargeLevel(2);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        search(0x45)->weapon_no = searchAt(p);
        search(0x45)->attached = 1;
        p = search(0x47);
        p->setPowerLevel(3);
        p->setSpeedLevel(1);
        p->setReloadLevel(1);
        p->setChargeLevel(4);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        arm(search(0x27));
        break;
    }
    }
    return type;
}

int cItemMgr::setUp(int no)
{
    int ret = 0;

    switch (no) {
    case 0:
        ret = set_game(0);
        break;
    case 1:
        ret = set_game(1);
        break;
    case 2:
        ret = set_stage1(0);
        break;
    case 3:
        ret = set_stage1(1);
        break;
    case 4:
        ret = set_stage1(2);
        break;
    case 5:
        ret = set_stage2(0);
        break;
    case 6:
        ret = set_stage2(1);
        break;
    case 7:
        ret = set_stage3(0);
        break;
    case 8:
        ret = set_stage3(1);
        break;
    case 9:
        ret = set_range(0);
        break;
    case 10:
        ret = set_range(1);
        break;
    case 11:
        ret = set_debug(0);
        break;
    case 12:
        ret = set_debug(1);
        break;
    case 13:
        ret = set_debug(2);
        break;
    case 14:
        ret = set_debug(3);
        break;
    case 15:
        ret = set_debug(4);
        break;
    case 16:
        ret = set_debug(5);
        break;
    case 17:
        ret = set_debug(6);
        break;
    case 18:
        ret = set_debug(7);
        break;
    case 19:
        ret = set_debug(8);
        break;
    case 20:
        ret = set_debug(9);
        break;
    case 21:
        ret = set_debug(10);
        break;
    case 22:
        ret = set_char(0);
        break;
    case 23:
        ret = set_char(2);
        break;
    case 24:
        ret = set_debug(11);
        break;
    }
    return ret;
}

void cItemMgr::gameInit()
{
    clear();
    roomInit();
    if (!SYS_CK(SYSTEM_FLAG_00) && !SYS_CK(SYSTEM_FLAG_01) && !SYS_CK(SYSTEM_FLAG_13)) {
        set_game(0);
        pG->money = pG->other_money = 0;
        get(0xAC, 1);
        get(0xAD, 1);
        if (pG->field_0x7eea == 1) {
            chara = 1;
            arm(NULL);
        }
    } else if (SYS_CK(SYSTEM_FLAG_00)) {
        set_ada(2, 0);
    } else if (SYS_CK(SYSTEM_FLAG_01)) {
        set_char(pG->field_0x7eea);
    } else if (SYS_CK(SYSTEM_FLAG_13)) {
        set_ada(2, 1);
    }
    pG->field_0x7ee2 = WeaponId2WeaponNo(ItemMgr.weapon_id);
    pG->field_0x7ee3 = WeaponId2WeaponType(ItemMgr.weapon_id);
}

void cItemMgr::roomInit()
{
    flagclear();
    use_id = 0xFFFF;
    if (pG->field_0x7eea == 1) {
        chara = 1;
    } else {
        chara = 0;
    }
}

int cItemMgr::init()
{
    int flag_num = 9;

    item_num = ITEM_NUM;
    item = (cItem*)mem_alloc(sizeof(cItem) * ITEM_NUM, NULL, 0, true, 13, 16);
    order = (ITEM_ORDER*)mem_alloc(sizeof(ITEM_ORDER) * item_num, NULL, 0, true, 13, 16);
    if (item != NULL) {
        cItem* p = item;
        for (int i = 0; i < item_num; i++, p++) {
            p->flag = 0;
        }
        available_flag_num = flag_num;
        available_flag = (u32*)mem_alloc(sizeof(u32) * flag_num, NULL, 0, true, 13, 16);
        if (available_flag != NULL) {
            flagclear();
            use_id = 0xFFFF;
            return 1;
        }
        Mem_free(item);
        Mem_free(order);
    }
    return 0;
}

void itemInfo(u16 id, ITEM_INFO* info)
{
    switch (id) {
    case 0x03: case 0x10: case 0x21: case 0x23: case 0x24: case 0x25:
    case 0x26: case 0x27: case 0x28: case 0x29: case 0x2A: case 0x2C:
    case 0x2D: case 0x2E: case 0x2F: case 0x30: case 0x32: case 0x34:
    case 0x36: case 0x37: case 0x3E: case 0x40: case 0x41: case 0x47:
    case 0x51: case 0x52: case 0x53: case 0x6B: case 0x6C: case 0x94:
    case 0x99: case 0xAB:
        info->type = ITEM_TYPE_WEAPON;
        info->num = 0;
        info->num_max = 0;
        break;
    case 0x01: case 0x02: case 0x0E: case 0x17: case 0x35: case 0x38:
    case 0x6D:
        info->type = ITEM_TYPE_GRENADE;
        info->num = 1;
        info->num_max = 1;
        break;
    case 0x04:
        info->type = ITEM_TYPE_BULLET;
        info->num = 10;
        info->num_max = 50;
        break;
    case 0x00:
        info->type = ITEM_TYPE_BULLET;
        info->num = 5;
        info->num_max = 10;
        break;
    case 0x18:
        info->type = ITEM_TYPE_BULLET;
        info->num = 10;
        if (pG->field_0x7ec5 < 4) {
            info->num_max = 25;
        } else {
            info->num_max = 15;
        }
        break;
    case 0x07:
        info->type = ITEM_TYPE_BULLET;
        info->num = 5;
        if (pG->field_0x7ec5 < 4) {
            info->num_max = 20;
        } else {
            info->num_max = 10;
        }
        break;
    case 0x20: case 0x6A:
        info->type = ITEM_TYPE_BULLET;
        info->num = 50;
        info->num_max = 100;
        break;
    case 0x1A:
        info->type = ITEM_TYPE_BULLET;
        info->num = 10;
        info->num_max = 10;
        break;
    case 0x46:
        info->type = ITEM_TYPE_BULLET;
        info->num = 1;
        if (pG->field_0x7ec5 < 4) {
            info->num_max = 10;
        } else {
            info->num_max = 5;
        }
        break;
    case 0x72:
        info->type = ITEM_TYPE_BULLET;
        info->num = 5;
        info->num_max = 20;
        break;
    case 0x11:
        info->type = ITEM_TYPE_BULLET;
        info->num = 5;
        info->num_max = 20;
        break;
    case 0x22: case 0x3F: case 0x42: case 0x43: case 0x44: case 0x45:
    case 0xAA: case 0xC5:
        info->type = ITEM_TYPE_PARTS;
        info->num = 0;
        info->num_max = 0;
        break;
    case 0x05: case 0x08: case 0x09: case 0x0A:
        info->type = ITEM_TYPE_RECOVER;
        info->num = 1;
        info->num_max = 1;
        break;
    case 0x06: case 0x12: case 0x13: case 0x14: case 0x15: case 0x16:
    case 0x19: case 0x1C: case 0x95: case 0x97: case 0xA8:
        info->type = ITEM_TYPE_RECOVER;
        info->num = 1;
        info->num_max = 1;
        break;
    case 0x56: case 0x57: case 0x5F: case 0x60: case 0x61: case 0x77:
    case 0xA1: case 0xB9: case 0xBA: case 0xBB: case 0xC7: case 0xC8:
    case 0xC9: case 0xD2: case 0xD3: case 0xD4:
        info->type = ITEM_TYPE_12;
        info->num = 1;
        info->num_max = 999;
        break;
    case 0x58: case 0x59: case 0x5A: case 0x5B: case 0x5C: case 0x5D:
    case 0x5E: case 0x62: case 0x63: case 0x64: case 0x65: case 0x66:
    case 0x67: case 0x68: case 0x70: case 0x89: case 0x8A: case 0x8F:
    case 0x90: case 0x91: case 0x93: case 0x96: case 0x98: case 0x9A:
    case 0x9B: case 0x9C: case 0x9D: case 0x9E: case 0x9F: case 0xB8:
    case 0xBC: case 0xBD: case 0xBE: case 0xBF: case 0xC0: case 0xC1:
    case 0xC2: case 0xC6: case 0xCA: case 0xCB: case 0xCC: case 0xCD:
    case 0xCE: case 0xCF: case 0xD0: case 0xD1: case 0xD5: case 0xD6:
    case 0xD7: case 0xD8: case 0xD9: case 0xDA: case 0xDB:
        info->type = ITEM_TYPE_TREASURE;
        info->num = 1;
        info->num_max = 999;
        break;
    case 0xA2:
        info->type = ITEM_TYPE_TREASURE;
        info->num = 1;
        info->num_max = 1;
        break;
    case 0x78:
        info->type = ITEM_TYPE_8;
        info->num = 30;
        info->num_max = 999;
        break;
    case 0x79:
        info->type = ITEM_TYPE_8;
        info->num = 30;
        info->num_max = 999;
        break;
    case 0x71:
        info->type = ITEM_TYPE_8;
        info->num = 5;
        info->num_max = 999;
        break;
    case 0x73:
        info->type = ITEM_TYPE_8;
        info->num = 30;
        info->num_max = 999;
        break;
    case 0x75:
        info->type = ITEM_TYPE_8;
        info->num = 30;
        info->num_max = 999;
        break;
    case 0x48: case 0x49: case 0x4A: case 0x4B: case 0x4C: case 0x4D:
    case 0x4E: case 0x4F: case 0x50: case 0xAC: case 0xAD: case 0xAE:
    case 0xAF: case 0xB0: case 0xB1: case 0xB2: case 0xB3: case 0xB4:
    case 0xB5: case 0xB6: case 0xB7: case 0xF4: case 0xF5: case 0xF6:
    case 0xF7: case 0xF8: case 0xF9: case 0xFA: case 0xFB: case 0xFC:
    case 0xFD: case 0x106: case 0x107: case 0x108: case 0x109: case 0x10A:
        info->type = ITEM_TYPE_FILE;
        info->num = 1;
        info->num_max = 1;
        break;
    case 0x54: case 0x55: case 0x7C: case 0x7D: case 0x7E: case 0x7F:
    case 0xA9: case 0xFE: case 0x10B: case 0x10C: case 0x10D: case 0x10E:
    case 0x10F:
        info->type = ITEM_TYPE_11;
        info->num = 1;
        info->num_max = 1;
        break;
    case 0xDC: case 0xDD: case 0xDE: case 0xDF: case 0xE0: case 0xE1:
    case 0xE2: case 0xE3: case 0xE4: case 0xE5: case 0xE6: case 0xE7:
    case 0xE8: case 0xE9: case 0xEA: case 0xEB: case 0xEC: case 0xED:
    case 0xEE: case 0xEF: case 0xF0: case 0xF1: case 0xF2: case 0xF3:
        info->type = ITEM_TYPE_13;
        info->num = 1;
        info->num_max = 1;
        break;
    case 0x0C:
        info->type = ITEM_TYPE_14;
        info->num = 1;
        info->num_max = 1;
        break;
    default:
        info->type = ITEM_TYPE_7;
        info->num = 1;
        info->num_max = 1;
        break;
    }
}

void cItemMgr::construct(cItem* p, u16 id)
{
    int no;

    p->id = id;
    p->flag = 1;
    p->num = 0;
    p->board = 0;
    p->x = 0;
    p->y = 0;
    p->rot = 0;
    p->chara = chara;
    if (itemType(id) == ITEM_TYPE_WEAPON) {
        switch (id) {
        case 0x40:
            p->id = 0x21;
            if (SCF_CK(SCENARIO_FLAG_30)) {
                p->power_level = 1;
            } else {
                p->power_level = 0;
            }
            p->speed_level = 0;
            p->reload_level = 0;
            p->charge_level = 0;
            break;
        case 0x34:
            p->level = 0x6006;
            break;
        default:
            p->level = 0;
            break;
        }
        if (SYS_CK(SYSTEM_FLAG_13)) {
            switch (id) {
            case 0x30:
                no = 1;
                break;
            case 0x2F:
                no = 2;
                break;
            case 0x47:
                no = 3;
                break;
            case 0x53:
                no = 5;
                break;
            case 0x27:
                no = 6;
                break;
            default:
                no = 0;
                break;
            }
            p->setPowerLevel(ada_weapon_level[no].power);
            p->setSpeedLevel(ada_weapon_level[no].speed);
            p->setReloadLevel(ada_weapon_level[no].reload);
            p->setChargeLevel(ada_weapon_level[no].charge);
        }
        p->bullet_type = 0;
        if (WeaponId2ChargeNum(id, p->chargeLevel()) == 0x8000) {
            p->bullet_num = WeaponId2ChargeNum(id, 1);
        } else {
            p->bullet_num = WeaponId2ChargeNum(id, p->chargeLevel());
        }
    }
    if (itemType(id) == ITEM_TYPE_PARTS) {
        p->attached = 0;
        p->weapon_no = 0xFFFF;
    }
    if (itemType(id) == ITEM_TYPE_FILE) {
        p->file_no = countFiles();
    }
}

cItem* cItemMgr::at(int no)
{
    if (no < item_num) {
        return &item[no];
    }
    return NULL;
}

int cItemMgr::searchAt(cItem* p)
{
    for (int i = 0; i < item_num; i++) {
        if (p == &item[i]) {
            return i;
        }
    }
    return -1;
}

/* The place of an item in the order in which the list shows them. */
static u8 itemOrderNo(u8 no)
{
    int num = g_item_order_num;

    if (ItemMgr.at(no) == NULL) {
        return 0xFF;
    }
    for (int i = 0; i < num; i++) {
        if (g_item_order[i] == ItemMgr.at(no)->id) {
            return i;
        }
    }
    return 0xFF;
}

static int itemOrderCompare(const void* a, const void* b)
{
    return itemOrderNo(*(u8*)a) - itemOrderNo(*(u8*)b);
}

int cItemMgr::makeItemList(u8* list, u32 all, s8& num, s8& treasure_num)
{
    cItem* p = item;
    int count = 0;
    int i;

    treasure_num = 0;
    num = 0;
    for (i = 0; i < item_num; i++, p++) {
        if (!all) {
            if (p->isOwner(chara)) {
                switch (itemType(p->id)) {
                case ITEM_TYPE_TREASURE:
                case ITEM_TYPE_12:
                    treasure_num++;
                    break;
                case ITEM_TYPE_0:
                case ITEM_TYPE_7:
                    list[num] = i;
                    num++;
                    break;
                case ITEM_TYPE_WEAPON:
                    break;
                }
            }
        } else {
            if (!p->isOwner(chara)) {
                list[i] = 0xFF;
            } else {
                list[i] = i;
            }
            count++;
        }
    }
    if (!all) {
        int no = 0;

        count = num + treasure_num;
        p = item;
        for (i = 0; i < item_num; i++, p++) {
            if (p->isOwner(chara)) {
                switch (itemType(p->id)) {
                case ITEM_TYPE_TREASURE:
                case ITEM_TYPE_12:
                    list[num + no] = i;
                    no++;
                    break;
                }
            }
        }
        qsort(&list[num], treasure_num, 1, itemOrderCompare);
    }
    return count;
}

cItem* cItemMgr::search(u16 id, s8 type)
{
    cItem* p = item;

    for (int i = 0; i < item_num; i++, p++) {
        if (p->isOwner(type) && p->id == id) {
            return p;
        }
    }
    return NULL;
}

cItem* cItemMgr::search(u16 id)
{
    cItem* p = item;

    for (int i = 0; i < item_num; i++, p++) {
        if (p->isOwner(chara) && p->id == id) {
            return p;
        }
    }
    return NULL;
}

/* The smallest heap of an item. */
cItem* cItemMgr::minimumSearch(u16 id)
{
    cItem* p = item;
    int num = 10000000;
    cItem* ret = NULL;

    for (int i = 0; i < item_num; i++, p++) {
        if (p->isOwner(chara) && id == p->id && p->num < num) {
            num = p->num;
            ret = p;
        }
    }
    return ret;
}

static int itemNumCompare(const void* a, const void* b)
{
    return ((ITEM_ORDER*)b)->num - ((ITEM_ORDER*)a)->num;
}

void cItemMgr::ordering(u16 id)
{
    cItem* p = item;
    int num = 0;

    for (int i = 0; i < item_num; i++, p++) {
        if (p->isOwner(chara) && id == p->id) {
            order[num].item = p;
            order[num].num = p->num;
            num++;
        }
    }
    order_num = num;
    qsort(order, num, sizeof(ITEM_ORDER), itemNumCompare);
}

static int moneyUp(int num)
{
    pG->money += num;
    return 1;
}

int cItemMgr::get(u16 id, u16 num)
{
    ITEM_INFO info;
    ITEM_INFO* p_info = &info;
    int num_max;
    cItem* p;

    switch (id) {
    case 0x78:
        if (num == 0) {
            return moneyUp(300);
        }
        return moneyUp(num * 10);
    case 0x79:
        if (num == 0) {
            return moneyUp(3000);
        }
        return moneyUp(num * 100);
    case 0x71:
        if (num != 0) {
            return moneyUp(num * 1000);
        }
        return moneyUp(5000);
    case 0x73:
        add_time = num;
        MercSysSetAddTime(num);
        pG->field_0x7e92 = add_time;
        return 1;
    case 0x75:
        if (num == 0) {
            num = 30;
        }
        bonus_time = num;
        MercSysSetBonusTime(num * 30);
        return 1;
    }
    switch (itemType(id)) {
    case ITEM_TYPE_TREASURE:
    case ITEM_TYPE_FILE:
    case ITEM_TYPE_12:
    case ITEM_TYPE_13:
        p = item;
        for (int i = 0; i < item_num; i++, p++) {
            if (p->isOwner(chara) && id == p->id) {
                if (num == 0) {
                    num = itemNum(id);
                }
                switch (itemType(id)) {
                case ITEM_TYPE_TREASURE:
                case ITEM_TYPE_12:
                    if (p->num + num <= itemNumMax(p->id)) {
                        p->num += num;
                        return 1;
                    }
                    p->num = itemNumMax(p->id);
                    return 1;
                case ITEM_TYPE_FILE:
                case ITEM_TYPE_13:
                    return 1;
                }
            }
        }
        break;
    }
    itemInfo(id, p_info);
    if (p_info->type == ITEM_TYPE_WEAPON || p_info->type == ITEM_TYPE_PARTS) {
        num = 1;
        num_max = 1;
    } else {
        if (num == 0) {
            num = p_info->num;
        }
        num_max = p_info->num_max;
    }
    if (num > num_max) {
        num = num_max;
    }
    get_item = NULL;
    p = item;
    for (int i = 0; i < item_num; i++, p++) {
        if (p->isFree()) {
            get_item = p;
            construct(p, id);
            p->num = num;
            break;
        }
    }
    return get_item != NULL;
}

int cItemMgr::use(cItem* p)
{
    bool max_up;
    bool up;
    int num;
    int level;

    if (p == NULL) {
        return 0;
    }
    if (itemType(p->id) == ITEM_TYPE_WEAPON) {
        return 0;
    }
    if (p->num == 0) {
        return 0;
    }
    switch (p->id) {
    case 0x15:
    case 0x16:
        max_up = false;
        up = false;
        num = 0;
        if (!partnerHeal()) {
            level = lifeLevel(20, pG->pl_life_max, 1200);
            if (level < 20) {
                level++;
                pG->pl_life_max = 1200;
                pG->pl_life_max += (int)(level * 60 + 0.5f);
                max_up = true;
            }
        } else if (pG->field_0x7eea == 1) {
            level = lifeLevel(5, pG->pl_life_max, 600);
            if (level < 5) {
                level++;
                pG->pl_life_max = 600;
                pG->pl_life_max += (int)(level * 120 + 0.5f);
                max_up = true;
            }
        } else {
            level = lifeLevel(5, pG->sub_life_max, 600);
            if (level < 5) {
                level++;
                pG->sub_life_max = 600;
                pG->sub_life_max += (int)(level * 120 + 0.5f);
                max_up = true;
            }
        }
        switch (p->id) {
        case 0x16:
            num = 600;
            break;
        case 0x15:
            num = 2400;
            break;
        }
        if (num != 0) {
            if (lifeUp(num)) {
                up = true;
            }
        }
        if (max_up || up) {
            p->num--;
        } else {
            return 0;
        }
        break;
    case 0x08:
        if (lifeUp(400)) {
            p->num--;
        } else {
            return 0;
        }
        break;
    case 0x09:
        if (lifeUp(800)) {
            p->num--;
        } else {
            return 0;
        }
        break;
    case 0x0A:
        if (lifeUp(2400)) {
            p->num--;
        } else {
            return 0;
        }
        break;
    case 0x05:
        if (lifeUp(2400)) {
            p->num--;
        } else {
            return 0;
        }
        break;
    case 0x95:
        if (lifeUp(900)) {
            p->num--;
        } else {
            return 0;
        }
        break;
    case 0x97:
        if (lifeUp(2400)) {
            p->num--;
        } else {
            return 0;
        }
        break;
    case 0x06:
        if (lifeUp(600)) {
            p->num--;
        } else {
            return 0;
        }
        break;
    case 0x12:
        if (lifeUp(1300)) {
            p->num--;
        } else {
            return 0;
        }
        break;
    case 0x13:
        if (lifeUp(2400)) {
            p->num--;
        } else {
            return 0;
        }
        break;
    case 0x14:
        if (lifeUp(2400)) {
            p->num--;
        } else {
            return 0;
        }
        break;
    default:
        if (Flg_ck(available_flag, p->id)) {
            flagclear();
            use_id = p->id;
            if (p->id != 0x84 && p->id != 0x92) {
                p->num--;
            }
        } else {
            return 0;
        }
        break;
    case 0x01:
    case 0x02:
    case 0x0E:
    case 0x17:
    case 0x35:
        p->num--;
        break;
    }
    if (p->num == 0) {
        p->flag = 0;
    }
    return 1;
}

void cItemMgr::erase(cItem* p)
{
    p->flag = 0;
    if (itemType(p->id) == ITEM_TYPE_WEAPON || p->id == 0x6D) {
        int no = ItemMgr.searchAt(p);
        cItem* parts = item;

        for (int i = 0; i < item_num; i++, parts++) {
            if (parts->isOwner(chara) && itemType(parts->id) == ITEM_TYPE_PARTS && parts->attached == 1
                && no == parts->weapon_no) {
                parts->attached = 0;
                parts->weapon_no = 0xFFFF;
            }
        }
        if (p == equip) {
            ItemMgr.arm(NULL);
        }
    } else if (itemType(ItemMgr.weapon_id) == ITEM_TYPE_WEAPON) {
        ItemMgr.arm(ItemMgr.equip);
    }
}

int cItemMgr::dump(u16 id)
{
    return dump(search(id));
}

/* Takes one away. */
int cItemMgr::dump(cItem* p)
{
    if (p == NULL) {
        return 0;
    }
    if (p->num == 0 || --p->num == 0) {
        erase(p);
    }
    return 1;
}

int cItemMgr::dumpAll(cItem* p)
{
    if (p == NULL) {
        return 0;
    }
    p->num = 0;
    erase(p);
    return 1;
}

int cItemMgr::dumpType(u32 type)
{
    cItem* p = item;

    for (int i = 0; i < item_num; i++, p++) {
        if (p->isOwner(chara) && type == itemType(p->id)) {
            dumpAll(p);
        }
    }
    return 1;
}

u16 cItemMgr::num(u16 id, ITEM_CHAR_TYPE type)
{
    cItem* p = item;
    u16 num = 0;

    for (int i = 0; i < item_num; i++, p++) {
        if (p->isOwner(type) && p->id == id) {
            num += p->num;
        }
    }
    return num;
}

u16 cItemMgr::num(u16 id)
{
    cItem* p = item;
    u16 num = 0;

    for (int i = 0; i < item_num; i++, p++) {
        if (p->isOwner(chara) && p->id == id) {
            num += p->num;
        }
    }
    return num;
}

int cItemMgr::num(cItem* p)
{
    if (p == NULL) {
        return 0;
    }
    return p->num;
}

int itemCombineCheck(u16 id)
{
    int num = ITEM_COMBINE_NUM;
    const ITEM_COMBINE* p = itemCombineTbl;

    for (int i = 0; i < num; i++, p++) {
        if (id == p->id0 || id == p->id1) {
            return 1;
        }
    }
    return 0;
}

/* What two items make together. */
static bool itemCombine(u16 id0, u16 id1, u16* id)
{
    int num = ITEM_COMBINE_NUM;
    const ITEM_COMBINE* p;
    int i;

    p = itemCombineTbl;
    for (i = 0; i < num; i++, p++) {
        if (id0 == p->id0 && id1 == p->id1) {
            *id = p->id;
            return true;
        }
    }
    p = itemCombineTbl;
    for (i = 0; i < num; i++, p++) {
        if (id1 == p->id0 && id0 == p->id1) {
            *id = p->id;
            return true;
        }
    }
    return false;
}

/* Puts two items together: bullets into a weapon, parts on a weapon, two stacks of bullets into one, herbs. Returns 0 when they do not fit. */
int cItemMgr::combine(cItem* p0, cItem* p1, u32 reload)
{
    int ret = 0;
    u16 id0;
    u16 id1;
    u16 id;
    int level;

    if (p0 == NULL || p1 == NULL) {
        return 0;
    }
    if (p0 == p1 && p1->num < 2) {
        return 0;
    }
    if (reload) {
        id0 = weaponId(p0);
        id1 = weaponId(p1);
    } else {
        id0 = p0->id;
        id1 = p1->id;
    }
    if (itemType(p0->id) == ITEM_TYPE_WEAPON) {
        /* FAKE: the same level in both branches, for the registers */
        if (reload) {
            level = p0->chargeLevel();
        } else {
            level = p0->chargeLevel();
        }
        if (itemType(p1->id) == ITEM_TYPE_BULLET) {
            if (!reload) {
                ret = 0;
                goto end;
            }
            int type = p0->bulletType();
            if (id1 == WeaponId2BulletId(id0, type)) {
                ret = bulletCharge(p0, p1, WeaponId2ChargeNum(id0, level));
            } else {
                u8 next = type == 0;
                if (id1 == WeaponId2BulletId(id0, next)) {
                    int num = p1->num;
                    p1->id = WeaponId2BulletId(id0, type);
                    p1->num = p0->bullet_num;
                    if (p1->num == 0) {
                        erase(p1);
                    }
                    p0->bullet_type = next;
                    p0->bullet_num = num;
                    if (p0 == equip) {
                        pG->field_0x7ee4 = p0->bulletType();
                    }
                    ret = 1;
                }
            }
        } else if (itemType(p1->id) == ITEM_TYPE_PARTS) {
            ret = partsCombine(p0, p1);
        }
    } else if (itemType(p1->id) == ITEM_TYPE_WEAPON) {
        /* FAKE: the same level in both branches, for the registers */
        if (reload) {
            level = p1->chargeLevel();
        } else {
            level = p1->chargeLevel();
        }
        if (itemType(p0->id) == ITEM_TYPE_BULLET) {
            if (!reload) {
                ret = 0;
                goto end;
            }
            int type = p1->bulletType();
            if (id0 == WeaponId2BulletId(id1, type)) {
                ret = bulletCharge(p1, p0, WeaponId2ChargeNum(id1, level));
            } else {
                u8 next = type == 0;
                if (id0 == WeaponId2BulletId(id1, next)) {
                    int num = p0->num;
                    p0->id = WeaponId2BulletId(id1, type);
                    p0->num = p1->bullet_num;
                    if (p0->num == 0) {
                        erase(p0);
                    }
                    p1->bullet_type = next;
                    p1->bullet_num = num;
                    if (p1 == equip) {
                        pG->field_0x7ee4 = p1->bulletType();
                    }
                    ret = 1;
                }
            }
        } else if (itemType(p0->id) == ITEM_TYPE_PARTS) {
            ret = partsCombine(p1, p0);
        }
    } else if (itemType(p0->id) == ITEM_TYPE_BULLET || itemType(p0->id) == ITEM_TYPE_GRENADE) {
        if (id0 == id1) {
            int num = itemNumMax(p0->id) - p0->num;

            if (num == 0) {
                ret = 0;
            } else {
                if (p1->num < num) {
                    p0->num += p1->num;
                    p1->num = 0;
                } else {
                    p0->num += num;
                    p1->num -= num;
                }
                ret = 1;
            }
        }
    } else {
        ret = itemCombine(id0, id1, &id);
        if (ret) {
            p0->num--;
            p1->num--;
            if (p0->num != 0 || (itemType(id) == ITEM_TYPE_TREASURE && search(id) != NULL)) {
                get(id, 1);
            } else {
                p0->id = id;
                p0->num = 1;
            }
        }
    }
    if (p0->num == 0) {
        erase(p0);
    }
    if (p1->num == 0) {
        erase(p1);
    }
end:
    return ret;
}

int cItemMgr::partsCombine(cItem* weapon, cItem* parts)
{
    cItem* list[2];
    u16 id;
    int ret = itemCombine(weapon->id, parts->id, &id);

    if (ret) {
        if (parts->attached) {
            parts->attached = 0;
            if (equip != NULL && equip == at(parts->weapon_no)) {
                weapon_id = weaponId(equip);
            }
            parts->weapon_no = 0xFFFF;
        }
        cItem* p = item;
        int no = searchAt(weapon);
        int num = 0;

        list[0] = NULL;
        list[1] = NULL;
        for (int i = 0; i < item_num; i++, p++) {
            if (p->isOwner(chara) && itemType(p->id) == ITEM_TYPE_PARTS && p->attached == 1 && no == p->weapon_no) {
                list[num] = p;
                num++;
            }
        }
        for (int i = 0; i < num; i++) {
            if (list[i]->id == parts->id) {
                list[i]->attached = 0;
                list[i]->weapon_no = 0xFFFF;
                list[i] = NULL;
            }
        }
        if (num == 1 && list[0] != NULL) {
            list[0]->attached = 0;
            list[0]->weapon_no = 0xFFFF;
            list[0] = NULL;
        }
        parts->weapon_no = searchAt(weapon);
        parts->attached = 1;
        if (equip != NULL && equip == weapon) {
            weapon_id = weaponId(weapon);
        }
    }
    return ret;
}

void cItemMgr::available(u16 id)
{
    Flg_on(available_flag, id);
}

void cItemMgr::flagclear()
{
    for (int i = 0; i < available_flag_num; i++) {
        available_flag[i] = 0;
    }
}

int cItemMgr::check(u16 id)
{
    if (id == use_id) {
        use_id = 0xFFFF;
        return 1;
    }
    return 0;
}

/* The weapon of empty hands. */
static u16 noWeaponId()
{
    return 0x800;
}

int cItemMgr::arm(cItem* p)
{
    if (p == NULL) {
        equip = NULL;
        weapon_id = noWeaponId();
        return 1;
    }
    if (chara == 1) {
        return 0;
    }
    if (p->num == 0) {
        return 0;
    }
    if (itemType(p->id) == ITEM_TYPE_WEAPON || itemType(p->id) == ITEM_TYPE_GRENADE
        || itemType(p->id) == ITEM_TYPE_RECOVER) {
        equip = p;
        weapon_id = weaponId(equip);
        equip->bullet_type = 0;
        if (itemType(p->id) == ITEM_TYPE_WEAPON) {
            pG->field_0x7ee5 = p->powerLevel() - 1;
            pG->field_0x7ee6 = p->speedLevel() - 1;
            pG->field_0x7eec = p->reloadLevel() - 1;
            pG->field_0x7ee7 = p->chargeLevel() - 1;
        }
    } else {
        return 0;
    }
    return 1;
}

int cItemMgr::reloadable()
{
    return reloadable(equip, 0);
}

int cItemMgr::reloadable(cItem* p, u32 change)
{
    int ret = 0;
    u16 id;

    if (p == NULL) {
        return 0;
    }
    id = weaponId(p);
    if (id == 0x52) {
        return 0;
    }
    if (id == 0x10) {
        return 0;
    }
    if (WeaponId2ChargeNum(id, p->chargeLevel()) == 0x8000) {
        return 1;
    }
    if (p->bullet_num < WeaponId2ChargeNum(id, p->chargeLevel())) {
        if (search(WeaponId2BulletId(id, p->bullet_type))) {
            ret = 1;
        } else if (change && (p->id == 0x36 || p->id == 0xAB)) {
            if (search(WeaponId2BulletId(p->id, p->bulletType() == 0))) {
                ret = 1;
            }
        }
    }
    return ret;
}

int cItemMgr::reload()
{
    return reload(equip, 0);
}

int cItemMgr::reload(cItem* p, u32 change)
{
    int ret = 0;
    u16 id;

    if (STA_CK(STATUS_FLAG_0D) || p == NULL) {
        return 0;
    }
    id = weaponId(p);
    if (itemType(id) == ITEM_TYPE_WEAPON) {
        if (WeaponId2ChargeNum(id, p->chargeLevel()) == 0x8000) {
            return 1;
        }
        id = WeaponId2BulletId(id, p->bullet_type);
        if (change && (p->id == 0x36 || p->id == 0xAB) && ItemMgr.bulletNum() == 0 && ItemMgr.num(id) == 0) {
            p->bullet_type = p->bulletType() == 0;
            id = WeaponId2BulletId(p->id, p->bullet_type);
            if (p == equip) {
                pG->field_0x7ee4 = p->bulletType();
            }
        }
        ordering(id);
        while (reloadable(p, change) && num(id) != 0) {
            combine(p, minimumSearch(id), 1);
            ret = 1;
        }
    }
    return ret;
}

static int bulletCharge(cItem* weapon, cItem* bullet, int num_max)
{
    int num = num_max - weapon->bullet_num;

    if (num == 0) {
        return 0;
    }
    if (bullet->num < num_max) {
        num_max = bullet->num;
    }
    int add = num < num_max ? num : num_max;
    weapon->bullet_num += add;
    bullet->num -= add;
    return 1;
}

int cItemMgr::trigger()
{
    int ret;

    switch (itemType(weapon_id)) {
    case ITEM_TYPE_WEAPON:
        ret = trigger(equip);
        break;
    case ITEM_TYPE_GRENADE:
    case ITEM_TYPE_RECOVER:
        if (equip != NULL && equip->flag && weapon_id == equip->id) {
            ret = trigger(equip);
            if (equip != NULL && equip->id != 0x6D) {
                equip = NULL;
            }
        } else {
            ret = trigger(minimumSearch(weapon_id));
        }
        break;
    default:
        ret = 0;
        break;
    }
    return ret;
}

int cItemMgr::trigger(cItem* p)
{
    if (p == NULL) {
        return 0;
    }
    if (p->id == 0x6D) {
        return 1;
    }
    if (WeaponId2ChargeNum(p->id, p->chargeLevel()) == 0x8000) {
        return 1;
    }
    switch (itemType(p->id)) {
    case ITEM_TYPE_WEAPON:
        if (p->id == 0x52) {
            return dump(0x72);
        }
        if (p->id == 0x10) {
            return dump(0x11);
        }
        if (p->bullet_num != 0) {
            p->bullet_num--;
            return 1;
        }
        return 0;
    case ITEM_TYPE_GRENADE:
    case ITEM_TYPE_RECOVER:
        if (p->id == 0x17 || p->id == 0x35) {
            ItemMgr.arm(NULL);
        }
        return dump(p);
    }
    return 0;
}

/* What a weapon is together with the parts on it. */
u16 cItemMgr::weaponId(cItem* weapon)
{
    cItem* p = item;
    int no = searchAt(weapon);
    u16 id = weapon->id;

    if (itemType(weapon->id) != ITEM_TYPE_WEAPON) {
        return weapon->id;
    }
    for (int i = 0; i < item_num; i++, p++) {
        if (p->isOwner(chara) && itemType(p->id) == ITEM_TYPE_PARTS && p->attached == 1 && no == p->weapon_no) {
            itemCombine(id, p->id, &id);
        }
    }
    return id;
}

cItem* cItemMgr::weaponParts(cItem* weapon, int no)
{
    cItem* p = item;
    int weapon_no = searchAt(weapon);
    int num = 0;

    if (weapon == NULL) {
        return NULL;
    }
    for (int i = 0; i < item_num; i++, p++) {
        if (p->isOwner(chara) && itemType(p->id) == ITEM_TYPE_PARTS && p->attached == 1 && weapon_no == p->weapon_no) {
            if (num++ == no) {
                return p;
            }
        }
    }
    return NULL;
}

/* With what is loaded in the weapons. */
int cItemMgr::bulletNumTotal(u16 id)
{
    u16 total = num(id);
    static int tbl_num = WEAPON_TBL_NUM;

    for (int i = 0; i < tbl_num; i++) {
        if (id == weaponTbl[i].bullet_id) {
            total += bulletNum(weaponTbl[i].id);
        }
    }
    return total;
}

u16 cItemMgr::bulletNum()
{
    return bulletNumCurrent();
}

u16 cItemMgr::bulletNumCurrent()
{
    if (chara == 1) {
        return 0;
    }
    u16 ret;

    switch (itemType(weapon_id)) {
    case ITEM_TYPE_WEAPON:
        ret = bulletNum(equip);
        break;
    case ITEM_TYPE_GRENADE:
    case ITEM_TYPE_RECOVER:
        ret = bulletNum(weapon_id);
        break;
    default:
        ret = 0;
        break;
    }
    return ret;
}

u16 cItemMgr::bulletNum(u16 id)
{
    cItem* p = item;
    u16 num = 0;

    if (id == 0x6D) {
        return 1;
    }
    for (int i = 0; i < item_num; i++, p++) {
        if (p->isOwner(chara) && p->id == id) {
            num += bulletNum(p);
        }
    }
    return num;
}

u16 cItemMgr::bulletNum(cItem* p)
{
    if (p == NULL) {
        return 0;
    }
    u16 ret;

    switch (itemType(p->id)) {
    case ITEM_TYPE_WEAPON:
        switch (p->id) {
        case 0x52:
            ret = num(0x72);
            break;
        case 0x10:
            ret = num(0x11);
            break;
        case 0x34:
        case 0x37:
        case 0x53:
            if (WeaponId2ChargeNum(p->id, p->chargeLevel()) == 0x8000) {
                ret = 1;
                break;
            }
        default:
            ret = p->bullet_num;
            break;
        }
        break;
    case ITEM_TYPE_RECOVER:
        switch (p->id) {
        case 8:
        case 9:
        case 10:
            ret = p->num;
            break;
        default:
            return 0;
        }
        break;
    case ITEM_TYPE_GRENADE:
        ret = p->num;
        break;
    default:
        ret = 0;
        break;
    }
    return ret;
}

int cItemMgr::saveDataSize()
{
    return sizeof(_ITEM_SAVE_DATA);
}

void cItemMgr::save(_ITEM_SAVE_DATA* data)
{
    ITEM_SAVE* save = data->item;
    cItem* p = item;

    data->equip_no = 0xFFFF;
    for (int i = 0; i < ITEM_NUM; i++) {
        memset(&save[i], 0, sizeof(ITEM_SAVE));
        save[i].id = 0xFFFF;
    }
    for (int i = 0; i < item_num; i++, p++) {
        memset(&save[i], 0, sizeof(ITEM_SAVE));
        if (p->isFree()) {
            save[i].id = 0xFFFF;
        } else {
            save[i].id = p->id;
            if (p->chara == 1) {
                save[i].id |= 0x8000;
            }
            switch (itemType(p->id)) {
            case ITEM_TYPE_WEAPON:
            case ITEM_TYPE_PARTS:
                save[i].num = p->level;
                save[i].bullet = p->bullet;
                break;
            case ITEM_TYPE_FILE:
                save[i].num = p->num;
                save[i].bullet = p->file_no;
                break;
            default:
                save[i].num = p->num;
                break;
            }
            save[i].x = p->x;
            save[i].y = p->y;
            save[i].rot = p->rot;
            save[i].board = p->board;
        }
        if (p == equip) {
            data->equip_no = i;
        }
    }
    data->weapon_id = weapon_id;
}

void cItemMgr::load(_ITEM_SAVE_DATA* data)
{
    ITEM_SAVE* save = data->item;
    cItem* p = item;

    equip = NULL;
    for (int i = 0; i < item_num; i++, p++) {
        if (save[i].id != 0xFFFF) {
            bool ashley = false;

            if (save[i].id & 0x8000) {
                ashley = true;
            }
            construct(p, save[i].id & 0x7FFF);
            if (ashley) {
                p->chara = 1;
            } else {
                p->chara = 0;
            }
            switch (itemType(p->id)) {
            case ITEM_TYPE_WEAPON:
                p->level = save[i].num;
                p->bullet = save[i].bullet;
                p->num = 1;
                break;
            case ITEM_TYPE_PARTS:
                p->level = save[i].num;
                p->bullet = save[i].bullet;
                p->num = 1;
                break;
            case ITEM_TYPE_FILE:
                p->num = save[i].num;
                p->file_no = save[i].bullet;
                break;
            default:
                p->num = save[i].num;
                break;
            }
            p->x = save[i].x;
            p->y = save[i].y;
            p->rot = save[i].rot;
            p->board = save[i].board;
        } else {
            p->flag = 0;
        }
        if (data->equip_no != 0xFFFF && i == data->equip_no) {
            equip = p;
        }
    }
    weapon_id = data->weapon_id;
}

/* Throws away what does not lie in the case, but for one item. */
int cItemMgr::offboardDump(cItem* keep)
{
    cItem* p = item;

    for (int i = 0; i < item_num; i++, p++) {
        if (p->isOwner(chara)) {
            switch (itemType(p->id)) {
            case ITEM_TYPE_WEAPON:
            case ITEM_TYPE_BULLET:
            case ITEM_TYPE_GRENADE:
            case ITEM_TYPE_RECOVER:
            case ITEM_TYPE_PARTS:
                if (p->board == 0) {
                    if (keep != p) {
                        erase(p);
                    }
                    if (equip == p) {
                        equip = NULL;
                        weapon_id = noWeaponId();
                    }
                }
                break;
            }
        }
    }
    return 1;
}

/* Leon takes what Ashley has. */
int cItemMgr::takeOver()
{
    int ret = 0;

    for (int i = 0; i < ItemMgr.item_num; i++) {
        cItem* p = ItemMgr.at(i);

        if (p->isOwner(1)) {
            switch (itemType(p->id)) {
            case ITEM_TYPE_WEAPON:
            case ITEM_TYPE_BULLET:
            case ITEM_TYPE_GRENADE:
            case ITEM_TYPE_4:
            case ITEM_TYPE_RECOVER: {
                ret = 1;
                float x = p->x * 0.5f;
                float y = p->y * 0.5f;

                p->x = (int)((5.0f - y) * 2.0f);
                p->y = (int)(x * 2.0f);
                s8 rot = p->rot;

                if (rot >= 0) {
                    if (rot < 4) {
                        p->rot++;
                        if (p->rot >= 4) {
                            p->rot -= 4;
                        }
                    } else if (rot < 8) {
                        p->rot++;
                        if (p->rot >= 8) {
                            p->rot -= 4;
                        }
                    }
                }
                p->board = 0;
                break;
            }
            case ITEM_TYPE_TREASURE:
            case ITEM_TYPE_12: {
                cItem* own = ItemMgr.search(p->id);

                if (own != NULL) {
                    own->num += p->num;
                    if (own->num > itemNumMax(own->id)) {
                        own->num = itemNumMax(own->id);
                    }
                    p->flag = 0;
                }
                break;
            }
            }
            p->chara = 0;
            if (itemType(p->id) == ITEM_TYPE_FILE) {
                p->chara = 1;
                get(p->id, 0);
            }
        }
    }
    return ret;
}

int cItemMgr::countFiles()
{
    int num = 0;

    for (int i = 0; i < ItemMgr.item_num; i++) {
        cItem* p = ItemMgr.at(i);

        if (p->isOwner(chara) && itemType(p->id) == ITEM_TYPE_FILE) {
            num++;
        }
    }
    return num;
}

u16 WeaponNo2WeaponId(u8 no, u8 type)
{
    static int tbl_num = WEAPON_TBL_NUM;

    for (int i = 0; i < tbl_num; i++) {
        if (no == weaponTbl[i].no && type == weaponTbl[i].type) {
            return weaponTbl[i].id;
        }
    }
    return 0xFFFF;
}

u16 WeaponId2WeaponNo(u16 id)
{
    static int tbl_num = WEAPON_TBL_NUM;

    for (int i = 0; i < tbl_num; i++) {
        if (id == weaponTbl[i].id) {
            return weaponTbl[i].no;
        }
    }
    return 0xFF;
}

u16 WeaponId2WeaponType(u16 id)
{
    static int tbl_num = WEAPON_TBL_NUM;

    for (int i = 0; i < tbl_num; i++) {
        if (id == weaponTbl[i].id) {
            return weaponTbl[i].type;
        }
    }
    return 0xFF;
}

u16 WeaponId2BulletId(u16 id, u8 bullet_type)
{
    static int tbl_num = WEAPON_TBL_NUM;

    for (int i = 0; i < tbl_num; i++) {
        if (id == weaponTbl[i].id && bullet_type == weaponTbl[i].bullet_type) {
            return weaponTbl[i].bullet_id;
        }
    }
    return 0xFFFF;
}

u16 WeaponId2ChargeNum(u16 id, int level)
{
    static int tbl_num = WEAPON_TBL_NUM;

    for (int i = 0; i < tbl_num; i++) {
        if (id == weaponTbl[i].id) {
            return weaponTbl[i].charge_num[level - 1];
        }
    }
    return 0xFFFF;
}

int WeaponId2MaxLevel(u16 id, int type)
{
    int num = WEAPON_LEVEL_NUM;

    for (int i = 0; i < num; i++) {
        if (id == weaponLevelMaxTbl[i].id) {
            return weaponLevelMaxTbl[i].level[type];
        }
    }
    return 1;
}
