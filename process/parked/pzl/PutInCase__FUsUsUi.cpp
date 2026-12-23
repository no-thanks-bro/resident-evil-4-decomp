/* 97.6% [regs], 6 places, with the made-up variable `one` (95.5% without it). Two values sit in $s0 in the game although nothing
   here makes them live over a call: a 1 that is loaded in front of itemInfo() and used for `type == 1` and `num = 1`, and
   `now` = ItemMgr.get_item at the end (here $a0).
   Tried: `now` declared at the top, set to &item or NULL there, x as a variable of the whole function that starts with 1,
   switch over the type, max = 1 first, the forms of get().
   Idea: both are variables of the whole function that are used in more places (as `max` in pzlPlayer::movePiece). */
int PutInCase(u16 id, u16 num, u32 size)
{
    int ret = 0;
    cItem item;
    ITEM_INFO info;
    int one = 1;
    u16 max;

    itemInfo(id, &info);
    if (info.type == one || info.type == ITEM_TYPE_PARTS) {
        if (num == 0) {
            num = 1;
        }
        max = 1;
    } else {
        if (num == 0) {
            num = info.num;
        }
        max = info.num_max;
    }
    if (num > max) {
        num = max;
    }

    ItemMgr.ordering(id);
    int space = 0;
    for (int i = 0; i < ItemMgr.order_num; i++) {
        space += max - ItemMgr.order[i].item->num;
    }
    if (space >= num) {
        u16 rest = num;
        for (int i = 0; i < ItemMgr.order_num; i++) {
            cItem* item = ItemMgr.order[i].item;
            u16 add = max - item->num;
            if (add >= rest) {
                item->num += rest;
                break;
            }
            item->num = max;
            rest -= add;
        }
        return 1;
    }

    pzlPlayer* pl = new pzlPlayer;
    if (pl == NULL) {
        return 0;
    }
    if (!pl->init(size)) {
        delete pl;
        return 0;
    }

    ItemMgr.construct(&item, id);
    item.flag |= 1;
    item.num = num;
    pl->appendExtraPiece(&item);
    pl->inHandExtraPiece();

    pzlPiece* p = pl->extra;
    int w = pl->item_case->w;
    int h = pl->item_case->h;
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            p->x = x + p->ofs_x;
            p->y = y + p->ofs_y;
            if (pl->putPiece(pl->item_case)) {
                ret = 1;
                goto end;
            }
        }
    }
    p->orientation(1);
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            p->x = x + p->ofs_x;
            p->y = y + p->ofs_y;
            if (pl->putPiece(pl->item_case)) {
                ret = 1;
                goto end;
            }
        }
    }
end:
    pl->save();
    if (ret) {
        ItemMgr.ordering(id);
        u16 rest = num;
        for (int i = 0; i < ItemMgr.order_num; i++) {
            cItem* now = ItemMgr.order[i].item;
            u16 add = max - now->num;
            now->num = max;
            rest -= add;
        }
        ItemMgr.get(id, rest);
        cItem* now = ItemMgr.get_item;
        if (now) {
            now->x = item.x;
            now->y = item.y;
            now->rot = item.rot;
            now->board = item.board;
        }
    }
    pl->quit();
    delete pl;
    return ret;
}
