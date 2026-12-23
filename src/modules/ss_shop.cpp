#include "fade_white.h"
#include "cockpit.h"
#include "dvd.h"
#include "fade.h"
#include "global.h"
#include "id_sys.h"
#include "id_tex.h"
#include "include_asm.h"
#include "item.h"
#include "libc.h"
#include "light.h"
#include "main_mem.h"
#include "map_obj.h"
#include "math.h"
#include "merchant.h"
#include "mes.h"
#include "model.h"
#include "pad.h"
#include "ps2otw.h"
#include "ps2snd.h"
#include "pzl.h"
#include "examine.h"
#include "ss_lib.h"
#include "ss_main.h"
#include "ss_pzzl.h"
#include "ss_shop.h"
#include "sscrn.h"
#include "vu0math.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/ss_shop.cpp"

/* The keys of the menus */
#define KEY_UP 0x1000000
#define KEY_DOWN 0x2000000
#define KEY_RIGHT 0x4000000
#define KEY_LEFT 0x8000000
#define KEY_CANCEL 0x40000000
#define KEY_OK 0x80000000

/* The classes of the pictures on this screen */
#define ID_SHOP_MONEY ((ID_CLASS)2)
#define ID_SHOP_CASE ((ID_CLASS)0x10)
#define ID_SHOP_BACK ((ID_CLASS)0x14)
#define ID_SHOP_ITEM ((ID_CLASS)0x1C)    /* the window with the chosen item */
#define ID_SHOP_LIST ((ID_CLASS)0x1D)
#define ID_SHOP_TOP ((ID_CLASS)0x1E)     /* the first menu */
#define ID_SHOP_TOTAL ((ID_CLASS)0x1F)   /* how many, and what they cost together */
#define ID_SHOP_NUMBER ((ID_CLASS)0x40)  /* of IdNum */
#define ID_SHOP_PRICE 0x80               /* the numbers of a line, a class for each */

#define LINE_NUM 5     /* lines of a list that are shown */
#define KIND_NUM 4     /* what can be tuned up: power, speed, reload, charge */
#define KIND_SPECIAL 4 /* the last tuning, all of them at once */

/* What the merchant says: the text and the voice, 0xFF = none */
struct SHOP_MES {
    u8 mes;                          /* 0x00 */
    u8 voice;                        /* 0x01 */
};

/* How the model of an item is turned in the window */
struct SHOP_MODEL_ADJUST {
    u32 id;                          /* 0x00: 0xFFFFFFFF = the end of the table */
    Vec ang;                         /* 0x10: in degrees */
    Vec sca;                         /* 0x20 */
};

/* The memory of the shop screen */
struct SS_SHOP_WORK {
    int list_num;                    /* 0x00: lines of the list */
    int list_top;                    /* 0x04: the first line that is shown */
    int cursor;                      /* 0x08 */
    int num;                         /* 0x0C: how many are bought or sold */
    u16 buy_id;                      /* 0x10 */
    cItem buy_item;                  /* 0x12 */
    int in_case;                     /* 0x20: the bought item is a piece that needs a place */
    cItem* item;                     /* 0x24: is sold or tuned up */
    int price;                       /* 0x28: of the tuning */
    int kind;                        /* 0x2C: what is tuned up, or KIND_SPECIAL */
    int level[KIND_NUM];             /* 0x30: after the tuning */
    int puzzle_end;                  /* 0x40: the piece has been put down */
    int back;                        /* 0x44: a list was closed */
    /* size 0x48 */
};

/* The first menu: sell, buy, tune up, leave. Before it the merchant greets the player. */
class ShopTopMenu : public SWidget {
public:
    s8 state;                        /* 0x10: 0 = he speaks, 1 = the window opens, 2 = choose */
    s8 cursor;                       /* 0x11 */
    s8 leave;                        /* 0x12: the cursor is on the line below the others */
    int mes_num;                     /* 0x14 */
    int mes[3];                      /* 0x18 */
    int mes_no;                      /* 0x24 */
    int mes_step;                    /* 0x28 */
    bool is_end;                     /* 0x2C */

