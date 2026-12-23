/* 98.51%, class code: 603 instructions, the game 602. The only difference: ours moves the constant 0.8f out of the
 * loop over the kinds (f23), the game loads it inside. The compiler decides by the number of instructions in the
 * loop before equal ends of branches are joined: with 7 to 15 more it stays inside (tried with dead stores).
 * So the game's source has something twice in the loop that is joined later. Tried: the tests of the level as inlines,
 * as `else if`, as bool; the kinds of the figures nested deeper; the level by an inline.
 * Next idea: a constant kept in a variable (as `num_min` in SellItemNum::move), other double ends of branches. */
static void dispLvUpItem(SUB_SCREEN* wk, bool on)
{
    SS_SHOP_WORK* shop = wk->shop;
    Merchant* merchant = wk->field_0x398;
    ID_UNIT* value_unit = NULL;
    ID_UNIT* level_unit = NULL;
    ID_UNIT* next_unit = NULL;
    int level = 0;
    ID_UNIT* unit;
    int value[2];
    u8 unit_no[2];

    for (int i = 0; i < LINE_NUM; i++) {
        IdSub.unitPtr(0x80 + i, ID_SHOP_LIST)->field_0x00 &= ~8;
    }
    if (!on) {
        int no = 0;
        for (int i = 0; i < KIND_NUM; i++) {
            switch (i) {
            case 0:
                no = 0x30;
                break;
            case 1:
                no = 0x50;
                break;
            case 2:
                no = 0x60;
                break;
            case 3:
                no = 0x70;
                break;
            }
            IdSub.unitPtr(no, ID_SHOP_LIST)->field_0x00 &= ~8;
        }
        return;
    }
    cItem* item = merchant->levelupItemPtr(shop->cursor);
    for (int kind = 0; kind < KIND_NUM; kind++) {
        {
            Vec pos;
            unit = IdSub.unitPtr(kind, ID_SHOP_LIST);
            PSVECAdd(&unit->field_0x90->field_0xd0, &unit->field_0xc0, &pos);
            int x = (int)((pos.x + 320.0f) * 0.8f);
            int y = (int)((240.0f - pos.y) * 0.8f);
            int no = kind + 8;
            cMes.setLayout(no, (MessageControl::LAYOUT_TYPE)6);
            cMes.MesSet(kind + 6, x, y, 0x200A1, no, 0, 3);
            cMes.setOt(no, 13, 6);
        }
        switch (kind) {
        case 0:
            value_unit = IdSub.unitPtr(0x30, ID_SHOP_LIST);
            level_unit = IdSub.unitPtr(0x39, ID_SHOP_LIST);
            next_unit = IdSub.unitPtr(0x37, ID_SHOP_LIST);
            break;
        case 1:
            value_unit = IdSub.unitPtr(0x50, ID_SHOP_LIST);
            level_unit = IdSub.unitPtr(0x59, ID_SHOP_LIST);
            next_unit = IdSub.unitPtr(0x57, ID_SHOP_LIST);
            break;
        case 2:
            value_unit = IdSub.unitPtr(0x60, ID_SHOP_LIST);
            level_unit = IdSub.unitPtr(0x69, ID_SHOP_LIST);
            next_unit = IdSub.unitPtr(0x67, ID_SHOP_LIST);
            break;
        case 3:
            value_unit = IdSub.unitPtr(0x70, ID_SHOP_LIST);
            level_unit = IdSub.unitPtr(0x79, ID_SHOP_LIST);
            next_unit = IdSub.unitPtr(0x77, ID_SHOP_LIST);
            break;
        }
        value_unit->field_0x00 |= 8;
        switch (kind) {
        case 0:
            level = item->powerLevel() + 1;
            break;
        case 1:
            level = item->speedLevel() + 1;
            break;
        case 2:
            level = item->reloadLevel() + 1;
            break;
        case 3:
            level = item->chargeLevel() + 1;
            break;
        }
        int level_max = merchant->levelMax(item->id, kind);
        if (level > level_max || level > WeaponId2MaxLevel(item->id, kind)) {
            next_unit->field_0x00 &= ~8;
        } else {
            next_unit->field_0x00 |= 8;
            level_unit->field_0xb3 |= 2;
            level_unit->field_0xa2 = level;
        }
        u16 id = item->id;
        switch (kind) {
        case 0:
            value[0] = (int)(getPowerRatio(id, level - 1) * 10.0f + 0.5f);
            value[1] = (int)(getPowerRatio(id, level) * 10.0f + 0.5f);
            unit_no[0] = 0x31;
            unit_no[1] = 0x34;
            break;
        case 1:
            value[0] = (int)(getSpeedRatio(id, level - 1) * 100.0f + 0.5f);
            value[1] = (int)(getSpeedRatio(id, level) * 100.0f + 0.5f);
            unit_no[0] = 0x51;
            unit_no[1] = 0x54;
            break;
        case 2:
            value[0] = (int)(getReloadRatio(id, level - 1) * 100.0f + 0.5f);
            value[1] = (int)(getReloadRatio(id, level) * 100.0f + 0.5f);
            unit_no[0] = 0x61;
            unit_no[1] = 0x64;
            break;
        case 3:
            value[0] = (int)getBulletRatio(id, level - 1);
            value[1] = (int)getBulletRatio(id, level);
            unit_no[0] = 0x71;
            unit_no[1] = 0x74;
            break;
        }
        {
            int j = 1;
            int figure[3];
            if (value[j] == 0x8000) {
                figure[0] = 13;
                figure[1] = 13;
                figure[2] = 13;
            } else {
                for (int i = 0; i < 3; i++) {
                    figure[i] = value[j] % 10;
                    value[j] /= 10;
                }
            }
            bool shown = false;
            for (int i = 2; i >= 0; i--) {
                unit = IdSub.unitPtr(unit_no[j] + i, ID_SHOP_LIST);
                unit->field_0xb3 |= 2;
                unit->field_0xa2 = figure[i];
                if (kind == 3) {
                    if (!shown && figure[i] == 0) {
                        unit->field_0x00 &= ~8;
                    } else {
                        shown = true;
                        unit->field_0x00 |= 8;
                    }
                } else if (kind == 0) {
                    if (i == 2 && figure[2] == 0) {
                        unit->field_0x00 &= ~8;
                    } else {
                        unit->field_0x00 |= 8;
                    }
                } else {
                    unit->field_0x00 |= 8;
                }
            }
        }
        if (level <= level_max && level <= WeaponId2MaxLevel(item->id, kind)) {
            Vec pos;
            ID_UNIT* unit = IdSub.unitPtr(0x40 + kind, ID_SHOP_LIST);
            PSVECAdd(&unit->field_0x90->field_0xd0, &unit->field_0xc0, &pos);
            dispPrice(ID_SHOP_PRICE + kind, 0, merchant->levelupPrice(item, kind, level), &pos, disp_price);
        } else {
            dispPrice(ID_SHOP_PRICE + kind, 0, 0, NULL, 0);
        }
    }
    if (merchant->specialTunable(item)) {
        Vec pos;
        ID_UNIT* price_unit = IdSub.unitPtr(0x44, ID_SHOP_LIST);
        PSVECAdd(&price_unit->field_0x90->field_0xd0, &price_unit->field_0xc0, &pos);
        int price = 0;
        for (int i = 0; i < KIND_NUM; i++) {
            int level_max = merchant->levelMax(item->id, i);
            if (level_max > WeaponId2MaxLevel(item->id, i)) {
                price += merchant->levelupPrice(item, i, level_max);
            }
        }
        dispPrice(ID_SHOP_PRICE + KIND_SPECIAL, 0, price, &pos, disp_price);
        {
            Vec pos;
            unit = IdSub.unitPtr(4, ID_SHOP_LIST);
            PSVECAdd(&unit->field_0x90->field_0xd0, &unit->field_0xc0, &pos);
            int x = (int)((pos.x + 320.0f) * 0.8f);
            int y = (int)((240.0f - pos.y) * 0.8f);
            cMes.setLayout(12, (MessageControl::LAYOUT_TYPE)6);
            cMes.MesSet(0x28, x, y, 0x200A1, 12, 0, 3);
            cMes.setOt(12, 13, 6);
        }
    } else {
        dispPrice(ID_SHOP_PRICE + KIND_SPECIAL, 0, 0, NULL, 0);
    }
}
