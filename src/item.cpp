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
    u8 no;              /* 0x03: GLOBAL_WORK::wep_no */
    u8 type;            /* 0x04: GLOBAL_WORK::wep_type */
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
    { ITEM_HANDGUN, 0, WEP_RUGER, 0, 1, ITEM_HANDGUN_AMMO, { 10, 13, 16, 19, 22, 25, 0 } },
    { ITEM_HANDGUN_SILENCER, 0, WEP_RUGER, 1, 1, ITEM_HANDGUN_AMMO, { 10, 13, 16, 19, 22, 25, 0 } },
    { ITEM_RED9, 0, WEP_MAUSER, 0, 1, ITEM_HANDGUN_AMMO, { 8, 10, 12, 15, 18, 22, 0 } },
    { ITEM_RED9_STOCK, 0, WEP_MAUSER, 2, 1, ITEM_HANDGUN_AMMO, { 8, 10, 12, 15, 18, 22, 0 } },
    { ITEM_MATILDA, 0, WEP_VP70, 0, 0, ITEM_HANDGUN_AMMO, { 15, 18, 21, 24, 27, 30, 100 } },
    { ITEM_PUNISHER, 0, WEP_FN57, 0, 1, ITEM_HANDGUN_AMMO, { 10, 13, 16, 20, 24, 28, 0 } },
    { ITEM_PUNISHER_FREE, 0, WEP_FN57, 0, 1, ITEM_HANDGUN_AMMO, { 10, 13, 16, 20, 24, 28, 0 } },
    { ITEM_BLACKTAIL, 0, WEP_XD9, 0, 1, ITEM_HANDGUN_AMMO, { 15, 18, 21, 25, 30, 35, 0 } },
    { ITEM_BROKEN_BUTTERFLY, 0, WEP_CIVILIAN, 0, 0, ITEM_MAGNUM_AMMO, { 6, 8, 10, 12, 0, 0, 0 } },
    { ITEM_SHOTGUN, 0, WEP_SHOTGUN, 0, 0, ITEM_SHOTGUN_SHELLS, { 6, 8, 10, 12, 15, 18, 0 } },
    { ITEM_STRIKER, 0, WEP_STRIKER, 0, 0, ITEM_SHOTGUN_SHELLS, { 12, 14, 16, 20, 24, 28, 100 } },
    { ITEM_RIFLE, 0, WEP_SNIPER, 0, 1, ITEM_RIFLE_AMMO, { 5, 7, 9, 12, 15, 18, 0 } },
    { ITEM_RIFLE_SCOPE, 0, WEP_SNIPER, 1, 1, ITEM_RIFLE_AMMO, { 5, 7, 9, 12, 15, 18, 0 } },
    { ITEM_RIFLE_INFRARED, 0, WEP_SNIPER, 2, 1, ITEM_RIFLE_AMMO, { 5, 7, 9, 12, 15, 18, 0 } },
    { ITEM_RIFLE_SEMI_AUTO, 0, WEP_HK_SNIPER, 0, 1, ITEM_RIFLE_AMMO, { 10, 12, 14, 17, 20, 24, 0 } },
    { ITEM_RIFLE_SEMI_AUTO_SCOPE, 0, WEP_HK_SNIPER, 1, 1, ITEM_RIFLE_AMMO, { 10, 12, 14, 17, 20, 24, 0 } },
    { ITEM_RIFLE_SEMI_AUTO_INFRARED, 0, WEP_HK_SNIPER, 2, 1, ITEM_RIFLE_AMMO, { 10, 12, 14, 17, 20, 24, 0 } },
    { ITEM_TMP, 0, WEP_MACHINEGUN, 0, 2, ITEM_TMP_AMMO, { 30, 50, 100, 150, 200, 250, 0 } },
    { ITEM_TMP_STOCK, 0, WEP_MACHINEGUN, 2, 2, ITEM_TMP_AMMO, { 30, 50, 100, 150, 200, 250, 0 } },
    { ITEM_MINE_THROWER, 0, WEP_MINE, 0, 1, ITEM_MINE_DARTS, { 5, 7, 10, 0, 0, 0, 0 } },
    { ITEM_MINE_THROWER_SCOPE, 0, WEP_MINE, 1, 1, ITEM_MINE_DARTS, { 5, 7, 10, 0, 0, 0, 0 } },
    { ITEM_KILLER7, 0, WEP_GOVERNMENT, 0, 1, ITEM_MAGNUM_AMMO, { 7, 10, 14, 0, 0, 0, 0 } },
    { ITEM_CHICAGO_TYPEWRITER, 0, WEP_TOMPSON, 0, 0, ITEM_CHICAGO_TYPEWRITER_AMMO, { 20, 25, 30, 35, 40, 50, 32768 } },
    { ITEM_ROCKET_LAUNCHER, 0, WEP_LAUNCHER, 0, 0, ITEM_NO_BULLET, { 1, 1, 1, 0, 0, 0, 0 } },
    { ITEM_ROCKET_LAUNCHER_SPECIAL, 0, WEP_LAUNCHER, 1, 0, ITEM_NO_BULLET, { 1, 1, 1, 0, 0, 0, 0 } },
    { ITEM_INFINITE_LAUNCHER, 0, WEP_LAUNCHER, 2, 0, ITEM_NO_BULLET, { 1, 1, 1, 0, 0, 0, 0 } },
    { ITEM_HANDCANNON, 0, WEP_MAGNUM, 0, 0, ITEM_HANDCANNON_AMMO, { 3, 4, 5, 6, 8, 10, 32768 } },
    { ITEM_COMBAT_KNIFE, 0, WEP_KNIFE, 0, 0, ITEM_NO_BULLET, { 1, 1, 1, 0, 0, 0, 0 } },
    { ITEM_HAND_GRENADE, 0, WEP_HAND_GRE, 0, 0, ITEM_NO_BULLET, { 1, 1, 1, 0, 0, 0, 0 } },
    { ITEM_INCENDIARY_GRENADE, 0, WEP_GRE_FIRE, 0, 0, ITEM_NO_BULLET, { 1, 1, 1, 0, 0, 0, 0 } },
    { ITEM_FLASH_GRENADE, 0, WEP_GRE_LIGHT, 0, 0, ITEM_NO_BULLET, { 1, 1, 1, 0, 0, 0, 0 } },
    { ITEM_NO_WEAPON, 0, WEP_NONE, 0, 0, ITEM_NO_BULLET, { 1, 1, 1, 0, 0, 0, 0 } },
    { ITEM_CHICKEN_EGG, 0, WEP_EGG, 0, 0, ITEM_NO_BULLET, { 1, 1, 1, 0, 0, 0, 0 } },
    { ITEM_BROWN_CHICKEN_EGG, 0, WEP_EGG_BROWN, 0, 0, ITEM_NO_BULLET, { 1, 1, 1, 0, 0, 0, 0 } },
    { ITEM_GOLD_CHICKEN_EGG, 0, WEP_EGG_GOLD, 0, 0, ITEM_NO_BULLET, { 1, 1, 1, 0, 0, 0, 0 } },
    { ITEM_RIOT_GUN, 0, WEP_RIOT_GUN, 0, 0, ITEM_SHOTGUN_SHELLS, { 7, 9, 11, 13, 15, 17, 0 } },
    { ITEM_KRAUSERS_BOW, 0, WEP_KLAUSER_BOW, 0, 0, ITEM_ARROWS, { 0, 0, 0, 0, 0, 0, 0 } },
    { ITEM_CUSTOM_TMP, 0, WEP_MACHINEGUN, 0, 0, ITEM_TMP_AMMO, { 30, 50, 100, 150, 200, 250, 0 } },
    { ITEM_PRL_412, 0, WEP_LASER, 0, 1, ITEM_MINE_DARTS, { 32768, 32768, 0, 0, 0, 0, 0 } },
    { ITEM_PRL_412_WITH_PARTS, 0, WEP_LASER, 1, 1, ITEM_MINE_DARTS, { 32768, 32768, 0, 0, 0, 0, 0 } },
    { ITEM_BOWGUN, 0, WEP_ADA_BOW, 0, 0, ITEM_BOWGUN_BOLTS, { 1, 1, 1, 0, 0, 0, 0 } },
    { ITEM_SHOTGUN_ADA, 0, WEP_SHOTGUN, 0, 0, ITEM_SHOTGUN_SHELLS, { 12, 12, 12, 12, 12, 12, 0 } },
    { ITEM_CHICAGO_TYPEWRITER_ADA, 0, WEP_TOMPSON, 0, 0, ITEM_CHICAGO_TYPEWRITER_AMMO, { 20, 25, 30, 35, 40, 50, 32768 } },
};

static const WEAPON_LEVEL_MAX weaponLevelMaxTbl[] = {
    { ITEM_HANDGUN, { 6, 3, 3, 6 } }, { ITEM_HANDGUN_SILENCER, { 6, 3, 3, 6 } }, { ITEM_RED9, { 6, 3, 3, 6 } },
    { ITEM_RED9_STOCK, { 6, 3, 3, 6 } }, { ITEM_MATILDA, { 6, 1, 3, 6 } }, { ITEM_PUNISHER, { 6, 3, 3, 6 } },
    { ITEM_PUNISHER_FREE, { 6, 3, 3, 6 } }, { ITEM_BLACKTAIL, { 6, 3, 3, 6 } },
    { ITEM_BROKEN_BUTTERFLY, { 6, 1, 3, 4 } }, { ITEM_SHOTGUN, { 6, 1, 3, 6 } }, { ITEM_STRIKER, { 6, 1, 3, 6 } },
    { ITEM_RIOT_GUN, { 6, 1, 3, 6 } }, { ITEM_RIFLE, { 6, 1, 3, 6 } }, { ITEM_RIFLE_SCOPE, { 6, 1, 3, 6 } },
    { ITEM_RIFLE_INFRARED, { 6, 1, 3, 6 } }, { ITEM_RIFLE_SEMI_AUTO, { 6, 1, 3, 6 } },
    { ITEM_RIFLE_SEMI_AUTO_SCOPE, { 6, 1, 3, 6 } }, { ITEM_RIFLE_SEMI_AUTO_INFRARED, { 6, 1, 3, 6 } },
    { ITEM_TMP, { 6, 1, 3, 6 } }, { ITEM_TMP_STOCK, { 6, 1, 3, 6 } }, { ITEM_CUSTOM_TMP, { 6, 1, 3, 6 } },
    { ITEM_MINE_THROWER, { 3, 1, 2, 3 } }, { ITEM_MINE_THROWER_SCOPE, { 3, 1, 2, 3 } },
    { ITEM_CHICAGO_TYPEWRITER, { 6, 1, 1, 6 } }, { ITEM_KILLER7, { 3, 1, 3, 3 } },
    { ITEM_HANDCANNON, { 6, 1, 3, 6 } }, { ITEM_SHOTGUN_ADA, { 6, 1, 1, 6 } },
    { ITEM_CHICAGO_TYPEWRITER_ADA, { 6, 1, 1, 6 } }, { ITEM_PRL_412, { 1, 1, 1, 1 } },
    { ITEM_PRL_412_WITH_PARTS, { 1, 1, 1, 1 } },
};

