/* 97.3%: in the switch the 1 of `case ITEM_TYPE_WEAPON` is loaded on the spot in the game (`li $v0, 1; beq`), here it shares the
   register ($fp, taken out of the loop) with `p->num = 1`. Tried: type in a variable (int, u8), order of the cases, a variable
   for the 1, the forms of the flag for Ashley. Idea: something keeps the loop pass from joining the two constants. */
void cItemMgr::load(_ITEM_SAVE_DATA* data)
{
    ITEM_SAVE* save = data->item;
    cItem* p = item;

    equip = NULL;
    for (int i = 0; i < item_num; i++, p++) {
        if (save[i].id != 0xFFFF) {
            bool ashley = false;

            if (save[i].id & 0x8000) {
                ashley = true;
            }
            construct(p, save[i].id & 0x7FFF);
            if (ashley) {
                p->chara = 1;
            } else {
                p->chara = 0;
            }
            switch (itemType(p->id)) {
            case ITEM_TYPE_WEAPON:
            case ITEM_TYPE_PARTS:
                p->level = save[i].num;
                p->bullet = save[i].bullet;
                p->num = 1;
                break;
            case ITEM_TYPE_FILE:
                p->num = save[i].num;
                p->file_no = save[i].bullet;
                break;
            default:
                p->num = save[i].num;
                break;
            }
            p->x = save[i].x;
            p->y = save[i].y;
            p->rot = save[i].rot;
            p->board = save[i].board;
        } else {
            p->flag = 0;
        }
        if (data->equip_no != 0xFFFF && i == data->equip_no) {
            equip = p;
        }
    }
    weapon_id = data->weapon_id;
}
