/* The screen with the items that are not in the case: choosing, using and combining them. */
#include "fade_white.h"
#include "light.h"
#include "cockpit.h"
#include "dvd.h"
#include "fade.h"
#include "global.h"
#include "id_sys.h"
#include "id_tex.h"
#include "item.h"
#include "libc.h"
#include "map_obj.h"
#include "mes.h"
#include "pad.h"
#include "path.h"
#include "ps2snd.h"
#include "ss_item.h"
#include "ss_lib.h"
#include "ss_main.h"
#include "ss_model.h"
#include "sscrn.h"
#include "vu0math.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/ss_item.cpp"

#define KEY_UP 0x1000000
#define KEY_DOWN 0x2000000
#define KEY_RIGHT 0x4000000
#define KEY_LEFT 0x8000000
#define KEY_CANCEL 0x40000000
#define KEY_DECIDE 0x80000000
#define KEY_NEXT_SCREEN 0x800000

/* The classes of the pictures on this screen */
#define ID_MENU ((ID_CLASS)0x14)
#define ID_ITEM ((ID_CLASS)0x15)     /* the pictures of the items */
#define ID_COMMAND ((ID_CLASS)0x16)
#define ID_CONFIRM ((ID_CLASS)0x1C)
#define ID_NAME ((ID_CLASS)0x1E)
#define ID_NUM 0x40                  /* the numbers, a class for each picture */
#define NUM_NUM 0x20

#define ROW_NUM 2                    /* above the key items, below the treasures */
#define CONFIRM_NUM 11               /* pictures of a question */

/* A row shows the pictures from -3 to 4, 0 is the chosen one. */
#define PICTURE_FIRST -3
#define PICTURE_END 5

/* How a row moves */
enum ROW_ACTION {
    ROW_STOP,
    ROW_LEFT,
    ROW_RIGHT,
    ROW_MOVE,
    ROW_SKIP                         /* the next move begins before the last one is at its end */
};

enum ITEM_COMMAND {
    COMMAND_USE,
    COMMAND_EXAMINE,
    COMMAND_COMBINE,
    COMMAND_DUMP
};

/* What the player looks at */
struct SS_ITEM_WORK {
    s8 field_0x00;                   /* 0x00 */
    s8 row;                          /* 0x01: -1 = the menu of the screens */
    s8 src[ROW_NUM];                 /* 0x02: the item in the middle of each row */
    s8 first[ROW_NUM];               /* 0x04: the chosen one */
    s8 second[ROW_NUM];              /* 0x06: the one to combine it with, -1 = none */
    s8 field_0x08;                   /* 0x08 */
};

/* One of the items is chosen. */
class ItemSelect : public SWidget {
public:
    int result;                      /* 0x10: 1 = back to the game, 2 = to the menu of the screens */

