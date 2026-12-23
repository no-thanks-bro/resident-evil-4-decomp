#ifndef SS_SHOP_H
#define SS_SHOP_H

#include "types.h"
#include "ss_lib.h"

class PzzlThinking;
class PieceSelect;
class CaseChange;
class ShopTopMenu;
class SellMenuSelect;
class SellItemNum;
class SellConfirm;
class BuyMenuSelect;
class BuyItemNum;
class BuyConfirm;
class BuyPuzzleEnd;
class LvUpMenuSelect;
class LvUpItemSelect;
class LvUpConfirm;

/* The first state: waits for the data. */
class SsShopInit : public SWidget {
public:
    int step;                        /* 0x10 */

    SsShopInit() : SWidget(1) {}
    virtual void init(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

/* The shop itself */
class SsShopMain : public SWidget {
public:
    PzzlThinking* thinking;          /* 0x10 */
    int field_0x14;                  /* 0x14 */
    int field_0x18;                  /* 0x18 */
    PieceSelect* piece_select;       /* 0x1C */
    CaseChange* case_change;         /* 0x20 */
    ShopTopMenu* top_menu;           /* 0x24 */
    SellMenuSelect* sell_menu;       /* 0x28 */
    SellItemNum* sell_num;           /* 0x2C */
    SellConfirm* sell_confirm;       /* 0x30 */
    BuyMenuSelect* buy_menu;         /* 0x34 */
    BuyItemNum* buy_num;             /* 0x38 */
    BuyConfirm* buy_confirm;         /* 0x3C */
    BuyPuzzleEnd* buy_puzzle_end;    /* 0x40 */
    LvUpMenuSelect* lvup_menu;       /* 0x44 */
    LvUpItemSelect* lvup_item;       /* 0x48 */
    LvUpConfirm* lvup_confirm;       /* 0x4C */
    Widget<SUB_SCREEN>* now;         /* 0x50 */
    Widget<SUB_SCREEN>* next_state;  /* 0x54 */

    SsShopMain() : SWidget(1) {}
    virtual void init(SUB_SCREEN*);
    virtual void quit(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

#endif
