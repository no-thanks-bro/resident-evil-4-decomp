/* The menu itself: opens, changes between its screens, closes. */
#include "fade_white.h"
#include "new.h"
#include "camera.h"
#include "cockpit.h"
#include "debug.h"
#include "dvd.h"
#include "eff_sys.h"
#include "esp_array.h"
#include "espgen.h"
#include "examine.h"
#include "fade.h"
#include "global.h"
#include "id_sys.h"
#include "id_tex.h"
#include "item.h"
#include "libc.h"
#include "light.h"
#include "main.h"
#include "map_obj.h"
#include "mes.h"
#include "model.h"
#include "motion.h"
#include "pad.h"
#include "ps2mtx.h"
#include "ps2os.h"
#include "ps2scheduler.h"
#include "ps2snd.h"
#include "ps2trans.h"
#include "ss_cap.h"
#include "ss_file.h"
#include "ss_item.h"
#include "ss_lib.h"
#include "ss_main.h"
#include "ss_map.h"
#include "ss_model.h"
#include "ss_pzzl.h"
#include "ss_shop.h"
#include "ss_term.h"
#include "sscrn.h"
#include "ssprim.h"
#include "vu0math.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/ss_main.cpp"

#define KEY_CANCEL 0x40000000
#define KEY_DECIDE 0x80000000
#define KEY_MENU 0x100000
#define KEY_VOICE 0x20000            /* of a bottle cap */
#define KEY_NEXT_SCREEN 0x800000
#define KEY_PREV_SCREEN 0x400000
#define KEY_UP 0x8000000
#define KEY_DOWN 0x4000000

#define SS_MODEL_NUM 0xA1            /* models of the screens */
#define SS_MAIN_MENU_NUM 5
#define MONEY_MAX 99999999
#define MONEY_DIGITS 8
#define PLAYER_FADE_TIME 10          /* frames that the player on the screen takes to come or go */

/* A number that goes round between 0 and max */
#define ROUND(x, max) ((x) < 0 ? (max) : (x) > (max) ? 0 : (x))

static void appendModelOt(cModel*);
static void mainMenuDisp(SUB_SCREEN*, bool);
static void weaponChangeTask();
static void weaponMotionMove();

static int wep_fade_out_time = 5;
static int wep_fade_in_time = 5;

cPartsMgr sscrnPartsMgr;
cModInfoMgr sscrnModInfoMgr;

extern "C" void _prolog()
{
    OSReport("prolog...\n");
    SubScreenTask();
}

extern "C" void _epilog()
{
    OSReport("epilog...\n");
}

extern "C" void _unresolved()
{
    OSReport("unresolved...\n");
    HALT(162);
}

void sscrnCameraInit(SUB_SCREEN* wk, CAMERA* camera)
{
    camera->target.x = 0.0f;
    camera->target.y = 0.0f;
    camera->target.z = 0.0f;
    camera->pos.x = 0.0f;
    camera->pos.y = 0.0f;
    camera->pos.z = 5000.0f;
    camera->up.x = 0.0f;
    camera->up.y = -1.0f;
    camera->up.z = 0.0f;
    camera->fovy = 20.0f;
    CameraSetOrientationUp(camera);
    C_MTXPerspective(camera->proj, camera->fovy, 4.0f / 3.0f, ZNEAR, ZFAR);
    camera->distance = PSVECDistance(&camera->pos, &camera->target);
    C_MTXLookAt(camera->view, &camera->pos, &camera->up, &camera->target);
}

/* Is a key pressed that leads back to the game? */
bool sscrnKey2Game(SUB_SCREEN* wk)
{
    if (wk->open_flag == SS_OPEN_CASE) {
        if (Key.trg & KEY_MENU) {
            return true;
        }
    } else {
        if (Key.trg & (KEY_CANCEL | KEY_MENU)) {
            return true;
        }
    }
    return false;
}

/* The bar beside a list: num lines, disp_num of them are seen from top on. */
void dispScrollBar(u32 top, u32 disp_num, u32 num, ID_UNIT* bar, ID_UNIT* upper, ID_UNIT* lower)
{
    if (disp_num < num) {
        float rate;

        rate = (float)disp_num / (float)num;
        bar->height = rate * (upper->pos.y - lower->pos.y);
        rate = (float)top / (float)num;
        bar->pos.y = upper->now_pos.y - rate * (upper->pos.y - lower->pos.y);
        bar->be_flag |= ID_BE_TRANS;
    } else {
        bar->be_flag &= ~ID_BE_TRANS;
    }
}