    ItemSelect() : SWidget(1) {}
    virtual void init(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

/* The list of commands for an item */
class ItemCommand : public SWidget {
public:
    ID_UNIT* unit[16];               /* 0x10: see commandUnit */
    ID_UNIT* confirm[16];            /* 0x50: a question behind the list */
    int step;                        /* 0x90 */
    s8 num;                          /* 0x94: commands in the list */
    s8 old_cursor;                   /* 0x95 */
    s8 answer;                       /* 0x96 */
    int result;                      /* 0x98: 1 = back to the game, 2 = to the bottle caps */

    ItemCommand() : SWidget(3) {}
    virtual void init(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

/* The second item for a combination is chosen. */
class ItemCombine : public SWidget {
public:
    ItemCombine() : SWidget(2) {}
    virtual void init(SUB_SCREEN*);
    virtual void quit(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

/* The class of the number beside a picture */
static inline int numClass(int row, int no)
{
    int top = row * 8;
    int offset = no - PICTURE_FIRST + ID_NUM;

    return top + offset;
}

static void itemFrameOut(SUB_SCREEN*);
static int itemFrameOutMove(SUB_SCREEN*);
static cItem* itemPtr(int no, int row);
static u8 pictureUnitNo(int no, int row);
static void pictureDisp(SUB_SCREEN*, int row);
static void pathInit(SUB_SCREEN*);
static void itemListMake();
static void commandUnit(u8 row, ID_UNIT** unit, s8* num);

/* Where the player was before he went to the bottle caps */
int g_cap_bak = 0;
s8 g_src0_bak = 0;
s8 g_src1_bak = 0;
s8 g_row_bak = 0;

u8 g_item_list[ITEM_NUM];            /* places in the list of all items, a row behind the other */
s8 g_item_num[ROW_NUM];
s8 g_item_list_num;
cItem* g_p_Item;
int g_path_change;                   /* the paths of the rows are not the ones of the file */
FUNC_PATH_PTR* g_p_path_org[ROW_NUM];
HERMITE_1_PTR* g_p_hrmt_org[ROW_NUM];
B_SPLINE_3_PTR* g_p_spln_org[ROW_NUM];
Vec g_pos_ini[ROW_NUM];
Vec g_pos_end[ROW_NUM];
int g_action[ROW_NUM];

/* The name of the item in the middle */
static void itemNameDisp(SUB_SCREEN* wk)
{
    static int name_font_w = 18;
    static int name_font_h = 24;
    static int name_space = -1;
    SS_ITEM_WORK* work = wk->item;
    ID_UNIT* unit = IdSub.unitPtr(1, ID_NAME);
    cItem* item = itemPtr(work->src[work->row], work->row);
    int x, y;
    s8 font_h;

    x = (int)((unit->now_pos.x + 320.0f) * 0.8f);
    y = (int)((240.0f - unit->now_pos.y) * 0.8f);
    font_h = cMes.getFontHeight(0);
    y -= font_h / 2;
    if (item->isFree()) {
        cMes.Delete(0);
    } else {
        cMes.setFontSize(0, name_font_w, name_font_h);
        cMes.setCharSpace(0, name_space);
        cMes.setLineSpace(0, 0);
        cMes.MesSet(item->id, x, y, 0x20088, 0, 0, 4);
    }
}

static void itemCameraInit(SUB_SCREEN* wk, CAMERA* camera) { sscrnCameraInit(wk, camera); }

void SsItemInit::init(SUB_SCREEN* wk)
{
    if (wk->open_flag == SS_OPEN_ITEM) {
        step = 2;
    } else {
        step = 0;
    }
    g_cap_bak = 0;
}

void SsItemInit::move(SUB_SCREEN* wk)
{
    static int wait = 0;
    static int read_id;

    switch (step) {
    case 0:
        if (wk->exit_func(wk) == 1) {
            if (wk->old_screen_no == 2) {
                wk->model_off = 1;
            }
            IdSubErase();
            IdNumErase();
            IdFreeBuffer();
            IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->cmmn_data, 12), 0xFF, ID_MENU, 5, 2, 0);
            wait = 0;
            step++;
        }
        break;
    case 1:
        if (--wait < 0) {
            step++;
        }
        break;
    case 2:
        IdSys.dispSw(ID_LIFE_METER, true);
        IdSys.dispSw(ID_WEAPON, true);
        IdSub.dispSw(ID_SS_MONEY, true);
        IdSys.dispSw(ID_LASER, true);
        sscrnDataFilename(wk, "ss_item.dat");
        read_id = DvdReadN(wk->path, (u32)wk->read_buff, 0, 0, 0, 0, SOURCE_FILE, 0xD5);
        if (read_id <= 0) {
            break;
        }
        if (wk->old_screen_no == 2 && wk->open_flag != SS_OPEN_ITEM) {
            sscrnModelFree(wk);
            generalModelAlloc(wk);
            playerModelInit();
            sscrnLightClear(wk);
            LifeMeter* meter = &Cckpt.life_meter;

            meter->fix(1);
            meter->frameIn();
        } else {
            sscrnModelClear(wk);
        }
        wk->model_off = 0;
        step++;
    case 3: {
        u32 mram_size;
        u32 aram_size;

        if (Dvd.ReadCheck(read_id, &mram_size, &aram_size, NULL) != 1) {
            break;
        }
        wk->item_data = wk->read_buff;
        step++;
    }
    case 4:
        if (wk->open_flag == SS_OPEN_ITEM) {
            FadeSet(0, (_GXColor){ 0, 0, 0, 0xFF }, (_GXColor){ 0, 0, 0, 0 }, 5, 0, 0x80000000);
        }
        change(0, wk);
        break;
    }
    if (wk->old_screen_no == 2 && wk->open_flag != SS_OPEN_ITEM) {
        if (g_pPl) {
            g_pPl->alpha2 = 0.0f;
        }
        if (g_pWp) {
            g_pWp->alpha2 = 0.0f;
        }
        if (g_pBl) {
            g_pBl->alpha2 = 0.0f;
        }
    }
}

void SsItemMain::init(SUB_SCREEN* wk)
{
    select = new ItemSelect;
    command = new ItemCommand;
    combine = new ItemCombine;
    examine = new SsItemExamine;

    select->setChild(0, command);
    command->setChild(0, select);
    command->setChild(1, combine);
    command->setChild(2, examine);
    combine->setChild(0, select);
    combine->setChild(1, command);
    examine->setChild(0, select);
    now = select;

    itemCameraInit(wk, &pG->camera);
    IdTexDataLoad(DataAdr(wk->item_data, 5), TEX_OWNER_SS);
    if (IdSub.setCk(ID_MENU) == 0) {
        IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->cmmn_data, 12), 0xFF, ID_MENU, 5, 2, 0);
    }
    IdNum.set((_ID_FILE_HEADER*)DataAdr(wk->item_data, 7), 0xFF, ID_ITEM, 5, 6, 0);
    for (int i = 0; i < NUM_NUM; i++) {
        IdNum.set((_ID_FILE_HEADER*)DataAdr(wk->cmmn_data, 8), 0xFF, (ID_CLASS)(i + ID_NUM), 5, 5, 0);
    }
    numRetain(NUM_NUM);
    for (int i = 0; i < NUM_NUM; i++) {
        numDisp((ID_CLASS)(i + ID_NUM), 0, NULL, 0);
    }
    for (int row = 0; row < ROW_NUM; row++) {
        for (int i = PICTURE_FIRST; i < PICTURE_END; i++) {
            int id_class = numClass(row, i);
            ID_UNIT* unit = IdNum.unitPtr(pictureUnitNo(i, row) - 0x30, ID_ITEM);

            IdNum.unitParent(unit, IdNum.unitPtr(0, (ID_CLASS)id_class));
        }
    }
    IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->item_data, 6), 0xFF, ID_COMMAND, 5, 4, 0);
    for (int i = 0; i < ROW_NUM; i++) {
        ID_UNIT* unit[16];
        s8 num;

        commandUnit(i, unit, &num);
        for (int j = 0; j < num * 2 + 4; j++) {
            unit[j]->stop_flag |= 0xF;
        }
    }
    IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->cmmn_data, 16), 0xFF, ID_NAME, 13, 1, 0);
    IdSub.unitPtr(0, ID_NAME)->be_flag &= ~ID_BE_TRANS;
    IdSub.unitPtr(2, ID_NAME)->be_flag &= ~ID_BE_TRANS;
    IdSub.unitPtr(0x60, ID_COMMAND)->stop_flag |= 0xF;
    IdSub.unitPtr(0x61, ID_COMMAND)->be_flag &= ~ID_BE_TRANS;
    IdSub.unitPtr(0x62, ID_COMMAND)->be_flag &= ~ID_BE_TRANS;
    IdSub.unitPtr(0x70, ID_COMMAND)->stop_flag |= 0xF;
    IdSub.unitPtr(0x71, ID_COMMAND)->be_flag &= ~ID_BE_TRANS;
    IdSub.unitPtr(0x72, ID_COMMAND)->be_flag &= ~ID_BE_TRANS;
    sscrnLightCreate(wk, DataAdr(wk->cmmn_data, 18));
    if (wk->old_screen_no == 2 && wk->open_flag != SS_OPEN_ITEM) {
        wk->pl_fade_out = 0;
        wk->pl_fade_time = 10;
    }
    MesData.setAddr(DataAdr(wk->item_data, 4), 2, 1);
    wk->item = (SS_ITEM_WORK*)mem_alloc(sizeof(SS_ITEM_WORK), NULL, 0, true, 13, 16);
    memset(wk->item, 0, sizeof(SS_ITEM_WORK));
    sscrnMainMenuInit(wk, false);
    step = 0;
    wk->item->second[0] = -1;
    wk->item->second[1] = -1;
    pathInit(wk);
    if (g_cap_bak) {
        wk->item->row = g_row_bak;
        wk->item->src[0] = g_src0_bak;
        wk->item->src[1] = g_src1_bak;
        pictureDisp(wk, 0);
        pictureDisp(wk, 1);
    }
    SndCall(0, 0x1E, NULL, 0, 0, NULL);
}

