#ifndef ITEM_H
#define ITEM_H

#include "types.h"

enum ITEM_CHAR_TYPE { ITEM_CHAR_TYPE_0 };

struct ITEM_INFO {
};

struct _ITEM_SAVE_DATA {
};

struct cItem {
};

class cItemMgr {
public:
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
    int at(int);
    int searchAt(cItem*);
    int makeItemList(u8*, u32, s8&, s8&);
    int search(u16, s8);
    int search(u16);
    int minimumSearch(u16);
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
    int weaponParts(cItem*, int);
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