/* The models of the screens lie in memory of their own. */
void generalModelAlloc(SUB_SCREEN* wk)
{
    wk->model_flag |= 1;
    sscrnModInfoMgr.roomInit();
    sscrnModInfoMgr.arrayAlloc(SS_MODEL_NUM);
    sscrnPartsMgr.roomInit();
    sscrnPartsMgr.arrayAlloc(0x101);
    cModel::mm = &sscrnModInfoMgr;
    cModel::pm = &sscrnPartsMgr;
    MapMgr.roomInit();
    MapMgr.arrayAlloc(SS_MODEL_NUM);
    for (int i = 0; i < SS_MODEL_NUM; i++) {
        MapMgr.create(0, i);
    }
}

/* The task of all screens: makes their states and moves the one that is on. */
void SubScreenTask()
{
    SUB_SCREEN* wk = &SubScreenWk;
    Widget<SUB_SCREEN>* now;
    SsPzzlInit* pzzl_init;
    SsPzzlMain* pzzl_main;
    SsItemInit* item_init;
    SsItemMain* item_main;
    SsMapInit* map_init;
    SsMapMain* map_main;
    SsFileInit* file_init;
    SsFileMain* file_main;
    SsCapInit* cap_init;
    SsCapMain* cap_main;
    SsExitInit* exit_init;
    SsExitMain* exit_main;
    SsShopInit* shop_init = NULL;
    SsShopMain* shop_main = NULL;
    SsTermInit* term_init = NULL;
    SsTermMain* term_main = NULL;

    exit_init = new SsExitInit;
    exit_main = new SsExitMain;
    exit_init->setChild(0, exit_main);

    now = NULL;
    if (wk->open_flag & SS_OPEN_SHOP) {
        shop_init = new SsShopInit;
        shop_main = new SsShopMain;
        shop_init->setChild(0, shop_main);
        shop_main->setChild(0, exit_init);
        now = shop_init;
        now->init(wk);
    } else if (wk->open_flag & SS_OPEN_TERM) {
        term_init = new SsTermInit;
        term_main = new SsTermMain;
        term_init->setChild(0, term_main);
        term_main->setChild(0, exit_init);
        now = term_init;
        now->init(wk);
    } else {
        pzzl_init = new SsPzzlInit;
        pzzl_main = new SsPzzlMain;
        item_init = new SsItemInit;
        item_main = new SsItemMain;
        map_init = new SsMapInit;
        map_main = new SsMapMain;
        file_init = new SsFileInit;
        file_main = new SsFileMain;
        cap_init = new SsCapInit;
        cap_main = new SsCapMain;

        pzzl_init->setChild(0, pzzl_main);
        pzzl_main->setChild(0, item_init);
        pzzl_main->setChild(2, map_init);
        pzzl_main->setChild(3, file_init);
        pzzl_main->setChild(4, exit_init);
        item_init->setChild(0, item_main);
        item_main->setChild(0, pzzl_init);
        item_main->setChild(2, map_init);
        item_main->setChild(3, file_init);
        item_main->setChild(5, exit_init);
        item_main->setChild(4, cap_init);
        map_init->setChild(0, map_main);
        map_main->setChild(0, pzzl_init);
        map_main->setChild(1, item_init);
        map_main->setChild(3, file_init);
        map_main->setChild(4, exit_init);
        file_init->setChild(0, file_main);
        file_main->setChild(0, pzzl_init);
        file_main->setChild(1, item_init);
        file_main->setChild(3, map_init);
        file_main->setChild(4, exit_init);
        cap_init->setChild(0, cap_main);
        cap_main->setChild(0, item_init);
        cap_main->setChild(1, exit_init);

        wk->wep_data = (u32*)(wk->data_adr + 0x182000);
        if (pG->pl_type != 1) {
            char name[64];

            weaponFilename(name, WeaponId2WeaponNo(ItemMgr.weapon_id));
            Dvd.ReadCheck(DvdReadN(name, (u32)wk->wep_data, 0, 0, 0, 1, SOURCE_FILE, 0x1B7), NULL, NULL, NULL);
        }
        generalModelAlloc(wk);
        playerModelInit();

        if (wk->open_flag & SS_OPEN_MAP) {
            now = map_init;
            now->init(wk);
        } else if (wk->open_flag & SS_OPEN_CASE_GET) {
            wk->pzzl_data = wk->read_buff;
            now = pzzl_main;
            now->init(wk);
        } else if (wk->open_flag & SS_OPEN_ITEM) {
            now = item_init;
            now->init(wk);
        } else if (wk->open_flag & SS_OPEN_FILE) {
            now = file_init;
            now->init(wk);
        } else {
            wk->pzzl_data = wk->read_buff;
            now = pzzl_main;
            now->init(wk);
        }
    }

    wk->wep_step = 0;
    wk->wep_req_no = 0;
    TaskExec(4, (void*)weaponChangeTask, NULL);
    while (wk->is_run) {
        if (exit_init != now && exit_main != now && shop_init != now && shop_main != now && term_init != now
            && term_main != now) {
            if (weaponChangeMoveCheck()) {
                float alpha = (float)wk->pl_fade_time / (float)PLAYER_FADE_TIME;

                if (wk->pl_fade_out == 0) {
                    wk->pl_fade_time--;
                    if (wk->pl_fade_time < 0) {
                        wk->pl_fade_time = 0;
                    }
                } else {
                    wk->pl_fade_time++;
                    if (wk->pl_fade_time > PLAYER_FADE_TIME) {
                        wk->pl_fade_time = PLAYER_FADE_TIME;
                    }
                }
                if (g_pPl) {
                    g_pPl->alpha2 = 1.0f - alpha;
                }
                if (g_pWp) {
                    g_pWp->alpha2 = 1.0f - alpha;
                }
                if (g_pBl) {
                    g_pBl->alpha2 = 1.0f - alpha;
                }
                weaponMotionMove();
            }
        }
        ssPrim.setBuff();
        now = now->exec(wk);
        LightMgr.move();
        if (pG->money >= MONEY_MAX) {
            pG->money = MONEY_MAX;
        }
        if (IdSub.setCk(ID_SS_MONEY)) {
            int digit[MONEY_DIGITS];
            int money = pG->money;
            int i;
            ID_UNIT* unit;

            for (i = 0; i < MONEY_DIGITS; i++) {
                digit[i] = money % 10;
                money /= 10;
            }
            for (i = 0; i < MONEY_DIGITS; i++) {
                unit = IdSub.unitPtr(i + 1, ID_SS_MONEY);
                unit->be_flag |= ID_BE_TRANS;
                unit->anm_flag |= 2;
                unit->ptn_no = digit[i];
            }
            for (i = MONEY_DIGITS - 1; i > 0 && digit[i] == 0; i--) {
                unit = IdSub.unitPtr(i + 1, ID_SS_MONEY);
                unit->be_flag &= ~ID_BE_TRANS;
            }
        }
        Cckpt.move();
        IdSub.move();
        IdNum.move();
        CameraMove();
        EffClearToolState();
        EspgenMove();
        EspMove();
        EspGenLoopMove();
        IdSub.trans();
        IdNum.trans();
        if (!wk->model_off) {
            MapMgr.forEach((void (*)(cMap*))appendModelOt);
            MapMgr.forEach((void (*)(cMap*))LightSetModel2);
        }
        TaskSleep(1);
    }
    TaskKill(4);
    TaskChain((void*)SubScreenExit, NULL);
}