static const ITEM_COMBINE itemCombineTbl[] = {
    { ITEM_HANDGUN, ITEM_PARTS_HANDGUN_SILENCER, ITEM_HANDGUN_SILENCER },
    { ITEM_RED9, ITEM_PARTS_RED9_STOCK, ITEM_RED9_STOCK },
    { ITEM_TMP, ITEM_PARTS_TMP_STOCK, ITEM_TMP_STOCK },
    { ITEM_RIFLE, ITEM_PARTS_RIFLE_SCOPE, ITEM_RIFLE_SCOPE },
    { ITEM_RIFLE_INFRARED, ITEM_PARTS_RIFLE_SCOPE, ITEM_RIFLE_SCOPE },
    { ITEM_RIFLE, ITEM_PARTS_INFRARED_SCOPE, ITEM_RIFLE_INFRARED },
    { ITEM_RIFLE_SCOPE, ITEM_PARTS_INFRARED_SCOPE, ITEM_RIFLE_INFRARED },
    { ITEM_RIFLE_SEMI_AUTO, ITEM_PARTS_SEMI_AUTO_SCOPE, ITEM_RIFLE_SEMI_AUTO_SCOPE },
    { ITEM_RIFLE_SEMI_AUTO_INFRARED, ITEM_PARTS_SEMI_AUTO_SCOPE, ITEM_RIFLE_SEMI_AUTO_SCOPE },
    { ITEM_RIFLE_SEMI_AUTO, ITEM_PARTS_INFRARED_SCOPE, ITEM_RIFLE_SEMI_AUTO_INFRARED },
    { ITEM_RIFLE_SEMI_AUTO_SCOPE, ITEM_PARTS_INFRARED_SCOPE, ITEM_RIFLE_SEMI_AUTO_INFRARED },
    { ITEM_MINE_THROWER, ITEM_PARTS_MINE_SCOPE, ITEM_MINE_THROWER_SCOPE },
    { ITEM_PRL_412, ITEM_PARTS_PRL_412, ITEM_PRL_412_WITH_PARTS },
    { ITEM_GREEN_HERB, ITEM_GREEN_HERB, ITEM_GREEN_HERB_X2 },
    { ITEM_GREEN_HERB_X2, ITEM_GREEN_HERB, ITEM_GREEN_HERB_X3 },
    { ITEM_GREEN_HERB, ITEM_RED_HERB, ITEM_MIXED_HERBS_GR },
    { ITEM_GREEN_HERB, ITEM_YELLOW_HERB, ITEM_MIXED_HERBS_GY },
    { ITEM_RED_HERB, ITEM_YELLOW_HERB, ITEM_MIXED_HERBS_RY },
    { ITEM_MIXED_HERBS_GR, ITEM_YELLOW_HERB, ITEM_MIXED_HERBS_GRY },
    { ITEM_MIXED_HERBS_GY, ITEM_RED_HERB, ITEM_MIXED_HERBS_GRY },
    { ITEM_MIXED_HERBS_RY, ITEM_GREEN_HERB, ITEM_MIXED_HERBS_GRY },
    { ITEM_BEERSTEIN, ITEM_GREEN_CATSEYE, ITEM_BEERSTEIN_G },
    { ITEM_BEERSTEIN, ITEM_RED_CATSEYE, ITEM_BEERSTEIN_R },
    { ITEM_BEERSTEIN, ITEM_YELLOW_CATSEYE, ITEM_BEERSTEIN_Y },
    { ITEM_BEERSTEIN_R, ITEM_GREEN_CATSEYE, ITEM_BEERSTEIN_GR },
    { ITEM_BEERSTEIN_Y, ITEM_GREEN_CATSEYE, ITEM_BEERSTEIN_GY },
    { ITEM_BEERSTEIN_G, ITEM_RED_CATSEYE, ITEM_BEERSTEIN_GR },
    { ITEM_BEERSTEIN_Y, ITEM_RED_CATSEYE, ITEM_BEERSTEIN_RY },
    { ITEM_BEERSTEIN_G, ITEM_YELLOW_CATSEYE, ITEM_BEERSTEIN_GY },
    { ITEM_BEERSTEIN_R, ITEM_YELLOW_CATSEYE, ITEM_BEERSTEIN_RY },
    { ITEM_BEERSTEIN_RY, ITEM_GREEN_CATSEYE, ITEM_BEERSTEIN_GRY },
    { ITEM_BEERSTEIN_GY, ITEM_RED_CATSEYE, ITEM_BEERSTEIN_GRY },
    { ITEM_BEERSTEIN_GR, ITEM_YELLOW_CATSEYE, ITEM_BEERSTEIN_GRY },
    { ITEM_CROWN, ITEM_CROWN_JEWEL, ITEM_CROWN_WITH_JEWELS },
    { ITEM_CROWN, ITEM_ROYAL_INSIGNIA, ITEM_CROWN_WITH_INSIGNIA },
    { ITEM_CROWN_WITH_JEWELS, ITEM_ROYAL_INSIGNIA, ITEM_SALAZAR_FAMILY_CROWN },
    { ITEM_CROWN_WITH_INSIGNIA, ITEM_CROWN_JEWEL, ITEM_SALAZAR_FAMILY_CROWN },
    { ITEM_BUTTERFLY_LAMP, ITEM_GREEN_EYE, ITEM_BUTTERFLY_LAMP_G },
    { ITEM_BUTTERFLY_LAMP, ITEM_RED_EYE, ITEM_BUTTERFLY_LAMP_R },
    { ITEM_BUTTERFLY_LAMP, ITEM_BLUE_EYE, ITEM_BUTTERFLY_LAMP_B },
    { ITEM_BUTTERFLY_LAMP_R, ITEM_GREEN_EYE, ITEM_BUTTERFLY_LAMP_GR },
    { ITEM_BUTTERFLY_LAMP_B, ITEM_GREEN_EYE, ITEM_BUTTERFLY_LAMP_GB },
    { ITEM_BUTTERFLY_LAMP_G, ITEM_RED_EYE, ITEM_BUTTERFLY_LAMP_GR },
    { ITEM_BUTTERFLY_LAMP_B, ITEM_RED_EYE, ITEM_BUTTERFLY_LAMP_RB },
    { ITEM_BUTTERFLY_LAMP_G, ITEM_BLUE_EYE, ITEM_BUTTERFLY_LAMP_GB },
    { ITEM_BUTTERFLY_LAMP_R, ITEM_BLUE_EYE, ITEM_BUTTERFLY_LAMP_RB },
    { ITEM_BUTTERFLY_LAMP_RB, ITEM_GREEN_EYE, ITEM_BUTTERFLY_LAMP_RGB },
    { ITEM_BUTTERFLY_LAMP_GB, ITEM_RED_EYE, ITEM_BUTTERFLY_LAMP_RGB },
    { ITEM_BUTTERFLY_LAMP_GR, ITEM_BLUE_EYE, ITEM_BUTTERFLY_LAMP_RGB },
    { ITEM_ELEGANT_MASK, ITEM_GREEN_GEM, ITEM_ELEGANT_MASK_G },
    { ITEM_ELEGANT_MASK, ITEM_RED_GEM, ITEM_ELEGANT_MASK_R },
    { ITEM_ELEGANT_MASK, ITEM_PURPLE_GEM, ITEM_ELEGANT_MASK_P },
    { ITEM_ELEGANT_MASK_R, ITEM_GREEN_GEM, ITEM_ELEGANT_MASK_GR },
    { ITEM_ELEGANT_MASK_P, ITEM_GREEN_GEM, ITEM_ELEGANT_MASK_GP },
    { ITEM_ELEGANT_MASK_G, ITEM_RED_GEM, ITEM_ELEGANT_MASK_GR },
    { ITEM_ELEGANT_MASK_P, ITEM_RED_GEM, ITEM_ELEGANT_MASK_RP },
    { ITEM_ELEGANT_MASK_G, ITEM_PURPLE_GEM, ITEM_ELEGANT_MASK_GP },
    { ITEM_ELEGANT_MASK_R, ITEM_PURPLE_GEM, ITEM_ELEGANT_MASK_RP },
    { ITEM_ELEGANT_MASK_RP, ITEM_GREEN_GEM, ITEM_ELEGANT_MASK_RGP },
    { ITEM_ELEGANT_MASK_GP, ITEM_RED_GEM, ITEM_ELEGANT_MASK_RGP },
    { ITEM_ELEGANT_MASK_GR, ITEM_PURPLE_GEM, ITEM_ELEGANT_MASK_RGP },
    { ITEM_GOLDEN_LYNX, ITEM_GREEN_STONE_OF_JUDGMENT, ITEM_GOLDEN_LYNX_G },
    { ITEM_GOLDEN_LYNX, ITEM_RED_STONE_OF_FAITH, ITEM_GOLDEN_LYNX_R },
    { ITEM_GOLDEN_LYNX, ITEM_BLUE_STONE_OF_TREASON, ITEM_GOLDEN_LYNX_B },
    { ITEM_GOLDEN_LYNX_R, ITEM_GREEN_STONE_OF_JUDGMENT, ITEM_GOLDEN_LYNX_GR },
    { ITEM_GOLDEN_LYNX_B, ITEM_GREEN_STONE_OF_JUDGMENT, ITEM_GOLDEN_LYNX_GB },
    { ITEM_GOLDEN_LYNX_G, ITEM_RED_STONE_OF_FAITH, ITEM_GOLDEN_LYNX_GR },
    { ITEM_GOLDEN_LYNX_B, ITEM_RED_STONE_OF_FAITH, ITEM_GOLDEN_LYNX_RB },
    { ITEM_GOLDEN_LYNX_G, ITEM_BLUE_STONE_OF_TREASON, ITEM_GOLDEN_LYNX_GB },
    { ITEM_GOLDEN_LYNX_R, ITEM_BLUE_STONE_OF_TREASON, ITEM_GOLDEN_LYNX_RB },
    { ITEM_GOLDEN_LYNX_RB, ITEM_GREEN_STONE_OF_JUDGMENT, ITEM_GOLDEN_LYNX_GRB },
    { ITEM_GOLDEN_LYNX_GB, ITEM_RED_STONE_OF_FAITH, ITEM_GOLDEN_LYNX_GRB },
    { ITEM_GOLDEN_LYNX_GR, ITEM_BLUE_STONE_OF_TREASON, ITEM_GOLDEN_LYNX_GRB },
    { ITEM_EMBLEM_RIGHT, ITEM_EMBLEM_LEFT, ITEM_HEXAGONAL_EMBLEM },
    { ITEM_MOONSTONE_RIGHT, ITEM_MOONSTONE_LEFT, ITEM_BLUE_MOONSTONE },
};

/* The order in which the lists show the items. */
u16 g_item_order[] = {
    ITEM_ATTACHE_CASE_XL, ITEM_ATTACHE_CASE_L, ITEM_ATTACHE_CASE_M, ITEM_TACTICAL_VEST, ITEM_TREASURE_MAP_VILLAGE,
    ITEM_HANDGUN_AMMO, ITEM_SHOTGUN_SHELLS, ITEM_MAGNUM_AMMO, ITEM_RIFLE_AMMO, ITEM_TMP_AMMO, ITEM_MINE_DARTS,
    ITEM_FLASH_GRENADE, ITEM_INCENDIARY_GRENADE, ITEM_HAND_GRENADE, ITEM_COMBAT_KNIFE, ITEM_HANDGUN, ITEM_RED9,
    ITEM_PUNISHER, ITEM_BLACKTAIL, ITEM_MATILDA, ITEM_BROKEN_BUTTERFLY, ITEM_KILLER7, ITEM_HANDCANNON, ITEM_SHOTGUN,
    ITEM_RIOT_GUN, ITEM_STRIKER, ITEM_RIFLE, ITEM_RIFLE_SEMI_AUTO, ITEM_TMP, ITEM_CHICAGO_TYPEWRITER,
    ITEM_MINE_THROWER, ITEM_ROCKET_LAUNCHER, ITEM_PARTS_HANDGUN_SILENCER, ITEM_PARTS_RED9_STOCK,
    ITEM_PARTS_TMP_STOCK, ITEM_PARTS_RIFLE_SCOPE, ITEM_PARTS_SEMI_AUTO_SCOPE, ITEM_PARTS_MINE_SCOPE,
    ITEM_CHICKEN_EGG, ITEM_BROWN_CHICKEN_EGG, ITEM_GOLD_CHICKEN_EGG, ITEM_BLACK_BASS, ITEM_BLACK_BASS_L,
    ITEM_GREEN_HERB, ITEM_RED_HERB, ITEM_YELLOW_HERB, ITEM_GREEN_HERB_X2, ITEM_GREEN_HERB_X3, ITEM_MIXED_HERBS_GR,
    ITEM_MIXED_HERBS_GY, ITEM_MIXED_HERBS_RY, ITEM_MIXED_HERBS_GRY, ITEM_FIRST_AID_SPRAY, ITEM_BOTTLE_CAPS,
    ITEM_SPINEL, ITEM_VELVET_BLUE, ITEM_EMERALD, ITEM_RUBY, ITEM_PEARL_PENDANT, ITEM_DIRTY_PEARL_PENDANT,
    ITEM_BRASS_POCKET_WATCH, ITEM_DIRTY_BRASS_POCKET_WATCH, ITEM_ELEGANT_HEADDRESS, ITEM_ANTIQUE_PIPE,
    ITEM_GOLD_BANGLE_PEARLS, ITEM_AMBER_RING, ITEM_GREEN_CATSEYE, ITEM_RED_CATSEYE, ITEM_YELLOW_CATSEYE,
    ITEM_BEERSTEIN, ITEM_BEERSTEIN_G, ITEM_BEERSTEIN_R, ITEM_BEERSTEIN_Y, ITEM_BEERSTEIN_GR, ITEM_BEERSTEIN_GY,
    ITEM_BEERSTEIN_RY, ITEM_BEERSTEIN_GRY, ITEM_GREEN_EYE, ITEM_RED_EYE, ITEM_BLUE_EYE, ITEM_BUTTERFLY_LAMP,
    ITEM_BUTTERFLY_LAMP_G, ITEM_BUTTERFLY_LAMP_R, ITEM_BUTTERFLY_LAMP_B, ITEM_BUTTERFLY_LAMP_GR,
    ITEM_BUTTERFLY_LAMP_GB, ITEM_BUTTERFLY_LAMP_RB, ITEM_BUTTERFLY_LAMP_RGB, ITEM_GREEN_GEM, ITEM_RED_GEM,
    ITEM_PURPLE_GEM, ITEM_ELEGANT_MASK, ITEM_ELEGANT_MASK_G, ITEM_ELEGANT_MASK_R, ITEM_ELEGANT_MASK_P,
    ITEM_ELEGANT_MASK_GR, ITEM_ELEGANT_MASK_GP, ITEM_ELEGANT_MASK_RP, ITEM_ELEGANT_MASK_RGP, ITEM_GOLD_BANGLE,
    ITEM_ILLUMINADOS_PENDANT, ITEM_STAFF_OF_ROYALTY, ITEM_ELEGANT_CHESSBOARD, ITEM_ELEGANT_PERFUME_BOTTLE,
    ITEM_MIRROR_PEARLS_RUBIES, ITEM_HOURGLASS_GOLD_DECOR, ITEM_CROWN_JEWEL, ITEM_ROYAL_INSIGNIA, ITEM_CROWN,
    ITEM_CROWN_WITH_JEWELS, ITEM_CROWN_WITH_INSIGNIA, ITEM_SALAZAR_FAMILY_CROWN, ITEM_GREEN_STONE_OF_JUDGMENT,
    ITEM_RED_STONE_OF_FAITH, ITEM_BLUE_STONE_OF_TREASON, ITEM_GOLDEN_LYNX, ITEM_GOLDEN_LYNX_G, ITEM_GOLDEN_LYNX_R,
    ITEM_GOLDEN_LYNX_B, ITEM_GOLDEN_LYNX_GR, ITEM_GOLDEN_LYNX_GB, ITEM_GOLDEN_LYNX_RB, ITEM_GOLDEN_LYNX_GRB,
};
int g_item_order_num = sizeof(g_item_order) / sizeof(g_item_order[0]);