void SsItemMain::move(SUB_SCREEN* wk)
{
    if (now != examine && step == 0) {
        itemNameDisp(wk);
    }
    wk->cursor_type = 0;
    switch (step) {
    case 0:
        after = now->exec(wk);
        if (now == select) {
            switch (((ItemSelect*)now)->result) {
            case 2:
                step = 1;
                wk->exit_flag |= 2;
                sscrnMainMenuInit(wk, true);
                break;
            case 1:
                wk->exit_flag |= 2;
                change(5, wk);
                break;
            default:
                if (wk->open_flag != SS_OPEN_ITEM && after == now && (Key.trg & KEY_NEXT_SCREEN)) {
                    wk->exit_flag = 0;
                    wk->old_screen_no = 0;
                    change(0, wk);
                }
                break;
            }
        }
        if (now == command) {
            switch (((ItemCommand*)now)->result) {
            case 1:
                wk->exit_flag |= 2;
                change(5, wk);
                break;
            case 2:
                wk->exit_flag |= 2;
                g_row_bak = wk->item->row;
                g_src0_bak = wk->item->src[0];
                g_src1_bak = wk->item->src[1];
                change(4, wk);
                SndCall(0, 0x1A, NULL, 0, 0, NULL);
                break;
            }
        }
        now = after;
        break;
    case 1:
        if (sscrnMainMenu(wk)) {
            switch (wk->screen_no) {
            case 1:
                change(0, wk);
                break;
            case 0:
                wk->item->row = 0;
                sscrnMainMenuInit(wk, false);
                step = 0;
                SndCall(0, 6, NULL, 0, 0, NULL);
                break;
            case 3:
                change(3, wk);
                break;
            case 2:
                change(2, wk);
                break;
            case 4:
                change(5, wk);
                break;
            }
        }
        if (Key.trg & KEY_DOWN) {
            wk->item->row = 0;
            sscrnMainMenuInit(wk, false);
            step = 0;
            SndCall(0, 6, NULL, 0, 0, NULL);
        }
        break;
    }
}

