#ifndef ITEM_H
#define ITEM_H

#include "global.h"
#include "types.h"

enum ITEM_CHAR_TYPE { ITEM_CHAR_TYPE_0 };

/* What an item is; the kinds without a name are not known. */
enum ITEM_TYPE {
    ITEM_TYPE_0,
    ITEM_TYPE_WEAPON,
    ITEM_TYPE_BULLET,
    ITEM_TYPE_GRENADE,
    ITEM_TYPE_4,
    ITEM_TYPE_TREASURE,
    ITEM_TYPE_RECOVER,
    ITEM_TYPE_7,
    ITEM_TYPE_8,
    ITEM_TYPE_PARTS,
    ITEM_TYPE_FILE,
    ITEM_TYPE_11,
    ITEM_TYPE_12,
    ITEM_TYPE_13,
    ITEM_TYPE_14
};

struct ITEM_INFO {
    u8 field_0x00[0x2];              /* 0x00 */
    u8 type;                         /* 0x02: ITEM_TYPE */
    u8 num;                          /* 0x03: how many one find is */
    u16 num_max;                     /* 0x04: how many one place holds */
};

struct cItem {
    u16 id;                          /* 0x00 */
    u16 num;                         /* 0x02 */
    u8 flag;                         /* 0x04: bit 0 = in use */
    u8 chara;                        /* 0x05: whose item, 0 = Leon, 1 = Ashley */
    union {
        u16 level;                   /* 0x06: of a weapon, each from 0 */
        struct {
            u8 power_level : 4;
            u16 speed_level : 4;
            u16 reload_level : 4;
            u16 charge_level : 4;
        };
        u16 attached;                /* 0x06: of a part: 1 = it is on a weapon */
        u8 file_no;                  /* 0x06: of a file */
    };
    union {
        u16 bullet;                  /* 0x08: of a weapon: what is loaded */
        struct {
            u8 bullet_type : 3;
            u16 bullet_num : 13;
        };
        u16 weapon_no;               /* 0x08: of a part: the place of the weapon in the list, 0xFFFF = none */
    };
    s8 x;                            /* 0x0A: the place in the case */
    s8 y;                            /* 0x0B */
    s8 rot;                          /* 0x0C */
    u8 board;                        /* 0x0D: 1 = lies in the case */
    /* size 0xE */

    void setPowerLevel(int level) { power_level = (u8)(level - 1); }
    void setSpeedLevel(int level) { speed_level = (u8)(level - 1); }
    void setReloadLevel(int level) { reload_level = (u8)(level - 1); }
    void setChargeLevel(int level) { charge_level = (u8)(level - 1); }
    int powerLevel() { return power_level + 1; }
    int speedLevel() { return speed_level + 1; }
    int reloadLevel() { return reload_level + 1; }
    int chargeLevel() { return charge_level + 1; }
    u8 bulletType() { return bullet_type; }

    bool isFree()
    {
        if ((flag ^ 1) & 1) {
            return true;
        }
        return false;
    }
    bool isOwner(u8 type)
    {
        if (flag & 1) {
            if (chara == type) {
                return true;
            }
            return false;
        }
        return false;
    }
};

/* An item in a saved game. */
struct ITEM_SAVE {
    u16 id;                          /* 0x00: 0x8000 = Ashley's, 0xFFFF = none */
    u16 num;                         /* 0x02: of a weapon and a part: cItem::level */
    u16 bullet;                      /* 0x04: of a file: its number */
    u8 field_0x06[2];                /* 0x06 */
    u8 x;                            /* 0x08 */
    u8 y;                            /* 0x09 */
    u8 rot;                          /* 0x0A */
    u8 board;                        /* 0x0B */
};

#define ITEM_NUM 0x180

struct _ITEM_SAVE_DATA {
    u16 weapon_id;                   /* 0x00 */
    u16 equip_no;                    /* 0x02: the place of the weapon in the hand, 0xFFFF = none */
    ITEM_SAVE item[ITEM_NUM];        /* 0x04 */
};

struct ITEM_ORDER {
    cItem* item;                     /* 0x00 */
    u16 num;                         /* 0x04 */
};

