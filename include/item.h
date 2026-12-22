#ifndef ITEM_H
#define ITEM_H

#include "types.h"

struct cItem;

enum ITEM_CHAR_TYPE { ITEM_CHAR_TYPE_0 };

struct ITEM_INFO {
    u8 field_0x00[0x2];              /* 0x00 */
    u8 field_0x02;                   /* 0x02 ? */
    u8 field_0x03;                   /* 0x03 ? */
    u16 field_0x04;                  /* 0x04 ? */
    u8 field_0x06[0x2];              /* 0x06 */
    /* size 0x8 or more */
};

struct _ITEM_SAVE_DATA {
    u16 field_0x00;                  /* 0x00 */
    u16 field_0x02;                  /* 0x02 */
    u16 field_0x04;                  /* 0x04 */
    u16 field_0x06;                  /* 0x06 */
    u16 field_0x08;                  /* 0x08 ? */
    u8 field_0x0a[0x2];              /* 0x0A */
    u8 field_0x0c;                   /* 0x0C */
    u8 field_0x0d;                   /* 0x0D */
    u8 field_0x0e;                   /* 0x0E */
    u8 field_0x0f;                   /* 0x0F */
    long field_0x10;                 /* 0x10 ? */
    long field_0x18;                 /* 0x18 ? */
    long field_0x20;                 /* 0x20 ? */
    long field_0x28;                 /* 0x28 ? */
    long field_0x30;                 /* 0x30 ? */
    long field_0x38;                 /* 0x38 ? */
    /* size 0x40 or more */
};

struct cItem {
    u16 field_0x00;                  /* 0x00 */
    u16 field_0x02;                  /* 0x02 */
    u8 field_0x04;                   /* 0x04 */
    u8 field_0x05;                   /* 0x05 */
    u16 field_0x06;                  /* 0x06 ? */
    u16 field_0x08;                  /* 0x08 ? */
    s8 field_0x0a;                   /* 0x0A */
    s8 field_0x0b;                   /* 0x0B */
    s8 field_0x0c;                   /* 0x0C ? */
    u8 field_0x0d;                   /* 0x0D ? */
    u8 field_0x0e[0x2];              /* 0x0E */
    /* size 0x10 or more */
};

class cItemMgr {
public:
    s32 field_0x00;                  /* 0x00 */
    s32 field_0x04;                  /* 0x04 */
    u16 field_0x08;                  /* 0x08 */
    u8 field_0x0a[0x2];              /* 0x0A */
    cItem* field_0x0c;               /* 0x0C */
    u16 field_0x10;                  /* 0x10 */
    s8 field_0x12;                   /* 0x12 */
    u8 field_0x13;                   /* 0x13 ? */
    void* field_0x14;                /* 0x14 */
    cItem* field_0x18;               /* 0x18 */
    s32 field_0x1c;                  /* 0x1C */
    s32 field_0x20;                  /* 0x20 */
    s32 field_0x24;                  /* 0x24 */
    s32 field_0x28;                  /* 0x28 ? */
    s32 field_0x2c;                  /* 0x2C */
    /* size 0x30 or more */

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
    int search(u16, s8);
    cItem* search(u16);
    cItem* minimumSearch(u16);
    void ordering(u16);
    int get(u16, u16);
    int use(cItem*);
    void erase(cItem*);
    void dump(u16);
    int dump(cItem*);
    int dumpAll(cItem*);
    int dumpType(u32);
    int num(u16, ITEM_CHAR_TYPE);
    int num(u16);
    int num(cItem*);
    int combine(cItem*, cItem*, u32);
    int partsCombine(cItem*, cItem*);
    void available(u16);
    void flagclear();
    int check(u16);
    int arm(cItem*);
    void reloadable();
    int reloadable(cItem*, u32);
    void reload();
    int reload(cItem*, u32);
    int trigger();
    int trigger(cItem*);
    int weaponId(cItem*);
    cItem* weaponParts(cItem*, int);
    int bulletNumTotal(u16);
    int bulletNum();
    int bulletNumCurrent();
    int bulletNum(u16);
    int bulletNum(cItem*);
    int saveDataSize();
    void save(_ITEM_SAVE_DATA*);
    void load(_ITEM_SAVE_DATA*);
    int offboardDump(cItem*);
    int takeOver();
    int countFiles();
};

extern cItemMgr ItemMgr;

int lifeLevel(int, int, int);
float getPowerRatio(u16, int);
float getSpeedRatio(u16, int);
float getReloadRatio(u16, int);
float getBulletRatio(u16, int);
void itemInfo(u16, ITEM_INFO*);
int itemCombineCheck(u16);
int WeaponNo2WeaponId(u8, u8);
int WeaponId2WeaponNo(u16);
int WeaponId2WeaponType(u16);
int WeaponId2BulletId(u16, u8);
int WeaponId2ChargeNum(u16, int);
int WeaponId2MaxLevel(u16, int);

#endif