void SsExitInit::init(SUB_SCREEN* wk) { step = 0; }

void SsExitInit::move(SUB_SCREEN* wk)
{
    switch (step) {
    case 0:
        FadeOut(0, 3);
        step++;
    case 1:
        if (wk->exit_func) {
            wk->exit_func(wk);
        }
        if (FadeCheck(0)) {
            break;
        }
        if (!weaponChangeReadCheck()) {
            break;
        }
        step++;
    case 2:
        sscrnModelFree(wk);
        sscrnLightClear(wk);
        IdTexRelease(TEX_OWNER_SS_COMMON);
        IdSubErase();
        IdNumErase();
        IdFreeBuffer();
        IdSub.roomInit();
        IdNum.roomInit();
        step++;
    case 3:
        change(0, wk);
        break;
    }
}

void SsExitMain::move(SUB_SCREEN* wk) { wk->is_run = 0; }

void SsItemExamine::init(SUB_SCREEN* wk) { step = 0; }

/* The number of the file with the model of an item */
static inline u32 modelFileNo(u16 id)
{
    u32 no = id;

    if (pG->pl_type == 0 && pG->pl_costume == 4) {
        if (no == 0x34) {
            no = 0x53;
        }
    }
    return no;
}

/* Is it better than the merchant's list of levels goes? */
static inline bool isSpecialTuned(cItem* item)
{
    if (item->powerLevel() > WeaponId2MaxLevel(item->id, 0) || item->speedLevel() > WeaponId2MaxLevel(item->id, 1)
        || item->reloadLevel() > WeaponId2MaxLevel(item->id, 2) || item->chargeLevel() > WeaponId2MaxLevel(item->id, 3)) {
        return true;
    }
    return false;
}