/* The first levels of a weapon in Ada's hand. */
struct WEAPON_LEVEL {
    u16 id;                          /* 0x00 */
    s8 power;                        /* 0x02 */
    s8 speed;                        /* 0x03 */
    s8 reload;                       /* 0x04 */
    s8 charge;                       /* 0x05 */
};

class cItemMgr {
public:
    u32* available_flag;             /* 0x00: a bit for each id */
    s32 available_flag_num;          /* 0x04 */
    u16 use_id;                      /* 0x08: the item that was used last, 0xFFFF = none */
    u8 field_0x0a[0x2];              /* 0x0A */
    cItem* equip;                    /* 0x0C: the weapon in the hand */
    u16 weapon_id;                   /* 0x10 */
    s8 target;                       /* 0x12: who is healed, 0 = the player, 1 = the partner */
    s8 chara;                        /* 0x13: whose items are shown */
    cItem* item;                     /* 0x14 */
    cItem* get_item;                 /* 0x18: the item that get made */
    s32 item_num;                    /* 0x1C */
    ITEM_ORDER* order;               /* 0x20: from ordering */
    s32 order_num;                   /* 0x24 */
    s32 add_time;                    /* 0x28 */
    s32 bonus_time;                  /* 0x2C */

    void clear();
    int set_game(int);
    int set_ada(int, int);
    int set_char(int);
    int set_stage1(int);
    int set_stage2(int);
    int set_stage3(int);
    int set_range(int);
    int set_debug(int);
    int setUp(int);
    void gameInit();
    void roomInit();
    int init();
    void construct(cItem*, u16);
    cItem* at(int);
    int searchAt(cItem*);
    int makeItemList(u8*, u32, s8&, s8&);
    cItem* search(u16, s8);
    cItem* search(u16);
    cItem* minimumSearch(u16);
    void ordering(u16);
    int get(u16, u16);
    int use(cItem*);
    void erase(cItem*);
    int dump(u16);
    int dump(cItem*);
    int dumpAll(cItem*);
    int dumpType(u32);
    u16 num(u16, ITEM_CHAR_TYPE);
    u16 num(u16);
    int num(cItem*);
    int combine(cItem*, cItem*, u32);
    int partsCombine(cItem*, cItem*);
    void available(u16);
    void flagclear();
    int check(u16);
    int arm(cItem*);
    int reloadable();
    int reloadable(cItem*, u32);
    int reload();
    int reload(cItem*, u32);
    int trigger();
    int trigger(cItem*);
    u16 weaponId(cItem*);
    cItem* weaponParts(cItem*, int);
    int bulletNumTotal(u16);
    u32 bulletNum();
    u32 bulletNumCurrent();
    int bulletNum(u16);
    int bulletNum(cItem*);
    int saveDataSize();
    void save(_ITEM_SAVE_DATA*);
    void load(_ITEM_SAVE_DATA*);
    int offboardDump(cItem*);
    int takeOver();
    int countFiles();

    /* Healing is for the partner, not for Leon. */
    bool partnerHeal()
    {
        if (target == 0) {
            return pG->field_0x7eea == 1;
        }
        return true;
    }
};

extern cItemMgr ItemMgr;

extern u16 g_item_order[];
extern int g_item_order_num;
extern WEAPON_LEVEL ada_weapon_level[7];

int lifeLevel(int, int, int);
float getPowerRatio(u16, int);
float getSpeedRatio(u16, int);
float getReloadRatio(u16, int);
float getBulletRatio(u16, int);
void itemInfo(u16, ITEM_INFO*);
inline u8 itemType(u16 id)
{
    ITEM_INFO info;

    itemInfo(id, &info);
    return info.type;
}
int itemCombineCheck(u16);
int WeaponNo2WeaponId(u8, u8);
int WeaponId2WeaponNo(u16);
int WeaponId2WeaponType(u16);
u16 WeaponId2BulletId(u16, u8);
u16 WeaponId2ChargeNum(u16, int);
int WeaponId2MaxLevel(u16, int);

#endif
