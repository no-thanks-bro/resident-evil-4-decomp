/* Shows an item in the middle of the screen, where it can be turned. */
#include "examine.h"
#include "eff_sys.h"
#include "est.h"
#include "light.h"
#include "filter.h"
#include "filter0d.h"
#include "global.h"
#include "id_sys.h"
#include "item.h"
#include "main.h"
#include "main_sub.h"
#include "math.h"
#include "model.h"
#include "new.h"
#include "pad.h"
#include "ps2mtx.h"
#include "ps2otw.h"
#include "ps2trans.h"
#include "sscrn.h"
#include "vu0math.h"

#define EXAMINE_EFF 0xD5   /* the effects of the items */
#define EXAMINE_EFF_ID 0xA001
#define EXAMINE_EFF_KIND 0x3B

static EXAMINE_DATA examine_tbl[] = {
    { ITEM_MAGNUM_AMMO, { 6e+01f, 0.0f, 0.0f }, 1.1f, 4, { 0, 0 } },
    { ITEM_HAND_GRENADE, { 0.0f, 0.0f, 2e+01f }, 1.1f, 4, { 0, 0 } },
    { ITEM_INCENDIARY_GRENADE, { 0.0f, 0.0f, 2e+01f }, 1.1f, 4, { 0, 0 } },
    { ITEM_MATILDA, { 0.0f, 0.0f, 4.0f }, 2.2f, 2, { 0, 0 } },
    { ITEM_HANDGUN_AMMO, { 6e+01f, 0.0f, 0.0f }, 1.0f, 4, { 0, 0 } },
    { ITEM_FIRST_AID_SPRAY, { 0.0f, 0.0f, 4e+01f }, 1.1f, 4, { 0, 0 } },
    { ITEM_GREEN_HERB, { 3e+01f, 0.0f, 0.0f }, 1.7f, 4, { 1, 0 } },
    { ITEM_RIFLE_AMMO, { 6e+01f, 0.0f, 0.0f }, 1.2f, 4, { 0, 0 } },
    { ITEM_CHICKEN_EGG, { 0.0f, 0.0f, 3e+01f }, 0.8f, 0, { 0, 0 } },
    { ITEM_BROWN_CHICKEN_EGG, { 0.0f, 0.0f, 3e+01f }, 0.8f, 0, { 0, 0 } },
    { ITEM_GOLD_CHICKEN_EGG, { 0.0f, 0.0f, 3e+01f }, 0.8f, 0, { 0, 0 } },
    { ITEM_0B, { 1e+01f, 0.0f, 0.0f }, 1.0f, 4, { 1, 1 } },
    { ITEM_PLAGA_SAMPLE, { -3e+01f, 0.0f, 0.0f }, 1.2f, 4, { 0, 0 } },
    { ITEM_KRAUSERS_KNIFE, { -2e+01f, 0.0f, 2e+01f }, 1.7f, 4, { 0, 0 } },
    { ITEM_FLASH_GRENADE, { 0.0f, 0.0f, 2e+01f }, 1.1f, 4, { 0, 0 } },
    { ITEM_SALAZAR_FAMILY_INSIGNIA, { 6e+01f, 0.0f, 0.0f }, 1.5f, 4, { 0, 0 } },
    { ITEM_BOWGUN, { -15.0f, 0.0f, -15.0f }, 2.4f, 2, { 0, 0 } },
    { ITEM_BOWGUN_BOLTS, { -15.0f, 0.0f, -25.0f }, 2.0f, 4, { 0, 0 } },
    { ITEM_GREEN_HERB_X2, { 0.0f, 0.0f, 0.0f }, 1.2f, 1, { 0, 0 } },
    { ITEM_GREEN_HERB_X3, { 0.0f, 0.0f, 0.0f }, 1.2f, 1, { 0, 0 } },
    { ITEM_MIXED_HERBS_GR, { 0.0f, 0.0f, 0.0f }, 1.2f, 1, { 0, 0 } },
    { ITEM_MIXED_HERBS_GRY, { 0.0f, 0.0f, 0.0f }, 1.2f, 1, { 0, 0 } },
    { ITEM_MIXED_HERBS_GY, { 0.0f, 0.0f, 0.0f }, 1.2f, 1, { 0, 0 } },
    { ITEM_ROCKET_LAUNCHER_SPECIAL, { 0.0f, 0.0f, 5.0f }, 2.5f, 2, { 0, 0 } },
    { ITEM_SHOTGUN_SHELLS, { 6e+01f, 0.0f, 0.0f }, 1.1f, 4, { 0, 0 } },
    { ITEM_RED_HERB, { 3e+01f, 0.0f, 0.0f }, 1.7f, 4, { 1, 0 } },
    { ITEM_HANDCANNON_AMMO, { 5e+01f, 0.0f, 0.0f }, 1.3f, 4, { 0, 0 } },
    { ITEM_HOURGLASS, { 3e+01f, 0.0f, 0.0f }, 1.3f, 4, { 0, 0 } },
    { ITEM_YELLOW_HERB, { 3e+01f, 0.0f, 0.0f }, 1.7f, 4, { 1, 0 } },
    { ITEM_STONE_TABLET, { 5e+01f, 0.0f, 0.0f }, 1.3f, 4, { 0, 0 } },
    { ITEM_LION_ORNAMENT, { -2e+01f, 0.0f, 0.0f }, 1.4f, 4, { 0, 0 } },
    { ITEM_GOAT_ORNAMENT, { -2e+01f, 0.0f, 0.0f }, 1.4f, 4, { 0, 0 } },
    { ITEM_TMP_AMMO, { 6e+01f, 0.0f, 0.0f }, 1.2f, 4, { 0, 0 } },
    { ITEM_PUNISHER, { -3e+01f, 0.0f, -2e+01f }, 1.4f, 0, { 0, 0 } },
    { ITEM_PARTS_PRL_412, { -3e+01f, 0.0f, -14.0f }, 1.8f, 0, { 0, 0 } },
    { ITEM_HANDGUN, { -3e+01f, 0.0f, -2e+01f }, 1.5f, 0, { 0, 0 } },
    { ITEM_HANDGUN_SILENCER, { -3e+01f, 0.0f, -14.0f }, 1.8f, 0, { 0, 0 } },
    { ITEM_RED9, { -3e+01f, 0.0f, -14.0f }, 1.8f, 0, { 0, 0 } },
    { ITEM_RED9_STOCK, { 0.0f, 0.0f, 0.0f }, 2.3f, 2, { 0, 0 } },
    { ITEM_BLACKTAIL, { -3e+01f, 0.0f, -14.0f }, 1.5f, 0, { 0, 0 } },
    { ITEM_PRL_412_WITH_PARTS, { 0.0f, 0.0f, -8.0f }, 1.8f, 0, { 0, 0 } },
    { ITEM_BROKEN_BUTTERFLY, { 7e+01f, 0.0f, 2e+01f }, 2.1f, 4, { 0, 0 } },
    { ITEM_KILLER7, { 7e+01f, 0.0f, 2e+01f }, 1.5f, 4, { 0, 0 } },
    { ITEM_KILLER7_SILENCER, { 7e+01f, 0.0f, 14.0f }, 1.8f, 4, { 0, 0 } },
    { ITEM_SHOTGUN, { -3e+01f, 0.0f, 4.0f }, 2.4f, 2, { 0, 0 } },
    { ITEM_STRIKER, { 0.0f, 0.0f, 5.0f }, 2.1f, 2, { 0, 0 } },
    { ITEM_RIFLE, { 0.0f, 0.0f, -5.0f }, 2.4f, 2, { 0, 0 } },
    { ITEM_RIFLE_SEMI_AUTO, { 3e+01f, 0.0f, -5.0f }, 2.4f, 2, { 0, 0 } },
    { ITEM_TMP, { -3e+01f, 0.0f, 12.0f }, 1.6f, 4, { 0, 0 } },
    { ITEM_ACTIVATION_KEY_BLUE, { -3e+01f, 0.0f, 12.0f }, 2.0f, 4, { 0, 0 } },
    { ITEM_TMP_STOCK, { -25.0f, 0.0f, 12.0f }, 2.0f, 4, { 0, 0 } },
    { ITEM_ACTIVATION_KEY_RED, { -3e+01f, 0.0f, 12.0f }, 1.8f, 4, { 0, 0 } },
    { ITEM_CHICAGO_TYPEWRITER, { -3e+01f, 0.0f, -1e+01f }, 2.4f, 2, { 0, 0 } },
    { ITEM_ROCKET_LAUNCHER, { 0.0f, 0.0f, 5.0f }, 2.5f, 2, { 0, 0 } },
    { ITEM_MINE_THROWER, { 0.0f, 0.0f, 0.0f }, 2.2f, 2, { 0, 0 } },
    { ITEM_HANDCANNON, { -3e+01f, 0.0f, -14.0f }, 2.0f, 0, { 0, 0 } },
    { ITEM_COMBAT_KNIFE, { -2e+01f, 0.0f, 2e+01f }, 1.7f, 4, { 0, 0 } },
    { ITEM_SERPENT_ORNAMENT, { -2e+01f, 0.0f, 0.0f }, 1.4f, 4, { 0, 0 } },
    { ITEM_MOONSTONE_RIGHT, { 7e+01f, -3e+01f, 0.0f }, 1.25f, 4, { 0, 0 } },
    { ITEM_INSIGNIA_KEY, { 6e+01f, 0.0f, 2e+01f }, 1.3f, 4, { 0, 0 } },
    { ITEM_ROUND_INSIGNIA, { -1e+01f, 0.0f, 0.0f }, 1.4f, 4, { 0, 0 } },
    { ITEM_FALSE_EYE, { 0.0f, 0.0f, 0.0f }, 0.8f, 4, { 0, 0 } },
    { ITEM_CUSTOM_TMP, { 15.0f, 0.0f, 7.0f }, 2.3f, 4, { 0, 0 } },
    { ITEM_PARTS_HANDGUN_SILENCER, { 0.0f, 0.0f, 0.0f }, 1.4f, 2, { 0, 0 } },
    { ITEM_PUNISHER_FREE, { 0.0f, 0.0f, 0.0f }, 1.4f, 4, { 0, 0 } },
    { ITEM_PRL_412, { 15.0f, 0.0f, 0.0f }, 2.2f, 4, { 1, 1 } },
    { ITEM_PARTS_RED9_STOCK, { 0.0f, 0.0f, 0.0f }, 1.4f, 4, { 0, 0 } },
    { ITEM_PARTS_TMP_STOCK, { 0.0f, 0.0f, 0.0f }, 1.4f, 2, { 0, 0 } },
    { ITEM_PARTS_RIFLE_SCOPE, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 0, 0 } },
    { ITEM_PARTS_SEMI_AUTO_SCOPE, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 0, 0 } },
    { ITEM_MINE_DARTS, { 35.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { ITEM_SHOTGUN_ADA, { 15.0f, -5.0f, -5.0f }, 2.0f, 2, { 1, 1 } },
    { ITEM_RIFLE_SEMI_AUTO_INFRARED, { 3e+01f, 0.0f, -5.0f }, 2.4f, 2, { 0, 0 } },
    { ITEM_KRAUSERS_BOW, { 65.0f, 0.0f, 0.0f }, 1.8f, 2, { 0, 0 } },
    { ITEM_CHICAGO_TYPEWRITER_ADA, { -3e+01f, 0.0f, -1e+01f }, 2.4f, 2, { 0, 0 } },
    { ITEM_VELVET_BLUE, { 1e+01f, 0.0f, 0.0f }, 1.3f, 3, { 0, 0 } },
    { ITEM_SPINEL, { 8e+01f, 0.0f, 0.0f }, 0.8f, 3, { 0, 0 } },
    { ITEM_PEARL_PENDANT, { 4e+01f, 0.0f, 0.0f }, 1.6f, 4, { 0, 0 } },
    { ITEM_BRASS_POCKET_WATCH, { 35.0f, 0.0f, 0.0f }, 1.9f, 4, { 0, 0 } },
    { ITEM_ELEGANT_HEADDRESS, { 3e+01f, 0.0f, 0.0f }, 1.6f, 4, { 0, 0 } },
    { ITEM_ANTIQUE_PIPE, { 9e+01f, 0.0f, 0.0f }, 1.7f, 4, { 0, 0 } },
    { ITEM_GOLD_BANGLE_PEARLS, { -3e+01f, 0.0f, 0.0f }, 1.3f, 4, { 0, 0 } },
    { ITEM_AMBER_RING, { -2e+01f, 0.0f, 0.0f }, 1.3f, 4, { 0, 0 } },
    { ITEM_BEERSTEIN, { 5.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { ITEM_GREEN_CATSEYE, { 9e+01f, 0.0f, 6e+01f }, 0.8f, 0, { 0, 0 } },
    { ITEM_RED_CATSEYE, { 9e+01f, 0.0f, 6e+01f }, 0.8f, 0, { 0, 0 } },
    { ITEM_YELLOW_CATSEYE, { 9e+01f, 0.0f, 6e+01f }, 0.8f, 0, { 0, 0 } },
    { ITEM_BEERSTEIN_G, { 5.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { ITEM_BEERSTEIN_R, { 5.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { ITEM_BEERSTEIN_Y, { 5.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { ITEM_BEERSTEIN_GR, { 5.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { ITEM_BEERSTEIN_GY, { 5.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { ITEM_BEERSTEIN_RY, { 5.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { ITEM_BEERSTEIN_GRY, { 5.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { ITEM_MOONSTONE_LEFT, { 7e+01f, -3e+01f, 0.0f }, 1.3f, 4, { 0, 0 } },
    { ITEM_CHICAGO_TYPEWRITER_AMMO, { 5e+01f, 0.0f, 0.0f }, 1.4f, 4, { 0, 0 } },
    { ITEM_RIFLE_SCOPE, { 0.0f, 0.0f, -5.0f }, 2.4f, 2, { 0, 0 } },
    { ITEM_RIFLE_SEMI_AUTO_SCOPE, { 3e+01f, 0.0f, -5.0f }, 2.4f, 2, { 0, 0 } },
    { ITEM_INFINITE_LAUNCHER, { 0.0f, 0.0f, 5.0f }, 2.5f, 2, { 0, 0 } },
    { ITEM_KINGS_GRAIL, { 15.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { ITEM_QUEENS_GRAIL, { 15.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { ITEM_STAFF_OF_ROYALTY, { 0.0f, 5e+01f, -65.0f }, 2.0f, 4, { 0, 0 } },
    { ITEM_GOLD_BARS, { 1.2e+02f, -4e+01f, -1.2e+02f }, 1.25f, 4, { 0, 0 } },
    { ITEM_ARROWS, { 0.0f, 0.0f, -2e+01f }, 1.8f, 4, { 0, 0 } },
    { ITEM_BONUS_TIME, { -3e+01f, 0.0f, 0.0f }, 1.3f, 4, { 0, 0 } },
    { ITEM_EMERGENCY_LOCK_CARD_KEY, { -3e+01f, -3e+01f, 0.0f }, 1.2f, 4, { 0, 0 } },
    { ITEM_BONUS_POINTS, { -3e+01f, 0.0f, 0.0f }, 1.3f, 4, { 0, 0 } },
    { ITEM_GREEN_CATSEYE_76, { 9e+01f, 0.0f, 6e+01f }, 0.8f, 0, { 0, 0 } },
    { ITEM_RUBY, { 8e+01f, 0.0f, 0.0f }, 0.9f, 4, { 0, 0 } },
    { ITEM_TREASURE_BOX_S, { 2e+01f, 0.0f, 0.0f }, 1.1f, 4, { 0, 0 } },
    { ITEM_TREASURE_BOX_L, { 3e+01f, 0.0f, 0.0f }, 1.4f, 4, { 0, 0 } },
    { ITEM_BLUE_MOONSTONE, { 7e+01f, -3e+01f, 0.0f }, 1.45f, 4, { 0, 0 } },
    { ITEM_KEY_TO_THE_MINE, { 9e+01f, -3e+01f, -6e+01f }, 1.3f, 4, { 0, 0 } },
    { ITEM_GOLDEN_SWORD, { -1.8e+02f, 3e+01f, 1.1e+02f }, 2.3f, 4, { 0, 0 } },
    { ITEM_IRON_KEY, { 9e+01f, 3e+01f, 6e+01f }, 1.3f, 4, { 0, 0 } },
    { ITEM_STONE_OF_SACRIFICE, { 6e+01f, -3e+01f, 0.0f }, 1.6f, 4, { 0, 0 } },
    { ITEM_STORAGE_ROOM_CARD_KEY, { -3e+01f, -3e+01f, 0.0f }, 1.2f, 4, { 0, 0 } },
    { ITEM_FREEZER_CARD_KEY, { -3e+01f, -3e+01f, 0.0f }, 1.2f, 4, { 0, 0 } },
    { ITEM_HOLY_BEAST_PANTHER, { -2e+01f, 0.0f, 0.0f }, 1.4f, 4, { 0, 0 } },
    { ITEM_HOLY_BEAST_SERPENT, { -2e+01f, 0.0f, 0.0f }, 1.3f, 4, { 0, 0 } },
    { ITEM_HOLY_BEAST_EAGLE, { -2e+01f, 0.0f, 0.0f }, 1.5f, 4, { 0, 0 } },
    { ITEM_JET_SKI_KEY, { 0.0f, 0.0f, 0.0f }, 1.6f, 4, { 0, 0 } },
    { ITEM_DIRTY_PEARL_PENDANT, { 4e+01f, 0.0f, 0.0f }, 1.6f, 4, { 0, 0 } },
    { ITEM_DIRTY_BRASS_POCKET_WATCH, { 35.0f, 0.0f, 0.0f }, 1.9f, 4, { 0, 0 } },
    { ITEM_OLD_KEY, { 6e+01f, 0.0f, 2e+01f }, 1.3f, 0, { 0, 0 } },
    { ITEM_CAMP_KEY, { 6e+01f, 0.0f, 2e+01f }, 1.3f, 4, { 0, 0 } },
    { ITEM_DYNAMITE, { -3e+01f, 0.0f, 1e+01f }, 1.1f, 1, { 0, 0 } },
    { ITEM_LIFT_ACTIVATION_KEY, { 9e+01f, 3e+01f, 6e+01f }, 1.3f, 4, { 0, 0 } },
    { ITEM_GOLD_BANGLE, { 4e+01f, 0.0f, 0.0f }, 1.3f, 4, { 0, 0 } },
    { ITEM_ELEGANT_PERFUME_BOTTLE, { 1e+01f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { ITEM_MIRROR_PEARLS_RUBIES, { 7e+01f, 0.0f, 0.0f }, 1.5f, 4, { 0, 0 } },
    { ITEM_WASTE_DISPOSAL_CARD_KEY, { -3e+01f, -3e+01f, 0.0f }, 1.2f, 4, { 0, 0 } },
    { ITEM_ELEGANT_CHESSBOARD, { 15.0f, 0.0f, 0.0f }, 2.6f, 4, { 1, 1 } },
    { ITEM_RIOT_GUN, { -3e+01f, 0.0f, 4.0f }, 2.4f, 2, { 0, 0 } },
    { ITEM_BLACK_BASS, { 0.0f, 0.0f, 0.0f }, 1.3f, 0, { 0, 0 } },
    { ITEM_HOURGLASS_GOLD_DECOR, { 3e+01f, 0.0f, 0.0f }, 1.3f, 4, { 0, 0 } },
    { ITEM_BLACK_BASS_L, { 0.0f, 0.0f, 0.0f }, 2.2f, 2, { 0, 0 } },
    { ITEM_ILLUMINADOS_PENDANT, { 7e+01f, 0.0f, 0.0f }, 1.4f, 4, { 0, 0 } },
    { ITEM_RIFLE_INFRARED, { 0.0f, 0.0f, -5.0f }, 2.2f, 2, { 0, 0 } },
    { ITEM_CROWN, { -12.0f, 0.0f, 0.0f }, 2.2f, 4, { 0, 0 } },
    { ITEM_CROWN_JEWEL, { 7e+01f, 0.0f, 0.0f }, 1.1f, 4, { 0, 0 } },
    { ITEM_ROYAL_INSIGNIA, { 8e+01f, 0.0f, 0.0f }, 1.2f, 4, { 0, 0 } },
    { ITEM_CROWN_WITH_JEWELS, { -12.0f, 0.0f, 0.0f }, 2.15f, 4, { 0, 0 } },
    { ITEM_CROWN_WITH_INSIGNIA, { -12.0f, 0.0f, 0.0f }, 2.2f, 4, { 0, 0 } },
    { ITEM_SALAZAR_FAMILY_CROWN, { -12.0f, 0.0f, 0.0f }, 2.2f, 4, { 0, 0 } },
    { ITEM_RIFLE_AMMO_INFRARED, { 4e+01f, 0.0f, 0.0f }, 1.2f, 4, { 0, 0 } },
    { ITEM_EMERALD, { 8e+01f, 0.0f, 0.0f }, 0.9f, 0, { 0, 0 } },
    { ITEM_BOTTLE_CAPS, { 0.0f, 0.0f, 0.0f }, 1.0f, 0, { 0, 0 } },
    { ITEM_GALLERY_KEY, { 75.0f, 0.0f, 2e+01f }, 1.4f, 4, { 0, 0 } },
    { ITEM_EMBLEM_RIGHT, { 6e+01f, 0.0f, 0.0f }, 1.3f, 4, { 0, 0 } },
    { ITEM_EMBLEM_LEFT, { 6e+01f, 0.0f, 0.0f }, 1.3f, 4, { 0, 0 } },
    { ITEM_HEXAGONAL_EMBLEM, { 6e+01f, 0.0f, 0.0f }, 1.6f, 4, { 0, 0 } },
    { ITEM_CASTLE_GATE_KEY, { 9e+01f, 0.0f, -7e+01f }, 1.3f, 4, { 0, 0 } },
    { ITEM_MIXED_HERBS_RY, { 0.0f, 0.0f, 0.0f }, 1.2f, 1, { 0, 0 } },
    { ITEM_TREASURE_MAP_VILLAGE, { 0.0f, 0.0f, 0.0f }, 1.0f, 0, { 0, 0 } },
    { ITEM_PARTS_MINE_SCOPE, { -2e+01f, 0.0f, 0.0f }, 1.0f, 4, { 0, 0 } },
    { ITEM_MINE_THROWER_SCOPE, { 0.0f, 0.0f, 0.0f }, 2.2f, 2, { 0, 0 } },
    { ITEM_FILE_PLAYING_MANUAL_1, { 0.0f, 0.0f, 0.0f }, 1.0f, 0, { 0, 0 } },
    { ITEM_FILE_INFO_ON_ASHLEY, { 0.0f, 0.0f, 0.0f }, 1.0f, 0, { 0, 0 } },
    { ITEM_FILE_PLAYING_MANUAL_2, { 0.0f, 0.0f, 0.0f }, 1.0f, 0, { 0, 0 } },
    { ITEM_FILE_ALERT_ORDER, { 0.0f, 0.0f, 0.0f }, 1.0f, 0, { 0, 0 } },
    { ITEM_FILE_BLUE_MEDALLIONS, { 0.0f, 0.0f, 0.0f }, 1.0f, 0, { 0, 0 } },
    { ITEM_FILE_CHIEFS_NOTE, { 0.0f, 0.0f, 0.0f }, 1.0f, 0, { 0, 0 } },
    { ITEM_FILE_CLOSURE_OF_THE_CHURCH, { 0.0f, 0.0f, 0.0f }, 1.0f, 0, { 0, 0 } },
    { ITEM_FILE_ANONYMOUS_LETTER, { 0.0f, 0.0f, 0.0f }, 1.0f, 0, { 0, 0 } },
    { ITEM_FILE_PLAYING_MANUAL_3, { 0.0f, 0.0f, 0.0f }, 1.0f, 0, { 0, 0 } },
    { ITEM_FILE_SERA_AND_THE_3RD_PARTY, { 0.0f, 0.0f, 0.0f }, 1.0f, 0, { 0, 0 } },
    { ITEM_FILE_TWO_ROUTES, { 0.0f, 0.0f, 0.0f }, 1.0f, 0, { 0, 0 } },
    { ITEM_FILE_VILLAGES_LAST_DEFENSE, { 0.0f, 0.0f, 0.0f }, 1.0f, 0, { 0, 0 } },
    { ITEM_BUTTERFLY_LAMP, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { ITEM_GREEN_EYE, { 1e+02f, -1e+01f, -1.3e+02f }, 0.8f, 0, { 0, 0 } },
    { ITEM_RED_EYE, { 1e+02f, -1e+01f, -1.3e+02f }, 0.8f, 0, { 0, 0 } },
    { ITEM_BLUE_EYE, { 1e+02f, -1e+01f, -1.3e+02f }, 0.8f, 0, { 0, 0 } },
    { ITEM_BUTTERFLY_LAMP_G, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { ITEM_BUTTERFLY_LAMP_R, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { ITEM_BUTTERFLY_LAMP_B, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { ITEM_BUTTERFLY_LAMP_GR, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { ITEM_BUTTERFLY_LAMP_GB, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { ITEM_BUTTERFLY_LAMP_RB, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { ITEM_BUTTERFLY_LAMP_RGB, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 1, 1 } },
    { ITEM_PRISON_KEY, { 0.0f, -4e+01f, -6e+01f }, 1.3f, 4, { 0, 0 } },
    { ITEM_PLATINUM_SWORD, { -1.8e+02f, 3e+01f, 1.1e+02f }, 2.3f, 4, { 0, 0 } },
    { ITEM_ELEGANT_MASK, { 6e+01f, 0.0f, 0.0f }, 1.9f, 4, { 0, 0 } },
    { ITEM_GREEN_GEM, { 1e+01f, 0.0f, 3e+01f }, 0.8f, 4, { 0, 0 } },
    { ITEM_RED_GEM, { 1e+01f, 0.0f, 3e+01f }, 0.8f, 4, { 0, 0 } },
    { ITEM_PURPLE_GEM, { 1e+01f, 0.0f, 3e+01f }, 0.8f, 4, { 0, 0 } },
    { ITEM_ELEGANT_MASK_G, { 6e+01f, 0.0f, 0.0f }, 1.9f, 4, { 0, 0 } },
    { ITEM_ELEGANT_MASK_R, { 6e+01f, 0.0f, 0.0f }, 1.9f, 4, { 0, 0 } },
    { ITEM_ELEGANT_MASK_P, { 6e+01f, 0.0f, 0.0f }, 1.9f, 4, { 0, 0 } },
    { ITEM_ELEGANT_MASK_GR, { 6e+01f, 0.0f, 0.0f }, 1.9f, 4, { 0, 0 } },
    { ITEM_ELEGANT_MASK_GP, { 6e+01f, 0.0f, 0.0f }, 1.9f, 4, { 0, 0 } },
    { ITEM_ELEGANT_MASK_RP, { 6e+01f, 0.0f, 0.0f }, 1.9f, 4, { 0, 0 } },
    { ITEM_ELEGANT_MASK_RGP, { 6e+01f, 0.0f, 0.0f }, 1.9f, 4, { 0, 0 } },
    { ITEM_GOLDEN_LYNX, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 0, 0 } },
    { ITEM_GREEN_STONE_OF_JUDGMENT, { 9e+01f, 1e+01f, 9e+01f }, 0.8f, 4, { 0, 0 } },
    { ITEM_RED_STONE_OF_FAITH, { 8e+01f, 0.0f, 1e+01f }, 0.8f, 4, { 0, 0 } },
    { ITEM_BLUE_STONE_OF_TREASON, { -8e+01f, 0.0f, 1.7e+02f }, 0.8f, 4, { 0, 0 } },
    { ITEM_GOLDEN_LYNX_G, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 0, 0 } },
    { ITEM_GOLDEN_LYNX_R, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 0, 0 } },
    { ITEM_GOLDEN_LYNX_B, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 0, 0 } },
    { ITEM_GOLDEN_LYNX_GR, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 0, 0 } },
    { ITEM_GOLDEN_LYNX_GB, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 0, 0 } },
    { ITEM_GOLDEN_LYNX_RB, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 0, 0 } },
    { ITEM_GOLDEN_LYNX_GRB, { 0.0f, 0.0f, 0.0f }, 1.5f, 4, { 0, 0 } },
    { ITEM_CAP_LEON_ROCKET_LAUNCHER, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { ITEM_CAP_LEON_SHOTGUN, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { ITEM_CAP_LEON_HANDGUN, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { ITEM_CAP_ASHLEY_GRAHAM, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { ITEM_CAP_LUIS_SERA, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { ITEM_CAP_DON_JOSE, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { ITEM_CAP_DON_DIEGO, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { ITEM_CAP_DON_ESTEBAN, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { ITEM_CAP_DON_MANUEL, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { ITEM_CAP_DR_SALVADOR, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { ITEM_CAP_MERCHANT, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { ITEM_CAP_ZEALOT_SCYTHE, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { ITEM_CAP_ZEALOT_SHIELD, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { ITEM_CAP_ZEALOT_BOWGUN, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { ITEM_CAP_LEADER_ZEALOT, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { ITEM_CAP_SOLDIER_DYNAMITE, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { ITEM_CAP_SOLDIER_STUN_ROD, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { ITEM_CAP_SOLDIER_HAMMER, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { ITEM_CAP_ISABEL, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { ITEM_CAP_MARIA, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { ITEM_CAP_ADA_WONG, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { ITEM_CAP_BELLA_SISTERS, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { ITEM_CAP_DON_PEDRO, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
    { ITEM_CAP_JJ, { 0.0f, 0.0f, 0.0f }, 2e+01f, 0, { 0, 0 } },
};

/* the same for the merchant's screen, looked through first */
static EXAMINE_DATA examine_tbl_sub[] = {
    { ITEM_BOWGUN_BOLTS, { 0.0f, 0.0f, -5e+01f }, 1.3f, 4, { 0, 0 } },
    { ITEM_BRASS_POCKET_WATCH, { -5.0f, 0.0f, 0.0f }, 2.1f, 4, { 0, 0 } },
    { ITEM_DIRTY_BRASS_POCKET_WATCH, { -5.0f, 0.0f, 0.0f }, 2.1f, 4, { 0, 0 } },
};

static float examine_dist_min = 5000.0f;
static float examine_dist_max = 10000.0f;
float g_rad_x = 0.0f;
static float examine_rad_min = 0.39269909f;
static float examine_rad_max = -1.0471976f;
static u16 capture_ot = OT_TYPE_0C;
static u8 capture_no = 0;
static float examine_target_rate = -0.8f;
static Vec examine_pos = { 0.0f, 0.0f, 0.0f };
static Vec examine_target = { 0.0f, 0.0f, 0.0f };
static Vec examine_up = { 0.0f, -1.0f, 0.0f };
static float examine_time = 60.0f;
static float examine_key_speed = 200.0f;
static float examine_stick_rate = -0.015f;
static float examine_stick_speed = 200.0f;
static u16 dummy_ot = OT_TYPE_0C;
static u8 dummy_no = 0;

ItemExamine itemExam;
CAMERA itemCamera;

static void captureTrans(void*) {}

static void dummyTrans(void*) {}

static EXAMINE_DATA* getExamineData(u16 id, int sub)
{
    if (sub) {
        EXAMINE_DATA* data = examine_tbl_sub;
        int num = sizeof(examine_tbl_sub) / sizeof(examine_tbl_sub[0]);
        for (int i = 0; i < num; i++, data++) {
            if (id == data->id) {
                return data;
            }
        }
    }
    EXAMINE_DATA* data = examine_tbl;
    int num = sizeof(examine_tbl) / sizeof(examine_tbl[0]);
    for (int i = 0; i < num; i++, data++) {
        if (id == data->id) {
            return data;
        }
    }
    return NULL;
}

/* Keeps the picture behind the item, blurred. */
void ItemExamine::setup()
{
    if (Render_checkBlurPermission()) {
        OTW otw;
        otw.Append((void*)0xCDCDCDCD, captureTrans, (OT_TYPE)capture_ot, capture_no);
        FILTER::use_blur = 0;
        Filter0dCapture();
    }
}

void ItemExamine::idSet()
{
    SUB_SCREEN* wk = &SubScreenWk;
    ID_UNIT* unit;
    switch (mode) {
    case 0:
        id_sys = &IdSys;
        break;
    case 1:
    case 2:
        id_sys = &IdSub;
        break;
    }
    switch (mode) {
    case 1: {
        id_sys->set((_ID_FILE_HEADER*)DataAdr(wk->cmmn_data, 15), 0xFF, ID_EXAMINE_INFO, 0xF, 3, 0);
        if (itemType(id) == ITEM_TYPE_WEAPON && id != ITEM_KRAUSERS_BOW && id != ITEM_PRL_412) {
            int num = 0;
            int lamp_no = 0;
            int num_no = 0;
            for (int i = 0; i < 4; i++) {
                switch (i) {
                case 0:
                    num = (int)(getPowerRatio(id, level_no[0]) * 10.0f + 0.5f);
                    lamp_no = 0x11;
                    num_no = 0xF1;
                    break;
                case 1:
                    num = (int)(getSpeedRatio(id, level_no[1]) * 100.0f + 0.5f);
                    lamp_no = 0x21;
                    num_no = 0xE1;
                    break;
                case 2:
                    num = (int)(getReloadRatio(id, level_no[2]) * 100.0f + 0.5f);
                    lamp_no = 0x31;
                    num_no = 0xD1;
                    break;
                case 3:
                    getBulletRatio(id, level_no[3]);
                    num = (int)getBulletRatio(id, level_no[3]);
                    lamp_no = 0x41;
                    num_no = 0xC1;
                    break;
                }
                int digit[3];
                if (num == 0x8000) {
                    digit[0] = 13;
                    digit[1] = 13;
                    digit[2] = 13;
                } else {
                    for (int j = 0; j < 3; j++) {
                        digit[j] = num % 10;
                        num /= 10;
                    }
                }
                int shown = 0;
                for (int j = 2; j >= 0; j--) {
                    unit = id_sys->unitPtr(num_no + j, ID_EXAMINE_INFO);
                    unit->anm_flag |= 2;
                    unit->ptn_no = digit[j];
                    if (i == 3) {
                        if (!shown && digit[j] == 0) {
                            unit->be_flag &= ~ID_BE_TRANS;
                        } else {
                            shown = 1;
                            unit->be_flag |= ID_BE_TRANS;
                        }
                    } else if (i == 0 && j == 2 && digit[2] == 0) {
                        unit->be_flag &= ~ID_BE_TRANS;
                    } else {
                        unit->be_flag |= ID_BE_TRANS;
                    }
                }
                for (int j = 0; j < 6; j++) {
                    ID_UNIT* unit = id_sys->unitPtr(lamp_no + j, ID_EXAMINE_INFO);
                    if (j < WeaponId2MaxLevel(id, i)) {
                        unit->be_flag |= ID_BE_TRANS;
                    } else {
                        unit->be_flag &= ~ID_BE_TRANS;
                    }
                    ID_UNIT* over = IdSub.unitPtr(1, ID_EXAMINE_INFO);
                    ID_UNIT* on = IdSub.unitPtr(2, ID_EXAMINE_INFO);
                    ID_UNIT* color = IdSub.unitPtr(3, ID_EXAMINE_INFO);
                    int level = level_no[i];
                    if (j < level) {
                        color = WeaponId2MaxLevel(id, i) < level ? over : on;
                    }
                    unit->r0 = color->r0;
                    unit->g0 = color->g0;
                    unit->b0 = color->b0;
                    unit->a0 = color->a0;
                }
            }
        } else {
            unit = id_sys->unitPtr(0, ID_EXAMINE_INFO);
            unit->be_flag &= ~ID_BE_TRANS;
            unit->stop_flag |= 0xF;
        }
        break;
    }
    case 2:
        id_sys->set((_ID_FILE_HEADER*)DataAdr(wk->cap_data, 8), 0xFF, ID_EXAMINE_INFO, 0xF, 3, 0);
        id_sys->set((_ID_FILE_HEADER*)DataAdr(wk->cap_data, 9), 0xFF, ID_EXAMINE_INFO, 0xF, 3, 0);
        break;
    }
    switch (mode) {
    case 0:
    case 1:
        id_sys->set((_ID_FILE_HEADER*)DataAdr(pG->core_data, 30), 0xFF, ID_EXAMINE, 0xD, 0, 0);
        break;
    case 2:
        id_sys->set((_ID_FILE_HEADER*)DataAdr(wk->cap_data, 7), 0xFF, ID_EXAMINE, 0xD, 0, 0);
        break;
    }
}

void ItemExamine::init(u16 item_id, cModel* item_model, int item_mode)
{
    id = item_id;
    model = item_model;
    model_flag = model->be_flag;
    model_pos = model->pos;
    model_ang = model->ang;
    model_field_0x157 = model->ot_kind;
    model->be_flag |= 0x4000;
    parts_parent = model->parts->parent;
    model->parts->parent = model;
    JOINT_DATA* joint = (JOINT_DATA*)((u32)model->model_info->model_data + model->model_info->model_data->joint_offset);
    parts_pos = model->parts->pos;
    model->parts->pos.x = joint->x;
    model->parts->pos.y = joint->y;
    model->parts->pos.z = joint->z;
    parts_ang = model->parts->ang;
    model->parts->ang.x = model->parts->ang.y = model->parts->ang.z = 0.0f;
    mode = item_mode;
    idSet();
    switch (mode) {
    case 1:
        data = getExamineData(id, 1);
        break;
    case 0:
        data = getExamineData(id, 0);
        break;
    case 2:
        data = NULL;
        break;
    }
    if (mode == 0) {
        switch (id) {
        case ITEM_LION_ORNAMENT:
        case ITEM_GOAT_ORNAMENT:
        case ITEM_SERPENT_ORNAMENT:
            model->sca.x = 1.0f;
            model->sca.y = 1.0f;
            model->sca.z = 1.0f;
            break;
        case ITEM_ROYAL_INSIGNIA:
            model->light_info.flag &= ~0x10;
            break;
        }
    }
    model->ot_kind = 6;
    if (data) {
        model->ang.x = data->ang[0] * PI / 180.0f;
        model->ang.y = data->ang[1] * PI / 180.0f;
        model->ang.z = data->ang[2] * PI / 180.0f;
    } else {
        model->ang.x = 0.0f;
        model->ang.y = 0.0f;
        model->ang.z = 0.0f;
    }
    model->pos.x = 0.0f;
    model->pos.y = 0.0f;
    model->pos.z = 0.0f;
    model->matUpdate();
    model->be_flag &= ~BE_MOVE;
    cParts* parts = model->getPartsPtr(0);
    if (parts) {
        PSVECScale(&parts->world, &model->pos, -1.0f);
    }
    model->matUpdate();
    model->partsMatCalc();
    model->partsWorldCalc();
    if (mode == 2) {
        Vec offset = { 0.0f, 0.0f, 0.0f };
        offset.z = examine_dist_max;
        Vec target;
        VecLinearCombination(model->getPartsPtr(0)->world, examine_target_rate, model->getPartsPtr(1)->world,
                             1.0f - examine_target_rate, target);
        PSVECScale(&target, &target, 0.5f);
        Vec pos;
        PSVECAdd(&target, &offset, &pos);
        itemCamera.target = target;
        itemCamera.pos = pos;
        itemCamera.distance = examine_dist_max;
        g_rad_x = 0.0f;
        itemCamera.roll = 0.0f;
        itemCamera.fovy = 30.0f;
        CameraSetOrientationRoll(&itemCamera);
    } else {
        u32 lit = DataAdr(pG->core_data, 22);
        if (data) {
            switch (data->light_type) {
            case 1:
                lit = DataAdr(pG->core_data, 23);
                break;
            case 2:
                lit = DataAdr(pG->core_data, 24);
                break;
            case 3:
                lit = DataAdr(pG->core_data, 25);
                break;
            case 4:
                lit = DataAdr(pG->core_data, 26);
                break;
            case 0:
            default:
                lit = DataAdr(pG->core_data, 22);
                break;
            }
        }
        for (int i = 0; i < 3; i++) {
            light[i] = LightMgr.create(lit, 0, i, 0);
        }
        LightMgr.offKind(0x7F);
        int eff = id;
        if (mode == 1) {
            switch (eff) {
            case 0x1B:
                eff = 0x96;
                break;
            case 0x0A:
                eff = 0x1B;
                break;
            case 0x89:
            case 0x8A:
                return;
            }
        } else {
            switch (eff) {
            case 0x89:
                if (pG->room_no == 0x113) {
                    return;
                }
                break;
            case 0x1B:
                eff = 0x96;
                break;
            }
        }
        u8 eff_no = eff;
        if (EspGetEstAddr(EXAMINE_EFF, eff_no, 1)) {
            EstSet(model, -1, NULL, NULL, EXAMINE_EFF, eff_no, EXAMINE_EFF_ID, EXAMINE_EFF_KIND, model, NULL);
        }
    }
}

/* The levels of a weapon, for its numbers and lamps */
void ItemExamine::level(s8 power, s8 speed, s8 reload, s8 bullet)
{
    level_no[0] = power;
    level_no[1] = speed;
    level_no[2] = reload;
    level_no[3] = bullet;
}

#define Clamp(x, min, max) ((x) < (min) ? (min) : (max) < (x) ? (max) : (x))

void ItemExamine::move()
{
    Mtx mtx;
    Vec axis;
    Vec origin = { 0.0f, 0.0f, 0.0f };
    int type = 0;
    float time;

    if (id == ITEM_ELEGANT_CHESSBOARD) {
        time = examine_time * 2.0f;
    } else {
        time = examine_time;
    }
    if (data) {
        switch (mode) {
        case 1:
            switch (data->axis_type[1]) {
            case 0:
                type = 0;
                break;
            case 1:
                type = 1;
                break;
            }
            break;
        case 0:
            switch (data->axis_type[0]) {
            case 0:
                type = 0;
                break;
            case 1:
                type = 1;
                break;
            }
            break;
        }
        switch (type) {
        case 0:
            axis.x = 0.0f;
            axis.y = 1.0f;
            axis.z = 0.0f;
            PSMTXIdentity(mtx);
            MtxRotAxisPosRad(mtx, axis, origin, PI / time);
            break;
        case 1:
            axis.x = model->mat[1][0];
            axis.y = model->mat[1][1];
            axis.z = model->mat[1][2];
            PSMTXIdentity(mtx);
            MtxRotAxisPosRad(mtx, axis, origin, PI / time);
            break;
        }
    } else {
        PSMTXIdentity(mtx);
        if (mode != 2) {
            axis.x = 0.0f;
            axis.y = 1.0f;
            axis.z = 0.0f;
            MtxRotAxisPosRad(mtx, axis, origin, PI / time);
        }
    }
    PSMTXConcat(mtx, model->mat, model->mat);
    model->partsMatCalc();
    model->partsWorldCalc();
    if (mode == 2) {
        if (Key.on & 0xC00000) {
            float dist = itemCamera.distance;
            if (Key.on & 0x400000) {
                dist += examine_key_speed;
            }
            if (Key.on & 0x800000) {
                dist -= examine_key_speed;
            }
            CameraCamposDistance(&itemCamera, Clamp(dist, examine_dist_min, examine_dist_max));
        } else {
            float stick = Joy[0].substick_y;
            if (stick != 0.0f) {
                float dist = itemCamera.distance;
                dist += examine_stick_speed * (stick * examine_stick_rate);
                CameraCamposDistance(&itemCamera, Clamp(dist, examine_dist_min, examine_dist_max));
            }
        }
        if (Key.stick_x) {
            Vec up = { 0.0f, 1.0f, 0.0f };
            CameraRotAxisPosRad(&itemCamera, &up, &itemCamera.target, RAD(Key.stick_x * -0.1f));
        }
        if (Key.stick_y) {
            float rad = RAD(Key.stick_y * -0.05f);
            if (rad + g_rad_x >= -1.0f * examine_rad_max) {
                rad = -1.0f * examine_rad_max - g_rad_x;
                g_rad_x = -1.0f * examine_rad_max;
            } else if (rad + g_rad_x <= -1.0f * examine_rad_min) {
                rad = -1.0f * examine_rad_min - g_rad_x;
                g_rad_x = -1.0f * examine_rad_min;
            } else {
                g_rad_x += rad;
            }
            CameraCamposRot(&itemCamera, 'X', rad);
        }
        itemCamera.roll = 0.0f;
        itemCamera.fovy = 30.0f;
        CameraSetOrientationRoll(&itemCamera);
    } else {
        cBoundingBox* box = &model->model_info->bounding_box;
        float size = box->size.x * box->size.x;
        size += box->size.y * box->size.y;
        size = SQRTF(size + box->size.z * box->size.z);
        if (data) {
            size /= data->scale;
        }
        Vec top = id_sys->unitPtr(0xF2, ID_EXAMINE)->pos;
        Vec bottom = id_sys->unitPtr(0xF3, ID_EXAMINE)->pos;
        Vec center;
        PSVECAdd(&top, &bottom, &center);
        PSVECScale(&center, &center, 0.5f);
        float screen = 240.0f / Vu0Tanf(RAD(30.0f) * 0.5f);
        float rad_top = Vu0Atan2f(top.y, screen);
        float rad_bottom = Vu0Atan2f(bottom.y, screen);
        float rad = Vu0Atan2f(center.y, screen);
        float dist = size * Vu0Tanf((PI - ABSF(rad_top - rad_bottom)) * 0.5f);
        float y = dist * SINF(rad);
        float z = dist * COSF(rad);
        examine_pos.y = examine_target.y = -y;
        examine_pos.z = z;
        itemCamera.pos = examine_pos;
        itemCamera.target = examine_target;
        itemCamera.up = examine_up;
        itemCamera.fovy = 30.0f;
    }
    C_MTXPerspective(itemCamera.proj, itemCamera.fovy, 4.0f / 3.0f, ZNEAR, ZFAR);
    C_MTXLookAt(itemCamera.view, &itemCamera.pos, &itemCamera.up, &itemCamera.target);
    LightMgr.setModel2(model);
    if (!STA_CK(STATUS_FLAG_0D)) {
        OTW otw;
        otw.Append((void*)0xCDCDCDCD, dummyTrans, (OT_TYPE)dummy_ot, dummy_no);
    }
}

void ItemExamine::trans() { AppendModelOt(model); }

void ItemExamine::quit()
{
    model->ot_kind = model_field_0x157;
    EffectEspDelete(EXAMINE_EFF_ID, EXAMINE_EFF_KIND, model, NULL);
    EffectEspgenDelete(EXAMINE_EFF_ID, EXAMINE_EFF_KIND, model);
    EffectEfmDelete(EXAMINE_EFF_ID, EXAMINE_EFF_KIND, model);
    id_sys->kill(0xFF, ID_EXAMINE);
    id_sys->kill(0xFF, ID_EXAMINE_INFO);
    for (int i = 0; i < 3; i++) {
        LightMgr.destroy(light[i]);
    }
    LightMgr.onKind(0x7F);
    FILTER::use_blur = 1;
}

/* Gives the model its old place again. */
void ItemExamine::reset()
{
    model->be_flag = model_flag;
    model->pos = model_pos;
    model->ang = model_ang;
    model->ot_kind = model_field_0x157;
    model->parts->parent = parts_parent;
    model->parts->pos = parts_pos;
    model->parts->ang = parts_ang;
    model->matUpdate();
}