/* The first levels of a weapon in Ada's hand. */
WEAPON_LEVEL ada_weapon_level[7] = {
    { ITEM_MAGNUM_AMMO, 1, 1, 1, 1 },
    { ITEM_TMP, 6, 1, 2, 3 },
    { ITEM_RIFLE_SEMI_AUTO, 6, 1, 2, 2 },
    { ITEM_SHOTGUN_ADA, 3, 1, 1, 4 },
    { ITEM_BOWGUN, 1, 1, 1, 1 },
    { ITEM_CHICAGO_TYPEWRITER_ADA, 7, 1, 1, 7 },
    { ITEM_BLACKTAIL, 3, 3, 2, 3 },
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
    mgr->dump(ITEM_ATTACHE_CASE_S);
    mgr->dump(ITEM_ATTACHE_CASE_M);
    mgr->dump(ITEM_ATTACHE_CASE_L);
    mgr->dump(ITEM_ATTACHE_CASE_XL);
    switch (type) {
    case 0:
        mgr->get(ITEM_ATTACHE_CASE_S, 0);
        break;
    case 1:
        mgr->get(ITEM_ATTACHE_CASE_M, 0);
        break;
    case 2:
        mgr->get(ITEM_ATTACHE_CASE_L, 0);
        break;
    case 3:
        mgr->get(ITEM_ATTACHE_CASE_XL, 0);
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
    if (id == ITEM_MINE_THROWER || id == ITEM_MINE_THROWER_SCOPE) {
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
    dump(ITEM_ATTACHE_CASE_S);
    dump(ITEM_ATTACHE_CASE_M);
    dump(ITEM_ATTACHE_CASE_L);
    dump(ITEM_ATTACHE_CASE_XL);
    get(ITEM_ATTACHE_CASE_S, 0);
    get(ITEM_HANDGUN, 1);
    cItem* p = get_item;
    p->x = 2;
    p->y = 1;
    p->rot = 0;
    p->board = 1;
    arm(p);
    if (pG->level < 4) {
        PutInCase(ITEM_SHOTGUN, 1, 0);
        PutInCase(ITEM_FIRST_AID_SPRAY, 1, 0);
        PutInCase(ITEM_HANDGUN_AMMO, 20, 0);
        PutInCase(ITEM_SHOTGUN_SHELLS, 15, 0);
    } else {
        get(ITEM_HANDGUN_AMMO, 20);
        p = get_item;
        p->x = 7;
        p->y = 0;
        p->rot = 0;
        p->board = 1;
        get(ITEM_FIRST_AID_SPRAY, 1);
        p = get_item;
        p->x = 6;
        p->y = 3;
        p->rot = 0;
        p->board = 1;
    }
    if (no) {
        ITEM_LIST list[] = {
            { ITEM_TMP, 1 }, { ITEM_TMP_AMMO, 100 }, { ITEM_TMP_AMMO, 100 }, { ITEM_TMP_AMMO, 100 },
            { ITEM_TMP_AMMO, 100 }, { ITEM_TMP_AMMO, 100 },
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
            { ITEM_PUNISHER, 1 }, { ITEM_TMP, 1 }, { ITEM_RIFLE_SEMI_AUTO, 1 }, { ITEM_PARTS_SEMI_AUTO_SCOPE, 1 },
            { ITEM_HANDGUN_AMMO, 30 }, { ITEM_TMP_AMMO, 50 }, { ITEM_RIFLE_AMMO, 5 }, { ITEM_HAND_GRENADE, 1 },
            { ITEM_FIRST_AID_SPRAY, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(ITEM_PUNISHER);
        p->setPowerLevel(6);
        p->setSpeedLevel(3);
        p->setReloadLevel(2);
        p->setChargeLevel(4);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        p = search(ITEM_TMP);
        p->setPowerLevel(6);
        p->setSpeedLevel(1);
        p->setReloadLevel(2);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        p = search(ITEM_RIFLE_SEMI_AUTO);
        p->setPowerLevel(6);
        p->setSpeedLevel(1);
        p->setReloadLevel(2);
        p->setChargeLevel(2);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        search(ITEM_PARTS_SEMI_AUTO_SCOPE)->weapon_no = searchAt(p);
        search(ITEM_PARTS_SEMI_AUTO_SCOPE)->attached = 1;
        arm(search(ITEM_PUNISHER));
        break;
    }
    case 1: {
        type = changeCase(this, 0);
        ITEM_LIST list[] = {
            { ITEM_BLACKTAIL, 1 }, { ITEM_SHOTGUN_ADA, 1 }, { ITEM_HANDGUN_AMMO, 30 }, { ITEM_SHOTGUN_SHELLS, 15 },
            { ITEM_FIRST_AID_SPRAY, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(ITEM_BLACKTAIL);
        p->setPowerLevel(3);
        p->setSpeedLevel(3);
        p->setReloadLevel(2);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        p = search(ITEM_SHOTGUN_ADA);
        p->setPowerLevel(3);
        p->setSpeedLevel(1);
        p->setReloadLevel(1);
        p->setChargeLevel(4);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        arm(search(ITEM_BLACKTAIL));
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
            { ITEM_BLACKTAIL, 1 }, { ITEM_RIOT_GUN, 1 }, { ITEM_HANDGUN_AMMO, 30 }, { ITEM_SHOTGUN_SHELLS, 10 },
            { ITEM_FIRST_AID_SPRAY, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(ITEM_BLACKTAIL);
        p->setPowerLevel(5);
        p->setSpeedLevel(2);
        p->setReloadLevel(2);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        p = search(ITEM_RIOT_GUN);
        p->setPowerLevel(5);
        p->setSpeedLevel(1);
        p->setReloadLevel(3);
        p->setChargeLevel(4);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        arm(search(ITEM_BLACKTAIL));
        break;
    }
    case 2: {
        type = changeCase(this, 0);
        ITEM_LIST list[] = {
            { ITEM_PUNISHER, 1 }, { ITEM_TMP, 1 }, { ITEM_RIFLE_SEMI_AUTO, 1 }, { ITEM_PARTS_SEMI_AUTO_SCOPE, 1 },
            { ITEM_HANDGUN_AMMO, 30 }, { ITEM_TMP_AMMO, 100 }, { ITEM_RIFLE_AMMO, 5 },
            { ITEM_INCENDIARY_GRENADE, 1 }, { ITEM_INCENDIARY_GRENADE, 1 }, { ITEM_INCENDIARY_GRENADE, 1 },
            { ITEM_FIRST_AID_SPRAY, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(ITEM_PUNISHER);
        p->setPowerLevel(7);
        p->setSpeedLevel(3);
        p->setReloadLevel(2);
        p->setChargeLevel(4);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        p = search(ITEM_TMP);
        p->setPowerLevel(5);
        p->setSpeedLevel(1);
        p->setReloadLevel(2);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        p = search(ITEM_RIFLE_SEMI_AUTO);
        p->setPowerLevel(6);
        p->setSpeedLevel(2);
        p->setReloadLevel(2);
        p->setChargeLevel(2);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        search(ITEM_PARTS_SEMI_AUTO_SCOPE)->weapon_no = searchAt(p);
        search(ITEM_PARTS_SEMI_AUTO_SCOPE)->attached = 1;
        arm(search(ITEM_PUNISHER));
        break;
    }
    case 3: {
        type = changeCase(this, 0);
        ITEM_LIST list[] = {
            { ITEM_CUSTOM_TMP, 1 }, { ITEM_TMP_AMMO, 50 }, { ITEM_HAND_GRENADE, 1 }, { ITEM_HAND_GRENADE, 1 },
            { ITEM_HAND_GRENADE, 1 }, { ITEM_FIRST_AID_SPRAY, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(ITEM_CUSTOM_TMP);
        p->setPowerLevel(5);
        p->setSpeedLevel(1);
        p->setReloadLevel(3);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        arm(search(ITEM_CUSTOM_TMP));
        break;
    }
    case 4: {
        type = changeCase(this, 0);
        ITEM_LIST list[] = {
            { ITEM_KRAUSERS_BOW, 1 }, { ITEM_ARROWS, 20 }, { ITEM_ARROWS, 10 }, { ITEM_FLASH_GRENADE, 1 },
            { ITEM_FLASH_GRENADE, 1 }, { ITEM_FLASH_GRENADE, 1 }, { ITEM_FIRST_AID_SPRAY, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        arm(search(ITEM_KRAUSERS_BOW));
        break;
    }
    case 5: {
        type = changeCase(this, 0);
        ITEM_LIST list[] = {
            { ITEM_HANDGUN, 1 }, { ITEM_KILLER7, 1 }, { ITEM_RIFLE_SEMI_AUTO, 1 },
            { ITEM_PARTS_HANDGUN_SILENCER, 1 }, { ITEM_HAND_GRENADE, 1 }, { ITEM_HAND_GRENADE, 1 },
            { ITEM_HAND_GRENADE, 1 }, { ITEM_HAND_GRENADE, 1 }, { ITEM_FLASH_GRENADE, 1 }, { ITEM_FLASH_GRENADE, 1 },
            { ITEM_FLASH_GRENADE, 1 }, { ITEM_INCENDIARY_GRENADE, 1 }, { ITEM_FIRST_AID_SPRAY, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(ITEM_HANDGUN);
        p->setPowerLevel(7);
        p->setSpeedLevel(3);
        p->setReloadLevel(3);
        p->setChargeLevel(6);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        search(ITEM_PARTS_HANDGUN_SILENCER)->weapon_no = searchAt(p);
        search(ITEM_PARTS_HANDGUN_SILENCER)->attached = 1;
        p = search(ITEM_KILLER7);
        p->setPowerLevel(2);
        p->setSpeedLevel(1);
        p->setReloadLevel(2);
        p->setChargeLevel(2);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        p = search(ITEM_RIFLE_SEMI_AUTO);
        p->setPowerLevel(6);
        p->setSpeedLevel(2);
        p->setReloadLevel(2);
        p->setChargeLevel(6);
        p->bullet_num = WeaponId2ChargeNum(ITEM_RIFLE_SEMI_AUTO, p->chargeLevel());
        arm(search(ITEM_HANDGUN));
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
            { ITEM_HANDGUN, 1 }, { ITEM_SHOTGUN, 1 }, { ITEM_RIFLE, 1 }, { ITEM_TMP, 1 }, { ITEM_HANDGUN_AMMO, 50 },
            { ITEM_SHOTGUN_SHELLS, 10 }, { ITEM_RIFLE_AMMO, 10 }, { ITEM_TMP_AMMO, 100 }, { ITEM_HAND_GRENADE, 1 },
            { ITEM_HAND_GRENADE, 1 }, { ITEM_HAND_GRENADE, 1 }, { ITEM_INCENDIARY_GRENADE, 1 },
            { ITEM_INCENDIARY_GRENADE, 1 }, { ITEM_INCENDIARY_GRENADE, 1 }, { ITEM_FLASH_GRENADE, 1 },
            { ITEM_FLASH_GRENADE, 1 }, { ITEM_FLASH_GRENADE, 1 }, { ITEM_MIXED_HERBS_GRY, 1 },
            { ITEM_FIRST_AID_SPRAY, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        arm(ItemMgr.search(ITEM_HANDGUN));
        pG->money = 0;
        break;
    }
    case 1: {
        type = changeCase(this, 1);
        ITEM_LIST list[] = {
            { ITEM_RED9, 1 }, { ITEM_SHOTGUN, 1 }, { ITEM_RIFLE, 1 }, { ITEM_TMP, 1 }, { ITEM_PARTS_RIFLE_SCOPE, 1 },
            { ITEM_HANDGUN_AMMO, 50 }, { ITEM_SHOTGUN_SHELLS, 10 }, { ITEM_RIFLE_AMMO, 10 }, { ITEM_TMP_AMMO, 100 },
            { ITEM_HAND_GRENADE, 1 }, { ITEM_HAND_GRENADE, 1 }, { ITEM_HAND_GRENADE, 1 },
            { ITEM_INCENDIARY_GRENADE, 1 }, { ITEM_INCENDIARY_GRENADE, 1 }, { ITEM_INCENDIARY_GRENADE, 1 },
            { ITEM_FLASH_GRENADE, 1 }, { ITEM_FLASH_GRENADE, 1 }, { ITEM_FLASH_GRENADE, 1 },
            { ITEM_MIXED_HERBS_GRY, 1 }, { ITEM_MIXED_HERBS_GRY, 1 }, { ITEM_FIRST_AID_SPRAY, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(ITEM_SHOTGUN);
        p->setPowerLevel(3);
        p->setChargeLevel(2);
        p->bullet_num = WeaponId2ChargeNum(ITEM_SHOTGUN, 2);
        p = search(ITEM_RIFLE);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(ITEM_RIFLE, 3);
        search(ITEM_PARTS_RIFLE_SCOPE)->weapon_no = searchAt(p);
        search(ITEM_PARTS_RIFLE_SCOPE)->attached = 1;
        search(ITEM_TMP);
        search(ITEM_RED9);
        arm(ItemMgr.search(ITEM_RED9));
        pG->money = 10000;
        break;
    }
    case 2: {
        type = changeCase(this, 1);
        ITEM_LIST list[] = {
            { ITEM_RED9, 1 }, { ITEM_SHOTGUN, 1 }, { ITEM_RIFLE, 1 }, { ITEM_PARTS_RIFLE_SCOPE, 1 },
            { ITEM_HANDGUN_AMMO, 50 }, { ITEM_SHOTGUN_SHELLS, 10 }, { ITEM_RIFLE_AMMO, 10 }, { ITEM_TMP_AMMO, 100 },
            { ITEM_HAND_GRENADE, 1 }, { ITEM_HAND_GRENADE, 1 }, { ITEM_HAND_GRENADE, 1 },
            { ITEM_INCENDIARY_GRENADE, 1 }, { ITEM_INCENDIARY_GRENADE, 1 }, { ITEM_INCENDIARY_GRENADE, 1 },
            { ITEM_MIXED_HERBS_GRY, 1 }, { ITEM_MIXED_HERBS_GRY, 1 }, { ITEM_MIXED_HERBS_GRY, 1 },
            { ITEM_MIXED_HERBS_GRY, 1 }, { ITEM_MIXED_HERBS_GRY, 1 }, { ITEM_MIXED_HERBS_GRY, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(ITEM_SHOTGUN);
        p->setPowerLevel(3);
        p->setChargeLevel(2);
        p->bullet_num = WeaponId2ChargeNum(ITEM_SHOTGUN, 2);
        p = search(ITEM_RIFLE);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(ITEM_RIFLE, 3);
        search(ITEM_PARTS_RIFLE_SCOPE)->weapon_no = searchAt(p);
        search(ITEM_PARTS_RIFLE_SCOPE)->attached = 1;
        search(ITEM_TMP);
        p = search(ITEM_RED9);
        p->setPowerLevel(3);
        p->setSpeedLevel(2);
        p->setReloadLevel(2);
        p->setChargeLevel(4);
        p->bullet_num = WeaponId2ChargeNum(ITEM_RED9, 4);
        arm(ItemMgr.search(ITEM_RED9));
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
            { ITEM_RED9, 1 }, { ITEM_TMP, 1 }, { ITEM_SHOTGUN, 1 }, { ITEM_RIFLE, 1 }, { ITEM_HANDGUN_AMMO, 50 },
            { ITEM_TMP_AMMO, 100 }, { ITEM_SHOTGUN_SHELLS, 10 }, { ITEM_RIFLE_AMMO, 10 }, { ITEM_HAND_GRENADE, 1 },
            { ITEM_INCENDIARY_GRENADE, 1 }, { ITEM_FLASH_GRENADE, 1 }, { ITEM_GREEN_HERB, 1 },
            { ITEM_MIXED_HERBS_GR, 1 }, { ITEM_PARTS_TMP_STOCK, 1 }, { ITEM_PARTS_RIFLE_SCOPE, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(ITEM_RED9);
        p->setPowerLevel(2);
        p->setSpeedLevel(2);
        p->setReloadLevel(2);
        p->setChargeLevel(2);
        p->bullet_num = WeaponId2ChargeNum(ITEM_RED9, 2);
        p = search(ITEM_TMP);
        p->setPowerLevel(3);
        p->setSpeedLevel(1);
        p->setReloadLevel(3);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(ITEM_TMP, 3);
        search(ITEM_PARTS_TMP_STOCK)->weapon_no = searchAt(p);
        search(ITEM_PARTS_TMP_STOCK)->attached = 1;
        p = search(ITEM_SHOTGUN);
        p->setPowerLevel(3);
        p->setSpeedLevel(1);
        p->setReloadLevel(2);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(ITEM_SHOTGUN, 3);
        p = search(ITEM_RIFLE);
        p->setPowerLevel(3);
        p->setSpeedLevel(1);
        p->setReloadLevel(2);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(ITEM_RIFLE, 3);
        search(ITEM_PARTS_RIFLE_SCOPE)->weapon_no = searchAt(p);
        search(ITEM_PARTS_RIFLE_SCOPE)->attached = 1;
        arm(ItemMgr.search(ITEM_RED9));
        pG->money = 40000;
        break;
    }
    case 1: {
        type = changeCase(this, 2);
        ITEM_LIST list[] = {
            { ITEM_BLACKTAIL, 1 }, { ITEM_RIOT_GUN, 1 }, { ITEM_RIFLE_SEMI_AUTO, 1 }, { ITEM_TMP, 1 },
            { ITEM_BROKEN_BUTTERFLY, 1 }, { ITEM_PARTS_SEMI_AUTO_SCOPE, 1 }, { ITEM_HANDGUN_AMMO, 50 },
            { ITEM_SHOTGUN_SHELLS, 10 }, { ITEM_RIFLE_AMMO, 10 }, { ITEM_TMP_AMMO, 100 }, { ITEM_MAGNUM_AMMO, 10 },
            { ITEM_HAND_GRENADE, 1 }, { ITEM_HAND_GRENADE, 1 }, { ITEM_INCENDIARY_GRENADE, 1 },
            { ITEM_INCENDIARY_GRENADE, 1 }, { ITEM_FLASH_GRENADE, 1 }, { ITEM_FLASH_GRENADE, 1 },
            { ITEM_FIRST_AID_SPRAY, 1 }, { ITEM_GREEN_HERB, 1 }, { ITEM_GREEN_HERB, 1 }, { ITEM_MIXED_HERBS_GRY, 1 },
            { ITEM_MIXED_HERBS_GRY, 1 }, { ITEM_MIXED_HERBS_GRY, 1 }, { ITEM_MIXED_HERBS_GRY, 1 },
            { ITEM_MIXED_HERBS_GRY, 1 }, { ITEM_MIXED_HERBS_GRY, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(ITEM_TMP);
        p->setPowerLevel(5);
        p->setSpeedLevel(1);
        p->setReloadLevel(3);
        p->setChargeLevel(4);
        p->bullet_num = WeaponId2ChargeNum(ITEM_TMP, 4);
        p = search(ITEM_BLACKTAIL);
        p->setPowerLevel(4);
        p->setSpeedLevel(2);
        p->setReloadLevel(2);
        p->setChargeLevel(4);
        p = search(ITEM_RIFLE_SEMI_AUTO);
        p->setPowerLevel(4);
        p->setSpeedLevel(1);
        p->setReloadLevel(2);
        p->setChargeLevel(4);
        p = search(ITEM_RIOT_GUN);
        p->setPowerLevel(4);
        p->setSpeedLevel(1);
        p->setReloadLevel(2);
        p->setChargeLevel(4);
        p->bullet_num = WeaponId2ChargeNum(ITEM_RIOT_GUN, 4);
        p = search(ITEM_BROKEN_BUTTERFLY);
        p->setPowerLevel(3);
        p->setSpeedLevel(1);
        p->setReloadLevel(2);
        p->setChargeLevel(3);
        arm(ItemMgr.search(ITEM_BLACKTAIL));
        pG->money = 20000;
        break;
    }
    case 2: {
        type = changeCase(this, 1);
        ITEM_LIST list[] = {
            { ITEM_SHOTGUN, 1 }, { ITEM_TMP, 1 }, { ITEM_HAND_GRENADE, 1 }, { ITEM_TMP_AMMO, 100 },
            { ITEM_SHOTGUN_SHELLS, 10 }, { ITEM_SHOTGUN_SHELLS, 10 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(ITEM_TMP);
        p->setChargeLevel(2);
        p = search(ITEM_SHOTGUN);
        p->setPowerLevel(1);
        p->setSpeedLevel(1);
        p->setReloadLevel(1);
        p->setChargeLevel(5);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        arm(ItemMgr.search(ITEM_SHOTGUN));
        break;
    }
    case 3: {
        type = changeCase(this, 1);
        ITEM_LIST list[] = {
            { ITEM_HANDGUN, 1 }, { ITEM_RIFLE, 1 }, { ITEM_HAND_GRENADE, 1 }, { ITEM_HANDGUN_AMMO, 50 },
            { ITEM_RIFLE_AMMO, 10 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(ITEM_RIFLE);
        p->setPowerLevel(1);
        p->setSpeedLevel(1);
        p->setReloadLevel(1);
        p->setChargeLevel(5);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        arm(ItemMgr.search(ITEM_HANDGUN));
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
            { ITEM_BLACKTAIL, 1 }, { ITEM_TMP, 1 }, { ITEM_STRIKER, 1 }, { ITEM_BROKEN_BUTTERFLY, 1 },
            { ITEM_RIFLE_SEMI_AUTO, 1 }, { ITEM_HANDGUN_AMMO, 50 }, { ITEM_TMP_AMMO, 100 },
            { ITEM_SHOTGUN_SHELLS, 10 }, { ITEM_MAGNUM_AMMO, 10 }, { ITEM_RIFLE_AMMO, 10 }, { ITEM_HAND_GRENADE, 1 },
            { ITEM_PARTS_TMP_STOCK, 1 }, { ITEM_PARTS_SEMI_AUTO_SCOPE, 1 }, { ITEM_FIRST_AID_SPRAY, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(ITEM_BLACKTAIL);
        p->setPowerLevel(4);
        p->setSpeedLevel(2);
        p->setReloadLevel(3);
        p->setChargeLevel(4);
        p->bullet_num = WeaponId2ChargeNum(ITEM_BLACKTAIL, p->chargeLevel());
        p = search(ITEM_TMP);
        p->setPowerLevel(6);
        p->setSpeedLevel(3);
        p->setReloadLevel(3);
        p->setChargeLevel(6);
        p->bullet_num = WeaponId2ChargeNum(ITEM_TMP, p->chargeLevel());
        search(ITEM_PARTS_TMP_STOCK)->weapon_no = searchAt(p);
        search(ITEM_PARTS_TMP_STOCK)->attached = 1;
        p = search(ITEM_STRIKER);
        p->setPowerLevel(3);
        p->setSpeedLevel(1);
        p->setReloadLevel(2);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(ITEM_STRIKER, p->chargeLevel());
        p = search(ITEM_BROKEN_BUTTERFLY);
        p->setPowerLevel(5);
        p->setSpeedLevel(1);
        p->setReloadLevel(3);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(ITEM_BROKEN_BUTTERFLY, p->chargeLevel());
        p = search(ITEM_RIFLE_SEMI_AUTO);
        p->setPowerLevel(5);
        p->setSpeedLevel(1);
        p->setReloadLevel(3);
        p->setChargeLevel(5);
        p->bullet_num = WeaponId2ChargeNum(ITEM_RIFLE_SEMI_AUTO, p->chargeLevel());
        search(ITEM_PARTS_SEMI_AUTO_SCOPE)->weapon_no = searchAt(p);
        search(ITEM_PARTS_SEMI_AUTO_SCOPE)->attached = 1;
        arm(ItemMgr.search(ITEM_BLACKTAIL));
        pG->money = 40000;
        break;
    }
    case 1: {
        type = changeCase(this, 2);
        ITEM_LIST list[] = {
            { ITEM_BLACKTAIL, 1 }, { ITEM_TMP, 1 }, { ITEM_STRIKER, 1 }, { ITEM_BROKEN_BUTTERFLY, 1 },
            { ITEM_RIFLE_SEMI_AUTO, 1 }, { ITEM_HANDGUN_AMMO, 50 }, { ITEM_TMP_AMMO, 100 },
            { ITEM_SHOTGUN_SHELLS, 10 }, { ITEM_MAGNUM_AMMO, 10 }, { ITEM_RIFLE_AMMO, 10 }, { ITEM_HAND_GRENADE, 1 },
            { ITEM_PARTS_TMP_STOCK, 1 }, { ITEM_PARTS_SEMI_AUTO_SCOPE, 1 }, { ITEM_PARTS_INFRARED_SCOPE, 1 },
            { ITEM_FIRST_AID_SPRAY, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(ITEM_BLACKTAIL);
        p->setPowerLevel(4);
        p->setSpeedLevel(2);
        p->setReloadLevel(3);
        p->setChargeLevel(4);
        p->bullet_num = WeaponId2ChargeNum(ITEM_BLACKTAIL, p->chargeLevel());
        p = search(ITEM_TMP);
        p->setPowerLevel(6);
        p->setSpeedLevel(3);
        p->setReloadLevel(3);
        p->setChargeLevel(6);
        p->bullet_num = WeaponId2ChargeNum(ITEM_TMP, p->chargeLevel());
        search(ITEM_PARTS_TMP_STOCK)->weapon_no = searchAt(p);
        search(ITEM_PARTS_TMP_STOCK)->attached = 1;
        p = search(ITEM_STRIKER);
        p->setPowerLevel(3);
        p->setSpeedLevel(1);
        p->setReloadLevel(2);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(ITEM_STRIKER, p->chargeLevel());
        p = search(ITEM_BROKEN_BUTTERFLY);
        p->setPowerLevel(5);
        p->setSpeedLevel(1);
        p->setReloadLevel(3);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(ITEM_BROKEN_BUTTERFLY, p->chargeLevel());
        p = search(ITEM_RIFLE_SEMI_AUTO);
        p->setPowerLevel(5);
        p->setSpeedLevel(1);
        p->setReloadLevel(3);
        p->setChargeLevel(5);
        p->bullet_num = WeaponId2ChargeNum(ITEM_RIFLE_SEMI_AUTO, p->chargeLevel());
        search(ITEM_PARTS_INFRARED_SCOPE)->weapon_no = searchAt(p);
        search(ITEM_PARTS_INFRARED_SCOPE)->attached = 1;
        arm(ItemMgr.search(ITEM_BLACKTAIL));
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
            { ITEM_SHOTGUN, 1 }, { ITEM_TMP, 1 }, { ITEM_HAND_GRENADE, 1 }, { ITEM_TMP_AMMO, 100 },
            { ITEM_SHOTGUN_SHELLS, 10 }, { ITEM_SHOTGUN_SHELLS, 10 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(ITEM_SHOTGUN);
        p->setReloadLevel(2);
        p->setChargeLevel(4);
        p->bullet_num = WeaponId2ChargeNum(ITEM_SHOTGUN, p->chargeLevel());
        p = search(ITEM_TMP);
        p->setChargeLevel(2);
        p->bullet_num = WeaponId2ChargeNum(ITEM_TMP, p->chargeLevel());
        arm(ItemMgr.search(ITEM_SHOTGUN));
        break;
    }
    case 1: {
        type = changeCase(this, 1);
        ITEM_LIST list[] = {
            { ITEM_HANDGUN, 1 }, { ITEM_RIFLE, 1 }, { ITEM_HAND_GRENADE, 1 }, { ITEM_HANDGUN_AMMO, 50 },
            { ITEM_RIFLE_AMMO, 10 }, { ITEM_RIFLE_AMMO, 10 }, { ITEM_RIFLE_AMMO, 10 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(ITEM_HANDGUN);
        p->setSpeedLevel(3);
        p->setReloadLevel(2);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(ITEM_HANDGUN, p->chargeLevel());
        p = search(ITEM_RIFLE);
        p->setReloadLevel(2);
        p->setChargeLevel(6);
        p->bullet_num = WeaponId2ChargeNum(ITEM_RIFLE, p->chargeLevel());
        arm(ItemMgr.search(ITEM_HANDGUN));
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
            { ITEM_SHOTGUN_SHELLS, 15 }, { ITEM_MAGNUM_AMMO, 10 }, { ITEM_RIFLE_AMMO, 10 }, { ITEM_TMP_AMMO, 100 },
            { ITEM_MINE_DARTS, 5 }, { ITEM_HANDCANNON_AMMO, 10 }, { ITEM_FLASH_GRENADE, 1 },
            { ITEM_INCENDIARY_GRENADE, 1 }, { ITEM_HAND_GRENADE, 1 }, { ITEM_ROCKET_LAUNCHER_SPECIAL, 1 },
            { ITEM_PARTS_INFRARED_SCOPE, 1 }, { ITEM_CHICKEN_EGG, 1 }, { ITEM_BROWN_CHICKEN_EGG, 1 },
            { ITEM_GOLD_CHICKEN_EGG, 1 }, { ITEM_BLACK_BASS, 1 }, { ITEM_BLACK_BASS_L, 1 }, { ITEM_GREEN_HERB, 1 },
            { ITEM_RED_HERB, 1 }, { ITEM_YELLOW_HERB, 1 }, { ITEM_MIXED_HERBS_GR, 1 }, { ITEM_MIXED_HERBS_GY, 1 },
            { ITEM_MIXED_HERBS_RY, 1 }, { ITEM_MIXED_HERBS_GRY, 1 }, { ITEM_GREEN_HERB_X2, 1 },
            { ITEM_GREEN_HERB_X3, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        arm(ItemMgr.search(ITEM_HANDGUN));
        break;
    }
    case 1: {
        type = changeCase(this, 3);
        ITEM_LIST list[] = {
            { ITEM_RED9, 1 }, { ITEM_TMP, 1 }, { ITEM_RIFLE, 1 }, { ITEM_SHOTGUN, 1 }, { ITEM_MINE_THROWER, 1 },
            { ITEM_ROCKET_LAUNCHER, 1 }, { ITEM_PARTS_RIFLE_SCOPE, 1 }, { ITEM_PARTS_MINE_SCOPE, 1 },
            { ITEM_PARTS_RED9_STOCK, 1 }, { ITEM_PARTS_TMP_STOCK, 1 }, { ITEM_HANDGUN_AMMO, 50 },
            { ITEM_MINE_DARTS, 5 }, { ITEM_FIRST_AID_SPRAY, 1 }, { ITEM_HAND_GRENADE, 1 }, { ITEM_HAND_GRENADE, 1 },
            { ITEM_HAND_GRENADE, 1 }, { ITEM_HAND_GRENADE, 1 }, { ITEM_HAND_GRENADE, 1 },
            { ITEM_INCENDIARY_GRENADE, 1 }, { ITEM_INCENDIARY_GRENADE, 1 }, { ITEM_INCENDIARY_GRENADE, 1 },
            { ITEM_INCENDIARY_GRENADE, 1 }, { ITEM_INCENDIARY_GRENADE, 1 }, { ITEM_FLASH_GRENADE, 1 },
            { ITEM_FLASH_GRENADE, 1 }, { ITEM_FLASH_GRENADE, 1 }, { ITEM_FLASH_GRENADE, 1 },
            { ITEM_FLASH_GRENADE, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        arm(ItemMgr.search(ITEM_RED9));
        break;
    }
    case 2: {
        type = changeCase(this, 2);
        ITEM_LIST list[] = {
            { ITEM_STRIKER, 1 }, { ITEM_RIFLE_SEMI_AUTO, 1 }, { ITEM_TMP, 1 }, { ITEM_BLACKTAIL, 1 },
            { ITEM_BROKEN_BUTTERFLY, 1 }, { ITEM_HANDGUN, 1 }, { ITEM_FIRST_AID_SPRAY, 1 },
            { ITEM_FIRST_AID_SPRAY, 1 }, { ITEM_SHOTGUN_SHELLS, 10 }, { ITEM_RIFLE_AMMO, 10 },
            { ITEM_TMP_AMMO, 100 }, { ITEM_HANDGUN_AMMO, 50 }, { ITEM_MAGNUM_AMMO, 10 }, { ITEM_HAND_GRENADE, 1 },
            { ITEM_HAND_GRENADE, 1 }, { ITEM_HAND_GRENADE, 1 }, { ITEM_HAND_GRENADE, 1 }, { ITEM_HAND_GRENADE, 1 },
            { ITEM_INCENDIARY_GRENADE, 1 }, { ITEM_INCENDIARY_GRENADE, 1 }, { ITEM_INCENDIARY_GRENADE, 1 },
            { ITEM_INCENDIARY_GRENADE, 1 }, { ITEM_INCENDIARY_GRENADE, 1 }, { ITEM_FLASH_GRENADE, 1 },
            { ITEM_FLASH_GRENADE, 1 }, { ITEM_FLASH_GRENADE, 1 }, { ITEM_FLASH_GRENADE, 1 },
            { ITEM_FLASH_GRENADE, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        arm(ItemMgr.search(ITEM_HANDGUN));
        break;
    }
    case 3: {
        type = changeCase(this, 1);
        ITEM_LIST list[] = {
            { ITEM_HANDGUN, 1 }, { ITEM_MATILDA, 1 }, { ITEM_FIRST_AID_SPRAY, 1 }, { ITEM_KILLER7, 1 },
            { ITEM_PUNISHER, 1 }, { ITEM_RED9, 1 }, { ITEM_BLACKTAIL, 1 }, { ITEM_BROKEN_BUTTERFLY, 1 },
            { ITEM_HANDCANNON, 1 }, { ITEM_HANDGUN_AMMO, 50 }, { ITEM_MAGNUM_AMMO, 10 },
            { ITEM_HANDCANNON_AMMO, 10 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        arm(ItemMgr.search(ITEM_HANDGUN));
        break;
    }
    case 4: {
        type = changeCase(this, 3);
        ITEM_LIST list[] = {
            { ITEM_TMP, 1 }, { ITEM_CHICAGO_TYPEWRITER, 1 }, { ITEM_SHOTGUN, 1 }, { ITEM_STRIKER, 1 },
            { ITEM_RIOT_GUN, 1 }, { ITEM_RIFLE, 1 }, { ITEM_RIFLE_SEMI_AUTO, 1 }, { ITEM_TMP_AMMO, 100 },
            { ITEM_SHOTGUN_SHELLS, 10 }, { ITEM_RIFLE_AMMO, 10 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        arm(ItemMgr.search(ITEM_TMP));
        break;
    }
    case 5: {
        type = changeCase(this, 3);
        ITEM_LIST list[] = {
            { ITEM_MINE_THROWER, 1 }, { ITEM_ROCKET_LAUNCHER_SPECIAL, 1 }, { ITEM_ROCKET_LAUNCHER, 1 },
            { ITEM_INFINITE_LAUNCHER, 1 }, { ITEM_PRL_412, 1 }, { ITEM_PARTS_MINE_SCOPE, 1 }, { ITEM_MINE_DARTS, 5 },
            { ITEM_MINE_DARTS, 5 }, { ITEM_MINE_DARTS, 5 }, { ITEM_MINE_DARTS, 5 }, { ITEM_MINE_DARTS, 5 },
            { ITEM_MINE_DARTS, 5 }, { ITEM_HAND_GRENADE, 1 }, { ITEM_HAND_GRENADE, 1 }, { ITEM_HAND_GRENADE, 1 },
            { ITEM_INCENDIARY_GRENADE, 1 }, { ITEM_INCENDIARY_GRENADE, 1 }, { ITEM_INCENDIARY_GRENADE, 1 },
            { ITEM_FLASH_GRENADE, 1 }, { ITEM_FLASH_GRENADE, 1 }, { ITEM_FLASH_GRENADE, 1 }, { ITEM_CHICKEN_EGG, 1 },
            { ITEM_CHICKEN_EGG, 1 }, { ITEM_CHICKEN_EGG, 1 }, { ITEM_BROWN_CHICKEN_EGG, 1 },
            { ITEM_BROWN_CHICKEN_EGG, 1 }, { ITEM_BROWN_CHICKEN_EGG, 1 }, { ITEM_GOLD_CHICKEN_EGG, 1 },
            { ITEM_GOLD_CHICKEN_EGG, 1 }, { ITEM_GOLD_CHICKEN_EGG, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(ITEM_MINE_THROWER);
        p->setPowerLevel(3);
        p->setSpeedLevel(1);
        p->setReloadLevel(2);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(ITEM_MINE_THROWER, p->chargeLevel());
        search(ITEM_PARTS_MINE_SCOPE)->weapon_no = searchAt(p);
        search(ITEM_PARTS_MINE_SCOPE)->attached = 1;
        arm(ItemMgr.search(ITEM_MINE_THROWER));
        break;
    }
    case 6: {
        type = changeCase(this, 0);
        ITEM_LIST list[] = {
            { ITEM_HANDGUN_AMMO, 50 }, { ITEM_SHOTGUN_SHELLS, 15 }, { ITEM_TMP_AMMO, 100 }, { ITEM_RIFLE_AMMO, 10 },
            { ITEM_MAGNUM_AMMO, 10 }, { ITEM_HANDGUN_AMMO, 50 }, { ITEM_SHOTGUN_SHELLS, 15 }, { ITEM_TMP_AMMO, 100 },
            { ITEM_RIFLE_AMMO, 10 }, { ITEM_MAGNUM_AMMO, 10 }, { ITEM_HANDGUN_AMMO, 50 },
            { ITEM_SHOTGUN_SHELLS, 15 }, { ITEM_TMP_AMMO, 100 }, { ITEM_RIFLE_AMMO, 10 }, { ITEM_MAGNUM_AMMO, 10 },
            { ITEM_HANDGUN_AMMO, 50 }, { ITEM_SHOTGUN_SHELLS, 15 }, { ITEM_TMP_AMMO, 100 }, { ITEM_RIFLE_AMMO, 10 },
            { ITEM_MAGNUM_AMMO, 10 }, { ITEM_HANDGUN_AMMO, 50 }, { ITEM_SHOTGUN_SHELLS, 15 }, { ITEM_TMP_AMMO, 100 },
            { ITEM_RIFLE_AMMO, 10 }, { ITEM_MAGNUM_AMMO, 10 }, { ITEM_HANDGUN_AMMO, 50 },
            { ITEM_SHOTGUN_SHELLS, 15 }, { ITEM_TMP_AMMO, 100 }, { ITEM_RIFLE_AMMO, 10 }, { ITEM_MAGNUM_AMMO, 10 },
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
            { ITEM_FIRST_AID_SPRAY, 1 }, { ITEM_MIXED_HERBS_GRY, 1 }, { ITEM_MIXED_HERBS_RY, 1 },
            { ITEM_MIXED_HERBS_GY, 1 }, { ITEM_MIXED_HERBS_GR, 1 }, { ITEM_GREEN_HERB_X3, 1 },
            { ITEM_GREEN_HERB_X2, 1 }, { ITEM_YELLOW_HERB, 1 }, { ITEM_RED_HERB, 1 }, { ITEM_GREEN_HERB, 1 },
            { ITEM_FIRST_AID_SPRAY, 1 }, { ITEM_MIXED_HERBS_GRY, 1 }, { ITEM_MIXED_HERBS_RY, 1 },
            { ITEM_MIXED_HERBS_GY, 1 }, { ITEM_MIXED_HERBS_GR, 1 }, { ITEM_GREEN_HERB_X3, 1 },
            { ITEM_GREEN_HERB_X2, 1 }, { ITEM_YELLOW_HERB, 1 }, { ITEM_RED_HERB, 1 }, { ITEM_GREEN_HERB, 1 },
            { ITEM_FIRST_AID_SPRAY, 1 }, { ITEM_MIXED_HERBS_GRY, 1 }, { ITEM_MIXED_HERBS_RY, 1 },
            { ITEM_MIXED_HERBS_GY, 1 }, { ITEM_MIXED_HERBS_GR, 1 }, { ITEM_GREEN_HERB_X3, 1 },
            { ITEM_GREEN_HERB_X2, 1 }, { ITEM_YELLOW_HERB, 1 }, { ITEM_RED_HERB, 1 }, { ITEM_GREEN_HERB, 1 },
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
            { ITEM_HAND_GRENADE, 1 }, { ITEM_HAND_GRENADE, 1 }, { ITEM_HAND_GRENADE, 1 }, { ITEM_HAND_GRENADE, 1 },
            { ITEM_HAND_GRENADE, 1 }, { ITEM_HAND_GRENADE, 1 }, { ITEM_HAND_GRENADE, 1 }, { ITEM_HAND_GRENADE, 1 },
            { ITEM_HAND_GRENADE, 1 }, { ITEM_HAND_GRENADE, 1 }, { ITEM_INCENDIARY_GRENADE, 1 },
            { ITEM_INCENDIARY_GRENADE, 1 }, { ITEM_INCENDIARY_GRENADE, 1 }, { ITEM_INCENDIARY_GRENADE, 1 },
            { ITEM_INCENDIARY_GRENADE, 1 }, { ITEM_INCENDIARY_GRENADE, 1 }, { ITEM_INCENDIARY_GRENADE, 1 },
            { ITEM_INCENDIARY_GRENADE, 1 }, { ITEM_INCENDIARY_GRENADE, 1 }, { ITEM_INCENDIARY_GRENADE, 1 },
            { ITEM_FLASH_GRENADE, 1 }, { ITEM_FLASH_GRENADE, 1 }, { ITEM_FLASH_GRENADE, 1 },
            { ITEM_FLASH_GRENADE, 1 }, { ITEM_FLASH_GRENADE, 1 }, { ITEM_FLASH_GRENADE, 1 },
            { ITEM_FLASH_GRENADE, 1 }, { ITEM_FLASH_GRENADE, 1 }, { ITEM_FLASH_GRENADE, 1 },
            { ITEM_FLASH_GRENADE, 1 },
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
            { ITEM_CHICKEN_EGG, 1 }, { ITEM_CHICKEN_EGG, 1 }, { ITEM_CHICKEN_EGG, 1 }, { ITEM_CHICKEN_EGG, 1 },
            { ITEM_CHICKEN_EGG, 1 }, { ITEM_CHICKEN_EGG, 1 }, { ITEM_CHICKEN_EGG, 1 }, { ITEM_CHICKEN_EGG, 1 },
            { ITEM_CHICKEN_EGG, 1 }, { ITEM_CHICKEN_EGG, 1 }, { ITEM_CHICKEN_EGG, 1 }, { ITEM_CHICKEN_EGG, 1 },
            { ITEM_CHICKEN_EGG, 1 }, { ITEM_CHICKEN_EGG, 1 }, { ITEM_CHICKEN_EGG, 1 }, { ITEM_CHICKEN_EGG, 1 },
            { ITEM_CHICKEN_EGG, 1 }, { ITEM_CHICKEN_EGG, 1 }, { ITEM_CHICKEN_EGG, 1 }, { ITEM_CHICKEN_EGG, 1 },
            { ITEM_BROWN_CHICKEN_EGG, 1 }, { ITEM_BROWN_CHICKEN_EGG, 1 }, { ITEM_BROWN_CHICKEN_EGG, 1 },
            { ITEM_BROWN_CHICKEN_EGG, 1 }, { ITEM_BROWN_CHICKEN_EGG, 1 }, { ITEM_BROWN_CHICKEN_EGG, 1 },
            { ITEM_BROWN_CHICKEN_EGG, 1 }, { ITEM_BROWN_CHICKEN_EGG, 1 }, { ITEM_BROWN_CHICKEN_EGG, 1 },
            { ITEM_BROWN_CHICKEN_EGG, 1 }, { ITEM_BROWN_CHICKEN_EGG, 1 }, { ITEM_BROWN_CHICKEN_EGG, 1 },
            { ITEM_BROWN_CHICKEN_EGG, 1 }, { ITEM_BROWN_CHICKEN_EGG, 1 }, { ITEM_BROWN_CHICKEN_EGG, 1 },
            { ITEM_BROWN_CHICKEN_EGG, 1 }, { ITEM_BROWN_CHICKEN_EGG, 1 }, { ITEM_BROWN_CHICKEN_EGG, 1 },
            { ITEM_BROWN_CHICKEN_EGG, 1 }, { ITEM_BROWN_CHICKEN_EGG, 1 }, { ITEM_GOLD_CHICKEN_EGG, 1 },
            { ITEM_GOLD_CHICKEN_EGG, 1 }, { ITEM_GOLD_CHICKEN_EGG, 1 }, { ITEM_GOLD_CHICKEN_EGG, 1 },
            { ITEM_GOLD_CHICKEN_EGG, 1 }, { ITEM_GOLD_CHICKEN_EGG, 1 }, { ITEM_GOLD_CHICKEN_EGG, 1 },
            { ITEM_GOLD_CHICKEN_EGG, 1 }, { ITEM_GOLD_CHICKEN_EGG, 1 }, { ITEM_GOLD_CHICKEN_EGG, 1 },
            { ITEM_GOLD_CHICKEN_EGG, 1 }, { ITEM_GOLD_CHICKEN_EGG, 1 }, { ITEM_GOLD_CHICKEN_EGG, 1 },
            { ITEM_GOLD_CHICKEN_EGG, 1 }, { ITEM_GOLD_CHICKEN_EGG, 1 }, { ITEM_GOLD_CHICKEN_EGG, 1 },
            { ITEM_GOLD_CHICKEN_EGG, 1 }, { ITEM_GOLD_CHICKEN_EGG, 1 }, { ITEM_GOLD_CHICKEN_EGG, 1 },
            { ITEM_GOLD_CHICKEN_EGG, 1 },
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
            { ITEM_BLACK_BASS_L, 1 }, { ITEM_BLACK_BASS_L, 1 }, { ITEM_BLACK_BASS_L, 1 }, { ITEM_BLACK_BASS, 1 },
            { ITEM_BLACK_BASS, 1 }, { ITEM_BLACK_BASS, 1 }, { ITEM_BLACK_BASS, 1 }, { ITEM_BLACK_BASS, 1 },
            { ITEM_BLACK_BASS, 1 }, { ITEM_BLACK_BASS, 1 }, { ITEM_BLACK_BASS, 1 },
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
            { ITEM_BLACKTAIL, 1 }, { ITEM_TMP, 1 }, { ITEM_RIFLE_SEMI_AUTO, 1 }, { ITEM_SHOTGUN_ADA, 1 },
            { ITEM_CHICAGO_TYPEWRITER_ADA, 1 }, { ITEM_BOWGUN, 1 }, { ITEM_HANDGUN_AMMO, 30 }, { ITEM_TMP_AMMO, 50 },
            { ITEM_RIFLE_AMMO, 5 }, { ITEM_SHOTGUN_SHELLS, 10 }, { ITEM_SHOTGUN_SHELLS, 10 },
            { ITEM_SHOTGUN_SHELLS, 10 }, { ITEM_CHICKEN_EGG, 1 }, { ITEM_HAND_GRENADE, 1 },
            { ITEM_INCENDIARY_GRENADE, 1 }, { ITEM_FLASH_GRENADE, 1 }, { ITEM_FIRST_AID_SPRAY, 1 },
            { ITEM_MIXED_HERBS_GRY, 1 }, { ITEM_MIXED_HERBS_GRY, 1 }, { ITEM_MIXED_HERBS_GRY, 1 },
            { ITEM_MIXED_HERBS_GRY, 1 }, { ITEM_MIXED_HERBS_GRY, 1 }, { ITEM_MIXED_HERBS_GRY, 1 },
            { ITEM_PARTS_SEMI_AUTO_SCOPE, 1 }, { ITEM_BOWGUN_BOLTS, 10 }, { ITEM_BROWN_CHICKEN_EGG, 1 },
            { ITEM_GOLD_CHICKEN_EGG, 1 }, { ITEM_MIXED_HERBS_GRY, 1 }, { ITEM_MIXED_HERBS_GRY, 1 },
            { ITEM_MIXED_HERBS_GRY, 1 },
        };
        int num = sizeof(list) / sizeof(list[0]);
        for (int i = 0; i < num; i++) {
            PutInCase(list[i].id, list[i].num, type);
        }
        p = search(ITEM_BLACKTAIL);
        p->setPowerLevel(3);
        p->setSpeedLevel(3);
        p->setReloadLevel(2);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        p = search(ITEM_TMP);
        p->setPowerLevel(6);
        p->setSpeedLevel(1);
        p->setReloadLevel(2);
        p->setChargeLevel(3);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        p = search(ITEM_RIFLE_SEMI_AUTO);
        p->setPowerLevel(6);
        p->setSpeedLevel(1);
        p->setReloadLevel(2);
        p->setChargeLevel(2);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        search(ITEM_PARTS_SEMI_AUTO_SCOPE)->weapon_no = searchAt(p);
        search(ITEM_PARTS_SEMI_AUTO_SCOPE)->attached = 1;
        p = search(ITEM_SHOTGUN_ADA);
        p->setPowerLevel(3);
        p->setSpeedLevel(1);
        p->setReloadLevel(1);
        p->setChargeLevel(4);
        p->bullet_num = WeaponId2ChargeNum(p->id, p->chargeLevel());
        arm(search(ITEM_BLACKTAIL));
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
        get(ITEM_FILE_PLAYING_MANUAL_1, 1);
        get(ITEM_FILE_INFO_ON_ASHLEY, 1);
        if (pG->pl_type == 1) {
            chara = 1;
            arm(NULL);
        }
    } else if (SYS_CK(SYSTEM_FLAG_00)) {
        set_ada(2, 0);
    } else if (SYS_CK(SYSTEM_FLAG_01)) {
        set_char(pG->pl_type);
    } else if (SYS_CK(SYSTEM_FLAG_13)) {
        set_ada(2, 1);
    }
    pG->wep_no = WeaponId2WeaponNo(ItemMgr.weapon_id);
    pG->wep_type = WeaponId2WeaponType(ItemMgr.weapon_id);
}

void cItemMgr::roomInit()
{
    flagclear();
    use_id = 0xFFFF;
    if (pG->pl_type == 1) {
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
    case ITEM_MATILDA: case ITEM_BOWGUN: case ITEM_PUNISHER: case ITEM_HANDGUN: case ITEM_HANDGUN_SILENCER:
    case ITEM_RED9:
    case ITEM_RED9_STOCK: case ITEM_BLACKTAIL: case ITEM_PRL_412_WITH_PARTS: case ITEM_BROKEN_BUTTERFLY:
    case ITEM_KILLER7: case ITEM_SHOTGUN:
    case ITEM_STRIKER: case ITEM_RIFLE: case ITEM_RIFLE_SEMI_AUTO: case ITEM_TMP: case ITEM_TMP_STOCK:
    case ITEM_CHICAGO_TYPEWRITER:
    case ITEM_MINE_THROWER: case ITEM_HANDCANNON: case ITEM_CUSTOM_TMP: case ITEM_PUNISHER_FREE: case ITEM_PRL_412:
    case ITEM_SHOTGUN_ADA:
    case ITEM_RIFLE_SEMI_AUTO_INFRARED: case ITEM_KRAUSERS_BOW: case ITEM_CHICAGO_TYPEWRITER_ADA:
    case ITEM_RIFLE_SCOPE: case ITEM_RIFLE_SEMI_AUTO_SCOPE: case ITEM_RIOT_GUN:
    case ITEM_RIFLE_INFRARED: case ITEM_MINE_THROWER_SCOPE:
        info->type = ITEM_TYPE_WEAPON;
        info->num = 0;
        info->num_max = 0;
        break;
    case ITEM_HAND_GRENADE: case ITEM_INCENDIARY_GRENADE: case ITEM_FLASH_GRENADE: case ITEM_ROCKET_LAUNCHER_SPECIAL:
    case ITEM_ROCKET_LAUNCHER: case ITEM_COMBAT_KNIFE:
    case ITEM_INFINITE_LAUNCHER:
        info->type = ITEM_TYPE_GRENADE;
        info->num = 1;
        info->num_max = 1;
        break;
    case ITEM_HANDGUN_AMMO:
        info->type = ITEM_TYPE_BULLET;
        info->num = 10;
        info->num_max = 50;
        break;
    case ITEM_MAGNUM_AMMO:
        info->type = ITEM_TYPE_BULLET;
        info->num = 5;
        info->num_max = 10;
        break;
    case ITEM_SHOTGUN_SHELLS:
        info->type = ITEM_TYPE_BULLET;
        info->num = 10;
        if (pG->level < 4) {
            info->num_max = 25;
        } else {
            info->num_max = 15;
        }
        break;
    case ITEM_RIFLE_AMMO:
        info->type = ITEM_TYPE_BULLET;
        info->num = 5;
        if (pG->level < 4) {
            info->num_max = 20;
        } else {
            info->num_max = 10;
        }
        break;
    case ITEM_TMP_AMMO: case ITEM_CHICAGO_TYPEWRITER_AMMO:
        info->type = ITEM_TYPE_BULLET;
        info->num = 50;
        info->num_max = 100;
        break;
    case ITEM_HANDCANNON_AMMO:
        info->type = ITEM_TYPE_BULLET;
        info->num = 10;
        info->num_max = 10;
        break;
    case ITEM_MINE_DARTS:
        info->type = ITEM_TYPE_BULLET;
        info->num = 1;
        if (pG->level < 4) {
            info->num_max = 10;
        } else {
            info->num_max = 5;
        }
        break;
    case ITEM_ARROWS:
        info->type = ITEM_TYPE_BULLET;
        info->num = 5;
        info->num_max = 20;
        break;
    case ITEM_BOWGUN_BOLTS:
        info->type = ITEM_TYPE_BULLET;
        info->num = 5;
        info->num_max = 20;
        break;
    case ITEM_PARTS_PRL_412: case ITEM_PARTS_HANDGUN_SILENCER: case ITEM_PARTS_RED9_STOCK: case ITEM_PARTS_TMP_STOCK:
    case ITEM_PARTS_RIFLE_SCOPE: case ITEM_PARTS_SEMI_AUTO_SCOPE:
    case ITEM_PARTS_MINE_SCOPE: case ITEM_PARTS_INFRARED_SCOPE:
        info->type = ITEM_TYPE_PARTS;
        info->num = 0;
        info->num_max = 0;
        break;
    case ITEM_FIRST_AID_SPRAY: case ITEM_CHICKEN_EGG: case ITEM_BROWN_CHICKEN_EGG: case ITEM_GOLD_CHICKEN_EGG:
        info->type = ITEM_TYPE_RECOVER;
        info->num = 1;
        info->num_max = 1;
        break;
    case ITEM_GREEN_HERB: case ITEM_GREEN_HERB_X2: case ITEM_GREEN_HERB_X3: case ITEM_MIXED_HERBS_GR:
    case ITEM_MIXED_HERBS_GRY: case ITEM_MIXED_HERBS_GY:
    case ITEM_RED_HERB: case ITEM_YELLOW_HERB: case ITEM_BLACK_BASS: case ITEM_BLACK_BASS_L:
    case ITEM_MIXED_HERBS_RY:
        info->type = ITEM_TYPE_RECOVER;
        info->num = 1;
        info->num_max = 1;
        break;
    case ITEM_VELVET_BLUE: case ITEM_SPINEL: case ITEM_GREEN_CATSEYE: case ITEM_RED_CATSEYE:
    case ITEM_YELLOW_CATSEYE: case ITEM_RUBY:
    case ITEM_EMERALD: case ITEM_GREEN_EYE: case ITEM_RED_EYE: case ITEM_BLUE_EYE: case ITEM_GREEN_GEM:
    case ITEM_RED_GEM:
    case ITEM_PURPLE_GEM: case ITEM_GREEN_STONE_OF_JUDGMENT: case ITEM_RED_STONE_OF_FAITH:
    case ITEM_BLUE_STONE_OF_TREASON:
        info->type = ITEM_TYPE_JEWEL;
        info->num = 1;
        info->num_max = 999;
        break;
    case ITEM_PEARL_PENDANT: case ITEM_BRASS_POCKET_WATCH: case ITEM_ELEGANT_HEADDRESS: case ITEM_ANTIQUE_PIPE:
    case ITEM_GOLD_BANGLE_PEARLS: case ITEM_AMBER_RING:
    case ITEM_BEERSTEIN: case ITEM_BEERSTEIN_G: case ITEM_BEERSTEIN_R: case ITEM_BEERSTEIN_Y: case ITEM_BEERSTEIN_GR:
    case ITEM_BEERSTEIN_GY:
    case ITEM_BEERSTEIN_RY: case ITEM_BEERSTEIN_GRY: case ITEM_STAFF_OF_ROYALTY: case ITEM_DIRTY_PEARL_PENDANT:
    case ITEM_DIRTY_BRASS_POCKET_WATCH: case ITEM_GOLD_BANGLE:
    case ITEM_ELEGANT_PERFUME_BOTTLE: case ITEM_MIRROR_PEARLS_RUBIES: case ITEM_ELEGANT_CHESSBOARD:
    case ITEM_HOURGLASS_GOLD_DECOR: case ITEM_ILLUMINADOS_PENDANT: case ITEM_CROWN:
    case ITEM_CROWN_JEWEL: case ITEM_ROYAL_INSIGNIA: case ITEM_CROWN_WITH_JEWELS: case ITEM_CROWN_WITH_INSIGNIA:
    case ITEM_SALAZAR_FAMILY_CROWN: case ITEM_BUTTERFLY_LAMP:
    case ITEM_BUTTERFLY_LAMP_G: case ITEM_BUTTERFLY_LAMP_R: case ITEM_BUTTERFLY_LAMP_B: case ITEM_BUTTERFLY_LAMP_GR:
    case ITEM_BUTTERFLY_LAMP_GB: case ITEM_BUTTERFLY_LAMP_RB:
    case ITEM_BUTTERFLY_LAMP_RGB: case ITEM_ELEGANT_MASK: case ITEM_ELEGANT_MASK_G: case ITEM_ELEGANT_MASK_R:
    case ITEM_ELEGANT_MASK_P: case ITEM_ELEGANT_MASK_GR:
    case ITEM_ELEGANT_MASK_GP: case ITEM_ELEGANT_MASK_RP: case ITEM_ELEGANT_MASK_RGP: case ITEM_GOLDEN_LYNX:
    case ITEM_GOLDEN_LYNX_G: case ITEM_GOLDEN_LYNX_R:
    case ITEM_GOLDEN_LYNX_B: case ITEM_GOLDEN_LYNX_GR: case ITEM_GOLDEN_LYNX_GB: case ITEM_GOLDEN_LYNX_RB:
    case ITEM_GOLDEN_LYNX_GRB:
        info->type = ITEM_TYPE_TREASURE;
        info->num = 1;
        info->num_max = 999;
        break;
    case ITEM_BOTTLE_CAPS:
        info->type = ITEM_TYPE_TREASURE;
        info->num = 1;
        info->num_max = 1;
        break;
    case ITEM_TREASURE_BOX_S:
        info->type = ITEM_TYPE_MONEY;
        info->num = 30;
        info->num_max = 999;
        break;
    case ITEM_TREASURE_BOX_L:
        info->type = ITEM_TYPE_MONEY;
        info->num = 30;
        info->num_max = 999;
        break;
    case ITEM_GOLD_BARS:
        info->type = ITEM_TYPE_MONEY;
        info->num = 5;
        info->num_max = 999;
        break;
    case ITEM_BONUS_TIME:
        info->type = ITEM_TYPE_MONEY;
        info->num = 30;
        info->num_max = 999;
        break;
    case ITEM_BONUS_POINTS:
        info->type = ITEM_TYPE_MONEY;
        info->num = 30;
        info->num_max = 999;
        break;
    case ITEM_FILE_CAPTURE_LUIS_SERA: case ITEM_FILE_TARGET_PRACTICE: case ITEM_FILE_LUIS_MEMO:
    case ITEM_FILE_CASTELLAN_MEMO: case ITEM_FILE_FEMALE_INTRUDER: case ITEM_FILE_BUTLERS_MEMO:
    case ITEM_FILE_SAMPLE_RETRIEVED: case ITEM_FILE_RITUAL_PREPARATION: case ITEM_FILE_LUIS_MEMO_2:
    case ITEM_FILE_PLAYING_MANUAL_1: case ITEM_FILE_INFO_ON_ASHLEY: case ITEM_FILE_PLAYING_MANUAL_2:
    case ITEM_FILE_ALERT_ORDER: case ITEM_FILE_BLUE_MEDALLIONS: case ITEM_FILE_CHIEFS_NOTE:
    case ITEM_FILE_CLOSURE_OF_THE_CHURCH: case ITEM_FILE_ANONYMOUS_LETTER: case ITEM_FILE_PLAYING_MANUAL_3:
    case ITEM_FILE_SERA_AND_THE_3RD_PARTY: case ITEM_FILE_TWO_ROUTES: case ITEM_FILE_VILLAGES_LAST_DEFENSE:
    case ITEM_FILE_LETTER_FROM_ADA: case ITEM_FILE_LUIS_MEMO_3: case ITEM_FILE_PAPER_AIRPLANE:
    case ITEM_FILE_OUR_PLAN: case ITEM_FILE_LUIS_MEMO_4: case ITEM_FILE_KRAUSERS_NOTE: case ITEM_FILE_LUIS_MEMO_5:
    case ITEM_FILE_OUR_MISSION: case ITEM_FILE_FC:
    case ITEM_FILE_FD: case ITEM_FILE_MISSION_DIRECTIVES_1: case ITEM_FILE_MISSION_DIRECTIVES_2:
    case ITEM_FILE_MISSION_DIRECTIVES_3: case ITEM_FILE_MISSION_DIRECTIVES_4: case ITEM_FILE_MISSION_DIRECTIVES_5:
        info->type = ITEM_TYPE_FILE;
        info->num = 1;
        info->num_max = 1;
        break;
    case ITEM_TREASURE_MAP_CASTLE: case ITEM_TREASURE_MAP_ISLAND: case ITEM_ATTACHE_CASE_S: case ITEM_ATTACHE_CASE_M:
    case ITEM_ATTACHE_CASE_L: case ITEM_ATTACHE_CASE_XL:
    case ITEM_TREASURE_MAP_VILLAGE: case ITEM_TACTICAL_VEST: case ITEM_TREASURE_MAP_MISSION_1:
    case ITEM_TREASURE_MAP_MISSION_2: case ITEM_TREASURE_MAP_MISSION_3: case ITEM_TREASURE_MAP_MISSION_4:
    case ITEM_TREASURE_MAP_MISSION_5:
        info->type = ITEM_TYPE_OUTFIT;
        info->num = 1;
        info->num_max = 1;
        break;
    case ITEM_CAP_LEON_ROCKET_LAUNCHER: case ITEM_CAP_LEON_SHOTGUN: case ITEM_CAP_LEON_HANDGUN:
    case ITEM_CAP_ASHLEY_GRAHAM: case ITEM_CAP_LUIS_SERA: case ITEM_CAP_DON_JOSE:
    case ITEM_CAP_DON_DIEGO: case ITEM_CAP_DON_ESTEBAN: case ITEM_CAP_DON_MANUEL: case ITEM_CAP_DR_SALVADOR:
    case ITEM_CAP_MERCHANT: case ITEM_CAP_ZEALOT_SCYTHE:
    case ITEM_CAP_ZEALOT_SHIELD: case ITEM_CAP_ZEALOT_BOWGUN: case ITEM_CAP_LEADER_ZEALOT:
    case ITEM_CAP_SOLDIER_DYNAMITE: case ITEM_CAP_SOLDIER_STUN_ROD: case ITEM_CAP_SOLDIER_HAMMER:
    case ITEM_CAP_ISABEL: case ITEM_CAP_MARIA: case ITEM_CAP_ADA_WONG: case ITEM_CAP_BELLA_SISTERS:
    case ITEM_CAP_DON_PEDRO: case ITEM_CAP_JJ:
        info->type = ITEM_TYPE_CAP;
        info->num = 1;
        info->num_max = 1;
        break;
    case ITEM_PLAGA_SAMPLE:
        info->type = ITEM_TYPE_SAMPLE;
        info->num = 1;
        info->num_max = 1;
        break;
    default:
        info->type = ITEM_TYPE_KEY;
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
        case ITEM_PUNISHER_FREE:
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
        case ITEM_CHICAGO_TYPEWRITER:
            p->level = 0x6006;
            break;
        default:
            p->level = 0;
            break;
        }
        if (SYS_CK(SYSTEM_FLAG_13)) {
            switch (id) {
            case ITEM_TMP:
                no = 1;
                break;
            case ITEM_RIFLE_SEMI_AUTO:
                no = 2;
                break;
            case ITEM_SHOTGUN_ADA:
                no = 3;
                break;
            case ITEM_CHICAGO_TYPEWRITER_ADA:
                no = 5;
                break;
            case ITEM_BLACKTAIL:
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
                case ITEM_TYPE_JEWEL:
                    treasure_num++;
                    break;
                case ITEM_TYPE_0:
                case ITEM_TYPE_KEY:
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
                case ITEM_TYPE_JEWEL:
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
    case ITEM_TREASURE_BOX_S:
        if (num == 0) {
            return moneyUp(300);
        }
        return moneyUp(num * 10);
    case ITEM_TREASURE_BOX_L:
        if (num == 0) {
            return moneyUp(3000);
        }
        return moneyUp(num * 100);
    case ITEM_GOLD_BARS:
        if (num != 0) {
            return moneyUp(num * 1000);
        }
        return moneyUp(5000);
    case ITEM_BONUS_TIME:
        add_time = num;
        MercSysSetAddTime(num);
        pG->add_time = add_time;
        return 1;
    case ITEM_BONUS_POINTS:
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
    case ITEM_TYPE_JEWEL:
    case ITEM_TYPE_CAP:
        p = item;
        for (int i = 0; i < item_num; i++, p++) {
            if (p->isOwner(chara) && id == p->id) {
                if (num == 0) {
                    num = itemNum(id);
                }
                switch (itemType(id)) {
                case ITEM_TYPE_TREASURE:
                case ITEM_TYPE_JEWEL:
                    if (p->num + num <= itemNumMax(p->id)) {
                        p->num += num;
                        return 1;
                    }
                    p->num = itemNumMax(p->id);
                    return 1;
                case ITEM_TYPE_FILE:
                case ITEM_TYPE_CAP:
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
    case ITEM_MIXED_HERBS_GRY:
    case ITEM_MIXED_HERBS_GY:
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
        } else if (pG->pl_type == 1) {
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
        case ITEM_MIXED_HERBS_GY:
            num = 600;
            break;
        case ITEM_MIXED_HERBS_GRY:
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
    case ITEM_CHICKEN_EGG:
        if (lifeUp(400)) {
            p->num--;
        } else {
            return 0;
        }
        break;
    case ITEM_BROWN_CHICKEN_EGG:
        if (lifeUp(800)) {
            p->num--;
        } else {
            return 0;
        }
        break;
    case ITEM_GOLD_CHICKEN_EGG:
        if (lifeUp(2400)) {
            p->num--;
        } else {
            return 0;
        }
        break;
    case ITEM_FIRST_AID_SPRAY:
        if (lifeUp(2400)) {
            p->num--;
        } else {
            return 0;
        }
        break;
    case ITEM_BLACK_BASS:
        if (lifeUp(900)) {
            p->num--;
        } else {
            return 0;
        }
        break;
    case ITEM_BLACK_BASS_L:
        if (lifeUp(2400)) {
            p->num--;
        } else {
            return 0;
        }
        break;
    case ITEM_GREEN_HERB:
        if (lifeUp(600)) {
            p->num--;
        } else {
            return 0;
        }
        break;
    case ITEM_GREEN_HERB_X2:
        if (lifeUp(1300)) {
            p->num--;
        } else {
            return 0;
        }
        break;
    case ITEM_GREEN_HERB_X3:
        if (lifeUp(2400)) {
            p->num--;
        } else {
            return 0;
        }
        break;
    case ITEM_MIXED_HERBS_GR:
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
            if (p->id != ITEM_FREEZER_CARD_KEY && p->id != ITEM_WASTE_DISPOSAL_CARD_KEY) {
                p->num--;
            }
        } else {
            return 0;
        }
        break;
    case ITEM_HAND_GRENADE:
    case ITEM_INCENDIARY_GRENADE:
    case ITEM_FLASH_GRENADE:
    case ITEM_ROCKET_LAUNCHER_SPECIAL:
    case ITEM_ROCKET_LAUNCHER:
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
    if (itemType(p->id) == ITEM_TYPE_WEAPON || p->id == ITEM_INFINITE_LAUNCHER) {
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
    u8 next;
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
        level = p0->chargeLevel();
        if (itemType(p1->id) == ITEM_TYPE_BULLET) {
            if (!reload) {
                ret = 0;
                goto end;
            }
            int type = p0->bulletType();
            if (id1 == WeaponId2BulletId(id0, type)) {
                ret = bulletCharge(p0, p1, WeaponId2ChargeNum(id0, level));
            } else {
                next = type == 0;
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
                        pG->bullet_type = p0->bulletType();
                    }
                    ret = 1;
                }
            }
        } else if (itemType(p1->id) == ITEM_TYPE_PARTS) {
            ret = partsCombine(p0, p1);
        }
    } else if (itemType(p1->id) == ITEM_TYPE_WEAPON) {
        level = p1->chargeLevel();
        if (itemType(p0->id) == ITEM_TYPE_BULLET) {
            if (!reload) {
                ret = 0;
                goto end;
            }
            int type = p1->bulletType();
            if (id0 == WeaponId2BulletId(id1, type)) {
                ret = bulletCharge(p1, p0, WeaponId2ChargeNum(id1, level));
            } else {
                next = type == 0;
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
                        pG->bullet_type = p1->bulletType();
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
    return ITEM_NO_WEAPON;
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
            pG->power_level = p->powerLevel() - 1;
            pG->speed_level = p->speedLevel() - 1;
            pG->reload_level = p->reloadLevel() - 1;
            pG->charge_level = p->chargeLevel() - 1;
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
    if (id == ITEM_KRAUSERS_BOW) {
        return 0;
    }
    if (id == ITEM_BOWGUN) {
        return 0;
    }
    if (WeaponId2ChargeNum(id, p->chargeLevel()) == 0x8000) {
        return 1;
    }
    if (p->bullet_num < WeaponId2ChargeNum(id, p->chargeLevel())) {
        if (search(WeaponId2BulletId(id, p->bullet_type))) {
            ret = 1;
        } else if (change && (p->id == ITEM_MINE_THROWER || p->id == ITEM_MINE_THROWER_SCOPE)) {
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
        if (change && (p->id == ITEM_MINE_THROWER || p->id == ITEM_MINE_THROWER_SCOPE) && ItemMgr.bulletNum() == 0 && ItemMgr.num(id) == 0) {
            p->bullet_type = p->bulletType() == 0;
            id = WeaponId2BulletId(p->id, p->bullet_type);
            if (p == equip) {
                pG->bullet_type = p->bulletType();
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
            if (equip != NULL && equip->id != ITEM_INFINITE_LAUNCHER) {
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
    if (p->id == ITEM_INFINITE_LAUNCHER) {
        return 1;
    }
    if (WeaponId2ChargeNum(p->id, p->chargeLevel()) == 0x8000) {
        return 1;
    }
    switch (itemType(p->id)) {
    case ITEM_TYPE_WEAPON:
        if (p->id == ITEM_KRAUSERS_BOW) {
            return dump(ITEM_ARROWS);
        }
        if (p->id == ITEM_BOWGUN) {
            return dump(ITEM_BOWGUN_BOLTS);
        }
        if (p->bullet_num != 0) {
            p->bullet_num--;
            return 1;
        }
        return 0;
    case ITEM_TYPE_GRENADE:
    case ITEM_TYPE_RECOVER:
        if (p->id == ITEM_ROCKET_LAUNCHER_SPECIAL || p->id == ITEM_ROCKET_LAUNCHER) {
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

    if (id == ITEM_INFINITE_LAUNCHER) {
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
        case ITEM_KRAUSERS_BOW:
            ret = num(ITEM_ARROWS);
            break;
        case ITEM_BOWGUN:
            ret = num(ITEM_BOWGUN_BOLTS);
            break;
        case ITEM_CHICAGO_TYPEWRITER:
        case ITEM_HANDCANNON:
        case ITEM_CHICAGO_TYPEWRITER_ADA:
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
        case ITEM_CHICKEN_EGG:
        case ITEM_BROWN_CHICKEN_EGG:
        case ITEM_GOLD_CHICKEN_EGG:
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
            case ITEM_TYPE_JEWEL: {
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
