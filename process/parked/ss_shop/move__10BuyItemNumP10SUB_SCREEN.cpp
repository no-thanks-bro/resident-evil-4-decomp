/* 90.53%, class regs: 486 of 486 instructions, only `this` (ours s5, the game s4) and the width of the board
 * (ours s4, the game s5) are exchanged. Tried without effect: six more uses of `this`; the search as an inline with
 * the sizes as parameters, as s8, with while, with `return`; the inlines of ss_pzzl (extraPiecePut); other scopes of
 * the variables. As an inline that returns bool: +6 instructions.
 * Next idea: the width must be used less or live longer (its priority is too high); look for what else holds it.
 * `static` functions of the file and the inlines are those of src/modules/ss_shop.cpp. */
inline void putBesideCase(pzlPlayer* player)
{
    pzlPiece* piece = player->extra;
    int w = player->side_board->w;
    int h = player->side_board->h;
    int x;
    int y;

    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            piece->x = x + piece->ofs_x;
            piece->y = y + piece->ofs_y;
            if (player->putPiece(player->side_board)) {
                goto end;
            }
        }
    }
    piece->orientation(1);
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            piece->x = x + piece->ofs_x;
            piece->y = y + piece->ofs_y;
            if (player->putPiece(player->side_board)) {
                goto end;
            }
        }
    }
end:
    player->board = player->side_board;
    player->getPiece(player->board);
}

void BuyItemNum::move(SUB_SCREEN* wk)
{
    SS_SHOP_WORK* shop = wk->shop;
    Merchant* merchant = wk->field_0x398;
    ID_UNIT* unit;
    itemPiece* piece;

    dispBuyList(wk, LINE_NUM, true);
    switch (step) {
    case 0:
        if (searchItemPieceData(shop->buy_id, piece_info)) {
        step = 1;
        if (pG->money >= merchant->sellPrice(shop->buy_id, shop->num)) {
            switch (shop->buy_id) {
            case 0x03:
                mes_no = 11;
                break;
            case 0x34:
            case 0x35:
            case 0x53:
            case 0x6D:
                mes_no = 12;
                break;
            case 0x36:
                mes_no = 13;
                break;
            case 0x37:
                mes_no = 14;
                break;
            case 0x40:
                mes_no = 16;
                break;
            case 0x21:
                mes_no = 15;
                break;
            case 0x25:
                mes_no = 17;
                break;
            case 0x29:
                mes_no = 18;
                break;
            default:
                mes_no = 10;
                break;
            }
            SndCall(0, 9, NULL, 0, 0, NULL);
        } else {
            mes_no = 19;
            SndCall(0, 0x19, NULL, 0, 0, NULL);
        }
        ID_UNIT* unit = IdSub.unitPtr(0xFC, ID_SHOP_ITEM);
        int x = (int)((unit->field_0xc0.x + 320.0f) * 0.8f);
        int y = (int)((240.0f - unit->field_0xc0.y) * 0.8f);
        x += mes_ofs_x;
        int no = mes_no;
        if (isEnglishUS()) {
            cMes.MesSet(msg_tbl[no].mes, x, y, 0x20801, 1, 0, 3);
        } else {
            cMes.MesSet(msg_tbl[no].mes, x, y, 0x20841, 1, 0, 3);
        }
        voicePlay(wk, msg_tbl[mes_no].voice);
        } else {
            shop->in_case = 0;
            shop->puzzle_end = 0;
            change(0, wk);
            break;
        }
    case 1:
        if (Key.trg & KEY_CANCEL) {
            cMes.Delete(1);
            change(1, wk);
            SndCall(0, 5, NULL, 0, 0, NULL);
            voiceStop(wk);
            break;
        }
        if (mes_no != 19) {
            answer = cMes.getMes(1)->result;
            if (answer != 0) {
                shop->in_case = 0;
                switch (answer) {
                case 1:
                    ItemMgr.construct(&shop->buy_item, shop->buy_id);
                    shop->buy_item.flag |= 1;
                    shop->buy_item.num = shop->num;
                    wk->field_0x330->appendExtraPiece(&shop->buy_item);
                    wk->field_0x330->inHandExtraPiece();
                    putBesideCase(wk->field_0x330);
                    piece = (itemPiece*)wk->field_0x330->extra;
                    pieceModelSet(piece);
                    pieceModelOrientation(wk, piece);
                    wk->field_0x334 = 1;
                    shop->in_case = 1;
                    dispItemModel(0, false);
                    change(2, wk);
                    unit = IdSub.unitPtr(0xFA, ID_SHOP_ITEM);
                    unit->field_0xb2 |= 0xF;
                    unit = IdSub.unitPtr(0xF9, ID_SHOP_ITEM);
                    unit->field_0xb2 |= 0xF;
                    IdSub.unitPtr(0xFA, ID_SHOP_LIST)->field_0xb2 |= 0xF;
                    for (int i = 0; i < LINE_NUM; i++) {
                        dispPrice(ID_SHOP_PRICE + i, 0, 0, NULL, 0);
                    }
                    SndCall(0, 0x18, NULL, 0, 0, NULL);
                    break;
                case 2:
                    change(1, wk);
                    SndCall(0, 5, NULL, 0, 0, NULL);
                    break;
                }
                voiceStop(wk);
                break;
            }
        }
        if (mes_no == 19 && (Key.trg & KEY_OK)) {
            cMes.Delete(1);
            change(1, wk);
            SndCall(0, 5, NULL, 0, 0, NULL);
        }
        break;
    }
}
