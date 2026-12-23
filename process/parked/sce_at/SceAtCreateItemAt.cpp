/* 86.05% [flow], 213 instructions, the game 215. SceAtReserveItemAt matches with the same saveItemSet. */
int SceAtCreateItemAt(const tagVec& pos, u16 id, u32 num, s8 eff_type, int save_no, cModel* parent, short parts)
{
    SCE_AT_DATA* at = (SCE_AT_DATA*)mem_calloc(sizeof(SCE_AT_DATA), NULL, 0, true, 13, 16);
    float height;
    u32 bin;
    u32 tpl;

    if (at == NULL) {
        return -1;
    }
    if (!newId(&at->id)) {
        return -1;
    }
    if (save_no < 0) {
        if (itemSaveCk(id, eff_type) == 1) {
            save_no = saveItemFree();
            if (save_no >= 0) {
                saveItemSet(save_no, pos, id, num, eff_type);
                at->item.flag |= 8;
            }
        } else if (save_no == -1) {
            at->item.field_0x31 = 0x3D;
            at->item.flag |= 0x20;
        }
    } else {
        at->item.flag |= 8;
    }
    at->flag = 7;
    at->parent = parent;
    at->parts = parts;
    at->field_0x37 |= 1;
    at->type = 3;
    at->who = 1;
    at->priority = 8;
    at->act_type = 0x28;
    at->hit_type = 8;
    SceAtItemAutoArea(at->area, pos, 0.0f);
    at->item.id = id;
    at->item.flag_no = 0;
    at->item.num = num;
    at->item.room_flag_no = 0;
    if (eff_type >= -1 && (eff_type <= 0 || eff_type == 6)) {
        at->item.field_0x2c = itemEffType(id);
    } else {
        at->item.field_0x2c = eff_type;
    }
    at->item.save_no = save_no;
    at->item.model = NULL;
    if (at->item.field_0x2c == 8) {
        height = 1000.0f;
    } else {
        height = 100.0f;
    }
    at->item.pos.x = pos.x;
    at->item.pos.y = pos.y + height;
    at->item.pos.z = pos.z;
    if (ItemGetBinTplAddr(id, &bin, &tpl)) {
        SceAtSetItemModel((SCE_AT_ITEM*)at, setItemObj(bin, tpl, vecZero, vecZero));
    }
    if (at->item.field_0x2c != 7 && at->item.field_0x2c != 8) {
        if (at->item.model) {
            at->item.model->be_flag &= ~2;
        }
    }
    itemParentSet(at);
    itemEffSet(at, NULL);
    AddPrim(&pSceAtSys->ot[at->priority], &at->tag);
    return at->id;
}