void SsItemMain::quit(SUB_SCREEN* wk)
{
    delete select;
    delete command;
    delete combine;
    delete examine;
    Mem_free(wk->item);
    itemFrameOut(wk);
    wk->exit_func = itemFrameOutMove;
}

/* The rows leave the screen. */
static void itemFrameOut(SUB_SCREEN* wk)
{
    ID_UNIT* unit;

    unit = IdSub.unitPtr(0, ID_COMMAND);
    unit->stop_flag |= 1;
    unit = IdSub.unitPtr(5, ID_COMMAND);
    unit->stop_flag |= 4;
    unit = IdNum.unitPtr(0x40, ID_ITEM);
    unit->path = g_p_path_org[0];
    unit->path_time = g_p_hrmt_org[0];
    unit->path_curve = g_p_spln_org[0];
    FuncPathParametrize(unit->path, unit->path_curve);
    if (g_path_change) {
        unit->stop_flag &= ~1;
        unit->pos = g_pos_ini[0];
        IdSub.setTime(unit, 0);
        IdSub.movePos(unit);
        IdSub.setTime(unit, 15);
        IdSub.movePos(unit);
    }
    unit->stop_flag |= 1;
    unit = IdNum.unitPtr(0x50, ID_ITEM);
    unit->path = g_p_path_org[1];
    unit->path_time = g_p_hrmt_org[1];
    unit->path_curve = g_p_spln_org[1];
    FuncPathParametrize(unit->path, unit->path_curve);
    if (g_path_change) {
        unit->stop_flag &= ~1;
        unit->pos = g_pos_ini[1];
        IdSub.setTime(unit, 0);
        IdSub.movePos(unit);
        IdSub.setTime(unit, 15);
        IdSub.movePos(unit);
    }
    unit->stop_flag |= 1;
    unit = IdSub.unitPtr(1, ID_NAME);
    unit->stop_flag |= 1;
    if (wk->menu_cursor == 2) {
        Cckpt.life_meter.frameOut();
        wk->pl_fade_out = 1;
    }
}

/* 1 = they are outside */
static int itemFrameOutMove(SUB_SCREEN* wk)
{
    return IdNum.unitPtr(0x40, ID_ITEM)->end_flag & 1;
}

/* An item of a row; behind the ends of the row it is a free one. */
static cItem* itemPtr(int no, int row)
{
    static cItem no_item;

    no_item.flag = 0;
    if (no >= 0 && no <= g_item_num[row] - 1) {
        no += row * g_item_num[0];
        if (g_item_list[no] == 0xFF) {
            return &no_item;
        }
        return ItemMgr.at(g_item_list[no]);
    }
    return &no_item;
}

/* The place of an item in its row, -1 = it is not there */
static int itemNo(cItem* item, int row)
{
    for (int i = 0; i < g_item_num[row]; i++) {
        if (item == ItemMgr.at(g_item_list[row * g_item_num[0] + i])) {
            return i;
        }
    }
    return -1;
}

/* The number of an item's picture */
static int pictureNo(int id)
{
    u8 id_tbl[] = {
        0xFF, 0xA2, 0x3B, 0x3C, 0x3D, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x5B, 0x5C,
        0x5D, 0x5E, 0x5F, 0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68,
        0x6E, 0x6F, 0x70, 0x77, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89,
        0x8A, 0x8B, 0x8C, 0x8D, 0x8F, 0x90, 0x91, 0xD2, 0x93, 0xD3, 0xD4, 0x96,
        0x9A, 0x9B, 0x9C, 0x9D, 0x9E, 0x9F, 0x98, 0xA1, 0x74, 0xA3, 0xA4, 0xA5,
        0xA6, 0x0F, 0xA7, 0xB8, 0xB9, 0xBA, 0xBB, 0xBC, 0xBD, 0xBE, 0xBF, 0xC0,
        0xC1, 0xC2, 0xC3, 0xC4, 0x92, 0x1D, 0x1E, 0x1F, 0x39, 0x80, 0x3A, 0x69,
        0x7A, 0x7B, 0xC6, 0xC7, 0xC8, 0xC9, 0xCA, 0xCB, 0xCC, 0xCD, 0xCE, 0xCF,
        0xD0, 0xD1, 0xD5, 0xD6, 0xD7, 0xD8, 0xD9, 0xDA, 0xDB, 0x81, 0x8E, 0x76,
        0x1B, 0x31, 0x33
    };

    int num = sizeof(id_tbl);

    for (int i = 0; i < num; i++) {
        if (id == id_tbl[i]) {
            return i;
        }
    }
    return 0;
}

