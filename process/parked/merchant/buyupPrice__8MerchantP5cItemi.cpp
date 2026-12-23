/* 61.48% [code]. Left: the constants 1, 2, 3 of the `switch` over the levels are moved out of the loop into saved
   registers in ours, not in the original, and all registers follow from that. The original loop must have more
   instructions (about 7) when loop.c counts them (`cc1plus -dL`: ours "58 real insns ... moved").
   Tried: int, u32 and u8 for level and loop variable, `while` and `do`, the level in an inline function with one or
   several returns, inline accessors with extra copies (gone before loop.c counts), the inner loop inline, `level +=`,
   a default case. Next idea: another form of the table search inside the loop that keeps dead instructions until flow. */
int Merchant::buyupPrice(cItem* item, int num)
{
    int price = buyupPrice(item->id, num);

    if (item->id == 0x6D || item->id == 0x34) {
        price = 500000;
    } else if (item->id == 0x53) {
        price = 150000;
    } else if (itemType(item->id) == ITEM_TYPE_WEAPON && num == 1) {
        if (item->id != 0x37 && item->id != 0x41) {
            price += buyupPrice(WeaponId2BulletId(item->id, item->bulletType()), item->bullet_num);
        }
        if (!SYS_CK(SYSTEM_FLAG_13)) {
            for (int type = 0; type < 4; type++) {
                int level = 0;
                switch (type) {
                case 0:
                    level = item->powerLevel();
                    break;
                case 1:
                    level = item->speedLevel();
                    break;
                case 2:
                    level = item->reloadLevel();
                    break;
                case 3:
                    level = item->chargeLevel();
                    break;
                }
                for (int i = 2; i <= level; i++) {
                    price += (int)(levelupPrice(item, type, i) * 0.5f);
                }
            }
        }
    }
    return price;
}
