#ifndef MERCHANT_H
#define MERCHANT_H

#include "types.h"

class MerchantCharacter;
struct cItem;

struct LEVEL_INFO {
};

struct LEVEL_PRICE {
};

struct MERCHANT_DATA {
};

struct MERCHANT_INFO {
};

struct PRICE_INFO {
};

struct STOCK_INFO {
};

class MerchantCharacter {
public:
    void setChar(MERCHANT_INFO*, MERCHANT_DATA*, PRICE_INFO*, PRICE_INFO*, LEVEL_PRICE*);
};

class Merchant {
public:
    Merchant(MerchantCharacter*);

    void save(MERCHANT_DATA*);
    void load(MERCHANT_DATA*);
    int stockPtr(u16);
    void stockAdd(u16, int);
    void stockSub(u16, int);
    int stockNum(u16);
    int stockNew(u16);
    int stockNew();
    int levelPtr(u16);
    int levelNew(u16);
    int levelNew();
    int levelMax(u16, int);
    int stockSpecial(u16);
    int specialTunable(cItem*);
    int specialTuned(cItem*);
    int tunable(cItem*);
    void makeList();
    int makeSellingList();
    int sellingItemNum();
    int sellingItemNo(int);
    int sellingItemId(u16);
    int makeExerciseList();
    int exerciseItemNum();
    int exerciseItemPtr(int);
    int exerciseItemNo(int);
    int exerciseItemId(u16);
    int buyupPrice(u16, int);
    int buyupPrice(cItem*, int);
    int buyup(cItem*, int, int*);
    int sellPrice(u16, int);
    int sellUnit(u16);
    int sell(u16, int, int*);
    int makeLevelUpList();
    int levelupItemNum();
    int levelupItemPtr(int);
    int levelupItemNo(int);
    int levelupItemId(u16);
    int levelupItemPrice(u16);
    int levelupPrice(u16, int, int);
    int levelupPrice(cItem*, int, int);
};

void MerchantGameInit();
void MerchantRoomInit();
int MerchantDataSize();
void MerchantDataSave(MERCHANT_DATA*);
void MerchantDataLoad(MERCHANT_DATA*);
void stockDataInit(MERCHANT_DATA*);
void stockDataAdd(MERCHANT_DATA*, STOCK_INFO*, u32);
void levelDataInit(MERCHANT_DATA*);
void levelDataAdd(MERCHANT_DATA*, LEVEL_INFO*, u32);

#endif