/* The unit of a picture; the one of its number is 0x30 in front of it. */
static u8 pictureUnitNo(int no, int row)
{
    switch (row) {
    case 0:
        switch (no) {
        case -3: return 0x48;
        case -2: return 0x47;
        case -1: return 0x46;
        case 0: return 0x45;
        case 1: return 0x44;
        case 2: return 0x43;
        case 3: return 0x42;
        case 4: return 0x41;
        }
        break;
    case 1:
        switch (no) {
        case -3: return 0x58;
        case -2: return 0x57;
        case -1: return 0x56;
        case 0: return 0x55;
        case 1: return 0x54;
        case 2: return 0x53;
        case 3: return 0x52;
        case 4: return 0x51;
        }
        break;
    }
    return 0x41;
}

static inline u16 itemNumMax(u16 id)
{
    ITEM_INFO info;

    itemInfo(id, &info);
    return info.num_max;
}

/* The pictures of a row and their numbers */
static void pictureDisp(SUB_SCREEN* wk, int row)
{
    static int num_x = 0;
    static int num_y = 0;
    SS_ITEM_WORK* work = wk->item;

    itemListMake();
    switch (row) {
    case 0:
        IdNum.unitPtr(0x40, ID_ITEM);
        break;
    case 1:
        IdNum.unitPtr(0x50, ID_ITEM);
        break;
    }
    for (int i = PICTURE_FIRST; i < PICTURE_END; i++) {
        int id_class = numClass(row, i);
        ID_UNIT* unit = IdNum.unitPtr(pictureUnitNo(i, row), ID_ITEM);
        cItem* item = itemPtr(i + work->src[row], row);

        if ((work->second[row] != -1 && work->first[row] == i + work->src[row]) || item->isFree()) {
            unit->be_flag &= ~ID_BE_TRANS;
            numDisp((ID_CLASS)id_class, 0, NULL, 0);
        } else {
            unit->be_flag |= ID_BE_TRANS;
            unit->anm_flag |= 2;
            unit->ptn_no = pictureNo(item->id);
            if (itemNumMax(item->id) != 1) {
                Vec pos;

                pos.x = num_x;
                pos.y = num_y;
                pos.z = 0.0f;
                numDisp((ID_CLASS)id_class, item->num, &pos, 1);
            } else {
                numDisp((ID_CLASS)id_class, 0, NULL, 0);
            }
        }
    }
}

/* Keeps the paths on which the rows come in, and where these begin and end. */
static void pathInit(SUB_SCREEN* wk)
{
    ID_UNIT* unit = NULL;

    g_path_change = 0;
    for (int i = 0; i < ROW_NUM; i++) {
        switch (i) {
        case 0:
            unit = IdNum.unitPtr(0x40, ID_ITEM);
            break;
        case 1:
            unit = IdNum.unitPtr(0x50, ID_ITEM);
            break;
        }
        g_p_path_org[i] = unit->path;
        g_p_hrmt_org[i] = unit->path_time;
        g_p_spln_org[i] = unit->path_curve;
        g_pos_ini[i] = unit->pos;
        IdSub.setTime(unit, 15);
        IdSub.movePos(unit);
        g_pos_end[i] = unit->now_pos;
        IdSub.setTime(unit, 0);
        g_action[i] = ROW_MOVE;
        pictureDisp(wk, i);
    }
}

/* A row goes to the next item. */
static void rowMove(SUB_SCREEN* wk, int row)
{
    ID_UNIT* unit = NULL;

    switch (row) {
    case 0:
        unit = IdNum.unitPtr(0x40, ID_ITEM);
        break;
    case 1:
        unit = IdNum.unitPtr(0x50, ID_ITEM);
        break;
    }
    switch (g_action[row]) {
    case ROW_STOP:
        break;
    case ROW_LEFT:
    case ROW_RIGHT:
        g_path_change = 1;
        unit->pos = g_pos_end[row];
        switch (g_action[row]) {
        case ROW_LEFT:
            unit->path = IdNum.unitPtr(6, ID_ITEM)->path;
            unit->path_time = IdNum.unitPtr(6, ID_ITEM)->path_time;
            unit->path_curve = IdNum.unitPtr(6, ID_ITEM)->path_curve;
            break;
        case ROW_RIGHT:
            unit->path = IdNum.unitPtr(7, ID_ITEM)->path;
            unit->path_time = IdNum.unitPtr(7, ID_ITEM)->path_time;
            unit->path_curve = IdNum.unitPtr(7, ID_ITEM)->path_curve;
            break;
        }
        FuncPathParametrize(unit->path, unit->path_curve);
        IdSub.setTime(unit, 0);
        unit->end_flag &= ~1;
        pictureDisp(wk, row);
        g_action[row] = ROW_MOVE;
        break;
    case ROW_MOVE:
        if (unit->end_flag & 1) {
            g_action[row] = ROW_STOP;
        }
        break;
    }
}