void SsItemExamine::move(SUB_SCREEN* wk)
{
    static int read_id;
    static u16 id;
    static u32 voice;
    static int is_special;

    char bin_name[256];
    char tpl_name[256];
    u32 size;
    u32 rest;

    switch (step) {
    case 0:
        switch (itemType(wk->examine_item->id)) {
        case ITEM_TYPE_WEAPON:
            id = ItemMgr.weaponId(wk->examine_item);
            break;
        case ITEM_TYPE_PARTS:
            if (wk->examine_item->attached == 1) {
                id = ItemMgr.weaponId(ItemMgr.at(wk->examine_item->weapon_no));
            } else {
                id = wk->examine_item->id;
            }
            break;
        default:
            id = wk->examine_item->id;
            break;
        }
        wk->examine_bin = wk->examine_buff;
        if (itemType(id) == ITEM_TYPE_CAP) {
            sprintf(bin_name, "SS/item/cap%02d.bin", id - 0xDB);
        } else {
            sprintf(bin_name, "SS/item/idm%03x.bin", modelFileNo(id));
        }
        read_id = DvdReadN(bin_name, wk->examine_bin, 0, 0, 0, 0, SOURCE_FILE, 0x363);
        step++;
    case 1:
        switch (Dvd.ReadCheck(read_id, &size, NULL, NULL)) {
        case 0:
            break;
        case 1:
            rest = size & 0x1F;
            if (rest) {
                size += (u8)(0x20 - rest);
            }
            wk->examine_tpl = wk->examine_buff + size;
            step++;
            break;
        default:
            change(0, wk);
            break;
        }
        break;
    case 2:
        if (itemType(id) == ITEM_TYPE_CAP) {
            sprintf(tpl_name, "SS/item/cap%02d.tpl", id - 0xDB);
        } else {
            sprintf(tpl_name, "SS/item/idm%03x.tpl", modelFileNo(id));
        }
        read_id = DvdReadN(tpl_name, wk->examine_tpl, 0, 0, 0, 0, SOURCE_FILE, 0x396);
        step++;
    case 3:
        switch (Dvd.ReadCheck(read_id, &size, NULL, NULL)) {
        case 0:
            break;
        case 1:
            step++;
            break;
        default:
            change(0, wk);
            break;
        }
        break;
    case 4: {
        cModel* model = wk->examine_model;

        model->modelInit(wk->examine_bin, wk->examine_tpl);
        model->be_flag |= 0x4000;
        model->light_info.init2(0, 1, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 10000.0f, 10000.0f, 0.0f }, 0x20);
        model->partsMatCalc();
        model->partsWorldCalc();
        is_special = 0;
        if (itemType(id) == ITEM_TYPE_WEAPON) {
            cItem* item = NULL;

            switch (itemType(wk->examine_item->id)) {
            case ITEM_TYPE_WEAPON:
                item = wk->examine_item;
                break;
            case ITEM_TYPE_PARTS:
                item = ItemMgr.at(wk->examine_item->weapon_no);
                break;
            }

            if (item) {
                examine.level(item->powerLevel(), item->speedLevel(), item->reloadLevel(), item->chargeLevel());
                switch (ItemMgr.weaponId(item)) {
                case ITEM_PUNISHER:
                case ITEM_HANDGUN:
                case ITEM_HANDGUN_SILENCER:
                case ITEM_SHOTGUN:
                case ITEM_MINE_THROWER:
                case ITEM_HANDCANNON:
                case ITEM_MINE_THROWER_SCOPE:
                    if (isSpecialTuned(item)) {
                        is_special = 1;
                    }
                    break;
                }
            }
        }
        if (itemType(id) == ITEM_TYPE_CAP) {
            examine.init(id, model, 2);
            voice = 0xFFFFFFFF;
        } else {
            examine.init(id, model, 1);
        }
        step++;
    }
    case 5: {
        ID_UNIT* unit;
        u32 mes;
        int x;
        int y;

        examine.move();
        examine.trans();
        unit = IdSub.unitPtr(0xFE, ID_EXAMINE_INFO);
        mes = id;
        cMes.setLayout(7, MessageControl::LAYOUT_TYPE_SUB_SCREEN);
        x = (int)((unit->pos.x + 320.0f) * 0.8f);
        y = (int)((240.0f - unit->pos.y) * 0.8f);
        if (is_special) {
            cItem* item = NULL;

            switch (itemType(wk->examine_item->id)) {
            case ITEM_TYPE_WEAPON:
                item = wk->examine_item;
                break;
            case ITEM_TYPE_PARTS:
                item = ItemMgr.at(wk->examine_item->weapon_no);
                break;
            }
            /* the text for the best form of a weapon */
            switch (ItemMgr.weaponId(item)) {
            case ITEM_PUNISHER:
                mes = 0x100;
                break;
            case ITEM_HANDGUN:
                mes = 0x101;
                break;
            case ITEM_SHOTGUN:
                mes = 0x102;
                break;
            case ITEM_MINE_THROWER:
                mes = 0x103;
                break;
            case ITEM_HANDCANNON:
                mes = 0x104;
                break;
            case ITEM_HANDGUN_SILENCER:
                mes = 0x24;
                break;
            case ITEM_MINE_THROWER_SCOPE:
                mes = 0x105;
                break;
            }
        }
        if (itemType(id) == ITEM_TYPE_CAP) {
            cMes.MesSet(mes, x, y, 0x84, 7, 0, 4);
        } else {
            cMes.MesSet(mes, x, y, 0x20084, 7, 0, 4);
        }
        if (Key.trg & KEY_VOICE) {
            if (itemType(id) == ITEM_TYPE_CAP) {
                int no = id - 0x14;

                if (voice != 0xFFFFFFFF) {
                    SndStrReq(voice, 8, 0, 0);
                }
                voice = SndStrReq(1, no, 0x80000003, 0, 0, 0.0f);
            }
        }
        if (Key.trg & (KEY_CANCEL | KEY_DECIDE)) {
            examine.quit();
            LightMgr.offKind(0x7F);
            wk->examine_model->be_flag &= ~BE_TRANS;
            change(0, wk);
            if (itemType(id) == ITEM_TYPE_CAP) {
                SndStrReq(voice, 8, 0, 0);
            }
            SndCall(0, 5, NULL, 0, 0, NULL);
        }
        break;
    }
    }
}

