/* The text below is a MATCH with the compiler copy of process/notes/S3_widths.md (constants of two widths not joined); 97.27% with the present one. */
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
                p->level = save[i].num;
                p->bullet = save[i].bullet;
                p->num = 1;
                break;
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
