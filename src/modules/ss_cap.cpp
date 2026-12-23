#include "fade_white.h"
#include "light.h"
#include "cockpit.h"
#include "dvd.h"
#include "fade.h"
#include "global.h"
#include "id_sys.h"
#include "id_tex.h"
#include "include_asm.h"
#include "item.h"
#include "map_obj.h"
#include "mes.h"
#include "pad.h"
#include "ps2snd.h"
#include "ss_item.h"
#include "ss_lib.h"
#include "ss_main.h"
#include "sscrn.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/ss_cap.cpp"

#define KEY_CANCEL 0x40000000
#define KEY_DECIDE 0x80000000
#define KEY_MENU 0x100000

#define ID_CAP ((ID_CLASS)0x14)
#define CAP_NUM 24

/* What the player looks at: the bottle caps lie in four columns of six. */
struct SS_CAP_WORK {
    s8 x;                            /* 0x00 */
    s8 y;                            /* 0x01 */
    s8 no;                           /* 0x02 */
};

/* The first state: waits for the data. */
class SsCapInit : public SWidget {
public:
    int step;                        /* 0x10 */

    SsCapInit() : SWidget(1) {}
    virtual void init(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

/* The screen of the bottle caps itself */
class SsCapMain : public SWidget {
public:
    int step;                        /* 0x10 */
    SWidget* select;                 /* 0x14 */
    SWidget* examine;                /* 0x18 */
    Widget<SUB_SCREEN>* now;         /* 0x1C */
    Widget<SUB_SCREEN>* after;       /* 0x20: the state of the next frame */

    SsCapMain() : SWidget(2) {}
    virtual void init(SUB_SCREEN*);
    virtual void quit(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

/* One of the caps is chosen. */
class CapSelect : public SWidget {
public:
    int result;                      /* 0x10: 1 = to the menu of the screens, 2 = back to the game */

    CapSelect() : SWidget(1) {}
    virtual void init(SUB_SCREEN*);
    virtual void quit(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

static void capFadeOut(SUB_SCREEN*);
static int capExit(SUB_SCREEN*);
static void capDisp(SUB_SCREEN*);

u16 cap_tbl[CAP_NUM] = {
    0xDC, 0xDD, 0xDE, 0xDF, 0xE0, 0xF0,
    0xE1, 0xE2, 0xE3, 0xE4, 0xE5, 0xF1,
    0xE6, 0xE7, 0xE8, 0xE9, 0xEA, 0xF2,
    0xEB, 0xEC, 0xED, 0xEE, 0xEF, 0xF3
};

void SsCapInit::init(SUB_SCREEN* wk)
{
    if (wk->field_0x2c == 0x100) {
        step = 2;
    } else {
        step = 0;
    }
}

void SsCapInit::move(SUB_SCREEN* wk)
{
    static int read_id;
    u32 mram_size;
    u32 aram_size;

    switch (step) {
    case 0:
        FadeOut(0, 5);
        step++;
    case 1:
        if (FadeCheck(0)) {
            break;
        }
        step++;
    case 2:
        IdSys.dispSw((ID_CLASS)0x21, false);
        IdSys.dispSw((ID_CLASS)0x32, false);
        IdSub.dispSw((ID_CLASS)2, false);
        IdSub.dispSw((ID_CLASS)0, false);
        IdSys.dispSw((ID_CLASS)0x34, false);
        sscrnDataFilename(wk, "ss_cap.dat");
        read_id = DvdReadN(wk->path, (u32)wk->field_0x250, 0, 0, 0, 0, SOURCE_FILE, 0x71);
        if (read_id <= 0) {
            break;
        }
        IdSubErase();
        IdNumErase();
        IdFreeBuffer();
        sscrnModelClear(wk);
        sscrnLightClear(wk);
        wk->field_0x2d9 = 1;
        wk->field_0x2da = 0;
        step++;
    case 3:
        if (Dvd.ReadCheck(read_id, &mram_size, &aram_size, NULL) != 1) {
            break;
        }
        wk->field_0x270 = wk->field_0x250;
        step++;
    case 4:
        FadeIn(0, 5);
        change(0, wk);
        break;
    }
}

void SsCapMain::init(SUB_SCREEN* wk)
{
    select = new CapSelect;
    examine = new SsItemExamine;
    select->setChild(0, examine);
    examine->setChild(0, select);
    IdTexDataLoad(DataAdr(wk->field_0x270, 5), (TEX_OWNER)9);
    IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->field_0x270, 6), 0xFF, ID_CAP, 5, 6, 0);
    sscrnLightCreate(wk, DataAdr(wk->field_0x24c, 20));
    MesData.setAddr(DataAdr(wk->field_0x270, 4), 2, 1);
    sscrnMainMenuInit(wk, false);
    step = 0;
    wk->cap = (SS_CAP_WORK*)mem_alloc(sizeof(SS_CAP_WORK), NULL, 0, true, 13, 16);
    wk->cap->x = 0;
    wk->cap->y = 0;
    wk->cap->no = 0;
    if (wk->field_0x2c == 0x100) {
        now = examine;
    } else {
        now = select;
    }
}

void SsCapMain::move(SUB_SCREEN* wk)
{
    cMes.setLayout(0, (MessageControl::LAYOUT_TYPE)2);
    switch (step) {
    case 0:
        after = now->exec(wk);
        if (now == select) {
            switch (((CapSelect*)now)->result) {
            case 1:
                wk->field_0x34 |= 0x80000;
                change(0, wk);
                break;
            case 2:
                wk->field_0x34 |= 0x80000;
                change(1, wk);
                break;
            }
        }
        now = after;
        break;
    }
}

void SsCapMain::quit(SUB_SCREEN* wk)
{
    sscrnLightClear(wk);
    sscrnLightCreate(wk, DataAdr(wk->field_0x24c, 18));
    if (((CapSelect*)select)->result == 1) {
        capFadeOut(wk);
        wk->exit_func = capExit;
    } else {
        wk->exit_func = NULL;
    }
    Mem_free(wk->cap);
    delete select;
    delete examine;
}

/* Back to the screen from which this one was opened */
static void capFadeOut(SUB_SCREEN* wk)
{
    FadeOut(0, 7);
    wk->field_0x2d6 = 0;
}

static int capExit(SUB_SCREEN* wk)
{
    if (!FadeCheck(0)) {
        IdSub.dispSw((ID_CLASS)0, true);
        wk->field_0x2d9 = 0;
        wk->field_0x2da = 0;
        Cckpt.life_meter.fix(0);
        FadeIn(0, 7);
        g_cap_bak = 1;
        return 1;
    }
    return 0;
}

/* The caps that are there, and the frame around the chosen one */
static void capDisp(SUB_SCREEN* wk)
{
    SS_CAP_WORK* cap = wk->cap;
    ID_CLASS id_class = ID_CAP;
    ID_UNIT* unit;

    for (int i = 0; i < CAP_NUM; i++) {
        unit = IdSub.unitPtr(i + 1, id_class);
        if (ItemMgr.search(cap_tbl[i])) {
            unit->field_0x00 |= 8;
            unit->field_0xb3 |= 2;
            unit->field_0xa2 = cap_tbl[i] + 0x25;
        } else {
            unit->field_0x00 &= ~8;
        }
    }
    unit = IdSub.unitPtr(0xFE, id_class);
    unit->field_0xc0 = IdSub.unitPtr(cap->no + 1, id_class)->field_0xc0;
}

void CapSelect::init(SUB_SCREEN* wk) {}

/* A number that goes round between 0 and max */
#define ROUND(x, max) ((x) < 0 ? (max) : (x) > (max) ? 0 : (x))

void CapSelect::move(SUB_SCREEN* wk)
{
    SS_CAP_WORK* cap = wk->cap;

    capDisp(wk);
    result = 0;
    if (Key.trg & KEY_MENU) {
        result = 2;
        return;
    }
    if (Key.trg & KEY_CANCEL) {
        result = 1;
        SndCall(0, 5, NULL, 0, 0, NULL);
        return;
    }
    if (Key.trg & KEY_DECIDE) {
        wk->field_0x2b8 = ItemMgr.search(cap_tbl[cap->no]);
        if (wk->field_0x2b8) {
            wk->field_0x2bc = MapMgr.at(2);
            change(0, wk);
            SndCall(0, 0x1A, NULL, 0, 0, NULL);
        }
        return;
    }
    s8 old = cap->no;
    if (Key.rep & 0x2000000) {
        cap->x--;
    }
    if (Key.rep & 0x1000000) {
        cap->x++;
    }
    cap->x = ROUND(cap->x, 3);
    if (Key.rep & 0x8000000) {
        cap->y--;
    }
    if (Key.rep & 0x4000000) {
        cap->y++;
    }
    cap->y = ROUND(cap->y, 5);
    cap->no = cap->x * 6 + cap->y;
    if (old != cap->no) {
        SndCall(0, 0xA, NULL, 0, 0, NULL);
    }
}

void CapSelect::quit(SUB_SCREEN* wk) {}

INCLUDE_DATA