/* Draws a model; while STATUS_FLAG_23 is on, only those with BE_NO_SUSPEND. */
static void appendModelOt(cModel* model)
{
    if (STA_CK(STATUS_FLAG_23) && !(model->be_flag & BE_NO_SUSPEND)) {
        return;
    }
    if (model->be_flag & BE_TRANS) {
        if (model->be_flag & BE_MODEL) {
            AppendModelOt(model);
        }
    }
}

void sscrnMainMenuInit(SUB_SCREEN* wk, bool is_on) { mainMenuDisp(wk, is_on); }

/* The menu that leads from one screen to another; returns 1 when the choice is made. */
int sscrnMainMenu(SUB_SCREEN* wk)
{
    int ret = 0;
    s8 old = wk->menu_cursor;

    if (Key.trg & KEY_MENU) {
        wk->screen_no = wk->menu_cursor = 4;
        ret = 1;
    } else if (Key.trg & KEY_CANCEL) {
        if (wk->menu_cursor == 4) {
            wk->screen_no = wk->menu_cursor = 4;
            ret = 1;
        } else {
            wk->menu_cursor = 4;
        }
    } else {
        if (Key.trg & (KEY_NEXT_SCREEN | KEY_PREV_SCREEN)) {
            bool is_change = false;

            if (!SYS_CK(SYSTEM_FLAG_00) && !SYS_CK(SYSTEM_FLAG_01) && wk->open_flag == SS_OPEN_CASE) {
                switch (wk->screen_no) {
                case 0:
                    if (Key.trg & KEY_NEXT_SCREEN) {
                        is_change = true;
                        wk->menu_cursor = 1;
                    }
                    break;
                case 1:
                    if (Key.trg & KEY_PREV_SCREEN) {
                        wk->menu_cursor = 0;
                        is_change = true;
                    }
                    break;
                }
            }
            if (is_change) {
                wk->old_screen_no = wk->screen_no;
                wk->screen_no = wk->menu_cursor;
                return 1;
            }
        }
        if (Key.rep & KEY_UP) {
            wk->menu_cursor--;
        } else if (Key.rep & KEY_DOWN) {
            wk->menu_cursor++;
        } else if (Key.trg & KEY_DECIDE) {
            if ((SYS_CK(SYSTEM_FLAG_00) || SYS_CK(SYSTEM_FLAG_01)) && (wk->menu_cursor == 0 || wk->menu_cursor == 3)) {
                SndCall(0, 7, NULL, 0, 0, NULL);
            } else {
                wk->old_screen_no = wk->screen_no;
                wk->screen_no = wk->menu_cursor;
                ret = 1;
                if (wk->screen_no != 4) {
                    wk->exit_flag = 0;
                    SndCall(0, 4, NULL, 0, 0, NULL);
                }
            }
        }
    }
    wk->menu_cursor = ROUND(wk->menu_cursor, SS_MAIN_MENU_NUM - 1);
    if (old != wk->menu_cursor) {
        mainMenuDisp(wk, true);
        SndCall(0, 0xA, NULL, 0, 0, NULL);
    }
    return ret;
}