static void itemListMake()
{
    g_item_list_num = ItemMgr.makeItemList(g_item_list, 0, g_item_num[0], g_item_num[1]);
}

/* The keys for the rows. is_second: the second item of a combination is chosen. Returns 1 when the player goes
   up to the menu of the screens. */
static int cursorMove(SUB_SCREEN* wk, int is_second)
{
    SS_ITEM_WORK* work = wk->item;
    int ret = 0;
    int i;

    if (wk->open_flag == SS_OPEN_ITEM) {
        work->row = 0;
    } else if (is_second == 0) {
        s8 old_row = work->row;

        if (Key.rep & KEY_UP) {
            work->row--;
        }
        if (Key.rep & KEY_DOWN) {
            work->row++;
        }
        work->row = work->row < -1 ? -1 : work->row > 1 ? 1 : work->row;
        if (old_row != work->row) {
            if (work->row < 0) {
                ret = 1;
            } else {
                SndCall(0, 6, NULL, 0, 0, NULL);
            }
            goto end;
        }
    }
    {
        int row = work->row;

        if (g_item_num[row]) {
            s8 old = work->src[row];

            if (Key.rep & KEY_LEFT) {
                work->src[row]--;
            }
            if (Key.rep & KEY_RIGHT) {
                work->src[row]++;
            }
            work->src[row] = work->src[row] < 0 ? 0
                             : work->src[row] > g_item_num[row] - 1 ? g_item_num[row] - 1
                                                                    : work->src[row];
            switch (is_second) {
            case 0:
                work->first[row] = work->src[row];
                work->second[row] = -1;
                break;
            case 1:
                work->second[row] = work->src[row];
                break;
            }
            s8 now = work->src[row];
            if (old != now) {
                if (g_action[work->row] == ROW_MOVE) {
                    work->src[row] = old;
                    g_action[work->row] = ROW_SKIP;
                    pictureDisp(wk, work->row);
                    work->src[row] = now;
                }
                if (work->src[row] < old) {
                    g_action[work->row] = ROW_LEFT;
                } else {
                    g_action[work->row] = ROW_RIGHT;
                }
                wk->cursor_flag = 1;
                SndCall(0, 6, NULL, 0, 0, NULL);
            }
        }
    }
end:
    for (i = 0; i < ROW_NUM; i++) {
        ID_UNIT* unit = IdSub.unitPtr(i + 1, ID_COMMAND);

        if (i == work->row) {
            unit->be_flag |= ID_BE_TRANS;
        } else {
            unit->be_flag &= ~ID_BE_TRANS;
        }
    }
    for (i = 0; i < ROW_NUM; i++) {
        rowMove(wk, i);
    }
    return ret;
}

void ItemSelect::init(SUB_SCREEN* wk)
{
    SS_ITEM_WORK* work = wk->item;

    work->second[0] = -1;
    work->second[1] = -1;
    for (int i = 0; i < ROW_NUM; i++) {
        pictureDisp(wk, i);
    }
}

void ItemSelect::move(SUB_SCREEN* wk)
{
    SS_ITEM_WORK* work = wk->item;
    int row = work->row;
    int i;

    result = 0;
    wk->cursor_type = 1;
    if (sscrnKey2Game(wk)) {
        result = 1;
        return;
    }
    if (Key.trg & KEY_CANCEL) {
        result = 2;
        SndCall(0, 0xA, NULL, 0, 0, NULL);
        for (i = 0; i < ROW_NUM; i++) {
            IdSub.unitPtr(i + 1, ID_COMMAND)->be_flag |= ID_BE_TRANS;
        }
        return;
    }
    if (Key.trg & KEY_DECIDE) {
        g_p_Item = itemPtr(work->first[row], row);
        if (!g_p_Item->isFree()) {
            change(0, wk);
        }
        return;
    }
    if (cursorMove(wk, 0)) {
        result = 2;
        SndCall(0, 0xA, NULL, 0, 0, NULL);
        for (i = 0; i < ROW_NUM; i++) {
            IdSub.unitPtr(i + 1, ID_COMMAND)->be_flag |= ID_BE_TRANS;
        }
    }
}

static inline void commandFadeOut(ItemCommand* list)
{
    for (int i = 0; i < list->num * 2 + 4; i++) {
        list->unit[i]->stop_flag |= 0xF;
    }
}

void ItemCommand::init(SUB_SCREEN* wk)
{
    commandUnit(wk->item->row ? 1 : 0, unit, &num);
    for (int i = 0; i < num * 2 + 4; i++) {
        unit[i]->stop_flag &= 0xF0;
        unit[i]->be_flag |= ID_BE_TRANS;
    }
    step = 0;
    old_cursor = 1;
    result = 0;
    wk->command_cursor = 0;
    SndCall(0, 4, NULL, 0, 0, NULL);
}

