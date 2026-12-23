/* 98.83% [flow]: this version has all registers right and one jump too many in case 1.
   With the plain form of case 1 (if dead: { if (!(flag & 1)) { list_em ? pos : on = 0 } } else on = 0) the code has the
   same 425 instructions in the same order and only $s3 / $s4 are swapped (on / the address of pG, 95.29%): on needs one
   more use, one that is gone in the finished code (two equal branches that are joined at the end?).
   `on = 1` directly in front of the switch gives the registers too (98.82%), but the game sets it at the very top.
   No difference: bool / u8 / s8 / u32 for on, u32 for ret_id, other orders of the big condition. */
static inline int etcBreakCk(SCE_AT_DATA* at, SCE_AT_DATA_ITEM* item, cEm** em)
{
    if (getRoomEtcBreak(at->field_0x47, em, 1)) {
            if (SYS_CK(SYSTEM_FLAG_13)) {
                if (item->field_0x2c >= 3 && item->field_0x2c <= 6) {
                    item->field_0x2c = 2;
                }
            }
        if (*GetEtcFlgPtr(at->field_0x47, pG->room_no) & 1) {
            return 1;
        }
    }
    return 0;
}
static inline int modeOff(SCE_AT_DATA* at)
{
    if (pG->field_0x7ec9 == 0) {
        return at->field_0x52 & 2;
    } else {
        return at->field_0x52 & 1;
    }
}

void itemCreate(SCE_AT_DATA* at)
{
    SCE_AT_DATA_ITEM_EX* item;
    cEm* em = NULL;
    int on = 1;
    int player;
    int ret_id;

    if (modeOff(at)) {
        SceAtSetEnable(at->id, false);
        return;
    }

    item = (SCE_AT_DATA_ITEM_EX*)&at->item;
    if (pG->field_0x7eea == 0) {
            player = 1;
        } else {
            player = 2;
        }

    switch (at->field_0x46) {
    case 1: {
        cEm* list_em = GetEmPtrFromList(at->field_0x47);
        on = 0;
        if (CkEmDie(at->field_0x47)) {
            on = 1;
            if (!(item->flag & 1)) {
                if (list_em) {
                    item->pos = list_em->pos;
                } else {
                    on = 0;
                }
            }
        }
        break;
    }
    case 2:
        if (!getRoomEtcBreak(at->field_0x47, &em, 1)) {
            on = 0;
            break;
        }
            if (SYS_CK(SYSTEM_FLAG_13)) {
                if (item->field_0x2c >= 3 && item->field_0x2c <= 6) {
                    item->field_0x2c = 2;
                }
            }
            if (!(*GetEtcFlgPtr(at->field_0x47, pG->room_no) & 1)) {
                on = 0;
                break;
            }
            if (!(item->flag & 1) && em) {
                item->pos = em->pos;
                item->pos.y += 50.0f;
                if (item->field_0x40 == 0.0f) {
                    item->ang_x = 0.0f;
                    item->field_0x40 = 1.0f;
                    item->ang_y = GetXZAngle(&em->pos, &pPL->pos);
                }
            }
        break;
    }

    if (!itemFlgCk(item) && (item->field_0x2e & player || item->field_0x2e == 0) && on == 1) {
        u32 id;
        u32 num;
        Vec ang;
        ang.x = item->ang_x;
        ang.y = item->ang_y;
        ang.z = item->field_0x40;
        int ret_id = SceAtCheckSystemItemSet(item->id, id, num, item->pos, ang);
                if (ret_id != 1) {
            at->flag &= ~1;
            itemFlgOn(item);
            return;
        }
        if (item->id != id) {
            item->id = id;
            item->num = num;
            int no = saveItemFree();
            if (no >= 0) {
                pG->save_item[no].field_0x04 = pG->room_no;
                pG->save_item[no].field_0x00 = ret_id;
                pG->save_item[no].field_0x01 = at->id;
                pG->save_item[no].field_0x06 = id;
                pG->save_item[no].field_0x08 = num;
                pG->save_item[no].field_0x02 = 0xFF;
            }
        }
        at->field_0x46 = 0;
        at->field_0x47 = 0;
        if (!(item->flag & 0x80)) {
            if (!(at->hit_type & 8)) {
                at->hit_type = 8;
                at->act_type = 0x28;
            } else {
                at->hit_type &= 0x7F;
            }
        } else {
            at->hit_type = 2;
        }
        if (!(item->flag & 1)) {
            if (item->flag & 0x10) {
                if (item->model) {
                    item->pos = item->model->pos;
                }
                if (itemFindFlgCk(item) == 1) {
                    item->flag &= ~0x10;
                    item->pos.y = EatMgr.getFloor(&item->pos, NULL, 0.0f, 100000.0f, 0);
                    item->field_0x40 = 0.0f;
                    item->field_0x2c = 2;
                }
            }
            if (item->flag & 0x40) {
                if (itemFindFlgCk(item) == 1) {
                    item->flag &= ~0x40;
                    item->pos.y = EatMgr.getFloor(&item->pos, NULL, 0.0f, 100000.0f, 0);
                    item->field_0x2c = 2;
                }
            }
        }
        if (!(item->flag & 2)) {
            SceAtItemAutoArea(at->area, item->pos, item->field_0x34);
        }
        if (item->field_0x2c == 6) {
            item->field_0x2c = itemEffType(item->id);
        }
        if (item->model == NULL) {
            u32 bin;
            u32 tpl;
            int ret;

            switch (item->id) {
                        case 0x106:
                        case 0x107:
                        case 0x108:
                        case 0x109:
                        case 0x10A:
                            ret = 1;
                            bin = pG->field_0x50[8] + (u32)pG->field_0x50;
                            tpl = pG->field_0x50[9] + (u32)pG->field_0x50;
                            break;
                        default:
                            ret = ItemGetBinTplAddr(item->id, &bin, &tpl) != 0;
                            if (!ret) {
                                bin = pG->field_0x50[8] + (u32)pG->field_0x50;
                                tpl = pG->field_0x50[9] + (u32)pG->field_0x50;
                            }
                            break;
                        }
            if (item->flag & 0x10) {
                SceAtSetShootDownItem((SCE_AT_ITEM*)at, bin, tpl);
                if (item->field_0x2d == 0) {
                    itemEffSet(at, at->item.model);
                }
            } else if (item->flag & 0x40) {
                SceAtSetItemModel((SCE_AT_ITEM*)at, setItemObj(bin, tpl, vecZero, vecZero));
                if (!ret && item->field_0x2c == 0) {
                    item->field_0x2c = 1;
                }
                ((cItemObj*)at->item.model)->speed = 0.0f;
                if (item->field_0x2d == 0) {
                    itemEffSet(at, at->item.model);
                }
            } else {
                if (ret == 1) {
                    SceAtSetItemModel((SCE_AT_ITEM*)at, setItemObj(bin, tpl, vecZero, vecZero));
                } else if (item->field_0x2c == 0) {
                    item->field_0x2c = 1;
                }
                if (item->field_0x2d == 0) {
                    itemEffSet(at, NULL);
                }
            }
        } else {
            item->model->be_flag |= 2;
            if (item->field_0x2d == 0) {
                itemEffSet(at, NULL);
            }
        }
        itemParentSet(at);
    } else {
        at->flag &= ~1;
        if (item->model) {
            item->model->be_flag &= ~2;
        }
    }
}