/* The mark on the line of the menu with the cursor */
static void mainMenuDisp(SUB_SCREEN* wk, bool is_on)
{
    ID_UNIT* unit;

    for (int i = 0; i < SS_MAIN_MENU_NUM; i++) {
        unit = IdSub.unitPtr(i, ID_SS_MENU);
        unit->be_flag &= ~ID_BE_TRANS;
    }
    if (is_on) {
        unit = IdSub.unitPtr(wk->menu_cursor, ID_SS_MENU);
        unit->be_flag |= ID_BE_TRANS;
        IdSub.setTime(unit, 0);
    }
}

void idMainMenuFade(SUB_SCREEN* wk, bool is_in)
{
    ID_UNIT* unit;

    if (wk->open_flag != SS_OPEN_SHOP) {
        unit = IdSub.unitPtr(7, ID_SS_MENU);
        if (is_in) {
            unit->stop_flag &= 0xF0;
        } else {
            unit->stop_flag |= 0xF;
        }
    }
}

/* Removes the pictures of the screen that is left. */
void IdSubErase()
{
    IdSub.kill(0xFF, (ID_CLASS)0x1C);
    IdSub.kill(0xFF, (ID_CLASS)0x1D);
    IdSub.kill(0xFF, (ID_CLASS)0x1E);
    IdSub.kill(0xFF, (ID_CLASS)0x1F);
    IdSub.kill(0xFF, (ID_CLASS)0x14);
    IdSub.kill(0xFF, (ID_CLASS)0x15);
    IdSub.kill(0xFF, (ID_CLASS)0x16);
    IdSub.kill(0xFF, (ID_CLASS)0x10);
    IdSub.kill(0xFF, (ID_CLASS)0x11);
    IdSub.kill(0xFF, (ID_CLASS)0x12);
    IdSub.kill(0xFF, (ID_CLASS)0x18);
    IdSub.kill(0xFF, (ID_CLASS)0x19);
    IdSub.kill(0xFF, (ID_CLASS)0x1A);
    IdSub.kill(0xFF, (ID_CLASS)0x80);
    IdSub.kill(0xFF, (ID_CLASS)0x81);
    IdSub.kill(0xFF, (ID_CLASS)0x82);
    IdSub.kill(0xFF, (ID_CLASS)0x83);
    IdSub.kill(0xFF, (ID_CLASS)0x84);
    IdTexRelease(TEX_OWNER_SS);
}

void IdNumErase()
{
    for (int i = 0; i < 0x3E; i++) {
        IdNum.kill(0xFF, (ID_CLASS)(i + 0x40));
    }
    IdNum.kill(0xFF, (ID_CLASS)0x10);
    IdNum.kill(0xFF, (ID_CLASS)0x11);
    IdNum.kill(0xFF, (ID_CLASS)0x12);
    IdNum.kill(0xFF, (ID_CLASS)0x14);
    IdNum.kill(0xFF, (ID_CLASS)0x15);
    IdNum.kill(0xFF, (ID_CLASS)0x16);
}

/* Hides all models but the first four: the player with his weapon, and the one of an item. */
void sscrnModelClear(SUB_SCREEN* wk)
{
    for (int i = 4; i < SS_MODEL_NUM; i++) {
        MapMgr.at(i)->be_flag &= ~BE_TRANS;
    }
}

/* The opposite of generalModelAlloc */
void sscrnModelFree(SUB_SCREEN* wk)
{
    if (!(wk->model_flag & 1)) {
        return;
    }
    cModel::mm = &ModInfoMgr;
    cModel::pm = &PartsMgr;
    MapMgr.destroyAll();
    sscrnModInfoMgr.arrayFree();
    sscrnPartsMgr.arrayFree();
    MapMgr.arrayFree();
    wk->model_flag &= ~1;
}