void ItemCommand::move(SUB_SCREEN* wk)
{
    static int command = COMMAND_USE;
    SS_ITEM_WORK* work = wk->item;

    wk->cursor_type = 1;
    switch (step) {
    case 0:
        if (Key.trg & KEY_CANCEL) {
            commandFadeOut(this);
            change(0, wk);
            SndCall(0, 5, NULL, 0, 0, NULL);
            return;
        }
        if (Key.trg & KEY_DECIDE) {
            int ret = 0;

            switch (work->row) {
            case 0:
                switch (wk->command_cursor) {
                case 0:
                    command = COMMAND_USE;
                    break;
                case 1:
                    command = COMMAND_COMBINE;
                    break;
                case 2:
                    command = COMMAND_EXAMINE;
                    break;
                }
                break;
            case 1:
                switch (wk->command_cursor) {
                case 0:
                    command = COMMAND_EXAMINE;
                    break;
                case 1:
                    command = COMMAND_COMBINE;
                    break;
                }
                break;
            }
            switch (command) {
            case COMMAND_COMBINE:
            case COMMAND_EXAMINE:
                commandFadeOut(this);
                break;
            }
            switch (command) {
            case COMMAND_COMBINE:
                change(1, wk);
                SndCall(0, 9, NULL, 0, 0, NULL);
                return;
            case COMMAND_USE:
                ret = ItemMgr.use(g_p_Item);
                break;
            case COMMAND_EXAMINE:
                wk->examine_model = MapMgr.at(2);
                wk->examine_item = g_p_Item;
                if (g_p_Item->id == 0xA2) {
                    result = 2;
                    return;
                }
                change(2, wk);
                SndCall(0, 0x1A, NULL, 0, 0, NULL);
                return;
            case COMMAND_DUMP:
                step = 1;
                answer = 1;
                SndCall(0, 0xB, NULL, 0, 0, NULL);
                return;
            }
            if (ret == 1) {
                commandFadeOut(this);
                result = 1;
                SndCall(0, 8, NULL, 0, 0, NULL);
                return;
            }
            SndCall(0, 7, NULL, 0, 0, NULL);
        }
        if (Key.rep & KEY_UP) {
            wk->command_cursor--;
        } else if (Key.rep & KEY_DOWN) {
            wk->command_cursor++;
        }
        wk->command_cursor = wk->command_cursor < 0 ? num - 1 : wk->command_cursor > num - 1 ? 0 : wk->command_cursor;
        if (Key.rep & (KEY_UP | KEY_DOWN)) {
            SndCall(0, 0xA, NULL, 0, 0, NULL);
        }
        if (old_cursor != wk->command_cursor) {
            for (int i = 0; i < num; i++) {
                if (i == wk->command_cursor) {
                    unit[i * 2 + 4]->be_flag |= ID_BE_TRANS;
                } else {
                    unit[i * 2 + 4]->be_flag &= ~ID_BE_TRANS;
                }
            }
            old_cursor = wk->command_cursor;
        }
        break;
    case 1: {
        int id_class = ID_CONFIRM;
        int no = 0;
        ID_UNIT* line;

        switch (command) {
        case COMMAND_USE:
            no = 0x70;
            break;
        case COMMAND_DUMP:
            no = 0x80;
            break;
        }
        for (int i = 0; i < CONFIRM_NUM; i++) {
            confirm[i] = IdSub.unitPtr(no + i, (ID_CLASS)id_class);
            confirm[i]->be_flag |= ID_BE_TRANS;
            confirm[i]->stop_flag &= 0xF0;
        }
        line = unit[wk->command_cursor * 2 + 4];
        PSVECAdd(&line->pos, &line->parent->pos, &confirm[0]->pos);
        step = 2;
    }
    case 2:
        if (Key.trg & KEY_CANCEL) {
            for (int i = 0; i < CONFIRM_NUM; i++) {
                confirm[i]->stop_flag |= 0xF;
            }
            step = 0;
            SndCall(0, 5, NULL, 0, 0, NULL);
            return;
        }
        if (Key.trg & KEY_DECIDE) {
            switch (command) {
            case COMMAND_DUMP:
                if (answer == 0) {
                    ItemMgr.dumpAll(g_p_Item);
                    SndCall(0, 0xD, NULL, 0, 0, NULL);
                } else {
                    SndCall(0, 5, NULL, 0, 0, NULL);
                }
                break;
            }
            commandFadeOut(this);
            for (int i = 0; i < CONFIRM_NUM; i++) {
                confirm[i]->stop_flag |= 0xF;
            }
            change(0, wk);
            return;
        } else {
            s8 old_answer = answer;

            if (Key.trg & KEY_UP) {
                answer--;
            } else if (Key.trg & KEY_DOWN) {
                answer++;
            }
            answer = answer < 0 ? 0 : answer > 1 ? 1 : answer;
            if (old_answer != answer) {
                SndCall(0, 0xA, NULL, 0, 0, NULL);
            }
            confirm[5]->be_flag &= ~ID_BE_TRANS;
            confirm[7]->be_flag &= ~ID_BE_TRANS;
            if (answer == 0) {
                confirm[5]->be_flag |= ID_BE_TRANS;
            } else {
                confirm[7]->be_flag |= ID_BE_TRANS;
            }
        }
        break;
    }
    for (int i = 0; i < ROW_NUM; i++) {
        rowMove(wk, i);
    }
}

