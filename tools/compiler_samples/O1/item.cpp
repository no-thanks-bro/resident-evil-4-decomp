//@ getBulletRatio__FUsi search__8cItemMgrUs itemCombineCheck__FUs
#include "sample.h"
struct ITEM_INFO { u16 id; u8 type; u8 b3; u16 h4; u16 h6; };
int itemInfo(u16, ITEM_INFO *);
int WeaponId2ChargeNum(u16, int);
f32 getBulletRatio(u16 id, int lv)
{
    ITEM_INFO info;
    itemInfo(id, &info);
    if (info.type != 1)
        return 0.0f;
    return WeaponId2ChargeNum(id, lv);
}
struct cItem { u16 id; u16 num; u8 flag; u8 owner; u8 pad[8]; bool alive(u8 o) { return (flag & 1) ? owner == o : false; } };
class cItemMgr { public: u8 pad[0x13]; u8 owner; cItem *item; u32 p18; int num; cItem *search(u16 id); };
cItem *cItemMgr::search(u16 id)
{
    cItem *p = item;
    for (int i = 0; i < num; i++, p++) {
        if (p->alive(owner) && p->id == id)
            return p;
    }
    return 0;
}
struct COMB { u16 a, b, c; };
extern COMB D_003A9E30[];
bool itemCombineCheck(u16 id)
{
    int n = 75;
    COMB *p = D_003A9E30;
    for (int i = 0; i < n; i++) {
        if (id == p->a || id == p->b)
            return true;
        p++;
    }
    return false;
}