    ShopTopMenu() : SWidget(3), cursor(1) {}
    virtual void init(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

class SellMenuSelect : public SWidget {
public:
    int step;                        /* 0x10: 0 = the window opens, 1 = choose */

    SellMenuSelect() : SWidget(2) {}
    virtual void init(SUB_SCREEN*);
    virtual void quit(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

class SellItemNum : public SWidget {
public:
    u16 time;                        /* 0x10: how long the key is held */
    u16 fast;                        /* 0x12 */

    SellItemNum() : SWidget(2) {}
    virtual void init(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

class SellConfirm : public SWidget {
public:
    int answer;                      /* 0x10: 1 = yes, 2 = no */

    SellConfirm() : SWidget(1) {}
    virtual void quit(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

class BuyMenuSelect : public SWidget {
public:
    int step;                        /* 0x10 */

    BuyMenuSelect() : SWidget(2) {}
    virtual void init(SUB_SCREEN*);
    virtual void quit(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

class BuyItemNum : public SWidget {
public:
    int step;                        /* 0x10 */
    u16 stock;                       /* 0x14 */
    s8 unit;                         /* 0x16: how many are sold at once */
    int answer;                      /* 0x18 */
    int mes_no;                      /* 0x1C */

    BuyItemNum() : SWidget(3) {}
    virtual void init(SUB_SCREEN*);
    virtual void quit(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

class BuyConfirm : public SWidget {
public:
    int answer;                      /* 0x10 */
    int mes_no;                      /* 0x14 */

    BuyConfirm() : SWidget(3) {}
    virtual void init(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

/* The piece of the bought item has been put down, in the case or beside it. */
class BuyPuzzleEnd : public SWidget {
public:
    int field_0x10;                  /* 0x10 */

    BuyPuzzleEnd() : SWidget(2) {}
    virtual void init(SUB_SCREEN*);
    virtual void quit(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

class LvUpMenuSelect : public SWidget {
public:
    int step;                        /* 0x10 */

    LvUpMenuSelect() : SWidget(2) {}
    virtual void init(SUB_SCREEN*);
    virtual void quit(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

/* What of the weapon is tuned up */
class LvUpItemSelect : public SWidget {
public:
    LvUpItemSelect() : SWidget(2) {}
    virtual void init(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

class LvUpConfirm : public SWidget {
public:
    s8 level[KIND_NUM];              /* 0x10: of the weapon now */
    s8 level_max[KIND_NUM];          /* 0x14 */
    int answer;                      /* 0x18 */
    int mes_no;                      /* 0x1C */

    LvUpConfirm() : SWidget(1) {}
    virtual void init(SUB_SCREEN*);
    virtual void quit(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

static void clearZ(SUB_SCREEN* wk);
static void voiceInit(SUB_SCREEN* wk);
static void voiceStop(SUB_SCREEN* wk);
static void voicePlay(SUB_SCREEN* wk, int no);
static void modelInit(SUB_SCREEN* wk);
static void listClose(SUB_SCREEN* wk);
static bool getTopMes(int* num, int* mes);
static u16 getItemMesNo(cItem* item);
static void dispSellList(SUB_SCREEN* wk, int line_num, bool on);
static void adjustCursor(SUB_SCREEN* wk);
static void dispBuyList(SUB_SCREEN* wk, int line_num, bool on);
static bool cancelPiece(SUB_SCREEN* wk);
static bool buyItem(SUB_SCREEN* wk);
static void dispLvUpList(SUB_SCREEN* wk, int line_num, bool on);
static void dispLvUpItem(SUB_SCREEN* wk, bool on);
static u32 getSpecialMesNo(u16 id);
static void dispItemMes(u16 id);
static void dispLevel(cItem* item, u16 id, bool on, int level);
static void dispStock(int num, bool on);
static void dispPrice(int cls, int num, int price, Vec* pos, int flag);
static int getItemTexNo(int id);
static void adjustModel(u16 id, cModel* mod);
static void dispItemModel(u16 id, bool on);
static void getWorldPos(Vec* scrn, Vec* pos);
static void moveItemModel();

MERCHANT_INFO merchant_info_A = {
    { 0, 0, 0, 0 }, { -10, -10, -10 }, -10, 10000, 5, 10, { 10, 10, 20, 30, 70, 30, 10, 0, 0, 0 }
};

/* What dispPrice shows */
static int disp_price = 1;
static int disp_num = 2;
static int disp_sold_out = 4;

static int mes_ofs_x = 55;
static int mes_ofs_y = 48;

SHOP_MES msg_tbl[] = {
    { 0x13, 0xB9 }, { 0x14, 0xB6 }, { 0x15, 0xFF }, { 0x16, 0xFF }, { 0x17, 0xFF }, { 0xFF, 0xBA }, { 0x0B, 0xB7 }, { 0x18, 0xB5 },
    { 0xFF, 0xB4 }, { 0xFF, 0xBB }, { 0x0C, 0xB7 }, { 0x19, 0xBC }, { 0x1A, 0xBD }, { 0x1B, 0xBE }, { 0x1C, 0xBF }, { 0x1D, 0xC0 },
    { 0x1E, 0xFF }, { 0x1F, 0xC1 }, { 0x20, 0xC2 }, { 0x0A, 0xB8 }, { 0x0D, 0xFF }, { 0xFF, 0xB4 }, { 0xFF, 0xBB }, { 0x0E, 0xB7 },
    { 0x0A, 0xB8 }, { 0xFF, 0xB4 }, { 0x3F, 0xB9 }, { 0x41, 0xB9 }, { 0x42, 0xB9 },
};

static Vec total_pos = { -10.0f, -105.0f, 0.0f };

static SHOP_MODEL_ADJUST model_adjust[] = {
    { 0x21, { 15.0f, 230.0f, 20.0f }, { 1.5f, 1.5f, 1.5f } },
    { 0x40, { 15.0f, 230.0f, 20.0f }, { 1.5f, 1.5f, 1.5f } },
    { 0x23, { -30.0f, -30.0f, 15.0f }, { 1.8f, 1.7f, 1.3f } },
    { 0x25, { 0.0f, -20.0f, 10.0f }, { 1.6f, 1.6f, 1.6f } },
    { 0x27, { -30.0f, -20.0f, -20.0f }, { 1.6f, 1.6f, 1.6f } },
    { 0x29, { 30.0f, 180.0f, 20.0f }, { 1.65f, 1.65f, 1.65f } },
    { 0x2A, { 15.0f, 240.0f, 36.0f }, { 1.85f, 1.85f, 1.85f } },
    { 0x2C, { 0.0f, 0.0f, 20.0f }, { 0.88f, 0.88f, 0.88f } },
    { 0x94, { 0.0f, 0.0f, -25.0f }, { 0.9f, 0.9f, 0.9f } },
    { 0x2D, { 0.0f, -25.0f, 5.0f }, { 1.4f, 1.3f, 1.3f } },
    { 0x2E, { 180.0f, 0.0f, 205.0f }, { 0.82f, 0.82f, 0.82f } },
    { 0x2F, { -30.0f, 10.0f, 20.0f }, { 0.97f, 0.97f, 0.97f } },
    { 0x30, { 0.0f, 240.0f, 0.0f }, { 1.8f, 1.5f, 1.0f } },
    { 0x35, { 20.0f, -160.0f, 25.0f }, { 0.85f, 0.85f, 0.85f } },
    { 0x36, { -10.0f, -40.0f, -10.0f }, { 1.6f, 1.4f, 1.3f } },
    { 0x03, { -20.0f, -30.0f, -10.0f }, { 1.5f, 1.5f, 1.5f } },
    { 0x6D, { -20.0f, 20.0f, -18.0f }, { 0.85f, 0.85f, 0.85f } },
    { 0x37, { -10.0f, 160.0f, 10.0f }, { 1.8f, 1.8f, 1.8f } },
    { 0x34, { 0.0f, 0.0f, 15.0f }, { 1.0f, 1.0f, 1.0f } },
    { 0x04, { -30.0f, 30.0f, 30.0f }, { 2.2f, 2.2f, 2.2f } },
    { 0x20, { -30.0f, 30.0f, 30.0f }, { 2.2f, 2.2f, 2.2f } },
    { 0x18, { -30.0f, 30.0f, 30.0f }, { 2.2f, 2.2f, 2.2f } },
    { 0x07, { -30.0f, 30.0f, 30.0f }, { 2.2f, 2.2f, 2.2f } },
    { 0x6A, { -30.0f, 30.0f, 30.0f }, { 2.2f, 2.2f, 2.2f } },
    { 0x1A, { -30.0f, 30.0f, 30.0f }, { 2.2f, 2.2f, 2.2f } },
    { 0x00, { -30.0f, 30.0f, 30.0f }, { 2.2f, 2.2f, 2.2f } },
    { 0x46, { -30.0f, 30.0f, 30.0f }, { 2.2f, 2.2f, 2.2f } },
    { 0x3F, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { 0x42, { -20.0f, 40.0f, 30.0f }, { 2.0f, 1.4f, 1.0f } },
    { 0x43, { -40.0f, -30.0f, 0.0f }, { 2.5f, 1.9f, 1.3f } },
    { 0x44, { -10.0f, -10.0f, -5.0f }, { 1.5f, 1.5f, 1.5f } },
    { 0x45, { 30.0f, -35.0f, 10.0f }, { 2.0f, 2.0f, 2.0f } },
    { 0xAA, { 0.0f, 65.0f, 0.0f }, { 1.6f, 1.6f, 1.6f } },
    { 0xC5, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { 0x01, { 20.0f, -40.0f, -30.0f }, { 2.0f, 2.2f, 2.0f } },
    { 0x02, { 20.0f, -40.0f, -30.0f }, { 2.0f, 2.2f, 2.0f } },
    { 0x0E, { 20.0f, -40.0f, -30.0f }, { 2.0f, 2.2f, 2.0f } },
    { 0x05, { 0.0f, -15.0f, -50.0f }, { 1.8f, 2.0f, 1.8f } },
    { 0x08, { 0.0f, 0.0f, -20.0f }, { 2.2f, 2.2f, 2.2f } },
    { 0x09, { 0.0f, 0.0f, -20.0f }, { 2.2f, 2.2f, 2.2f } },
    { 0x0A, { 0.0f, 0.0f, -20.0f }, { 2.2f, 2.2f, 2.2f } },
    { 0x95, { 0.0f, -10.0f, 105.0f }, { 1.3f, 1.3f, 1.3f } },
    { 0x97, { 0.0f, 0.0f, -70.0f }, { 1.2f, 1.2f, 1.2f } },
    { 0x06, { 0.0f, 0.0f, 30.0f }, { 2.0f, 2.0f, 2.0f } },
    { 0x19, { 0.0f, 0.0f, 30.0f }, { 2.0f, 2.0f, 2.0f } },
    { 0x1C, { 0.0f, 0.0f, 30.0f }, { 2.0f, 2.0f, 2.0f } },
    { 0x14, { -50.0f, -70.0f, 0.0f }, { 1.0f, 2.4f, 1.0f } },
    { 0x16, { -50.0f, -70.0f, 0.0f }, { 1.0f, 2.4f, 1.0f } },
    { 0xA8, { -50.0f, -70.0f, 0.0f }, { 1.0f, 2.4f, 1.0f } },
    { 0x12, { -50.0f, -70.0f, 0.0f }, { 1.0f, 2.4f, 1.0f } },
    { 0x13, { -50.0f, -70.0f, 0.0f }, { 1.0f, 2.4f, 1.0f } },
    { 0x15, { -50.0f, -70.0f, 0.0f }, { 1.0f, 2.4f, 1.0f } },
    { 0x17, { 20.0f, 200.0f, -18.0f }, { 0.85f, 0.85f, 0.85f } },
    { 0xC5, { -10.0f, -20.0f, 5.0f }, { 1.7f, 1.7f, 1.7f } },
    { 0x47, { 10.0f, 180.0f, 10.0f }, { 1.18f, 1.18f, 1.18f } },
    { 0x53, { 0.0f, 35.0f, 12.0f }, { 1.08f, 1.08f, 1.08f } },
    { 0x41, { 30.0f, -15.0f, 10.0f }, { 1.05f, 0.9f, 1.05f } },
    { 0x10, { -60.0f, -35.0f, -15.0f }, { 2.0f, 2.0f, 2.0f } },
    { 0x11, { 0.0f, 200.0f, -25.0f }, { 1.72f, 1.1f, 1.1f } },
    { 0xFFFFFFFF, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
};

static int z_buffer;
static int read_id;
Vec g_peseta_pos0;
MES_CHAR* g_ssQueue[5];

/* x between two values */
#define CLAMP(x, min, max) ((x) < (min) ? (min) : ((x) > (max) ? (max) : (x)))

/* A question or an answer of the merchant, in the window of the item */
#define dispQuestion(no)                                                               \
    {                                                                                  \
        ID_UNIT* unit = IdSub.unitPtr(0xFC, ID_SHOP_ITEM);                             \
        int x = (int)((unit->field_0xc0.x + 320.0f) * 0.8f);                           \
        int y = (int)((240.0f - unit->field_0xc0.y) * 0.8f);                           \
                                                                                       \
        x += mes_ofs_x;                                                                \
        if (isEnglishUS()) {                                                           \
            cMes.MesSet(msg_tbl[no].mes, x, y, 0x20801, 1, 0, 3);                      \
        } else {                                                                       \
            cMes.MesSet(msg_tbl[no].mes, x, y, 0x20841, 1, 0, 3);                      \
        }                                                                              \
    }
inline bool isSpecialTuned(cItem* item)
{
    if (item->powerLevel() > WeaponId2MaxLevel(item->id, 0) || item->speedLevel() > WeaponId2MaxLevel(item->id, 1)
        || item->reloadLevel() > WeaponId2MaxLevel(item->id, 2) || item->chargeLevel() > WeaponId2MaxLevel(item->id, 3)) {
        return true;
    }
    return false;
}

int case_change_start_init(SUB_SCREEN* wk)
{
    ID_UNIT* unit;

    unit = IdSub.unitPtr(0xFA, ID_SHOP_ITEM);
    unit->field_0xb2 |= 0xF;
    unit = IdSub.unitPtr(0xF9, ID_SHOP_ITEM);
    unit->field_0xb2 |= 0xF;
    unit = IdSub.unitPtr(0xFA, ID_SHOP_LIST);
    unit->field_0xb2 |= 0xF;
    return 1;
}

int case_change_end_init(SUB_SCREEN* wk)
{
    ID_UNIT* unit;

    unit = IdSub.unitPtr(0xFA, ID_SHOP_ITEM);
    unit->field_0xb2 &= 0xF0;
    unit = IdSub.unitPtr(0xF9, ID_SHOP_ITEM);
    unit->field_0xb2 &= 0xF0;
    unit = IdSub.unitPtr(0xFA, ID_SHOP_LIST);
    unit->field_0xb2 &= 0xF0;
    return 1;
}

int case_change_anima_check(SUB_SCREEN* wk)
{
    dispBuyList(wk, LINE_NUM, true);
    ID_UNIT* item = IdSub.unitPtr(0xFA, ID_SHOP_ITEM);
    ID_UNIT* case_window = IdSub.unitPtr(0xF9, ID_SHOP_ITEM);
    if ((item->field_0xb9 & 1) && (case_window->field_0xb9 & 1)) {
        return 1;
    }
    return 0;
}

static void clearZ(SUB_SCREEN* wk)
{
    OTW otw;

    otw.Append(&z_buffer, (void (*)(void*))clearZbuffer, (OT_TYPE)8, 2);
    otw.Append(&z_buffer, (void (*)(void*))clearZbuffer, (OT_TYPE)14, 2);
}

/* The texts that stay on the screen get a queue of their own. */
void setShopMsgQueue(bool on)
{
    for (int i = 0; i < 5; i++) {
        if (on) {
            cMes.setQueue(i + 8, g_ssQueue[i]);
        } else {
            cMes.setQueue(i + 8, NULL);
        }
    }
}

static void voiceInit(SUB_SCREEN* wk)
{
    wk->voice_id = 0xFFFFFFFF;
}

static void voiceStop(SUB_SCREEN* wk)
{
    if (wk->voice_id != 0xFFFFFFFF) {
        SndStrReq(wk->voice_id, 8, 0, 0);
    }
}

static void voicePlay(SUB_SCREEN* wk, int no)
{
    voiceStop(wk);
    if (no != 0xFF) {
        wk->voice_id = SndStrReq(1, no, 3, 0, 0, 0.0f);
    } else {
        voiceInit(wk);
    }
}

inline int getModelNum(pzlPlayer* player) { return player->piece_num + 5; }

static void modelInit(SUB_SCREEN* wk)
{
    pzlPlayer* player = wk->field_0x330;

    wk->field_0x38 |= 1;
    sscrnModInfoMgr.roomInit();
    sscrnModInfoMgr.arrayAlloc(getModelNum(player));
    sscrnPartsMgr.roomInit();
    sscrnPartsMgr.arrayAlloc(190);
    cModel::mm = &sscrnModInfoMgr;
    cModel::pm = &sscrnPartsMgr;
    MapMgr.roomInit();
    MapMgr.arrayAlloc(getModelNum(player));
    for (int i = 0; i < getModelNum(player); i++) {
        MapMgr.create(0, i);
    }
}

static void listClose(SUB_SCREEN* wk)
{
    ID_UNIT* unit;

    wk->shop->back = 1;
    unit = IdSub.unitPtr(0xFA, ID_SHOP_ITEM);
    unit->field_0xb2 |= 0xF;
    unit = IdSub.unitPtr(0xFA, ID_SHOP_LIST);
    unit->field_0xb2 |= 0xF;
    unit = IdSub.unitPtr(0x50, ID_SHOP_TOP);
    unit->field_0xb2 |= 0xF;
    unit = IdSub.unitPtr(0xF4, ID_SHOP_TOP);
    unit->field_0xb2 |= 0xF;
}

void SsShopInit::init(SUB_SCREEN* wk)
{
    step = 2;
    if (isEurope()) {
        mes_ofs_x = 0;
    } else {
        mes_ofs_x = 55;
    }
}

void SsShopInit::move(SUB_SCREEN* wk)
{
    u32 size;
    u32 adr;

    switch (step) {
    case 0:
    case 1:
    case 2:
        sscrnModelFree(wk);
        sscrnLightClear(wk);
        wk->field_0x274 = (u32*)(wk->field_0x234 + wk->field_0x230);
        sscrnDataFilename(wk, "ss_shop.dat");
        read_id = DvdReadN(wk->path, (u32)wk->field_0x274, 0, 0, 0, 0, SOURCE_FILE, 426);
        if (read_id <= 0) {
            break;
        }
        IdSub.kill(0xFF, ID_SHOP_BACK);
        IdTexRelease((TEX_OWNER)9);
        step++;
    case 3:
        if (Dvd.ReadCheck(read_id, &size, &adr, NULL) != 1) {
            break;
        }
        wk->field_0x254 = wk->field_0x250;
        step++;
    case 4:
        FadeSet(0, (_GXColor){ 0, 0, 0, 0xFF }, (_GXColor){ 0, 0, 0, 0 }, 5, 0, 0x80000000);
        change(0, wk);
        break;
    }
}

void SsShopMain::init(SUB_SCREEN* wk)
{
    ID_UNIT* unit;
    int i;

    thinking = new PzzlThinking;
    piece_select = new PieceSelect;
    case_change = new CaseChange;
    top_menu = new ShopTopMenu;
    lvup_menu = new LvUpMenuSelect;
    lvup_item = new LvUpItemSelect;
    lvup_confirm = new LvUpConfirm;
    sell_menu = new SellMenuSelect;
    sell_num = new SellItemNum;
    sell_confirm = new SellConfirm;
    buy_menu = new BuyMenuSelect;
    buy_num = new BuyItemNum;
    buy_confirm = new BuyConfirm;
    buy_puzzle_end = new BuyPuzzleEnd;
    case_change->is_wait = 1;
    case_change->start_init = case_change_start_init;
    case_change->start_check = case_change_anima_check;
    case_change->end_init = case_change_end_init;
    case_change->end_check = case_change_anima_check;
    thinking->setChild(0, piece_select);
    piece_select->setChild(1, thinking);
    piece_select->setChild(2, case_change);
    piece_select->setChild(3, buy_puzzle_end);
    top_menu->setChild(0, sell_menu);
    top_menu->setChild(1, buy_menu);
    top_menu->setChild(2, lvup_menu);
    lvup_menu->setChild(0, lvup_item);
    lvup_menu->setChild(1, top_menu);
    lvup_item->setChild(0, lvup_confirm);
    lvup_item->setChild(1, lvup_menu);
    lvup_confirm->setChild(0, lvup_item);
    sell_menu->setChild(0, sell_num);
    sell_menu->setChild(1, top_menu);
    sell_num->setChild(0, sell_confirm);
    sell_num->setChild(1, sell_menu);
    sell_confirm->setChild(0, sell_menu);
    buy_menu->setChild(0, buy_num);
    buy_menu->setChild(1, top_menu);
    buy_num->setChild(0, buy_confirm);
    buy_num->setChild(1, buy_menu);
    buy_num->setChild(2, thinking);
    buy_confirm->setChild(0, buy_menu);
    buy_confirm->setChild(1, case_change);
    buy_confirm->setChild(2, thinking);
    buy_puzzle_end->setChild(0, buy_confirm);
    buy_puzzle_end->setChild(1, buy_menu);
    case_change->setChild(0, buy_menu);

    wk->field_0x398 = new Merchant(&merchantChar);
    for (i = 0; i < 5; i++) {
        g_ssQueue[i] = (MES_CHAR*)mem_alloc(0x2000, NULL, 0, true, 13, 16);
    }
    setShopMsgQueue(true);
    puzzleCameraInit(wk, &pG->camera);
    IdTexDataLoad(DataAdr(wk->field_0x254, 410), (TEX_OWNER)9);
    IdTexDataLoad(DataAdr(wk->field_0x274, 4), (TEX_OWNER)9);
    IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->field_0x24c, 12), 0xFF, ID_SHOP_BACK, 5, 6, 0);
    IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->field_0x254, 411), 0xFF, ID_SHOP_CASE, 8, 0, 0);
    tempSpaceDisp(false);
    for (i = 0; i < 62; i++) {
        if (i == 0) {
            IdNum.set((_ID_FILE_HEADER*)DataAdr(wk->field_0x24c, 8), 0xFF, ID_SHOP_NUMBER, 13, 8, 0);
        } else {
            IdNum.set((_ID_FILE_HEADER*)DataAdr(wk->field_0x24c, 8), 0xFF, (ID_CLASS)(ID_SHOP_NUMBER + i), 13, 9, 0);
        }
    }
    numRetain(62);
    IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->field_0x274, 6), 0xFF, ID_SHOP_LIST, 13, 7, 0);
    for (i = 0; i < LINE_NUM; i++) {
        IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->field_0x274, 8), 0xFF, (ID_CLASS)(ID_SHOP_PRICE + i), 13, 5, 0);
    }
    IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->field_0x274, 7), 0xFF, ID_SHOP_ITEM, 13, 4, 0);
    IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->field_0x274, 9), 0xFF, ID_SHOP_TOTAL, 13, 3, 0);
    IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->field_0x274, 5), 0xFF, ID_SHOP_TOP, 15, 1, 0);
    IdSub.unitPtr(0x52, ID_SHOP_TOP)->field_0x00 &= ~8;
    IdSub.unitPtr(0x56, ID_SHOP_TOP)->field_0x00 &= ~8;
    IdSub.unitPtr(0x57, ID_SHOP_TOP)->field_0x00 &= ~8;
    if (!SYS_CK(SYSTEM_FLAG_13)) {
        IdSub.unitPtr(1, ID_SHOP_TOP)->field_0x00 &= ~8;
    }
    g_peseta_pos0 = IdSub.unitPtr(0, ID_SHOP_MONEY)->field_0xc0;
    dispLvUpItem(wk, false);
    IdSub.unitPtr(0, ID_SHOP_TOTAL)->field_0x00 &= ~8;
    for (i = 0; i < KIND_NUM; i++) {
        IdSub.unitPtr(0x21 + i, ID_SHOP_ITEM)->field_0x00 &= ~8;
    }
    IdSub.unitPtr(0xFA, ID_SHOP_ITEM)->field_0x00 &= ~8;
    IdSub.unitPtr(0xFA, ID_SHOP_ITEM)->field_0xb2 |= 0xF;
    IdSub.unitPtr(0xFA, ID_SHOP_LIST)->field_0x00 &= ~8;
    IdSub.unitPtr(0xFA, ID_SHOP_LIST)->field_0xb2 |= 0xF;
    unit = IdSub.unitPtr(0x50, ID_SHOP_TOP);
    unit->field_0xb2 |= 0xF;
    unit = IdSub.unitPtr(0xF4, ID_SHOP_TOP);
    unit->field_0xb2 |= 0xF;
    sscrnLightCreate(wk, DataAdr(wk->field_0x24c, 18));
    wk->field_0x330 = new pzlPlayer;
    if (!wk->field_0x330->init(wk->field_0x32e)) {
        delete wk->field_0x330;
    }
    modelInit(wk);
    pieceModelInit(wk);
    wk->shop = (SS_SHOP_WORK*)mem_alloc(sizeof(SS_SHOP_WORK), NULL, 0, true, 13, 16);
    wk->shop->back = 0;
    now = top_menu;
    now->init(wk);
    MesData.setData(0, DataAdr(wk->field_0x24c, 5), 1);
    MesData.setData(2, DataAdr(wk->field_0x254, 404), 1);
    voiceInit(wk);
}

void SsShopMain::move(SUB_SCREEN* wk)
{
    Widget<SUB_SCREEN>* state;

    caseModelMove(0);
    clearZ(wk);
    pieceModelDisp(wk);
    pzzlCursorDisp(wk, true);
    wk->field_0x2d7 = 0;
    state = now;
    state->move(wk);
    next_state = state->next;
    wk->field_0x330->save();
    wk->field_0x398->makeList();
    wk->field_0x398->save(merchantChar.data);
    if (now == top_menu && top_menu->is_end == true) {
        wk->field_0x34 |= 0x10000;
        change(0, wk);
    }
    now = next_state;
}

void SsShopMain::quit(SUB_SCREEN* wk)
{
    delete wk->field_0x330;
    Mem_free(wk->shop);
    setShopMsgQueue(false);
    for (int i = 0; i < 5; i++) {
        Mem_free(g_ssQueue[i]);
    }
    voiceStop(wk);
}

/* What the merchant says when the shop opens; false = nothing */
static bool getTopMes(int* num, int* mes)
{
    Merchant* merchant = SubScreenWk.field_0x398;

    if (SYS_CK(SYSTEM_FLAG_13)) {
        *num = 0;
        if (!STA_CK(STATUS_FLAG_4D)) {
            STA_ON(STATUS_FLAG_4D);
            if (!SCF_CK(SCENARIO_FLAG_5C)) {
                SCF_ON(SCENARIO_FLAG_5C);
                mes[(*num)++] = 0x1B;
                return true;
            } else {
                mes[(*num)++] = 0x1C;
                return true;
            }
        }
        return false;
    }
    if (!SCF_CK(SCENARIO_FLAG_29)) {
        SCF_ON(SCENARIO_FLAG_29);
        STA_ON(STATUS_FLAG_4D);
        *num = 0;
        if (pG->room_no == 0x104 && !SCF_CK(SCENARIO_FLAG_22)) {
            SCF_ON(SCENARIO_FLAG_22);
            mes[(*num)++] = 0x1A;
        } else if (pG->room_no == 0x102 && !SCF_CK(SCENARIO_FLAG_B9)) {
            SCF_ON(SCENARIO_FLAG_B9);
            mes[(*num)++] = 0x1A;
        } else if (merchant->stockNew() || merchant->levelNew()) {
            mes[(*num)++] = 1;
        } else {
            mes[(*num)++] = 0;
        }
        if (pG->field_0x7ebc == 0) {
            mes[(*num)++] = 2;
        }
        return true;
    }
    if (!STA_CK(STATUS_FLAG_4D)) {
        STA_ON(STATUS_FLAG_4D);
        *num = 0;
        if (pG->room_no == 0x104 && !SCF_CK(SCENARIO_FLAG_22)) {
            SCF_ON(SCENARIO_FLAG_22);
            mes[(*num)++] = 0x1A;
        } else if (pG->room_no == 0x102 && !SCF_CK(SCENARIO_FLAG_B9)) {
            SCF_ON(SCENARIO_FLAG_B9);
            mes[(*num)++] = 0x1A;
        } else if (merchant->stockNew() || merchant->levelNew()) {
            mes[(*num)++] = 1;
        } else {
            mes[(*num)++] = 0;
        }
        if (pG->stage == 1) {
            if (!SCF_CK(SCENARIO_FLAG_0D)) {
                if (!SCF_CK(SCENARIO_FLAG_27) && pG->field_0x7ebc == 0) {
                    mes[(*num)++] = 3;
                }
            } else if (!Flg_ck(pG->item_flag, 3)) {
                mes[(*num)++] = 4;
            }
        }
        return true;
    }
    return false;
}

/* The text for an item; some weapons have another one after the last tuning. */
static u16 getItemMesNo(cItem* item)
{
    u16 no = item->id;
    bool special = false;

    switch (no) {
    case 0x21:
    case 0x23:
    case 0x2C:
    case 0x36:
    case 0x37:
        if (isSpecialTuned(item)) {
            special = true;
        }
        break;
    }
    if (special) {
        switch (item->id) {
        case 0x21:
            no = 0x100;
            break;
        case 0x23:
            no = 0x101;
            break;
        case 0x2C:
            no = 0x102;
            break;
        case 0x36:
            no = 0x103;
            break;
        case 0x37:
            no = 0x104;
            break;
        }
    }
    return no;
}

void ShopTopMenu::init(SUB_SCREEN* wk)
{
    wk->field_0x398->makeList();
    for (int i = 0; i < LINE_NUM; i++) {
        dispPrice(ID_SHOP_PRICE + i, 0, 0, NULL, 0);
    }
    dispItemModel(0, false);
    IdSub.unitPtr(0, ID_SHOP_MONEY)->field_0xc0 = g_peseta_pos0;
    leave = 0;
    if (getTopMes(&mes_num, mes)) {
        IdSub.unitPtr(0, ID_SHOP_TOP)->field_0x00 |= 8;
        mes_step = 0;
        mes_no = 0;
        state = 0;
    } else {
        IdSub.unitPtr(0, ID_SHOP_TOP)->field_0x00 &= ~8;
        IdSub.unitPtr(0, ID_SHOP_TOP)->field_0xb2 |= 0xF;
        state = 1;
    }
}

void ShopTopMenu::move(SUB_SCREEN* wk)
{
    is_end = false;
    switch (state) {
    case 0:
        switch (mes_step) {
        case 0: {
            u8 no = msg_tbl[mes[mes_no]].mes;
            u8 voice = msg_tbl[mes[mes_no]].voice;
            ID_UNIT* unit = IdSub.unitPtr(0xFE, ID_SHOP_TOP);
            float x = (unit->field_0xc0.x + 320.0f) * 0.8f;
            float y = (240.0f - unit->field_0xc0.y) * 0.8f;
            cMes.MesSet(no, x, y, 0x20001, 0, 0, 3);
            mes_step = 1;
            voicePlay(wk, voice);
            break;
        }
        case 1:
            if (cMes.getMes(0)->flag & 2) {
                mes_no++;
                if (mes_no == mes_num) {
                    IdSub.unitPtr(0, ID_SHOP_TOP)->field_0x00 &= ~8;
                    IdSub.unitPtr(0, ID_SHOP_TOP)->field_0xb2 |= 0xF;
                    state = 1;
                    SndCall(0, 10, NULL, 0, 0, NULL);
                } else {
                    mes_step = 0;
                }
            }
            break;
        }
        break;
    case 1:
        if (IdSub.unitPtr(0x50, ID_SHOP_TOP)->field_0xb9 & 1) {
            if (wk->shop->back) {
                wk->shop->back = 0;
                SndCall(0, 0x17, NULL, 0, 0, NULL);
            }
            state = 2;
        }
        break;
    case 2:
        if (Key.trg & KEY_CANCEL) {
            is_end = true;
            return;
        }
        if (Key.trg & KEY_OK) {
            bool ok = true;

            wk->shop->cursor = 0;
            wk->shop->list_top = 0;
            if (leave == 0) {
                switch (cursor) {
                case 0:
                    if (wk->field_0x398->exerciseItemNum() != 0) {
                        change(0, wk);
                    } else {
                        ok = false;
                    }
                    break;
                case 1:
                    change(1, wk);
                    break;
                case 2:
                    if (wk->field_0x398->levelupItemNum() != 0) {
                        change(2, wk);
                    } else {
                        ok = false;
                    }
                    break;
                }
            } else {
                is_end = true;
                IdSub.unitPtr(0x52, ID_SHOP_TOP)->field_0x00 &= ~8;
                return;
            }
            if (leave == 0 && ok == true) {
                ID_UNIT* unit = NULL;

                IdSub.unitPtr(0x10, ID_SHOP_ITEM)->field_0x00 &= ~8;
                IdSub.unitPtr(0x11, ID_SHOP_ITEM)->field_0x00 &= ~8;
                IdSub.unitPtr(0x12, ID_SHOP_ITEM)->field_0x00 &= ~8;
                switch (cursor) {
                case 0:
                    unit = IdSub.unitPtr(0x11, ID_SHOP_ITEM);
                    break;
                case 1:
                    unit = IdSub.unitPtr(0x12, ID_SHOP_ITEM);
                    break;
                case 2:
                    unit = IdSub.unitPtr(0x10, ID_SHOP_ITEM);
                    break;
                }
                unit->field_0x00 |= 8;
                unit = IdSub.unitPtr(0x50, ID_SHOP_TOP);
                unit->field_0xb2 &= 0xF0;
                unit = IdSub.unitPtr(0xF4, ID_SHOP_TOP);
                unit->field_0xb2 &= 0xF0;
                unit = IdSub.unitPtr(0, ID_SHOP_MONEY);
                unit->field_0xc0 = IdSub.unitPtr(7, ID_SHOP_LIST)->field_0xc0;
                IdSub.unitPtr(0x52, ID_SHOP_TOP)->field_0x00 &= ~8;
                int mes;
                switch (cursor) {
                case 0:
                    mes = 5;
                    break;
                case 2:
                    mes = 0x16;
                    break;
                case 1:
                default:
                    mes = 9;
                    break;
                }
                voicePlay(wk, msg_tbl[mes].voice);
                SndCall(0, 0x16, NULL, 0, 0, NULL);
            } else {
                SndCall(0, 0x19, NULL, 0, 0, NULL);
            }
            return;
        }
        break;
    }
    if (state > 0) {
        s8 old_leave = leave;
        s8 old = cursor;

        if (leave == 0) {
            if (Key.trg & KEY_LEFT) {
                cursor--;
            } else if (Key.trg & KEY_RIGHT) {
                cursor++;
            } else if (Key.trg & KEY_DOWN) {
                leave = 1;
            }
        } else if (Key.trg & KEY_UP) {
            leave = 0;
        }
        if (!SYS_CK(SYSTEM_FLAG_13)) {
            cursor = CLAMP(cursor, 0, 2);
        } else {
            cursor = CLAMP(cursor, 0, 1);
        }
        if (old != cursor || old_leave != leave) {
            SndCall(0, 10, NULL, 0, 0, NULL);
        }
    }
    ID_UNIT* unit = IdSub.unitPtr(0x52, ID_SHOP_TOP);
    if (leave == 0) {
        switch (cursor) {
        case 0:
            unit->field_0xc0 = IdSub.unitPtr(0x51, ID_SHOP_TOP)->field_0xc0;
            break;
        case 1:
            unit->field_0xc0 = IdSub.unitPtr(0x55, ID_SHOP_TOP)->field_0xc0;
            break;
        case 2:
            unit->field_0xc0 = IdSub.unitPtr(0x53, ID_SHOP_TOP)->field_0xc0;
            break;
        }
    } else {
        unit->field_0xc0 = IdSub.unitPtr(0x54, ID_SHOP_TOP)->field_0xc0;
    }
    if (state == 2) {
        unit->field_0x00 |= 8;
    } else {
        unit->field_0x00 &= ~8;
    }
    unit = IdSub.unitPtr(0x56, ID_SHOP_TOP);
    if (wk->field_0x398->stockNew()) {
        unit->field_0x00 |= 8;
    } else {
        unit->field_0x00 &= ~8;
    }
    unit = IdSub.unitPtr(0x57, ID_SHOP_TOP);
    if (wk->field_0x398->levelNew()) {
        unit->field_0x00 |= 8;
    } else {
        unit->field_0x00 &= ~8;
    }
}

static void dispSellList(SUB_SCREEN* wk, int line_num, bool on)
{
    SS_SHOP_WORK* shop = wk->shop;
    Merchant* merchant = wk->field_0x398;
    int top = shop->list_top;

    for (int i = 0; i < LINE_NUM; i++) {
        dispPrice(ID_SHOP_PRICE + i, 0, 0, NULL, 0);
    }
    for (int i = 0; i < LINE_NUM; i++) {
        IdSub.unitPtr(0x80 + i, ID_SHOP_LIST)->field_0x00 &= ~8;
    }
    ID_UNIT* bar = IdSub.unitPtr(0xF8, ID_SHOP_LIST);
    ID_UNIT* bar_top = IdSub.unitPtr(0xFD, ID_SHOP_LIST);
    ID_UNIT* bar_bottom = IdSub.unitPtr(0xFE, ID_SHOP_LIST);
    dispScrollBar(top, line_num, shop->list_num, bar, bar_top, bar_bottom);
    for (int i = top; i < top + line_num; i++) {
        int line = i - top;
        cItem* item = merchant->exerciseItemPtr(i);
        PRICE_INFO* info = merchant->exerciseItemNo(i);

        if (info == NULL) {
            break;
        }
        int num;
        if (itemType(info->id) == ITEM_TYPE_WEAPON) {
            num = 1;
        } else {
            num = ItemMgr.num(info->id);
        }
        u8 color = 6;
        if (item) {
            color = 0;
        }
        ID_UNIT* line_unit = IdSub.unitPtr(0x40 + line, ID_SHOP_LIST);
        ID_UNIT* name_unit = IdSub.unitPtr(line, ID_SHOP_LIST);
        if (i == shop->cursor) {
            ID_UNIT* unit = IdSub.unitPtr(0x3F, ID_SHOP_LIST);
            PSVECAdd(&line_unit->field_0x90->field_0xd0, &line_unit->field_0xc0, &unit->field_0xc0);
        }
        ID_UNIT* cursor = IdSub.unitPtr(0x3F, ID_SHOP_LIST);
        if (on) {
            cursor->field_0x00 |= 8;
        } else {
            cursor->field_0x00 &= ~8;
        }
        u16 id;
        int price;
        if (item) {
            id = item->id;
            price = merchant->buyupPrice(item, 1);
        } else {
            id = info->id;
            price = merchant->buyupPrice(id, 1);
        }
        {
            Vec pos;
            PSVECAdd(&name_unit->field_0x90->field_0xd0, &name_unit->field_0xc0, &pos);
            int x = (int)((pos.x + 320.0f) * 0.8f);
            int y = (int)((240.0f - pos.y) * 0.8f);
            u8 no = line + 8;
            cMes.setLayout(no, (MessageControl::LAYOUT_TYPE)6);
            cMes.MesSet(id, x, y, 0x200A8, no, color, 4);
            cMes.setOt(no, 13, 6);
        }
        IdSub.unitPtr(0x80 + line, ID_SHOP_LIST)->field_0x00 &= ~8;
        if (i == shop->cursor) {
            if (itemType(info->id) == ITEM_TYPE_WEAPON && info->id != 0x41) {
                if (item) {
                    dispLevel(item, item->id, true, 1);
                } else {
                    dispLevel(NULL, info->id, true, 1);
                }
            } else {
                dispLevel(NULL, info->id, false, 1);
            }
            dispStock(0, false);
        }
        {
            Vec pos;
            ID_UNIT* unit = IdSub.unitPtr(0x40 + line, ID_SHOP_LIST);
            PSVECAdd(&unit->field_0x90->field_0xd0, &unit->field_0xc0, &pos);
            dispPrice(ID_SHOP_PRICE + line, num, price, &pos, disp_num | disp_price);
        }
    }
}

/* Keeps the cursor inside the list and the list so that it shows the cursor. */
static void adjustCursor(SUB_SCREEN* wk)
{
    SS_SHOP_WORK* shop = wk->shop;

    if (shop->list_num == 0) {
        shop->cursor = 0;
    } else {
        shop->cursor = CLAMP(shop->cursor, 0, shop->list_num - 1);
    }
    if (shop->cursor > shop->list_top + 4) {
        shop->list_top = shop->cursor - 4;
    }
    if (shop->cursor < shop->list_top) {
        shop->list_top = shop->cursor;
    }
    if (shop->list_num >= LINE_NUM && shop->list_num < shop->list_top + LINE_NUM) {
        shop->list_top = shop->list_num - LINE_NUM;
    }
}

void SellMenuSelect::init(SUB_SCREEN* wk)
{
    SS_SHOP_WORK* shop = wk->shop;
    Merchant* merchant = wk->field_0x398;
    ID_UNIT* unit;

    merchant->makeList();
    shop->list_num = wk->field_0x398->exerciseItemNum();
    unit = IdSub.unitPtr(0xFA, ID_SHOP_ITEM);
    unit->field_0x00 |= 8;
    unit->field_0xb2 &= 0xF0;
    unit = IdSub.unitPtr(0xFA, ID_SHOP_LIST);
    unit->field_0x00 |= 8;
    unit->field_0xb2 &= 0xF0;
    adjustCursor(wk);
    if (merchant->exerciseItemNo(shop->cursor)) {
        dispItemModel(merchant->exerciseItemNo(shop->cursor)->id, true);
    } else {
        dispItemModel(0xFFFF, false);
    }
    IdSub.unitPtr(0xFA, ID_SHOP_LIST)->field_0xb2 &= 0xF0;
    step = 0;
}

void SellMenuSelect::move(SUB_SCREEN* wk)
{
    SS_SHOP_WORK* shop = wk->shop;
    Merchant* merchant = wk->field_0x398;

    if (shop->list_num > 0) {
        moveItemModel();
        cItem* item = merchant->exerciseItemPtr(shop->cursor);
        if (item) {
            dispItemMes(getItemMesNo(item));
        }
        dispSellList(wk, LINE_NUM, step != 0);
    }
    if ((Key.trg & KEY_CANCEL) || shop->list_num == 0) {
        change(1, wk);
        listClose(wk);
        SndCall(0, 5, NULL, 0, 0, NULL);
        return;
    }
    switch (step) {
    case 0:
        if (IdSub.unitPtr(0xFA, ID_SHOP_LIST)->field_0xb9 & 1) {
            step = 1;
        }
        break;
    case 1: {
        if (Key.trg & KEY_OK) {
            shop->item = merchant->exerciseItemPtr(shop->cursor);
            if (shop->item) {
                change(0, wk);
                SndCall(0, 4, NULL, 0, 0, NULL);
                return;
            }
        }
        int old = shop->cursor;
        if (Key.rep & KEY_UP) {
            shop->cursor--;
        }
        if (Key.rep & KEY_DOWN) {
            shop->cursor++;
        }
        adjustCursor(wk);
        if (old != shop->cursor) {
            SndCall(0, 6, NULL, 0, 0, NULL);
        }
        if (old != shop->cursor) {
            dispItemModel(merchant->exerciseItemNo(shop->cursor)->id, true);
        }
        break;
    }
    }
}

void SellMenuSelect::quit(SUB_SCREEN* wk)
{
}

void SellItemNum::init(SUB_SCREEN* wk)
{
    wk->shop->num = 1;
    time = 0;
    fast = 0;
}

void SellItemNum::move(SUB_SCREEN* wk)
{
    SS_SHOP_WORK* shop = wk->shop;
    Merchant* merchant = wk->field_0x398;
    ID_UNIT* unit;
    int num_min = 1;

    dispSellList(wk, LINE_NUM, true);
    {
        ID_UNIT* unit = IdSub.unitPtr(0xFC, ID_SHOP_ITEM);
        int x = (int)((unit->field_0xc0.x + 320.0f) * 0.8f);
        int y = (int)((240.0f - unit->field_0xc0.y) * 0.8f);
        cMes.setLayout(0, (MessageControl::LAYOUT_TYPE)2);
        cMes.MesSet(shop->item->id, x, y, 0x20088, 0, 0, 4);
    }
    int value = 0;
    int figures = 0;
    int unit_no = 0;
    unit = IdSub.unitPtr(0, ID_SHOP_TOTAL);
    unit->field_0x00 |= 8;
    unit->field_0xc0 = total_pos;
    for (int j = 0; j < 2; j++) {
        switch (j) {
        case 0:
            figures = 4;
            value = shop->num;
            unit_no = 1;
            break;
        case 1:
            figures = 7;
            value = merchant->buyupPrice(shop->item, shop->num);
            unit_no = 0x11;
            break;
        }
        int figure[10];
        for (int i = 0; i < figures; i++) {
            figure[i] = value % 10;
            value /= 10;
            unit = IdSub.unitPtr(unit_no + i, ID_SHOP_TOTAL);
            unit->field_0x00 &= ~8;
        }
        bool on = false;
        for (int i = figures - 1; i >= 0; i--) {
            if (!on) {
                if (figure[i] != 0) {
                    on = true;
                } else if (i == 0) {
                    on = true;
                } else {
                    continue;
                }
            }
            unit = IdSub.unitPtr(unit_no + i, ID_SHOP_TOTAL);
            unit->field_0x00 |= 8;
            unit->field_0xb3 |= 2;
            unit->field_0xa2 = figure[i];
        }
    }
    int num_max;
    if (itemType(shop->item->id) == ITEM_TYPE_WEAPON) {
        num_max = 1;
    } else {
        num_max = ItemMgr.num(shop->item->id);
    }
    if (Key.trg & KEY_CANCEL) {
        IdSub.unitPtr(0, ID_SHOP_TOTAL)->field_0x00 &= ~8;
        change(1, wk);
        SndCall(0, 5, NULL, 0, 0, NULL);
        return;
    }
    if (Key.trg & KEY_OK) {
        if (shop->num == 0) {
            IdSub.unitPtr(0, ID_SHOP_TOTAL)->field_0x00 &= ~8;
            change(1, wk);
            SndCall(0, 5, NULL, 0, 0, NULL);
            return;
        }
        int price = merchant->buyupPrice(shop->item, 1);
        int mes = 6;
        if (price >= 10000) {
            mes = 7;
        }
        ID_UNIT* unit = IdSub.unitPtr(0xFC, ID_SHOP_ITEM);
        int x = (int)((unit->field_0xc0.x + 320.0f) * 0.8f);
        int y = (int)((240.0f - unit->field_0xc0.y) * 0.8f);

        x += mes_ofs_x;
        y += mes_ofs_y;
        if (isEnglishUS()) {
            cMes.MesSet(msg_tbl[mes].mes, x, y, 0x20801, 1, 0, 3);
        } else {
            cMes.MesSet(msg_tbl[mes].mes, x, y, 0x20841, 1, 0, 3);
        }
        cMes.setCursor(1, 1);
        change(0, wk);
        SndCall(0, 9, NULL, 0, 0, NULL);
        voicePlay(wk, msg_tbl[mes].voice);
        return;
    }
    int old = shop->num;
    if (shop->num == num_min && (Key.trg & KEY_DOWN)) {
        shop->num = num_max;
    } else if (shop->num == num_max && (Key.trg & KEY_UP)) {
        shop->num = num_min;
    } else {
        if (Key.on & (KEY_UP | KEY_DOWN)) {
            time++;
            if (time > 30) {
                time = 30;
                fast = 1;
            } else {
                fast = 0;
            }
        } else {
            time = 0;
            fast = 0;
        }
        int add = fast ? 8 : 1;
        if (Key.rep & KEY_DOWN) {
            shop->num -= add;
        } else if (Key.rep & KEY_UP) {
            shop->num += add;
        }
        shop->num = CLAMP(shop->num, num_min, num_max);
    }
    if (old != shop->num) {
        SndCall(0, 10, NULL, 0, 0, NULL);
    }
}

void SellConfirm::move(SUB_SCREEN* wk)
{
    SS_SHOP_WORK* shop = wk->shop;
    Merchant* merchant = wk->field_0x398;

    dispSellList(wk, LINE_NUM, true);
    {
        ID_UNIT* unit = IdSub.unitPtr(0xFC, ID_SHOP_ITEM);
        int x = (int)((unit->field_0xc0.x + 320.0f) * 0.8f);
        int y = (int)((240.0f - unit->field_0xc0.y) * 0.8f);
        cMes.setLayout(0, (MessageControl::LAYOUT_TYPE)2);
        cMes.MesSet(shop->item->id, x, y, 0x20088, 0, 0, 4);
    }
    if (Key.trg & KEY_CANCEL) {
        cMes.Delete(1);
        change(0, wk);
        SndCall(0, 5, NULL, 0, 0, NULL);
        return;
    }
    answer = cMes.getMes(1)->result;
    if (answer == 0) {
        return;
    }
    switch (answer) {
    case 1:
        merchant->buyup(shop->item, shop->num, &pG->money);
        if (itemType(shop->item->id) == ITEM_TYPE_WEAPON) {
            ItemMgr.dumpAll(shop->item);
        } else {
            u16 num = shop->num;
            u16 id = shop->item->id;

            while (true) {
                cItem* item = ItemMgr.minimumSearch(id);
                if (item->num >= num) {
                    for (int i = 0; i < num; i++) {
                        ItemMgr.dump(item);
                    }
                    break;
                }
                num -= item->num;
                ItemMgr.dumpAll(item);
            }
            if (id == ItemMgr.weapon_id && ItemMgr.num(id) == 0) {
                ItemMgr.arm(NULL);
            }
        }
        wk->field_0x330->rehash();
        voicePlay(wk, msg_tbl[8].voice);
        SndCall(0, 0x25, NULL, 0, 0, NULL);
        break;
    case 2:
        SndCall(0, 5, NULL, 0, 0, NULL);
        break;
    }
    change(0, wk);
}

void SellConfirm::quit(SUB_SCREEN* wk)
{
    IdSub.unitPtr(0, ID_SHOP_TOTAL)->field_0x00 &= ~8;
}

static void dispBuyList(SUB_SCREEN* wk, int line_num, bool on)
{
    SS_SHOP_WORK* shop = wk->shop;
    Merchant* merchant = wk->field_0x398;
    int top = shop->list_top;

    for (int i = 0; i < LINE_NUM; i++) {
        dispPrice(ID_SHOP_PRICE + i, 0, 0, NULL, 0);
    }
    for (int i = 0; i < LINE_NUM; i++) {
        IdSub.unitPtr(0x80 + i, ID_SHOP_LIST)->field_0x00 &= ~8;
    }
    ID_UNIT* bar = IdSub.unitPtr(0xF8, ID_SHOP_LIST);
    ID_UNIT* bar_top = IdSub.unitPtr(0xFD, ID_SHOP_LIST);
    ID_UNIT* bar_bottom = IdSub.unitPtr(0xFE, ID_SHOP_LIST);
    dispScrollBar(top, line_num, shop->list_num, bar, bar_top, bar_bottom);
    for (int i = top; i < top + line_num; i++) {
        int line = i - top;
        PRICE_INFO* info = merchant->sellingItemNo(i);

        if (info == NULL) {
            break;
        }
        u16 id;
        int price;
        u8 color = wk->field_0x398->stockNum(info->id) >= wk->field_0x398->sellUnit(info->id) ? 0 : 6;
        ID_UNIT* line_unit = IdSub.unitPtr(0x40 + line, ID_SHOP_LIST);
        ID_UNIT* name_unit = IdSub.unitPtr(line, ID_SHOP_LIST);
        if (i == shop->cursor) {
            ID_UNIT* unit = IdSub.unitPtr(0x3F, ID_SHOP_LIST);
            PSVECAdd(&line_unit->field_0x90->field_0xd0, &line_unit->field_0xc0, &unit->field_0xc0);
        }
        ID_UNIT* cursor = IdSub.unitPtr(0x3F, ID_SHOP_LIST);
        if (on) {
            cursor->field_0x00 |= 8;
        } else {
            cursor->field_0x00 &= ~8;
        }
        id = info->id;
        price = merchant->sellPrice(id, 1);
        int num = wk->field_0x398->stockNum(info->id);
        {
            Vec pos;
            PSVECAdd(&name_unit->field_0x90->field_0xd0, &name_unit->field_0xc0, &pos);
            int x = (int)((pos.x + 320.0f) * 0.8f);
            int y = (int)((240.0f - pos.y) * 0.8f);
            u8 no = line + 8;
            cMes.setLayout(no, (MessageControl::LAYOUT_TYPE)6);
            cMes.MesSet(id, x, y, 0x200A8, no, color, 4);
            cMes.setOt(no, 13, 6);
        }
        if (wk->field_0x398->stockNew(info->id)) {
            IdSub.unitPtr(0x80 + line, ID_SHOP_LIST)->field_0x00 |= 8;
        }
        if (info->id == 0x40) {
            IdSub.unitPtr(0x80 + line, ID_SHOP_LIST)->field_0x00 |= 8;
        }
        if (i == shop->cursor) {
            if (itemType(info->id) == ITEM_TYPE_WEAPON && info->id != 0x41) {
                dispLevel(NULL, info->id, true, 1);
            } else {
                dispLevel(NULL, info->id, false, 1);
            }
            dispStock(num, true);
        }
        {
            Vec pos;
            ID_UNIT* unit = IdSub.unitPtr(0x40 + line, ID_SHOP_LIST);
            PSVECAdd(&unit->field_0x90->field_0xd0, &unit->field_0xc0, &pos);
            int flag;
            if (num != 0) {
                flag = disp_price;
            } else {
                flag = disp_price | disp_sold_out;
            }
            dispPrice(ID_SHOP_PRICE + line, 0, price, &pos, flag);
        }
    }
}

void BuyMenuSelect::init(SUB_SCREEN* wk)
{
    SS_SHOP_WORK* shop = wk->shop;
    Merchant* merchant = wk->field_0x398;
    ID_UNIT* unit;

    merchant->makeList();
    shop->list_num = wk->field_0x398->sellingItemNum();
    unit = IdSub.unitPtr(0xFA, ID_SHOP_ITEM);
    unit->field_0x00 |= 8;
    unit->field_0xb2 &= 0xF0;
    unit = IdSub.unitPtr(0xFA, ID_SHOP_LIST);
    unit->field_0x00 |= 8;
    unit->field_0xb2 &= 0xF0;
    unit = IdSub.unitPtr(0xF9, ID_SHOP_ITEM);
    unit->field_0x00 |= 8;
    unit->field_0xb2 &= 0xF0;
    dispItemModel(merchant->sellingItemNo(shop->cursor)->id, true);
    IdSub.unitPtr(0xFA, ID_SHOP_LIST)->field_0xb2 &= 0xF0;
    step = 0;
}

void BuyMenuSelect::move(SUB_SCREEN* wk)
{
    SS_SHOP_WORK* shop = wk->shop;
    Merchant* merchant = wk->field_0x398;

    moveItemModel();
    dispItemMes(merchant->sellingItemNo(shop->cursor)->id);
    dispBuyList(wk, LINE_NUM, step != 0);
    if (Key.trg & KEY_CANCEL) {
        change(1, wk);
        listClose(wk);
        SndCall(0, 5, NULL, 0, 0, NULL);
        return;
    }
    switch (step) {
    case 0:
        if (IdSub.unitPtr(0xFA, ID_SHOP_LIST)->field_0xb9 & 1) {
            step = 1;
        }
        break;
    case 1: {
        if (Key.trg & KEY_OK) {
            u16 id = merchant->sellingItemNo(shop->cursor)->id;
            if (wk->field_0x398->stockNum(id) >= wk->field_0x398->sellUnit(id)) {
                shop->buy_id = id;
                change(0, wk);
                break;
            }
        }
        int old = shop->cursor;
        if (Key.rep & KEY_UP) {
            shop->cursor--;
        }
        if (Key.rep & KEY_DOWN) {
            shop->cursor++;
        }
        shop->cursor = CLAMP(shop->cursor, 0, shop->list_num - 1);
        if (old != shop->cursor) {
            SndCall(0, 6, NULL, 0, 0, NULL);
        }
        if (shop->cursor > shop->list_top + 4) {
            shop->list_top = shop->cursor - 4;
        }
        if (shop->cursor < shop->list_top) {
            shop->list_top = shop->cursor;
        }
        if (old != shop->cursor) {
            dispItemModel(merchant->sellingItemNo(shop->cursor)->id, true);
        }
        break;
    }
    }
}

void BuyMenuSelect::quit(SUB_SCREEN* wk)
{
}

void BuyItemNum::init(SUB_SCREEN* wk)
{
    unit = wk->field_0x398->sellUnit(wk->shop->buy_id);
    stock = wk->field_0x398->stockNum(wk->shop->buy_id);
    wk->shop->num = unit;
    step = 0;
}

inline void putBesideCase(pzlPlayer* player)
{
    pzlPiece* piece = player->extra;
    int w = player->side_board->size_x();
    int h = player->side_board->size_y();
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

void BuyItemNum::quit(SUB_SCREEN* wk)
{
}

/* Gives up the piece of an item that is not bought after all. */
static bool cancelPiece(SUB_SCREEN* wk)
{
    if (wk->field_0x330->extra && wk->field_0x330->removeExtraPiece()) {
        return true;
    }
    return false;
}

/* Pays, and puts the item into the list; true = it was a case */
static bool buyItem(SUB_SCREEN* wk)
{
    SS_SHOP_WORK* shop = wk->shop;
    bool is_case = false;

    wk->field_0x398->sell(shop->buy_id, shop->num, &pG->money);
    ItemMgr.get(shop->buy_id, shop->num);
    if (shop->in_case) {
        cItem* item = ItemMgr.get_item;
        if (item) {
            item->x = shop->buy_item.x;
            item->y = shop->buy_item.y;
            item->rot = shop->buy_item.rot;
            item->board = shop->buy_item.board;
            wk->field_0x330->extra->item = item;
        }
    } else if (ItemMgr.get_item) {
        switch (ItemMgr.get_item->id) {
        case 0x7C:
            wk->field_0x32f = 0;
            is_case = true;
            break;
        case 0x7D:
            wk->field_0x32f = 1;
            is_case = true;
            break;
        case 0x7E:
            wk->field_0x32f = 2;
            is_case = true;
            break;
        case 0x7F:
            wk->field_0x32f = 3;
            is_case = true;
            break;
        }
    }
    wk->field_0x330->save();
    return is_case;
}

void BuyConfirm::init(SUB_SCREEN* wk)
{
    SS_SHOP_WORK* shop = wk->shop;
    Merchant* merchant = wk->field_0x398;

    if (shop->puzzle_end == 0) {
        if (pG->money >= merchant->sellPrice(shop->buy_id, shop->num)) {
            mes_no = 10;
            SndCall(0, 9, NULL, 0, 0, NULL);
        } else {
            mes_no = 19;
            SndCall(0, 0x19, NULL, 0, 0, NULL);
        }
    } else {
        mes_no = 20;
    }
    dispQuestion(mes_no);
    voicePlay(wk, msg_tbl[mes_no].voice);
}

void BuyConfirm::move(SUB_SCREEN* wk)
{
    SS_SHOP_WORK* shop = wk->shop;

    if (shop->puzzle_end == 0) {
        dispBuyList(wk, LINE_NUM, true);
    }
    int result = 0;
    if (Key.trg & KEY_CANCEL) {
        result = shop->puzzle_end == 0 ? 1 : 3;
        SndCall(0, 5, NULL, 0, 0, NULL);
    } else if (mes_no == 19) {
        if (Key.trg & KEY_OK) {
            result = 1;
            SndCall(0, 5, NULL, 0, 0, NULL);
        }
    } else {
        answer = cMes.getMes(1)->result;
        if (answer != 0) {
            switch (answer) {
            case 1:
                if (shop->puzzle_end == 0) {
                    result = 2;
                    SndCall(0, 0x27, NULL, 0, 0, NULL);
                } else {
                    result = 1;
                    SndCall(0, 5, NULL, 0, 0, NULL);
                }
                break;
            case 2:
                if (shop->puzzle_end == 0) {
                    result = 1;
                    SndCall(0, 5, NULL, 0, 0, NULL);
                } else {
                    result = 3;
                    SndCall(0, 13, NULL, 0, 0, NULL);
                }
                break;
            }
        }
    }
    switch (result) {
    case 1:
    case 2:
    case 3:
        cMes.Delete(1);
        SPF_OFF(STOP_FLAG_00);
        break;
    }
    switch (result) {
    case 1:
        if (shop->in_case) {
            cancelPiece(wk);
            tempSpaceDisp(false);
            Cckpt.life_meter.frameIn();
            IdSub.unitPtr(0, ID_SHOP_MONEY)->field_0xb2 &= 0xF0;
        }
        change(0, wk);
        break;
    case 2:
        if (buyItem(wk)) {
            change(1, wk);
            ID_UNIT* unit;
            unit = IdSub.unitPtr(0xFA, ID_SHOP_ITEM);
            unit->field_0xb2 |= 0xF;
            unit = IdSub.unitPtr(0xF9, ID_SHOP_ITEM);
            unit->field_0xb2 |= 0xF;
            IdSub.unitPtr(0xFA, ID_SHOP_LIST)->field_0xb2 |= 0xF;
        } else {
            change(0, wk);
        }
        voicePlay(wk, msg_tbl[0x15].voice);
        break;
    case 3:
        wk->field_0x330->side_board->rmPiece(wk->field_0x330->extra);
        wk->field_0x330->inHandExtraPiece();
        wk->field_0x330->board = wk->field_0x330->side_board;
        change(2, wk);
        IdSub.unitPtr(0xF9, ID_SHOP_ITEM)->field_0xb2 |= 0xF;
        break;
    }
}

void BuyPuzzleEnd::init(SUB_SCREEN* wk)
{
    ID_UNIT* unit = IdSub.unitPtr(0xF9, ID_SHOP_ITEM);

    unit->field_0x00 |= 8;
    unit->field_0xb2 &= 0xF0;
}

void BuyPuzzleEnd::move(SUB_SCREEN* wk)
{
    SS_SHOP_WORK* shop = wk->shop;

    if (wk->field_0x330->item_case->search(wk->field_0x330->extra)) {
        buyItem(wk);
        change(1, wk);
        voicePlay(wk, msg_tbl[0x15].voice);
        SndCall(0, 5, NULL, 0, 0, NULL);
    } else {
        shop->puzzle_end = 1;
        change(0, wk);
        SndCall(0, 9, NULL, 0, 0, NULL);
    }
}

void BuyPuzzleEnd::quit(SUB_SCREEN* wk)
{
}

static void dispLvUpList(SUB_SCREEN* wk, int line_num, bool on)
{
    SS_SHOP_WORK* shop = wk->shop;
    Merchant* merchant = wk->field_0x398;
    int top = shop->list_top;

    for (int i = 0; i < LINE_NUM; i++) {
        dispPrice(ID_SHOP_PRICE + i, 0, 0, NULL, 0);
    }
    ID_UNIT* bar = IdSub.unitPtr(0xF8, ID_SHOP_LIST);
    ID_UNIT* bar_top = IdSub.unitPtr(0xFD, ID_SHOP_LIST);
    ID_UNIT* bar_bottom = IdSub.unitPtr(0xFE, ID_SHOP_LIST);
    dispScrollBar(top, line_num, shop->list_num, bar, bar_top, bar_bottom);
    for (int i = 0; i < LINE_NUM; i++) {
        IdSub.unitPtr(0x80 + i, ID_SHOP_LIST)->field_0x00 &= ~8;
    }
    dispStock(0, false);
    for (int i = top; i < top + line_num; i++) {
        int line = i - top;
        cItem* item = merchant->levelupItemPtr(i);
        LEVEL_INFO* info = merchant->levelupItemNo(i);

        if (info == NULL) {
            break;
        }
        u8 color;
        if (item) {
            if (merchant->tunable(item)) {
                color = 0;
            } else {
                color = 6;
            }
        } else {
            color = 6;
        }
        ID_UNIT* line_unit = IdSub.unitPtr(0x40 + line, ID_SHOP_LIST);
        ID_UNIT* name_unit = IdSub.unitPtr(line, ID_SHOP_LIST);
        if (i == shop->cursor) {
            ID_UNIT* unit = IdSub.unitPtr(0x3F, ID_SHOP_LIST);
            PSVECAdd(&line_unit->field_0x90->field_0xd0, &line_unit->field_0xc0, &unit->field_0xc0);
        }
        ID_UNIT* cursor = IdSub.unitPtr(0x3F, ID_SHOP_LIST);
        if (on) {
            cursor->field_0x00 |= 8;
        } else {
            cursor->field_0x00 &= ~8;
        }
        u16 id = info->id;
        {
            Vec pos;
            PSVECAdd(&name_unit->field_0x90->field_0xd0, &name_unit->field_0xc0, &pos);
            int x = (int)((pos.x + 320.0f) * 0.8f);
            int y = (int)((240.0f - pos.y) * 0.8f);
            u8 no = line + 8;
            cMes.setLayout(no, (MessageControl::LAYOUT_TYPE)6);
            cMes.MesSet(id, x, y, 0x200A8, no, color, 4);
            cMes.setOt(no, 13, 6);
        }
        if (wk->field_0x398->levelNew(info->id)) {
            IdSub.unitPtr(0x80 + line, ID_SHOP_LIST)->field_0x00 |= 8;
        }
        if (i == shop->cursor) {
            if (itemType(info->id) == ITEM_TYPE_WEAPON && info->id != 0x41) {
                if (item) {
                    dispLevel(item, info->id, true, 1);
                } else {
                    dispLevel(NULL, info->id, true, 1);
                }
            } else {
                dispLevel(item, info->id, false, 1);
            }
        }
    }
}

/* What can be tuned up at the chosen weapon, with the values and the prices */
static void dispLvUpItem(SUB_SCREEN* wk, bool on)
{
    SS_SHOP_WORK* shop = wk->shop;
    Merchant* merchant = wk->field_0x398;
    ID_UNIT* value_unit = NULL;
    ID_UNIT* level_unit = NULL;
    ID_UNIT* next_unit = NULL;
    int level = 0;
    ID_UNIT* unit;
    int value[2];
    u8 unit_no[2];

    for (int i = 0; i < LINE_NUM; i++) {
        IdSub.unitPtr(0x80 + i, ID_SHOP_LIST)->field_0x00 &= ~8;
    }
    if (!on) {
        int no = 0;
        for (int i = 0; i < KIND_NUM; i++) {
            switch (i) {
            case 0:
                no = 0x30;
                break;
            case 1:
                no = 0x50;
                break;
            case 2:
                no = 0x60;
                break;
            case 3:
                no = 0x70;
                break;
            }
            IdSub.unitPtr(no, ID_SHOP_LIST)->field_0x00 &= ~8;
        }
        return;
    }
    cItem* item = merchant->levelupItemPtr(shop->cursor);
    for (int kind = 0; kind < KIND_NUM; kind++) {
        {
            Vec pos;
            unit = IdSub.unitPtr(kind, ID_SHOP_LIST);
            PSVECAdd(&unit->field_0x90->field_0xd0, &unit->field_0xc0, &pos);
            int x = (int)((pos.x + 320.0f) * 0.8f);
            int y = (int)((240.0f - pos.y) * 0.8f);
            int no = kind + 8;
            cMes.setLayout(no, (MessageControl::LAYOUT_TYPE)6);
            cMes.MesSet(kind + 6, x, y, 0x200A1, no, 0, 3);
            cMes.setOt(no, 13, 6);
        }
        switch (kind) {
        case 0:
            value_unit = IdSub.unitPtr(0x30, ID_SHOP_LIST);
            level_unit = IdSub.unitPtr(0x39, ID_SHOP_LIST);
            next_unit = IdSub.unitPtr(0x37, ID_SHOP_LIST);
            break;
        case 1:
            value_unit = IdSub.unitPtr(0x50, ID_SHOP_LIST);
            level_unit = IdSub.unitPtr(0x59, ID_SHOP_LIST);
            next_unit = IdSub.unitPtr(0x57, ID_SHOP_LIST);
            break;
        case 2:
            value_unit = IdSub.unitPtr(0x60, ID_SHOP_LIST);
            level_unit = IdSub.unitPtr(0x69, ID_SHOP_LIST);
            next_unit = IdSub.unitPtr(0x67, ID_SHOP_LIST);
            break;
        case 3:
            value_unit = IdSub.unitPtr(0x70, ID_SHOP_LIST);
            level_unit = IdSub.unitPtr(0x79, ID_SHOP_LIST);
            next_unit = IdSub.unitPtr(0x77, ID_SHOP_LIST);
            break;
        }
        value_unit->field_0x00 |= 8;
        switch (kind) {
        case 0:
            level = item->powerLevel() + 1;
            break;
        case 1:
            level = item->speedLevel() + 1;
            break;
        case 2:
            level = item->reloadLevel() + 1;
            break;
        case 3:
            level = item->chargeLevel() + 1;
            break;
        }
        int level_max = merchant->levelMax(item->id, kind);
        if (level > level_max || level > WeaponId2MaxLevel(item->id, kind)) {
            next_unit->field_0x00 &= ~8;
        } else {
            next_unit->field_0x00 |= 8;
            level_unit->field_0xb3 |= 2;
            level_unit->field_0xa2 = level;
        }
        u16 id = item->id;
        switch (kind) {
        case 0:
            value[0] = (int)(getPowerRatio(id, level - 1) * 10.0f + 0.5f);
            value[1] = (int)(getPowerRatio(id, level) * 10.0f + 0.5f);
            unit_no[0] = 0x31;
            unit_no[1] = 0x34;
            break;
        case 1:
            value[0] = (int)(getSpeedRatio(id, level - 1) * 100.0f + 0.5f);
            value[1] = (int)(getSpeedRatio(id, level) * 100.0f + 0.5f);
            unit_no[0] = 0x51;
            unit_no[1] = 0x54;
            break;
        case 2:
            value[0] = (int)(getReloadRatio(id, level - 1) * 100.0f + 0.5f);
            value[1] = (int)(getReloadRatio(id, level) * 100.0f + 0.5f);
            unit_no[0] = 0x61;
            unit_no[1] = 0x64;
            break;
        case 3:
            value[0] = (int)getBulletRatio(id, level - 1);
            value[1] = (int)getBulletRatio(id, level);
            unit_no[0] = 0x71;
            unit_no[1] = 0x74;
            break;
        }
        {
            int j = 1;
            int figure[3];
            if (value[j] == 0x8000) {
                figure[0] = 13;
                figure[1] = 13;
                figure[2] = 13;
            } else {
                for (int i = 0; i < 3; i++) {
                    figure[i] = value[j] % 10;
                    value[j] /= 10;
                }
            }
            bool shown = false;
            for (int i = 2; i >= 0; i--) {
                unit = IdSub.unitPtr(unit_no[j] + i, ID_SHOP_LIST);
                unit->field_0xb3 |= 2;
                unit->field_0xa2 = figure[i];
                if (kind == 3) {
                    if (!shown && figure[i] == 0) {
                        unit->field_0x00 &= ~8;
                    } else {
                        shown = true;
                        unit->field_0x00 |= 8;
                    }
                } else if (kind == 0) {
                    if (i == 2 && figure[2] == 0) {
                        unit->field_0x00 &= ~8;
                    } else {
                        unit->field_0x00 |= 8;
                    }
                } else {
                    unit->field_0x00 |= 8;
                }
            }
        }
        if (level <= level_max && level <= WeaponId2MaxLevel(item->id, kind)) {
            Vec pos;
            ID_UNIT* unit = IdSub.unitPtr(0x40 + kind, ID_SHOP_LIST);
            PSVECAdd(&unit->field_0x90->field_0xd0, &unit->field_0xc0, &pos);
            dispPrice(ID_SHOP_PRICE + kind, 0, merchant->levelupPrice(item, kind, level), &pos, disp_price);
        } else {
            dispPrice(ID_SHOP_PRICE + kind, 0, 0, NULL, 0);
        }
    }
    if (merchant->specialTunable(item)) {
        Vec pos;
        ID_UNIT* price_unit = IdSub.unitPtr(0x44, ID_SHOP_LIST);
        PSVECAdd(&price_unit->field_0x90->field_0xd0, &price_unit->field_0xc0, &pos);
        int price = 0;
        for (int i = 0; i < KIND_NUM; i++) {
            int level_max = merchant->levelMax(item->id, i);
            if (level_max > WeaponId2MaxLevel(item->id, i)) {
                price += merchant->levelupPrice(item, i, level_max);
            }
        }
        dispPrice(ID_SHOP_PRICE + KIND_SPECIAL, 0, price, &pos, disp_price);
        {
            Vec pos;
            unit = IdSub.unitPtr(4, ID_SHOP_LIST);
            PSVECAdd(&unit->field_0x90->field_0xd0, &unit->field_0xc0, &pos);
            int x = (int)((pos.x + 320.0f) * 0.8f);
            int y = (int)((240.0f - pos.y) * 0.8f);
            cMes.setLayout(12, (MessageControl::LAYOUT_TYPE)6);
            cMes.MesSet(0x28, x, y, 0x200A1, 12, 0, 3);
            cMes.setOt(12, 13, 6);
        }
    } else {
        dispPrice(ID_SHOP_PRICE + KIND_SPECIAL, 0, 0, NULL, 0);
    }
}

void LvUpMenuSelect::init(SUB_SCREEN* wk)
{
    SS_SHOP_WORK* shop = wk->shop;
    Merchant* merchant = wk->field_0x398;
    ID_UNIT* unit;

    shop->list_num = merchant->levelupItemNum();
    for (int i = 0; i < KIND_NUM; i++) {
        IdSub.unitPtr(0x21 + i, ID_SHOP_ITEM)->field_0x00 &= ~8;
    }
    unit = IdSub.unitPtr(0xFA, ID_SHOP_ITEM);
    unit->field_0x00 |= 8;
    unit->field_0xb2 &= 0xF0;
    unit = IdSub.unitPtr(0xFA, ID_SHOP_LIST);
    unit->field_0x00 |= 8;
    unit->field_0xb2 &= 0xF0;
    dispLvUpItem(wk, false);
    dispItemModel(merchant->levelupItemNo(shop->cursor)->id, true);
    step = 0;
}

void LvUpMenuSelect::move(SUB_SCREEN* wk)
{
    SS_SHOP_WORK* shop = wk->shop;
    Merchant* merchant = wk->field_0x398;

    moveItemModel();
    cItem* item = merchant->levelupItemPtr(shop->cursor);
    u16 no;
    if (item) {
        no = getItemMesNo(item);
    } else {
        no = merchant->levelupItemNo(shop->cursor)->id;
    }
    dispItemMes(no);
    dispLvUpList(wk, LINE_NUM, step != 0);
    if (Key.trg & KEY_CANCEL) {
        change(1, wk);
        listClose(wk);
        SndCall(0, 5, NULL, 0, 0, NULL);
        return;
    }
    switch (step) {
    case 0:
        if (IdSub.unitPtr(0xFA, ID_SHOP_LIST)->field_0xb9 & 1) {
            step = 1;
        }
        break;
    case 1: {
        if (Key.trg & KEY_OK) {
            shop->item = merchant->levelupItemPtr(shop->cursor);
            if (shop->item && merchant->tunable(shop->item)) {
                if (merchant->specialTunable(shop->item)) {
                    shop->kind = KIND_SPECIAL;
                } else {
                    shop->kind = 0;
                }
                change(0, wk);
                SndCall(0, 4, NULL, 0, 0, NULL);
                return;
            }
        }
        int old = shop->cursor;
        if (Key.rep & KEY_UP) {
            shop->cursor--;
        }
        if (Key.rep & KEY_DOWN) {
            shop->cursor++;
        }
        shop->cursor = CLAMP(shop->cursor, 0, shop->list_num - 1);
        if (old != shop->cursor) {
            SndCall(0, 6, NULL, 0, 0, NULL);
        }
        if (shop->cursor > shop->list_top + 4) {
            shop->list_top = shop->cursor - 4;
        }
        if (shop->cursor < shop->list_top) {
            shop->list_top = shop->cursor;
        }
        if (old != shop->cursor) {
            dispItemModel(merchant->levelupItemNo(shop->cursor)->id, true);
        }
        break;
    }
    }
}

void LvUpMenuSelect::quit(SUB_SCREEN* wk)
{
}

/* The text for the last tuning of a weapon */
static u32 getSpecialMesNo(u16 id)
{
    switch (id) {
    case 0x23:
        return 0x29;
    case 0x25:
        return 0x2A;
    case 0x03:
        return 0x2B;
    case 0x21:
        return 0x2C;
    case 0x27:
        return 0x2D;
    case 0x29:
        return 0x2E;
    case 0x2C:
        return 0x2F;
    case 0x2D:
        return 0x30;
    case 0x94:
        return 0x31;
    case 0x2E:
        return 0x32;
    case 0x2F:
        return 0x33;
    case 0x30:
        return 0x34;
    case 0x36:
        return 0x35;
    case 0x34:
    case 0x53:
        return 0x36;
    case 0x2A:
        return 0;
    case 0x37:
        return 0x37;
    }
    return 0;
}

void LvUpItemSelect::init(SUB_SCREEN* wk)
{
}

void LvUpItemSelect::move(SUB_SCREEN* wk)
{
    SS_SHOP_WORK* shop = wk->shop;
    Merchant* merchant = wk->field_0x398;
    cItem* item = merchant->levelupItemPtr(shop->cursor);

    dispLevel(item, item->id, true, 1);
    dispLvUpItem(wk, true);
    {
        ID_UNIT* unit = IdSub.unitPtr(0xFC, ID_SHOP_ITEM);
        int x = (int)((unit->field_0xc0.x + 320.0f) * 0.8f);
        int y = (int)((240.0f - unit->field_0xc0.y) * 0.8f);
        cMes.setLayout(1, (MessageControl::LAYOUT_TYPE)2);
        if (shop->kind == KIND_SPECIAL) {
            cMes.MesSet(getSpecialMesNo(item->id), x, y, 0x20081, 1, 0, 3);
        } else {
            int no = shop->kind + 15;
            if (item->id == 0x36 && shop->kind == 0) {
                no = 0x38;
            }
            cMes.MesSet(no, x, y, 0x20081, 1, 0, 3);
        }
    }
    if ((Key.trg & KEY_CANCEL) || !merchant->tunable(item)) {
        change(1, wk);
        if (merchant->tunable(item) == true) {
            SndCall(0, 5, NULL, 0, 0, NULL);
        }
        return;
    }
    if (Key.trg & KEY_OK) {
        int i = 0;
        bool ok = false;

        if (merchant->specialTunable(shop->item)) {
            if (shop->kind == KIND_SPECIAL) {
                shop->price = 0;
                for (; i < KIND_NUM; i++) {
                    int level_max = merchant->levelMax(item->id, i);
                    if (level_max > WeaponId2MaxLevel(item->id, i)) {
                        shop->price += merchant->levelupPrice(shop->item, i, level_max);
                    }
                }
                ok = true;
            }
        } else {
            switch (shop->kind) {
            case 0:
                i = item->powerLevel() + 1;
                break;
            case 1:
                i = item->speedLevel() + 1;
                break;
            case 2:
                i = item->reloadLevel() + 1;
                break;
            case 3:
                i = item->chargeLevel() + 1;
                break;
            }
            int level_max = merchant->levelMax(item->id, shop->kind);
            shop->price = merchant->levelupPrice(shop->item, shop->kind, i);
            if (i <= WeaponId2MaxLevel(item->id, shop->kind) && i <= level_max) {
                ok = true;
            }
        }
        if (ok) {
            change(0, wk);
        }
        return;
    }
    int old = shop->kind;
    if (Key.rep & KEY_UP) {
        shop->kind--;
    }
    if (Key.rep & KEY_DOWN) {
        shop->kind++;
    }
    if (merchant->specialTunable(shop->item) == true) {
        shop->kind = CLAMP(shop->kind, 0, KIND_SPECIAL);
    } else {
        shop->kind = CLAMP(shop->kind, 0, KIND_NUM - 1);
    }
    if (old != shop->kind) {
        SndCall(0, 6, NULL, 0, 0, NULL);
    }
    for (int i = 0; i < LINE_NUM; i++) {
        ID_UNIT* unit = IdSub.unitPtr(0x40 + i, ID_SHOP_LIST);
        if (i == shop->kind) {
            IdSub.unitPtr(0x3F, ID_SHOP_LIST)->field_0xc0 = unit->field_0xc0;
        }
    }
    for (int i = 0; i < KIND_NUM; i++) {
        IdSub.unitPtr(0x21 + i, ID_SHOP_ITEM)->field_0x00 &= ~8;
    }
    if (shop->kind != KIND_SPECIAL) {
        IdSub.unitPtr(0x21 + shop->kind, ID_SHOP_ITEM)->field_0x00 |= 8;
    }
}

void LvUpConfirm::init(SUB_SCREEN* wk)
{
    Merchant* merchant = wk->field_0x398;
    SS_SHOP_WORK* shop = wk->shop;

    level[0] = shop->item->powerLevel();
    level[1] = shop->item->speedLevel();
    level[2] = shop->item->reloadLevel();
    level[3] = shop->item->chargeLevel();
    level_max[0] = merchant->levelMax(shop->item->id, 0);
    level_max[1] = merchant->levelMax(shop->item->id, 1);
    level_max[2] = merchant->levelMax(shop->item->id, 2);
    level_max[3] = merchant->levelMax(shop->item->id, 3);
    shop->level[0] = level[0];
    shop->level[1] = level[1];
    shop->level[2] = level[2];
    shop->level[3] = level[3];
    if (merchant->specialTunable(shop->item) == true) {
        for (int i = 0; i < KIND_NUM; i++) {
            shop->level[i] = level_max[i];
        }
    } else {
        shop->level[shop->kind] = level[shop->kind] + 1;
    }
    if (shop->price <= pG->money) {
        mes_no = 0x17;
        SndCall(0, 9, NULL, 0, 0, NULL);
    } else {
        mes_no = 0x18;
        SndCall(0, 0x19, NULL, 0, 0, NULL);
    }
    dispQuestion(mes_no);
    voicePlay(wk, msg_tbl[mes_no].voice);
}

void LvUpConfirm::move(SUB_SCREEN* wk)
{
    SS_SHOP_WORK* shop = wk->shop;

    dispLvUpItem(wk, true);
    if (Key.trg & KEY_CANCEL) {
        cMes.Delete(1);
        change(0, wk);
        SndCall(0, 5, NULL, 0, 0, NULL);
        return;
    }
    if (mes_no == 0x17) {
        answer = cMes.getMes(1)->result;
        if (answer != 0) {
            switch (answer) {
            case 1:
                shop->item->setPowerLevel(shop->level[0]);
                shop->item->setSpeedLevel(shop->level[1]);
                shop->item->setReloadLevel(shop->level[2]);
                shop->item->setChargeLevel(shop->level[3]);
                if (shop->kind == 3 || shop->kind == KIND_SPECIAL) {
                    cItem* item = shop->item;
                    item->bullet_num = WeaponId2ChargeNum(item->id, item->chargeLevel());
                }
                if (ItemMgr.equip == shop->item) {
                    ItemMgr.arm(ItemMgr.equip);
                }
                pG->money -= shop->price;
                voicePlay(wk, msg_tbl[0x19].voice);
                SndCall(0, 0x18, NULL, 0, 0, NULL);
                change(0, wk);
                break;
            case 2:
                SndCall(0, 5, NULL, 0, 0, NULL);
            default:
                change(0, wk);
                break;
            }
            return;
        }
    }
    if (mes_no == 0x18 && (Key.trg & KEY_OK)) {
        cMes.Delete(1);
        change(0, wk);
        SndCall(0, 5, NULL, 0, 0, NULL);
    }
}

void LvUpConfirm::quit(SUB_SCREEN* wk)
{
    IdSub.unitPtr(0xFA, ID_SHOP_LIST)->field_0xb2 &= 0xF0;
}

static void dispItemMes(u16 id)
{
    ID_UNIT* unit = IdSub.unitPtr(0xFC, ID_SHOP_ITEM);
    int x = (int)((unit->field_0xc0.x + 320.0f) * 0.8f);
    int y = (int)((240.0f - unit->field_0xc0.y) * 0.8f);

    cMes.MesSet(id, x, y, 0x200A4, 1, 0, 4);
}

/* The values of a weapon. Without an item: those of a new one with this level. */
static void dispLevel(cItem* item, u16 id, bool on, int first_level)
{
    ID_UNIT* unit = IdSub.unitPtr(5, ID_SHOP_ITEM);
    int level = 0;

    if (!on) {
        unit->field_0x00 &= ~8;
        return;
    }
    unit->field_0x00 |= 8;
    for (int kind = 0; kind < KIND_NUM; kind++) {
        int bar_no = 0;
        int figure_no = 0;
        int value = 0;

        if (item) {
            switch (kind) {
            case 0:
                level = item->powerLevel();
                break;
            case 1:
                level = item->speedLevel();
                break;
            case 2:
                level = item->reloadLevel();
                break;
            case 3:
                level = item->chargeLevel();
                break;
            }
        } else {
            level = first_level;
            switch (id) {
            case 0x40:
                switch (kind) {
                case 0:
                    level = SCF_CK(SCENARIO_FLAG_30) ? 2 : 1;
                    break;
                case 1:
                    level = 1;
                    break;
                case 2:
                    level = 1;
                    break;
                case 3:
                    level = 1;
                    break;
                }
                break;
            case 0x34:
            case 0x53:
                switch (kind) {
                case 0:
                    level = 7;
                    break;
                case 1:
                    level = 1;
                    break;
                case 2:
                    level = 1;
                    break;
                case 3:
                    level = 7;
                    break;
                }
                break;
            }
            if (SYS_CK(SYSTEM_FLAG_13)) {
                int no;
                switch (id) {
                case 0x30:
                    no = 1;
                    break;
                case 0x2F:
                    no = 2;
                    break;
                case 0x47:
                    no = 3;
                    break;
                case 0x53:
                    no = 5;
                    break;
                case 0x27:
                    no = 6;
                    break;
                default:
                    no = 0;
                    break;
                }
                switch (kind) {
                case 0:
                    level = ada_weapon_level[no].power;
                    break;
                case 1:
                    level = ada_weapon_level[no].speed;
                    break;
                case 2:
                    level = ada_weapon_level[no].reload;
                    break;
                case 3:
                    level = ada_weapon_level[no].charge;
                    break;
                }
            }
        }
        switch (kind) {
        case 0:
            value = (int)(getPowerRatio(id, level) * 10.0f + 0.5f);
            figure_no = 0x61;
            bar_no = 0x65;
            break;
        case 1:
            value = (int)(getSpeedRatio(id, level) * 100.0f + 0.5f);
            figure_no = 0x71;
            bar_no = 0x75;
            break;
        case 2:
            value = (int)(getReloadRatio(id, level) * 100.0f + 0.5f);
            figure_no = 0x81;
            bar_no = 0x85;
            break;
        case 3:
            value = (int)getBulletRatio(id, level);
            figure_no = 0x91;
            bar_no = 0x95;
            break;
        }
        for (int i = 0; i < 6; i++) {
            ID_UNIT* unit = IdSub.unitPtr(bar_no + i, ID_SHOP_ITEM);
            if (i < WeaponId2MaxLevel(id, kind)) {
                unit->field_0x00 |= 8;
            } else {
                unit->field_0x00 &= ~8;
            }
            ID_UNIT* special = IdSub.unitPtr(1, ID_SHOP_ITEM);
            ID_UNIT* filled = IdSub.unitPtr(2, ID_SHOP_ITEM);
            ID_UNIT* color = IdSub.unitPtr(3, ID_SHOP_ITEM);
            if (i < level) {
                if (level > WeaponId2MaxLevel(id, kind)) {
                    color = special;
                } else {
                    color = filled;
                }
            }
            unit->field_0x130 = color->field_0x130;
            unit->field_0x131 = color->field_0x131;
            unit->field_0x132 = color->field_0x132;
            unit->field_0x133 = color->field_0x133;
        }
        int figure[3];
        if (value == 0x8000) {
            figure[0] = 13;
            figure[1] = 13;
            figure[2] = 13;
        } else {
            for (int i = 0; i < 3; i++) {
                figure[i] = value % 10;
                value /= 10;
            }
        }
        bool shown = false;
        for (int i = 2; i >= 0; i--) {
            unit = IdSub.unitPtr(figure_no + i, ID_SHOP_ITEM);
            unit->field_0xb3 |= 2;
            unit->field_0xa2 = figure[i];
            if (kind == 3) {
                if (!shown && figure[i] == 0) {
                    unit->field_0x00 &= ~8;
                } else {
                    shown = true;
                    unit->field_0x00 |= 8;
                }
            } else if (kind == 0 && i == 2 && figure[2] == 0) {
                unit->field_0x00 &= ~8;
            } else {
                unit->field_0x00 |= 8;
            }
        }
    }
}

/* How many the merchant has, or that it is sold out */
static void dispStock(int num, bool on)
{
    ID_UNIT* unit = IdSub.unitPtr(6, ID_SHOP_ITEM);
    ID_UNIT* digit;

    if (!on) {
        unit->field_0x00 &= ~8;
        IdSub.unitPtr(0xF2, ID_SHOP_ITEM)->field_0x00 &= ~8;
        return;
    }
    ID_UNIT* sold_out = IdSub.unitPtr(0xF2, ID_SHOP_ITEM);
    if (num != 0) {
        unit->field_0x00 |= 8;
        sold_out->field_0x00 &= ~8;
        int figure[3];
        int rest = num;
        for (int i = 0; i < 3; i++) {
            figure[i] = rest % 10;
            rest /= 10;
            digit = IdSub.unitPtr(0xA1 + i, ID_SHOP_ITEM);
            digit->field_0x00 &= ~8;
        }
        bool shown = false;
        for (int i = 2; i >= 0; i--) {
            if (!shown) {
                if (figure[i] != 0) {
                    shown = true;
                } else if (i == 0) {
                    shown = true;
                } else {
                    continue;
                }
            }
            digit = IdSub.unitPtr(0xA1 + i, ID_SHOP_ITEM);
            digit->field_0x00 |= 8;
            digit->field_0xb3 |= 2;
            digit->field_0xa2 = figure[i];
        }
    } else {
        unit->field_0x00 &= ~8;
        sold_out->field_0x00 |= 8;
    }
}

/* The numbers of one line of a list; flag: disp_price, disp_num, disp_sold_out, 0 = nothing */
static void dispPrice(int cls, int num, int price, Vec* pos, int flag)
{
    ID_UNIT* unit;
    bool shown;

    if (flag == 0) {
        IdSub.unitPtr(0, (ID_CLASS)cls)->field_0x00 &= ~8;
        return;
    }
    IdSub.unitPtr(0, (ID_CLASS)cls)->field_0x00 |= 8;
    if (pos) {
        IdSub.unitPtr(0, (ID_CLASS)cls)->field_0xc0 = *pos;
    }
    if (flag & disp_num) {
        IdSub.unitPtr(0x10, (ID_CLASS)cls)->field_0x00 |= 8;
        int figure[4];
        int rest = num;
        for (int i = 0; i < 4; i++) {
            figure[i] = rest % 10;
            rest /= 10;
        }
        for (int i = 0; i < 4; i++) {
            IdSub.unitPtr(0x11 + i, (ID_CLASS)cls)->field_0x00 &= ~8;
        }
        shown = false;
        for (int i = 3; i >= 0; i--) {
            if (!shown) {
                if (figure[i] != 0 || i == 0) {
                    shown = true;
                } else {
                    continue;
                }
            }
            unit = IdSub.unitPtr(0x11 + i, (ID_CLASS)cls);
            unit->field_0x00 |= 8;
            unit->field_0xb3 |= 2;
            unit->field_0xa2 = figure[i];
        }
    } else {
        IdSub.unitPtr(0x10, (ID_CLASS)cls)->field_0x00 &= ~8;
    }
    if (flag & disp_price) {
        IdSub.unitPtr(0xFE, (ID_CLASS)cls)->field_0x00 |= 8;
        int figure[7];
        int rest = price;
        for (int i = 0; i < 7; i++) {
            figure[i] = rest % 10;
            rest /= 10;
        }
        for (int i = 0; i < 7; i++) {
            IdSub.unitPtr(1 + i, (ID_CLASS)cls)->field_0x00 &= ~8;
        }
        shown = false;
        for (int i = 6; i >= 0; i--) {
            if (!shown) {
                if (figure[i] != 0 || i == 0) {
                    shown = true;
                } else {
                    continue;
                }
            }
            unit = IdSub.unitPtr(1 + i, (ID_CLASS)cls);
            unit->field_0x00 |= 8;
            unit->field_0xb3 |= 2;
            unit->field_0xa2 = figure[i];
        }
    } else {
        IdSub.unitPtr(0xFE, (ID_CLASS)cls)->field_0x00 &= ~8;
    }
    if (flag & disp_sold_out) {
        IdSub.unitPtr(0x20, (ID_CLASS)cls)->field_0x00 |= 8;
    } else {
        IdSub.unitPtr(0x20, (ID_CLASS)cls)->field_0x00 &= ~8;
    }
}

/* The picture of an item that has no model, 0 = none */
static int getItemTexNo(int id)
{
    u8 tbl[] = {
        0xFF, 0x57, 0x58, 0x59, 0x5A, 0x5B, 0x5C, 0x5D, 0x5E, 0x5F, 0x60, 0x61, 0x62, 0x63, 0x64, 0x65,
        0x66, 0x67, 0x68, 0x70, 0x77, 0x89, 0x8A, 0x8F, 0x90, 0x91, 0x93, 0x96, 0x9A, 0x9B, 0x9C, 0x9D,
        0x9E, 0x9F, 0xB8, 0xB9, 0xBA, 0xBB, 0xBC, 0xBD, 0xBE, 0xBF, 0xC0, 0xC1, 0xC2, 0xC6, 0xC7, 0xC8,
        0xC9, 0xCA, 0xCB, 0xCC, 0xCD, 0xCE, 0xCF, 0xD0, 0xD1, 0xD2, 0xD3, 0xD4, 0xD5, 0xD6, 0xD7, 0xD8,
        0xD9, 0xDA, 0xDB, 0xA1, 0x56, 0xA2, 0xFE, 0xA9, 0x7F, 0x7D, 0x7E, 0xFF, 0x98,
    };
    int num = sizeof(tbl);
    u16 no = id;

    switch (id) {
    case 0x54:
    case 0x55:
    case 0x10B:
    case 0x10C:
    case 0x10D:
    case 0x10E:
    case 0x10F:
        no = 0xA9;
        break;
    }
    for (int i = 0; i < num; i++) {
        if (no == tbl[i]) {
            return i;
        }
    }
    return 0;
}

static void adjustModel(u16 id, cModel* mod)
{
    mod->ang.x = mod->ang.y = mod->ang.z = 0.0f;
    mod->sca.x = mod->sca.y = mod->sca.z = 1.0f;
    for (int i = 0; model_adjust[i].id < 0xFFFFFFFF; i++) {
        if (id == model_adjust[i].id) {
            PSVECScale(&model_adjust[i].ang, &mod->ang, RAD(1.0f));
            mod->sca = model_adjust[i].sca;
        }
    }
    mod->matUpdate();
}

static void dispItemModel(u16 id, bool on)
{
    ID_UNIT* unit = IdSub.unitPtr(0xF3, ID_SHOP_ITEM);
    cMap* mod = MapMgr.at(1);

    if (!on) {
        unit->field_0x00 &= ~8;
        mod->setTrans(false);
        return;
    }
    if (getItemTexNo(id)) {
        unit->field_0x00 |= 8;
        unit->field_0xb3 |= 2;
        unit->field_0xa2 = getItemTexNo(id);
        mod->setTrans(false);
        return;
    }
    unit->field_0x00 &= ~8;
    ITEM_PIECE_MODEL* model = searchItemModelData(id, piece_info);
    if (model) {
        mod->modelInit(model->bin, model->tpl);
        mod->light_info.init2(0, 0, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 0x10);
        mod->field_0x15c_b[1] = 2;
        mod->field_0x157 = 6;
        adjustModel(id, mod);
        moveItemModel();
        mod->setTrans(true);
    } else {
        mod->setTrans(false);
    }
    itemCamera = pG->camera;
}

/* From a place on the screen to one in front of the camera of the game */
static void getWorldPos(Vec* scrn, Vec* pos)
{
    CAMERA* camera = &pG->camera;
    float z = camera->pos.z;
    float size = ABSF(z * Vu0Tanf(camera->fovy * 0.5f * PI / 180.0f));

    pos->x = size * scrn->x / 240.0f;
    pos->y = size * scrn->y / 240.0f;
    pos->z = 0.0f;
}

static void moveItemModel()
{
    ID_UNIT* unit = IdSub.unitPtr(0xF3, ID_SHOP_ITEM);
    cMap* mod = MapMgr.at(1);
    Vec scrn;
    Vec pos;

    scrn.x = unit->field_0x10[3][0];
    scrn.y = unit->field_0x10[3][1];
    scrn.z = unit->field_0x10[3][2];
    getWorldPos(&scrn, &pos);
    mod->pos.x = pos.x;
    mod->pos.y = pos.y;
    mod->pos.z = pos.z;
    mod->matUpdate();
}
