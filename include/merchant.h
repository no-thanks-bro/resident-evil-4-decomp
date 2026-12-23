#ifndef MERCHANT_H
#define MERCHANT_H

#include "types.h"

struct cItem;

/* What a merchant is like. */
struct MERCHANT_INFO {
    s8 field_0x00[4];                /* 0x00 */
    s8 field_0x04[3];                /* 0x04 */
    s8 buyup_favor;                  /* 0x07: added to the favor when the player sells him something */
    s32 big_sell;                    /* 0x08: from here on it was much money */
    s8 big_sell_favor;               /* 0x0C: added to the favor when the player buys something */
    s8 sell_favor;                   /* 0x0D: the same for less money */
    s8 field_0x0e[10];               /* 0x0E */
};

/* What one thing costs; a list ends with id 0xFFFF. */
struct PRICE_INFO {
    u16 id;                          /* 0x00 */
    u16 price;                       /* 0x02: in tens */
    u8 unit;                         /* 0x04: how many are sold at once */
};

/* What it costs to tune a weapon up, from level 2 on, in tens. */
struct LEVEL_PRICE {
    u16 id;                          /* 0x00 */
    s16 power[7];                    /* 0x02 */
    s16 speed[3];                    /* 0x10 */
    s16 reload[3];                   /* 0x16 */
    s16 charge[7];                   /* 0x1C */
};

/* What the merchant has. */
struct STOCK_INFO {
    u16 id;                          /* 0x00 */
    s16 num;                         /* 0x02 */
    s8 is_new;                       /* 0x04 */
    u8 field_0x05[3];                /* 0x05 */
};

/* How far the merchant can tune a weapon up. */
struct LEVEL_INFO {
    u16 id;                          /* 0x00 */
    u8 level[4];                     /* 0x02: power, speed, reload, charge */
    u8 is_new;                       /* 0x06 */
};

#define STOCK_NUM 64
#define LEVEL_NUM 32

struct MERCHANT_DATA {
    STOCK_INFO stock[STOCK_NUM];     /* 0x000 */
    LEVEL_INFO level[LEVEL_NUM];     /* 0x200 */
    s8 favor;                        /* 0x300 */
    s8 field_0x301;                  /* 0x301 */
    s8 discount;                     /* 0x302: in percent */
    s8 field_0x303;                  /* 0x303 */
};

class MerchantCharacter {
public:
    MERCHANT_INFO* info;             /* 0x00 */
    MERCHANT_DATA* data;             /* 0x04 */
    PRICE_INFO* sell_price;          /* 0x08 */
    PRICE_INFO* buyup_price;         /* 0x0C */
    LEVEL_PRICE* level_price;        /* 0x10 */

    MerchantCharacter() {}
    ~MerchantCharacter() {}
    void setChar(MERCHANT_INFO*, MERCHANT_DATA*, PRICE_INFO*, PRICE_INFO*, LEVEL_PRICE*);
};

#define MERCHANT_LIST_NUM 255

/* The shop while it is open. "exercise" are the things of the player that the merchant buys. */
class Merchant {
public:
    MERCHANT_INFO* info;             /* 0x000 */
    PRICE_INFO* sell_price;          /* 0x004 */
    PRICE_INFO* buyup_price;         /* 0x008 */
    LEVEL_PRICE* level_price;        /* 0x00C */
    STOCK_INFO stock[STOCK_NUM];     /* 0x010 */
    LEVEL_INFO level[LEVEL_NUM];     /* 0x210 */
    s8 favor;                        /* 0x310: 0 to 100 */
    s8 field_0x311;                  /* 0x311 */
    s8 discount;                     /* 0x312: in percent, for one sale */
    s8 field_0x313;                  /* 0x313 */
    u8 exercise_num;                 /* 0x314 */
    u8 selling_num;                  /* 0x315 */
    u8 levelup_num;                  /* 0x316 */
    u16 exercise_list[MERCHANT_LIST_NUM]; /* 0x318: places in ItemMgr */
    u16 selling_list[MERCHANT_LIST_NUM];  /* 0x516: places in sell_price */
    u16 levelup_list[MERCHANT_LIST_NUM];  /* 0x714: places in ItemMgr, or 0x8000 | id */
    /* size 0x914 */

    Merchant(MerchantCharacter*);

    void save(MERCHANT_DATA*);
    void load(MERCHANT_DATA*);
    STOCK_INFO* stockPtr(u16);
    void stockAdd(u16, int);
    void stockSub(u16, int);
    int stockNum(u16);
    bool stockNew(u16);
    bool stockNew();
    LEVEL_INFO* levelPtr(u16);
    bool levelNew(u16);
    bool levelNew();
    int levelMax(u16, int);
    bool stockSpecial(u16);
    bool specialTunable(cItem*);
    bool specialTuned(cItem*);
    bool tunable(cItem*);
    void makeList();
    int makeSellingList();
    int sellingItemNum();
    PRICE_INFO* sellingItemNo(int);
    PRICE_INFO* sellingItemId(u16);
    int makeExerciseList();
    int exerciseItemNum();
    cItem* exerciseItemPtr(int);
    PRICE_INFO* exerciseItemNo(int);
    PRICE_INFO* exerciseItemId(u16);
    int buyupPrice(u16, int);
    int buyupPrice(cItem*, int);
    bool buyup(cItem*, int, int*);
    int sellPrice(u16, int);
    int sellUnit(u16);
    bool sell(u16, int, int*);
    int makeLevelUpList();
    int levelupItemNum();
    cItem* levelupItemPtr(int);
    LEVEL_INFO* levelupItemNo(int);
    LEVEL_INFO* levelupItemId(u16);
    LEVEL_PRICE* levelupItemPrice(u16);
    int levelupPrice(u16, int, int);
    int levelupPrice(cItem*, int, int);
};

#define MERCHANT_NUM 1

void MerchantGameInit();
void MerchantRoomInit();
int MerchantDataSize();
void MerchantDataSave(MERCHANT_DATA*);
void MerchantDataLoad(MERCHANT_DATA*);
void stockDataInit(MERCHANT_DATA*);
void stockDataAdd(MERCHANT_DATA*, STOCK_INFO*, u32);
void levelDataInit(MERCHANT_DATA*);
void levelDataAdd(MERCHANT_DATA*, LEVEL_INFO*, u32);

extern MerchantCharacter merchantChar;
extern MERCHANT_DATA merchantData[MERCHANT_NUM];
extern STOCK_INFO stock_1st_mission[];

extern STOCK_INFO stock_2st_first[];
extern LEVEL_INFO level_r200[];

extern MERCHANT_INFO merchant_info_A;
extern LEVEL_PRICE level_price[];
extern PRICE_INFO g_item_price_tbl[];
extern LEVEL_INFO level_null[];
extern STOCK_INFO stock_r11c[];
extern STOCK_INFO stock_r11c_after_event[];

#endif
