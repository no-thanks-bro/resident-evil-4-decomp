/* idSet__11ItemExamine, 0x208650. Best 87.28% [referent] as it stands here (all includes are in src/examine.cpp).
   Left: 1. `lui v0,%hi(SubScreenWk); addiu v0,v0,%lo; lw a1,0x24C(v0)` for each single use, made anew behind each call; ours folds to
   `%lo(SubScreenWk+0x24C)`. A pointer that is used twice stays (SubScreenWait2 matches with `SUB_SCREEN* wk = &SubScreenWk;`), one that is
   used once is folded. A `volatile SUB_SCREEN*` gives the game's form (89.02%), but then the pointer lives across the call in case 2.
   Not different: inline functions with the pointer or the data as parameter, `do {} while (0)`, a cast.
   2. `lhu a0, 0x60(s2)` in the delay slots of the inner switch (`beql`), v0 against v1 for the second number (0x14($sp)): probably one cause. */
void ItemExamine::idSet()
{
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
        id_sys->set((_ID_FILE_HEADER*)DataAdr(SubScreenWk.field_0x24c, 15), 0xFF, (ID_CLASS)0x27, 0xF, 3, 0);
        if (itemType(id) == ITEM_TYPE_WEAPON && id != 0x52 && id != 0x41) {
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
                    ID_UNIT* unit = id_sys->unitPtr(num_no + j, (ID_CLASS)0x27);
                    unit->field_0xb3 |= 2;
                    unit->field_0xa2 = digit[j];
                    if (i == 3) {
                        if (shown || digit[j]) {
                            shown = 1;
                            unit->field_0x00 |= 8;
                        } else {
                            unit->field_0x00 &= ~8;
                        }
                    } else if (i == 0 && j == 2 && digit[2] == 0) {
                        unit->field_0x00 &= ~8;
                    } else {
                        unit->field_0x00 |= 8;
                    }
                }
                for (int j = 0; j < 6; j++) {
                    ID_UNIT* unit = id_sys->unitPtr(lamp_no + j, (ID_CLASS)0x27);
                    if (j < WeaponId2MaxLevel(id, i)) {
                        unit->field_0x00 |= 8;
                    } else {
                        unit->field_0x00 &= ~8;
                    }
                    ID_UNIT* over = IdSub.unitPtr(1, (ID_CLASS)0x27);
                    ID_UNIT* on = IdSub.unitPtr(2, (ID_CLASS)0x27);
                    ID_UNIT* off = IdSub.unitPtr(3, (ID_CLASS)0x27);
                    int level = level_no[i];
                    ID_UNIT* color = off;
                    if (j < level) {
                        color = WeaponId2MaxLevel(id, i) < level ? over : on;
                    }
                    unit->field_0x130 = color->field_0x130;
                    unit->field_0x131 = color->field_0x131;
                    unit->field_0x132 = color->field_0x132;
                    unit->field_0x133 = color->field_0x133;
                }
            }
        } else {
            ID_UNIT* unit = id_sys->unitPtr(0, (ID_CLASS)0x27);
            unit->field_0x00 &= ~8;
            unit->field_0xb2 |= 0xF;
        }
        break;
    }
    case 2:
        id_sys->set((_ID_FILE_HEADER*)DataAdr(SubScreenWk.field_0x270, 8), 0xFF, (ID_CLASS)0x27, 0xF, 3, 0);
        id_sys->set((_ID_FILE_HEADER*)DataAdr(SubScreenWk.field_0x270, 9), 0xFF, (ID_CLASS)0x27, 0xF, 3, 0);
        break;
    }
    switch (mode) {
    case 0:
    case 1:
        id_sys->set((_ID_FILE_HEADER*)DataAdr(pG->field_0x50, 30), 0xFF, (ID_CLASS)0x26, 0xD, 0, 0);
        break;
    case 2:
        id_sys->set((_ID_FILE_HEADER*)DataAdr(SubScreenWk.field_0x270, 7), 0xFF, (ID_CLASS)0x26, 0xD, 0, 0);
        break;
    }
}

