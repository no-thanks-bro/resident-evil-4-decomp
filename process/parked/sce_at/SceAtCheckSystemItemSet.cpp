/* 98.97% [regs]: only the block in front of EmSetEvent is left. The game loads 1 into $v1, then 1000 into $v0 (ours the other way round, or with the registers swapped). All orders of the three assignments and locals for the two numbers tried. */
int SceAtCheckSystemItemSet(u32 id, u32& item_id, u32& num, const tagVec& pos, const tagVec& ang)
{
    switch (id) {
    case 0x1000: {
        EM_LIST list;
        list.id = 0x24;
                list.type = 0;
                list.field_0x03 = 0;
                list.field_0x04 = 1;
                list.pos_x = (s16)(pos.x / 10.0f);
                list.pos_y = (s16)(pos.y / 10.0f);
                list.pos_z = (s16)(pos.z / 10.0f);
                if (ang.z > 0.0f) {
                    list.ang_x = (s16)(ang.x * RAD_TO_DEG) * 0x8000 / 360;
                    list.ang_y = (s16)(ang.y * RAD_TO_DEG) * 0x8000 / 360;
                    list.ang_z = 0;
                } else {
                    list.ang_x = 0;
                    list.ang_y = 0;
                    list.ang_z = 0;
                }
                int one = 1;
                        list.hp = 1000;
                        list.field_0x1a = one;
                        list.field_0x0b = 0;
        EmSetEvent(&list);
        break;
    }
    case 0x1001:
        if (RandomItemCk(0x10, item_id, num, 0) == 1) {
            return 1;
        }
        item_id = 0xFFFF;
                num = 0;
                return 0;
    case 0x1002:
        if (RandomItemCk(0x10, item_id, num, 1) == 1) {
            return 1;
        }
        item_id = 0xFFFF;
                num = 0;
                return 0;
    case 0x1003:
        switch (pG->field_0x7eea) {
        case 0:
        case 1:
        default:
            item_id = 0x18;
            num = 15;
            break;
        case 2:
            item_id = 0x20;
            num = 100;
            break;
        case 4:
            item_id = 0x72;
            num = 20;
            break;
        case 3:
        case 5:
            item_id = 1;
            num = 1;
            break;
        }
        return 1;
    case 0x1004:
        switch (pG->field_0x7eea) {
        case 0:
        case 1:
        default:
            item_id = 0x18;
            num = 10;
            break;
        case 2:
            item_id = 7;
            num = 10;
            break;
        case 4:
            item_id = 0x72;
            num = 10;
            break;
        case 3:
            item_id = 0x20;
            num = 50;
            break;
        case 5:
            item_id = 0;
            num = 5;
            break;
        }
        return 1;
    case 0x1005:
        switch (pG->field_0x7eea) {
        case 4:
            item_id = 0xE;
            num = 1;
            break;
        case 3:
            item_id = 0x20;
            num = 25;
            break;
        case 0:
        case 1:
        case 2:
        case 5:
        default:
            item_id = 4;
            num = 20;
            break;
        }
        return 1;
    default:
        if (id < 0x1000) {
            item_id = id;
            num = 0;
            return 1;
        }
        break;
    }
        item_id = 0xFFFF;
        num = 0;
        return 0;
}