void sscrnLightClear(SUB_SCREEN* wk)
{
    for (int i = 0; i < 8; i++) {
        LightMgr.cManager<cLight>::destroy(wk->light[i]);
        wk->light[i] = NULL;
    }
}

/* The lights of a screen, from its data */
void sscrnLightCreate(SUB_SCREEN* wk, u32 data)
{
    for (int i = 0; i < 3; i++) {
        if (!wk->light[i]) {
            wk->light[i] = LightMgr.create(data, 0, i, 0);
        }
    }
}

#define NUM_NONE 0x8000              /* as a number: "---" */

/* A number of three digits. flag: 1 = without zeros in front, 2 = in the other colour */
void numDisp(ID_CLASS id_class, int num, tagVec* pos, u32 flag)
{
    ID_UNIT* unit;

    unit = numParent(id_class);
    unit->be_flag &= ~ID_BE_TRANS;
    if (pos) {
        s8 digit[3];
        bool is_none = num == NUM_NONE;
        ID_UNIT* color = IdSub.unitPtr(0xFD, (ID_CLASS)0x14);
        ID_UNIT* color2 = IdSub.unitPtr(0xFE, (ID_CLASS)0x14);
        int i;

        for (i = 1; i < 4; i++) {
            unit = IdNum.unitPtr(i, id_class);
            unit->be_flag &= ~ID_BE_TRANS;
            if (flag & 2) {
                unit->r0 = color2->r0;
                unit->g0 = color2->g0;
                unit->b0 = color2->b0;
                unit->a0 = color2->a0;
            } else {
                unit->r0 = color->r0;
                unit->g0 = color->g0;
                unit->b0 = color->b0;
                unit->a0 = color->a0;
            }
        }
        for (i = 0x11; i < 0x14; i++) {
            unit = IdNum.unitPtr(i, id_class);
            unit->be_flag &= ~ID_BE_TRANS;
        }
        if (is_none) {
            digit[0] = 13;
            digit[1] = 13;
            digit[2] = 13;
        } else {
            for (i = 0; i < 3; i++) {
                digit[i] = num % 10;
                num /= 10;
            }
        }
        bool is_begun = false;
        for (i = 2; i >= 0; i--) {
            if ((flag & 1) && !is_begun) {
                if (digit[i] == 0 && i != 0) {
                    continue;
                }
                is_begun = true;
            }
            unit = IdNum.unitPtr(i + 1, id_class);
            unit->be_flag |= ID_BE_TRANS;
            unit->anm_flag |= 2;
            unit->ptn_no = digit[i];
            unit = IdNum.unitPtr(i + 0x11, id_class);
            unit->be_flag |= ID_BE_TRANS;
        }
        unit = numParent(id_class);
        unit->be_flag |= ID_BE_TRANS;
        unit->pos = *pos;
    }
}

/* The player on the screens shall have another weapon in the hand; Ashley has none. */
void weaponChangeRequest(u16 no, u16 attached)
{
    SUB_SCREEN* wk = &SubScreenWk;

    if (pG->pl_type == 1) {
        return;
    }
    switch (pG->pl_type) {
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
        wk->wep_req[wk->wep_req_no].on = 1;
        wk->wep_req[wk->wep_req_no].no = no;
        wk->wep_req[wk->wep_req_no].attached = attached;
        break;
    }
}

/* Is every weapon there that was asked for? */
bool weaponChangeReadCheck()
{
    SUB_SCREEN* wk = &SubScreenWk;

    if (!wk->wep_req[0].on && !wk->wep_req[1].on) {
        return true;
    }
    return false;
}

/* The models may move: the memory of the weapon is not just being filled. */
bool weaponChangeMoveCheck()
{
    SUB_SCREEN* wk = &SubScreenWk;

    return !(wk->wep_step == 3 || wk->wep_step == 4);
}