void ItemCombine::init(SUB_SCREEN* wk)
{
    SS_ITEM_WORK* work = wk->item;
    int row = work->row;
    u8 no = 0;
    ID_UNIT* unit;
    cItem* item;

    switch (row) {
    case 0:
        no = 0x60;
        break;
    case 1:
        no = 0x70;
        break;
    }
    IdSub.unitPtr(no, ID_COMMAND)->stop_flag &= 0xF0;
    IdSub.unitPtr(no + 1, ID_COMMAND)->be_flag |= ID_BE_TRANS;
    IdSub.unitPtr(no + 2, ID_COMMAND)->be_flag |= ID_BE_TRANS;
    item = itemPtr(work->first[row], row);
    unit = IdSub.unitPtr(no + 1, ID_COMMAND);
    unit->anm_flag |= 2;
    unit->ptn_no = pictureNo(item->id);
    work->second[row] = work->first[row];
    pictureDisp(wk, row);
}

void ItemCombine::quit(SUB_SCREEN* wk)
{
    SS_ITEM_WORK* work = wk->item;
    int row = work->row;
    u8 no = 0;

    switch (row) {
    case 0:
        no = 0x60;
        break;
    case 1:
        no = 0x70;
        break;
    }
    IdSub.unitPtr(no, ID_COMMAND)->stop_flag |= 0xF;
    IdSub.unitPtr(no + 1, ID_COMMAND)->be_flag &= ~ID_BE_TRANS;
    IdSub.unitPtr(no + 2, ID_COMMAND)->be_flag &= ~ID_BE_TRANS;
    work->second[row] = -1;
}

void ItemCombine::move(SUB_SCREEN* wk)
{
    SS_ITEM_WORK* work = wk->item;
    int row = work->row;

    wk->cursor_type = 2;
    if (Key.trg & KEY_CANCEL) {
        int dist = work->src[row] - work->first[row];

        work->src[row] = work->first[row];
        work->second[row] = -1;
        if (dist > 0) {
            g_action[row] = ROW_LEFT;
        } else if (dist < 0) {
            g_action[row] = ROW_RIGHT;
        } else {
            pictureDisp(wk, row);
        }
        change(1, wk);
        return;
    }
    if (Key.trg & KEY_DECIDE) {
        cItem* first = itemPtr(work->first[row], row);
        cItem* second = itemPtr(work->second[row], row);

        if (second != first && ItemMgr.combine(second, first, 0)) {
            ItemMgr.makeItemList(g_item_list, 0, g_item_num[0], g_item_num[1]);
            work->src[row] = itemNo(second, row);
            change(0, wk);
            SndCall(0, 0x27, NULL, 0, 0, NULL);
        } else {
            SndCall(0, 7, NULL, 0, 0, NULL);
        }
        return;
    }
    cursorMove(wk, 1);
}

/* The pictures of a list of commands: its frame, then two for each command, the first of them marks the line. */
static void commandUnit(u8 row, ID_UNIT** unit, s8* num)
{
    ID_CLASS id_class = ID_COMMAND;

    switch (row) {
    case 0:
        unit[0] = IdSub.unitPtr(0x20, id_class);
        unit[1] = IdSub.unitPtr(0x21, id_class);
        unit[2] = IdSub.unitPtr(0x22, id_class);
        unit[3] = IdSub.unitPtr(0x29, id_class);
        *num = 3;
        unit[4] = IdSub.unitPtr(0x23, id_class);
        unit[5] = IdSub.unitPtr(0x26, id_class);
        unit[6] = IdSub.unitPtr(0x24, id_class);
        unit[7] = IdSub.unitPtr(0x27, id_class);
        unit[8] = IdSub.unitPtr(0x25, id_class);
        unit[9] = IdSub.unitPtr(0x28, id_class);
        break;
    case 1:
        unit[0] = IdSub.unitPtr(0x30, id_class);
        unit[1] = IdSub.unitPtr(0x31, id_class);
        unit[2] = IdSub.unitPtr(0x32, id_class);
        unit[3] = IdSub.unitPtr(0x37, id_class);
        *num = 2;
        unit[4] = IdSub.unitPtr(0x33, id_class);
        unit[5] = IdSub.unitPtr(0x35, id_class);
        unit[6] = IdSub.unitPtr(0x34, id_class);
        unit[7] = IdSub.unitPtr(0x36, id_class);
        break;
    }
}
