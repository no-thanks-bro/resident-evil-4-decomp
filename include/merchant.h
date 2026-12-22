#ifndef MERCHANT_H
#define MERCHANT_H

#include "types.h"

struct PRICE_INFO;
struct MERCHANT_INFO;
struct MERCHANT_DATA;
struct LEVEL_PRICE;
class MerchantCharacter;
struct cItem;

struct LEVEL_INFO {
    u16 field_0x00;                  /* 0x00 ? */
    u8 field_0x02[6];                /* 0x02 ? */
    u16 field_0x08;                  /* 0x08 ? */
    u8 field_0x0a[0x2];              /* 0x0A */
    /* size 0xC or more */
};

struct LEVEL_PRICE {
};

struct MERCHANT_DATA {
    u16 field_0x00;                  /* 0x00 */
    s16 field_0x02;                  /* 0x02 ? */
    u8 field_0x04;                   /* 0x04 ? */
    u8 field_0x05[0x3];              /* 0x05 */
    u16 field_0x08;                  /* 0x08 */
    u8 field_0x0a[0x2];              /* 0x0A */
    u8 field_0x0c;                   /* 0x0C ? */
    u8 field_0x0d[0x3];              /* 0x0D */
    long field_0x10;                 /* 0x10 ? */
    long field_0x18;                 /* 0x18 ? */
    long field_0x20;                 /* 0x20 ? */
    long field_0x28;                 /* 0x28 ? */
    long field_0x30;                 /* 0x30 ? */
    u8 field_0x38[14][0x20];         /* 0x38 ?: long first in each */
    u8 field_0x1f8[0x8];             /* 0x1F8 */
    u16 field_0x200;                 /* 0x200 */
    u8 field_0x202[4];               /* 0x202 ? */
    u8 field_0x206;                  /* 0x206 ? */
    u8 field_0x207[0x1];             /* 0x207 */
    u16 field_0x208;                 /* 0x208 */
    u8 field_0x20a[0x4];             /* 0x20A */
    u8 field_0x20e;                  /* 0x20E ? */
    u8 field_0x20f[0x1];             /* 0x20F */
    long field_0x210;                /* 0x210 ? */
    long field_0x218;                /* 0x218 ? */
    long field_0x220;                /* 0x220 ? */
    long field_0x228;                /* 0x228 ? */
    long field_0x230;                /* 0x230 ? */
    u8 field_0x238[6][0x20];         /* 0x238 ?: long first in each */
    u8 field_0x2f8[0x8];             /* 0x2F8 */
    u8 field_0x300;                  /* 0x300 */
    u8 field_0x301;                  /* 0x301 */
    u8 field_0x302;                  /* 0x302 */
    u8 field_0x303;                  /* 0x303 */
    u8 field_0x304[0x4];             /* 0x304 */
    /* size 0x308 or more */
};

struct MERCHANT_INFO {
};

struct PRICE_INFO {
};

struct STOCK_INFO {
};

class MerchantCharacter {
public:
    MERCHANT_INFO* field_0x00;       /* 0x00 ? */
    MERCHANT_DATA* field_0x04;       /* 0x04 */
    PRICE_INFO* field_0x08;          /* 0x08 ? */
    PRICE_INFO* field_0x0c;          /* 0x0C ? */
    LEVEL_PRICE* field_0x10;         /* 0x10 ? */
    /* size 0x14 or more */

    void setChar(MERCHANT_INFO*, MERCHANT_DATA*, PRICE_INFO*, PRICE_INFO*, LEVEL_PRICE*);
};

class Merchant {
public:
    void* field_0x00;                /* 0x00 */
    void* field_0x04;                /* 0x04 */
    void* field_0x08;                /* 0x08 */
    void* field_0x0c;                /* 0x0C */
    u16 field_0x10;                  /* 0x10 */
    u8 field_0x12[0x2];              /* 0x12 */
    s8 field_0x14;                   /* 0x14 ? */
    u8 field_0x15[0x3];              /* 0x15 */
    u16 field_0x18;                  /* 0x18 */
    u8 field_0x1a[0x2];              /* 0x1A */
    s8 field_0x1c;                   /* 0x1C ? */
    u8 field_0x1d[0x3];              /* 0x1D */
    s32 field_0x20;                  /* 0x20 ? */
    u8 field_0x24[0x4];              /* 0x24 */
    s32 field_0x28;                  /* 0x28 ? */
    u8 field_0x2c[0x4];              /* 0x2C */
    s32 field_0x30;                  /* 0x30 ? */
    u8 field_0x34[0x4];              /* 0x34 */
    s32 field_0x38;                  /* 0x38 ? */
    u8 field_0x3c[0x4];              /* 0x3C */
    s32 field_0x40;                  /* 0x40 ? */
    u8 field_0x44[0x4];              /* 0x44 */
    u8 field_0x48[14][0x20];         /* 0x48 ?: int first in each */
    u8 field_0x208[0x8];             /* 0x208 */
    u16 field_0x210;                 /* 0x210 */
    u8 field_0x212[0x4];             /* 0x212 */
    u8 field_0x216;                  /* 0x216 ? */
    u8 field_0x217[0x1];             /* 0x217 */
    u16 field_0x218;                 /* 0x218 */
    u8 field_0x21a[0x4];             /* 0x21A */
    u8 field_0x21e;                  /* 0x21E ? */
    u8 field_0x21f[0x1];             /* 0x21F */
    s32 field_0x220;                 /* 0x220 ? */
    u8 field_0x224[0x4];             /* 0x224 */
    s32 field_0x228;                 /* 0x228 ? */
    u8 field_0x22c[0x4];             /* 0x22C */
    s32 field_0x230;                 /* 0x230 ? */
    u8 field_0x234[0x4];             /* 0x234 */
    s32 field_0x238;                 /* 0x238 ? */
    u8 field_0x23c[0x4];             /* 0x23C */
    s32 field_0x240;                 /* 0x240 ? */
    u8 field_0x244[0x4];             /* 0x244 */
    u8 field_0x248[6][0x20];         /* 0x248 ?: int first in each */
    u8 field_0x308[0x8];             /* 0x308 */
    u8 field_0x310;                  /* 0x310 ? */
    u8 field_0x311;                  /* 0x311 */
    u8 field_0x312;                  /* 0x312 ? */
    u8 field_0x313;                  /* 0x313 */
    u8 field_0x314;                  /* 0x314 */
    u8 field_0x315;                  /* 0x315 */
    u8 field_0x316;                  /* 0x316 */
    u8 field_0x317[0x1];             /* 0x317 */
    u16 field_0x318[255];            /* 0x318 */
    u16 field_0x516[255];            /* 0x516 */
    u16 field_0x714;                 /* 0x714 */
    u8 field_0x716[0x1fe];           /* 0x716 */
    /* size 0x914 */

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
    cItem* exerciseItemPtr(int);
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
    cItem* levelupItemPtr(int);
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

extern MERCHANT_DATA merchantData;
extern STOCK_INFO stock_1st_mission[];

#endif