/* Changes the weapon in the hand: the models fade out, the data is read, they fade in again. */
static void weaponChangeTask()
{
    static u16 wep_no;
    static u16 wep_attached;
    static s8 req_no;
    static int read_id;
    SUB_SCREEN* wk = &SubScreenWk;

    while (1) {
        switch (wk->wep_step) {
        case 0:
            if (wk->wep_req[wk->wep_req_no].on) {
                req_no = wk->wep_req_no;
                wk->wep_req_no = wk->wep_req_no == 0;
                wk->wep_step++;
                wk->wep_time = wep_fade_out_time;
            }
            break;
        case 1: {
            wk->wep_time--;
            float alpha = (float)wk->wep_time / (float)wep_fade_out_time;
            if (g_pPl) {
                g_pPl->alpha = alpha;
            }
            if (g_wp_flag) {
                g_pWp->alpha = alpha;
            }
            if (g_bl_flag) {
                g_pBl->alpha = alpha;
            }
            if (wk->wep_time <= 0) {
                if (g_pPl) {
                    g_pPl->be_flag &= ~BE_TRANS;
                }
                if (g_wp_flag) {
                    g_pWp->be_flag &= ~BE_TRANS;
                }
                if (g_bl_flag) {
                    g_pBl->be_flag &= ~BE_TRANS;
                }
                wk->wep_step++;
            }
            break;
        }
        case 2:
            SndBlkStop(2);
            wk->wep_step++;
        case 3: {
            char name[64];

            wep_no = wk->wep_req[req_no].no;
            wep_attached = wk->wep_req[req_no].attached;
            weaponFilename(name, wep_no);
            read_id = DvdReadN(name, (u32)wk->wep_data, 0, 0, 0, 0, SOURCE_FILE, 0x6FF);
            if (read_id > 0) {
                wk->wep_step++;
            }
            break;
        }
        case 4: {
            u32 mram_size;
            u32 aram_size;

            if (Dvd.ReadCheck(read_id, &mram_size, &aram_size, NULL) != 1) {
                break;
            }
            wk->wep_step++;
        }
        case 5:
            switch (pG->pl_type) {
            case 0:
                leonModelInit(wep_no, wep_attached);
                break;
            case 1:
                ashleyModelInit();
                break;
            case 2:
                adaModelInit(wep_no, wep_attached);
                break;
            case 4:
                klauserModelInit(wep_no, wep_attached);
                break;
            case 3:
                hunkModelInit(wep_no, wep_attached);
                break;
            case 5:
                weskerModelInit(wep_no, wep_attached);
                break;
            }
            if (g_pPl) {
                g_pPl->be_flag |= BE_TRANS;
                g_pPl->alpha = 0.0f;
            }
            if (g_wp_flag) {
                g_pWp->be_flag |= BE_TRANS;
                g_pWp->alpha = 0.0f;
            }
            if (g_bl_flag) {
                g_pBl->be_flag |= BE_TRANS;
                g_pBl->alpha = 0.0f;
            }
            weaponMotionMove();
            wk->wep_req[req_no].on = 0;
            wk->wep_time = 0;
            wk->wep_step++;
            break;
        case 6: {
            wk->wep_time++;
            float alpha = (float)wk->wep_time / (float)wep_fade_in_time;
            if (g_pPl) {
                g_pPl->alpha = alpha;
            }
            if (g_wp_flag) {
                g_pWp->alpha = alpha;
            }
            if (g_bl_flag) {
                g_pBl->alpha = alpha;
            }
            if (wk->wep_time >= wep_fade_in_time) {
                if (g_pPl) {
                    g_pPl->alpha = 1.0f;
                }
                if (g_wp_flag) {
                    g_pWp->alpha = 1.0f;
                }
                if (g_bl_flag) {
                    g_pBl->alpha = 1.0f;
                }
                wk->wep_step = 0;
            }
            break;
        }
        }
        TaskSleep(1);
    }
}

/* The player and his weapon; some weapons have a motion of their own. */
static void weaponMotionMove()
{
    if (g_pl_flag) {
        MotionMove(g_pPl, NULL);
    }
    if (g_wp_flag && g_pWp) {
        switch (WeaponId2WeaponNo(ItemMgr.weapon_id)) {
        case 25:
        case 31:
        case 32:
        case 46:
            if (pG->pl_type == 0) {
                MotionMove(g_pWp, NULL);
            } else {
                g_pWp->matUpdate();
            }
            break;
        case 28:
            if (pG->pl_type == 4) {
                MotionMove(g_pWp, NULL);
            } else {
                g_pWp->matUpdate();
            }
            break;
        case 48:
            if (pG->pl_type == 2) {
                MotionMove(g_pWp, NULL);
            } else {
                g_pWp->matUpdate();
            }
            break;
        default:
            g_pWp->matUpdate();
            break;
        }
    }
    if (g_bl_flag) {
        g_pBl->matUpdate();
    }
}
