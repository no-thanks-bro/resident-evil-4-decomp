#include "option.h"
#include "card.h"
#include "cockpit.h"
#include "dvd.h"
#include "fade.h"
#include "game.h"
#include "global.h"
#include "hermite.h"
#include "id_sys.h"
#include "id_tex.h"
#include "include_asm.h"
#include "libc.h"
#include "main_sub.h"
#include "mes.h"
#include "pad.h"
#include "ps2snd.h"
#include "sscrn.h"
#include "vu0math.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/option.cpp"

/* The keys of the menus */
#define KEY_START 0x2000
#define KEY_SKIP 0x10000
#define KEY_UP 0x1000000
#define KEY_DOWN 0x2000000
#define KEY_RIGHT 0x4000000
#define KEY_LEFT 0x8000000
#define KEY_CANCEL 0x40000000
#define KEY_OK 0x80000000

enum {
    ID_RESULT = 0x28,
    ID_OPTION = 0x2A,
    ID_OPTION_BACK = 0x2B
};

/* The switches in SYSTEM_SAVE::field_0x00 */
enum {
    SAVE_FLAG_REVERSE = 0,
    SAVE_FLAG_01 = 1,
    SAVE_FLAG_VIBRATION = 4,
    SAVE_FLAG_05 = 5
};

#define OptData(no) DataAdr(pG->field_0x54, no)

#define CLAMP(x, min, max) ((x) < (min) ? (min) : (x) > (max) ? (max) : (x))

#define setColor(unit, r, g, b, a)  \
    {                               \
        (unit)->field_0x130 = r;    \
        (unit)->field_0x131 = g;    \
        (unit)->field_0x132 = b;    \
        (unit)->field_0x133 = a;    \
    }

OptionScreen OptScrn;

static int topMove(OptionScreen* opt);
static void backToTop(OptionScreen* opt);
static int retryMove(OptionScreen* opt);
static int controllerMove(OptionScreen* opt);
static int screenMove(OptionScreen* opt);
static int soundMove(OptionScreen* opt);
static void keyTypeInit();
static void keyTypeChange();
static int keyTypeMove(OptionScreen* opt);
static void dispNumber(int num, int keta, int zero, u8 id, ID_CLASS cls, int left);

static inline int optionSe(u16 no)
{
    return SndCall(0, no, NULL, 0, 0, NULL);
}

static inline void unitOn(u8 no)
{
    IdSys.unitPtr(no, (ID_CLASS)ID_OPTION)->field_0x00 |= 8;
}

static inline void unitOff(u8 no)
{
    IdSys.unitPtr(no, (ID_CLASS)ID_OPTION)->field_0x00 &= ~8;
}

/* The line that is chosen has the colour of the cursor, which changes all the time */
static inline void setCursorColor(ID_UNIT* unit, ID_UNIT* cursor)
{
    unit->field_0x130 = (u8)cursor->field_0x138;
    unit->field_0x131 = (u8)cursor->field_0x13c;
    unit->field_0x132 = (u8)cursor->field_0x140;
    unit->field_0x133 = (u8)cursor->field_0x144;
}

static inline void copyColor(ID_UNIT* unit, ID_UNIT* from)
{
    unit->field_0x130 = from->field_0x130;
    unit->field_0x131 = from->field_0x131;
    unit->field_0x132 = from->field_0x132;
    unit->field_0x133 = from->field_0x133;
}

void setLangExt3(char* ext)
{
    if (isJapanese()) {
        ext[0] = 'j';
        ext[1] = 'p';
        ext[2] = 'n';
    } else if (isEnglishUS()) {
        ext[0] = 'e';
        ext[1] = 'n';
        ext[2] = 'g';
    } else if (isEnglishUK()) {
        ext[0] = 'e';
        ext[1] = 'n';
        ext[2] = 'g';
    } else if (isGerman()) {
        ext[0] = 'g';
        ext[1] = 'e';
        ext[2] = 'r';
    } else if (isFrench()) {
        ext[0] = 'f';
        ext[1] = 'r';
        ext[2] = 'a';
    } else if (isSpanish()) {
        ext[0] = 'e';
        ext[1] = 's';
        ext[2] = 'p';
    } else if (isItalian()) {
        ext[0] = 'i';
        ext[1] = 't';
        ext[2] = 'a';
    } else if (isEnglish2()) {
        ext[0] = 'e';
        ext[1] = 'n';
        ext[2] = 'g';
    } else if (isEurope()) {
        ext[0] = 'e';
        ext[1] = 'n';
        ext[2] = 'g';
    }
}

void setEasyExt3(char* ext)
{
    ext[0] = 'e';
    ext[1] = 's';
    ext[2] = 'y';
}

int OptionOpenCheck()
{
    if (SubScreenWk.field_0x3c > 0 || STA_CK(STATUS_FLAG_15)) {
        return 0;
    }
    if (STA_CK(STATUS_FLAG_19)) {
        return 0;
    }
    return !STA_CK(STATUS_FLAG_03);
}

void OptionScreen::init(u32 t)
{
    type = t;
    if (t) {
        mes_attr = 0x94;
        mes_color = 0;
    } else {
        mes_attr = 0x91;
        mes_color = 4;
    }
    cMes.setLayout(0, (MessageControl::LAYOUT_TYPE)0);
    IdSys.dispSw((ID_CLASS)0x21, false);
    IdSys.dispSw((ID_CLASS)0x20, false);
    IdSys.dispSw((ID_CLASS)0x23, false);
    IdSys.dispSw((ID_CLASS)0x32, false);
    IdSys.dispSw((ID_CLASS)0x34, false);
    IdTexDataLoad(OptData(8), (TEX_OWNER)10);
    IdSys.set((_ID_FILE_HEADER*)OptData(9), 0xFF, (ID_CLASS)ID_OPTION_BACK, 13, 4, 0);
    if (type) {
        ID_UNIT* unit = IdSys.unitPtr(0, (ID_CLASS)ID_OPTION_BACK);
        HERMITE_1_PTR* path = unit->field_0x1a8;

        IdSys.setTime(unit, path->point[path->num - 1].time);
    }
    IdSys.set((_ID_FILE_HEADER*)OptData(10), 0xFF, (ID_CLASS)ID_OPTION, 13, 3, 0);
    screen = 0;
    menu = 0;
    line = 0;
    step = 0;
    if (STA_CK(STATUS_FLAG_50)) {
        menu = 1;
    }
    optionSe(0x33);
    Cckpt.saveCountDown();
}

int OptionScreen::move()
{
    int ret = 0;

    switch (screen) {
    case 0:
        ret = topMove(this);
        break;
    case 1:
        switch (menu) {
        case 0:
            retryMove(this);
            break;
        case 1:
            controllerMove(this);
            break;
        case 2:
            screenMove(this);
            break;
        case 3:
            soundMove(this);
            break;
        case 4:
            ret = 1;
            break;
        }
        break;
    case 2:
        keyTypeMove(this);
        break;
    }
    return ret;
}

void OptionScreen::quit()
{
    IdSys.dispSw((ID_CLASS)0x21, true);
    IdSys.dispSw((ID_CLASS)0x20, true);
    IdSys.dispSw((ID_CLASS)0x23, true);
    IdSys.dispSw((ID_CLASS)0x32, true);
    IdSys.dispSw((ID_CLASS)0x34, true);
    IdTexRelease((TEX_OWNER)10);
    IdSys.kill(0xFF, (ID_CLASS)ID_OPTION_BACK);
    IdSys.kill(0xFF, (ID_CLASS)ID_OPTION);
    Cckpt.loadCountDown();
}

static int top_mes_x = 100;
static int top_mes_y = 245;

static int topMove(OptionScreen* opt)
{
    int old = opt->menu;
    int i;
    ID_UNIT* unit;
    ID_UNIT* cursor;

    if (Key.trg & KEY_START) {
        opt->screen = 1;
        opt->menu = 4;
        opt->line = 0;
        opt->step = 0;
        return 0;
    }
    if (Key.trg & KEY_CANCEL) {
        if (opt->menu == 4) {
            opt->screen = 1;
            opt->line = 0;
            opt->step = 0;
            return 0;
        }
        opt->menu = 4;
        optionSe(0x39);
    } else if (Key.trg & KEY_OK) {
        _ID_FILE_HEADER* data = NULL;

        switch (opt->menu) {
        case 0:
            data = (_ID_FILE_HEADER*)OptData(11);
            break;
        case 1:
            data = (_ID_FILE_HEADER*)OptData(12);
            break;
        case 2:
            data = (_ID_FILE_HEADER*)OptData(13);
            break;
        case 3:
            data = (_ID_FILE_HEADER*)OptData(14);
            break;
        }
        if (opt->menu != 4) {
            IdSys.kill(0xFF, (ID_CLASS)ID_OPTION);
            IdSys.set(data, 0xFF, (ID_CLASS)ID_OPTION, 13, 3, 0);
            optionSe(0x36);
        }
        if (opt->menu == 2) {
            IdSys.unitPtr(0, (ID_CLASS)ID_OPTION_BACK)->field_0xb2 |= 0xF;
        }
        if (Flg_ck(&pSys->field_0x00, SAVE_FLAG_REVERSE)) {
            opt->reverse = 1;
        } else {
            opt->reverse = 0;
        }
        if (Flg_ck(&pSys->field_0x00, SAVE_FLAG_VIBRATION)) {
            opt->vibration = 1;
        } else {
            opt->vibration = 0;
        }
        if (Flg_ck(&pSys->field_0x00, SAVE_FLAG_05)) {
            opt->field_0x0e = 1;
        } else {
            opt->field_0x0e = 0;
        }
        switch (pSys->field_0x0c) {
        case 0:
            opt->sound = 1;
            break;
        case 2:
            opt->sound = 2;
            break;
        case 1:
        default:
            opt->sound = 0;
            break;
        }
        switch (pSys->field_0x0b) {
        case 0:
        default:
            opt->key_type = 0;
            break;
        case 1:
            opt->key_type = 1;
            break;
        }
        if (Flg_ck(&pSys->field_0x00, SAVE_FLAG_01)) {
            opt->field_0x13 = 1;
        } else {
            opt->field_0x13 = 0;
        }
        opt->screen = 1;
        opt->line = 0;
        opt->step = 0;
        if (opt->menu == 3) {
            opt->line = opt->sound;
        }
        return 0;
    } else {
        old = opt->menu;
        if (Key.trg & KEY_UP) {
            opt->menu--;
        }
        if (Key.trg & KEY_DOWN) {
            opt->menu++;
        }
        opt->menu = CLAMP(opt->menu, 0, 4);
        if (STA_CK(STATUS_FLAG_50) && opt->menu == 0 && (Key.trg & KEY_UP)) {
            opt->menu = 1;
        }
        if (old != opt->menu) {
            optionSe(0x34);
        }
    }

    cursor = IdSys.unitPtr(8, (ID_CLASS)ID_OPTION);
    if (old != opt->menu) {
        IdSys.setTime(cursor, 0);
    }
    for (i = 0; i < 5; i++) {
        unit = IdSys.unitPtr(i + 2, (ID_CLASS)ID_OPTION);
        if (opt->menu == i) {
            setCursorColor(unit, cursor);
        } else {
            setColor(unit, 0xFF, 0xFF, 0xFF, 0xFF);
        }
        if (STA_CK(STATUS_FLAG_50) && i == 0) {
            setColor(unit, 0x40, 0x40, 0x40, 0xFF);
        }
    }

    u8 mes[5] = { 0x90, 0x91, 0x92, 0x93, 0x94 };

    cMes.MesSet(mes[opt->menu], top_mes_x, top_mes_y, opt->mes_attr, 0, 0, opt->mes_color);
    return 0;
}

static void backToTop(OptionScreen* opt)
{
    IdSys.kill(0xFF, (ID_CLASS)ID_OPTION);
    IdSys.set((_ID_FILE_HEADER*)OptData(10), 0xFF, (ID_CLASS)ID_OPTION, 13, 3, 0);
    opt->screen = 0;
    optionSe(0x39);
}

static int retry_select = 0;     /* 1 = "no" */
static int retry_se = 0;
static int retry_ask_x = 100;
static int retry_ask_y = 245;
static int retry_mes_x = 100;
static int retry_mes_y = 245;

/* The game from the last point, from a saved game or the end of it */
static int retryMove(OptionScreen* opt)
{
    int old = opt->line;
    int ask = 0;
    int i;
    ID_UNIT* unit;
    ID_UNIT* cursor;

    switch (opt->step) {
    case 0:
        if (Key.trg & KEY_CANCEL) {
            if (opt->line == 3) {
                backToTop(opt);
                return 0;
            }
            opt->line = 3;
            optionSe(0x39);
        } else if (Key.trg & KEY_OK) {
            switch (opt->line) {
            case 0:
            case 2:
                cMes.MesSet(opt->line == 0 ? 0xA7 : 0x99, retry_ask_x, retry_ask_y, (opt->mes_attr | 0x40) & ~0x80, 0, 0,
                            opt->mes_color);
                cMes.setCursor(0, 1);
                opt->step = 1;
                ask = 1;
                retry_select = 1;
                optionSe(0x37);
                break;
            case 1:
                opt->step = 2;
                optionSe(0x36);
                if (pG->room_no == 0x22C && IdSys.setCk((ID_CLASS)0x2C)) {
                    IdTexRelease((TEX_OWNER)6);
                    IdSys.kill(0xFF, (ID_CLASS)0x2C);
                }
                break;
            case 3:
                backToTop(opt);
                return 0;
            }
        } else {
            old = opt->line;
            if (Key.trg & KEY_UP) {
                opt->line--;
            }
            if (Key.trg & KEY_DOWN) {
                opt->line++;
            }
            opt->line = CLAMP(opt->line, 0, 3);
            if ((SYS_CK(SYSTEM_FLAG_00) || SYS_CK(SYSTEM_FLAG_01)) && opt->line == 1) {
                if (Key.trg & KEY_UP) {
                    opt->line = 0;
                }
                if (Key.trg & KEY_DOWN) {
                    opt->line = 2;
                }
            }
            if (old != opt->line) {
                optionSe(0x34);
            }
        }
        cursor = IdSys.unitPtr(8, (ID_CLASS)ID_OPTION);
        if (old != opt->line) {
            IdSys.setTime(cursor, 0);
        }
        for (i = 0; i < 4; i++) {
            unit = IdSys.unitPtr(i + 2, (ID_CLASS)ID_OPTION);
            if (opt->line == i) {
                setCursorColor(unit, cursor);
            } else {
                setColor(unit, 0xFF, 0xFF, 0xFF, 0xFF);
            }
            if ((SYS_CK(SYSTEM_FLAG_00) || SYS_CK(SYSTEM_FLAG_01)) && i == 1) {
                setColor(unit, 0x40, 0x40, 0x40, 0xFF);
            }
        }
        if (!ask) {
            u8 mes[4] = { 0x96, 0x97, 0x98, 0x95 };

            cMes.MesSet(mes[opt->line], retry_mes_x, retry_mes_y, opt->mes_attr, 0, 0, opt->mes_color);
        }
        break;
    case 1:
        if (Key.trg & KEY_CANCEL) {
            opt->step = 0;
            cMes.Delete(0);
            optionSe(0x39);
        } else {
            int answer = cMes.mes[0].field_0xf1;

            if (answer != 0) {
                cMes.Delete(0);
                if (answer == 1) {
                    switch (opt->line) {
                    case 0:
                        GameContinue(true);
                        optionSe(0x38);
                        break;
                    case 2:
                        retry_se = optionSe(0x38);
                        opt->step = 3;
                        break;
                    }
                } else {
                    opt->step = 0;
                    optionSe(0x39);
                }
            } else {
                if (Key.trg & KEY_LEFT) {
                    retry_select = 1;
                } else if (Key.trg & KEY_RIGHT) {
                    retry_select = 0;
                }
                if (Key.trg & (KEY_LEFT | KEY_RIGHT)) {
                    optionSe(0x34);
                }
            }
        }
        break;
    case 2:
        if (CardLoad() == 1) {
            ScreenReSize(512, 448);
            GameContinue(true);
            GameLoad();
        } else {
            ScreenReSize(512, 448);
            if (opt->type != 1) {
                Cckpt.roomInit();
                Cckpt.move();
                IdSys.dispSw((ID_CLASS)0x21, false);
                IdSys.dispSw((ID_CLASS)0x20, false);
                IdSys.dispSw((ID_CLASS)0x23, false);
                IdSys.dispSw((ID_CLASS)0x32, false);
                IdSys.dispSw((ID_CLASS)0x34, false);
            }
            IdTexDataLoad(OptData(8), (TEX_OWNER)10);
            IdSys.set((_ID_FILE_HEADER*)OptData(9), 0xFF, (ID_CLASS)ID_OPTION_BACK, 13, 4, 0);

            ID_UNIT* back = IdSys.unitPtr(0, (ID_CLASS)ID_OPTION_BACK);
            HERMITE_1_PTR* path = back->field_0x1a8;

            IdSys.setTime(back, path->point[path->num - 1].time);
            IdSys.kill(0xFF, (ID_CLASS)ID_OPTION);
            IdSys.set((_ID_FILE_HEADER*)OptData(11), 0xFF, (ID_CLASS)ID_OPTION, 13, 3, 0);
            opt->step = 0;
        }
        break;
    case 3:
        if (SndEndCheck(retry_se)) {
            if (pG->field_0x00 == 1) {
                SYS_ON(SYSTEM_FLAG_05);
            } else {
                SYS_ON(SYSTEM_FLAG_10);
            }
        }
        break;
    }
    return 0;
}

static int vib_time = 10;
static int vib_power = 255;
static int controller_mes_x = 100;
static int controller_mes_y = 245;
static int controller_mes_y_fr = -16;

/* The switches of the lines that are not chosen show again what is set */
static inline void resetController(OptionScreen* opt)
{
    if (opt->line != 0) {
        if (Flg_ck(&pSys->field_0x00, SAVE_FLAG_REVERSE)) {
            opt->reverse = 1;
        } else {
            opt->reverse = 0;
        }
    }
    if (opt->line != 1) {
        if (Flg_ck(&pSys->field_0x00, SAVE_FLAG_VIBRATION)) {
            opt->vibration = 1;
        } else {
            opt->vibration = 0;
        }
    }
    if (opt->line != 2) {
        if (Flg_ck(&pSys->field_0x00, SAVE_FLAG_05)) {
            opt->field_0x0e = 1;
        } else {
            opt->field_0x0e = 0;
        }
    }
}

static int controllerMove(OptionScreen* opt)
{
    int old = opt->line;
    ID_UNIT* unit;
    ID_UNIT* cursor;
    ID_UNIT* on;
    ID_UNIT* off;

    if (Key.trg & KEY_CANCEL) {
        if (old == 4) {
            backToTop(opt);
            return 0;
        }
        opt->line = 4;
        optionSe(0x39);
        resetController(opt);
    } else if (Key.trg & KEY_OK) {
        switch (opt->line) {
        case 0:
            if (opt->reverse) {
                Flg_on(&pSys->field_0x00, SAVE_FLAG_REVERSE);
            } else {
                Flg_off(&pSys->field_0x00, SAVE_FLAG_REVERSE);
            }
            break;
        case 1:
            if (opt->vibration) {
                Flg_on(&pSys->field_0x00, SAVE_FLAG_VIBRATION);
                VibSet(vib_time, vib_power, 0, 4);
                SPF_OFF(STOP_FLAG_10);
            } else {
                Flg_off(&pSys->field_0x00, SAVE_FLAG_VIBRATION);
            }
            break;
        case 2:
            if (opt->field_0x0e) {
                Flg_on(&pSys->field_0x00, SAVE_FLAG_05);
            } else {
                Flg_off(&pSys->field_0x00, SAVE_FLAG_05);
            }
            break;
        case 3:
            IdSys.kill(0xFF, (ID_CLASS)ID_OPTION);
            IdSys.set((_ID_FILE_HEADER*)OptData(16), 0xFF, (ID_CLASS)ID_OPTION, 13, 3, 0);
            optionSe(0x36);
            keyTypeInit();
            opt->screen = 2;
            opt->line = 0;
            opt->step = 0;
            return 0;
        case 4:
            backToTop(opt);
            return 0;
        }
        optionSe(0x3A);
    } else {
        switch (opt->line) {
        case 0:
            old = opt->reverse;
            if (Key.trg & KEY_LEFT) {
                opt->reverse = 1;
            }
            if (Key.trg & KEY_RIGHT) {
                opt->reverse = 0;
            }
            if (old != opt->reverse) {
                optionSe(0x35);
                goto disp;
            }
            break;
        case 1:
            old = opt->vibration;
            if (Key.trg & KEY_LEFT) {
                opt->vibration = 1;
            }
            if (Key.trg & KEY_RIGHT) {
                opt->vibration = 0;
            }
            if (old != opt->vibration) {
                optionSe(0x35);
                goto disp;
            }
            break;
        case 2:
            old = opt->field_0x0e;
            if (Key.trg & KEY_LEFT) {
                opt->field_0x0e = 0;
            }
            if (Key.trg & KEY_RIGHT) {
                opt->field_0x0e = 1;
            }
            if (old != opt->field_0x0e) {
                optionSe(0x35);
                goto disp;
            }
            break;
        }
        old = opt->line;
        if (Key.trg & KEY_UP) {
            opt->line--;
        }
        if (Key.trg & KEY_DOWN) {
            opt->line++;
        }
        if (pG->field_0x7eea != 0 && pG->field_0x7eea != 4 && !SYS_CK(SYSTEM_FLAG_13) && !STA_CK(STATUS_FLAG_50)
            && opt->line == 2) {
            if (Key.trg & KEY_UP) {
                opt->line = 1;
            }
            if (Key.trg & KEY_DOWN) {
                opt->line = 3;
            }
        }
        opt->line = CLAMP(opt->line, 0, 4);
        if (old != opt->line) {
            resetController(opt);
            optionSe(0x34);
        }
    }

disp:
    on = NULL;
    off = NULL;
    cursor = IdSys.unitPtr(8, (ID_CLASS)ID_OPTION);
    if (old != opt->line) {
        IdSys.setTime(cursor, 0);
    }
    for (int i = 0; i < 5; i++) {
        u8 id = 0;

        switch (i) {
        case 0:
            id = 2;
            break;
        case 1:
            id = 5;
            break;
        case 2:
            id = 0x11;
            break;
        case 3:
            id = 0x21;
            break;
        case 4:
            id = 9;
            break;
        }
        unit = IdSys.unitPtr(id, (ID_CLASS)ID_OPTION);
        if (opt->line == i) {
            setCursorColor(unit, cursor);
        } else {
            setColor(unit, 0xFF, 0xFF, 0xFF, 0xFF);
        }
        if (pG->field_0x7eea != 0 && pG->field_0x7eea != 4 && !SYS_CK(SYSTEM_FLAG_13) && !STA_CK(STATUS_FLAG_50)
            && i == 2) {
            setColor(unit, 0x40, 0x40, 0x40, 0xFF);
        }
    }

    ID_UNIT* gray = IdSys.unitPtr(0xE, (ID_CLASS)ID_OPTION);

    for (int i = 0; i < 4; i++) {
        switch (i) {
        case 0:
            if (opt->reverse) {
                on = IdSys.unitPtr(3, (ID_CLASS)ID_OPTION);
                off = IdSys.unitPtr(4, (ID_CLASS)ID_OPTION);
            } else {
                off = IdSys.unitPtr(3, (ID_CLASS)ID_OPTION);
                on = IdSys.unitPtr(4, (ID_CLASS)ID_OPTION);
            }
            break;
        case 1:
            if (opt->vibration) {
                on = IdSys.unitPtr(6, (ID_CLASS)ID_OPTION);
                off = IdSys.unitPtr(7, (ID_CLASS)ID_OPTION);
            } else {
                off = IdSys.unitPtr(6, (ID_CLASS)ID_OPTION);
                on = IdSys.unitPtr(7, (ID_CLASS)ID_OPTION);
            }
            break;
        case 2:
            if (opt->field_0x0e) {
                off = IdSys.unitPtr(0x12, (ID_CLASS)ID_OPTION);
                on = IdSys.unitPtr(0x13, (ID_CLASS)ID_OPTION);
            } else {
                on = IdSys.unitPtr(0x12, (ID_CLASS)ID_OPTION);
                off = IdSys.unitPtr(0x13, (ID_CLASS)ID_OPTION);
            }
            break;
        case 3:
            if (opt->key_type) {
                off = IdSys.unitPtr(0x22, (ID_CLASS)ID_OPTION);
                on = IdSys.unitPtr(0x23, (ID_CLASS)ID_OPTION);
            } else {
                on = IdSys.unitPtr(0x22, (ID_CLASS)ID_OPTION);
                off = IdSys.unitPtr(0x23, (ID_CLASS)ID_OPTION);
            }
            break;
        }
        if (i == opt->line && i != 3) {
            setCursorColor(on, cursor);
        } else {
            setColor(on, 0xFF, 0xFF, 0xFF, 0xFF);
        }
        copyColor(off, gray);
    }
    if (Flg_ck(&pSys->field_0x00, SAVE_FLAG_REVERSE)) {
        unitOn(0xA);
        unitOff(0xB);
    } else {
        unitOff(0xA);
        unitOn(0xB);
    }
    if (Flg_ck(&pSys->field_0x00, SAVE_FLAG_VIBRATION)) {
        unitOn(0xC);
        unitOff(0xD);
    } else {
        unitOff(0xC);
        unitOn(0xD);
    }
    if (Flg_ck(&pSys->field_0x00, SAVE_FLAG_05)) {
        unitOff(0x14);
        unitOn(0x15);
    } else {
        unitOn(0x14);
        unitOff(0x15);
    }
    switch (pSys->field_0x0b) {
    case 0:
    default:
        unitOn(0x24);
        unitOff(0x25);
        break;
    case 1:
        unitOff(0x24);
        unitOn(0x25);
        break;
    }

    u8 mes[5] = { 0x9A, 0x9B, 0xA1, 0xB4, 0x95 };

    if (isFrench() && opt->line == 2) {
        cMes.MesSet(mes[opt->line], controller_mes_x, controller_mes_y + controller_mes_y_fr, opt->mes_attr, 0, 0,
                    opt->mes_color);
    } else {
        cMes.MesSet(mes[opt->line], controller_mes_x, controller_mes_y, opt->mes_attr, 0, 0, opt->mes_color);
    }
    return 0;
}

static int bright_base = 64;
static int bright_min = -30;
static int bright_max = 50;
static int screen_mes_x = 100;
static int screen_mes_y = 245;

static int screenMove(OptionScreen* opt)
{
    int old = opt->line;
    ID_UNIT* unit;
    ID_UNIT* cursor;
    ID_UNIT* on;
    ID_UNIT* off;

    if (Key.trg & KEY_CANCEL) {
        if (old == 2) {
            backToTop(opt);
            IdSys.unitPtr(0, (ID_CLASS)ID_OPTION_BACK)->field_0xb2 &= 0xF0;
            return 0;
        }
        opt->line = 2;
        optionSe(0x39);
        if (opt->line != 1) {
            if (Flg_ck(&pSys->field_0x00, SAVE_FLAG_01)) {
                opt->field_0x13 = 1;
            } else {
                opt->field_0x13 = 0;
            }
        }
    } else if (Key.trg & KEY_OK) {
        switch (opt->line) {
        case 0:
            break;
        case 1:
            if (opt->field_0x13) {
                Flg_on(&pSys->field_0x00, SAVE_FLAG_01);
            } else {
                Flg_off(&pSys->field_0x00, SAVE_FLAG_01);
            }
            optionSe(0x36);
            break;
        case 2:
            backToTop(opt);
            IdSys.unitPtr(0, (ID_CLASS)ID_OPTION_BACK)->field_0xb2 &= 0xF0;
            return 0;
        }
    } else {
        switch (opt->line) {
        case 0: {
            u8 bright = pSys->field_0x0a;

            if (Key.rep2 & KEY_LEFT) {
                pSys->field_0x0a--;
            }
            if (Key.rep2 & KEY_RIGHT) {
                pSys->field_0x0a++;
            }
            pSys->field_0x0a = CLAMP(pSys->field_0x0a, bright_base + bright_min, bright_base + bright_max);
            if (bright != pSys->field_0x0a) {
                optionSe(0x3B);
            }
            break;
        }
        case 1:
            old = opt->field_0x13;
            if (Key.trg & KEY_LEFT) {
                opt->field_0x13 = 1;
            }
            if (Key.trg & KEY_RIGHT) {
                opt->field_0x13 = 0;
            }
            if (old != opt->field_0x13) {
                optionSe(0x35);
                goto disp;
            }
            break;
        case 2:
            break;
        }
        old = opt->line;
        if (Key.trg & KEY_UP) {
            opt->line--;
        }
        if (Key.trg & KEY_DOWN) {
            opt->line++;
        }
        opt->line = CLAMP(opt->line, 0, 2);
        if (old != opt->line) {
            if (opt->line != 1) {
                if (Flg_ck(&pSys->field_0x00, SAVE_FLAG_01)) {
                    opt->field_0x13 = 1;
                } else {
                    opt->field_0x13 = 0;
                }
            }
            optionSe(0x34);
        }
    }

disp:
    int bright = pSys->field_0x0a - bright_base;

    cursor = IdSys.unitPtr(8, (ID_CLASS)ID_OPTION);
    if (old != opt->line) {
        IdSys.setTime(cursor, 0);
    }

    int num = (int)ABSF(bright);

    if (bright == 0) {
        unitOff(4);
        unitOff(5);
    } else if (bright > 0) {
        unitOff(4);
        unitOn(5);
    } else if (bright < 0) {
        unitOn(4);
        unitOff(5);
    }
    for (int i = 0; i < 2; i++) {
        unit = IdSys.unitPtr(i + 4, (ID_CLASS)ID_OPTION);
        if (opt->line == 0) {
            setCursorColor(unit, cursor);
        } else {
            setColor(unit, 0xFF, 0xFF, 0xFF, 0xFF);
        }
    }
    for (int i = 0; i < 2; i++) {
        int digit = num % 10;

        num /= 10;
        unit = IdSys.unitPtr(3 - i, (ID_CLASS)ID_OPTION);
        unit->field_0xb3 |= 2;
        unit->field_0xa2 = digit;
        if (opt->line == 0) {
            setCursorColor(unit, cursor);
        } else {
            setColor(unit, 0xFF, 0xFF, 0xFF, 0xFF);
        }
    }

    /* The knob between the two ends */
    {
        Vec from = IdSys.unitPtr(9, (ID_CLASS)ID_OPTION)->field_0xc0;
        Vec to = IdSys.unitPtr(0x10, (ID_CLASS)ID_OPTION)->field_0xc0;
        Vec dir;
        f32 rate = (f32)(pSys->field_0x0a - (bright_base + bright_min)) / (f32)(bright_max - bright_min);

        PSVECSubtract(&to, &from, &dir);
        PSVECScale(&dir, &dir, rate);
        PSVECAdd(&from, &dir, &IdSys.unitPtr(1, (ID_CLASS)ID_OPTION)->field_0xc0);
    }
    for (int i = 0; i < 3; i++) {
        u8 id[3] = { 0xF0, 0xF1, 6 };

        unit = IdSys.unitPtr(id[i], (ID_CLASS)ID_OPTION);
        if (i == opt->line) {
            setCursorColor(unit, cursor);
        } else {
            setColor(unit, 0xFF, 0xFF, 0xFF, 0xFF);
        }
    }
    if (opt->field_0x13) {
        off = IdSys.unitPtr(0xF3, (ID_CLASS)ID_OPTION);
        on = IdSys.unitPtr(0xF2, (ID_CLASS)ID_OPTION);
    } else {
        on = IdSys.unitPtr(0xF3, (ID_CLASS)ID_OPTION);
        off = IdSys.unitPtr(0xF2, (ID_CLASS)ID_OPTION);
    }
    if (opt->line == 1) {
        setCursorColor(on, cursor);
    } else {
        setColor(on, 0xFF, 0xFF, 0xFF, 0xFF);
    }
    copyColor(off, IdSys.unitPtr(0xE, (ID_CLASS)ID_OPTION));
    if (Flg_ck(&pSys->field_0x00, SAVE_FLAG_01)) {
        unitOff(0xF5);
        unitOn(0xF4);
    } else {
        unitOn(0xF5);
        unitOff(0xF4);
    }

    u8 mes[3] = { 0x9C, 0xB5, 0x95 };

    cMes.MesSet(mes[opt->line], screen_mes_x, screen_mes_y, opt->mes_attr, 0, 0, opt->mes_color);
    return 0;
}

static int sound_mes_x = 100;
static int sound_mes_y = 245;

static int soundMove(OptionScreen* opt)
{
    int old = opt->line;
    int i;
    ID_UNIT* unit;
    ID_UNIT* cursor;
    ID_UNIT* gray;

    if (Key.trg & KEY_CANCEL) {
        if (old == 3) {
            backToTop(opt);
            return 0;
        }
        opt->line = 3;
        optionSe(0x39);
    } else if (Key.trg & KEY_OK) {
        switch (opt->line) {
        case 0:
            SndSetOutputMode(1, 0);
            break;
        case 1:
            SndSetOutputMode(0, 0);
            break;
        case 2:
            SndSetOutputMode(2, 0);
            break;
        case 3:
            backToTop(opt);
            return 0;
        }
        if (opt->line != 3) {
            opt->sound = opt->line;
        }
        optionSe(0x3A);
    } else {
        old = opt->line;
        if (Key.trg & KEY_UP) {
            opt->line--;
        }
        if (Key.trg & KEY_DOWN) {
            opt->line++;
        }
        opt->line = CLAMP(opt->line, 0, 3);
        if (old != opt->line) {
            optionSe(0x34);
        }
    }

    cursor = IdSys.unitPtr(8, (ID_CLASS)ID_OPTION);
    gray = IdSys.unitPtr(0xE, (ID_CLASS)ID_OPTION);
    if (old != opt->line) {
        IdSys.setTime(cursor, 0);
    }
    for (i = 0; i < 4; i++) {
        unit = IdSys.unitPtr(i + 2, (ID_CLASS)ID_OPTION);
        if (opt->line == i) {
            setCursorColor(unit, cursor);
        } else if (i == 3 || i == opt->sound) {
            setColor(unit, 0xFF, 0xFF, 0xFF, 0xFF);
        } else {
            copyColor(unit, gray);
        }
    }
    unitOff(0xA);
    unitOff(0xB);
    unitOff(0xC);
    switch (pSys->field_0x0c) {
    case 0:
        unit = IdSys.unitPtr(0xB, (ID_CLASS)ID_OPTION);
        break;
    case 2:
        unit = IdSys.unitPtr(0xC, (ID_CLASS)ID_OPTION);
        break;
    case 1:
    default:
        unit = IdSys.unitPtr(0xA, (ID_CLASS)ID_OPTION);
        break;
    }
    unit->field_0x00 |= 8;

    u8 mes[4] = { 0x9D, 0x9D, 0x9D, 0x95 };

    cMes.MesSet(mes[opt->line], sound_mes_x, sound_mes_y, opt->mes_attr, 0, 0, opt->mes_color);
    return 0;
}

/* The picture of the controller turns to the type that is set, here at once */
static void keyTypeInit()
{
    ID_UNIT* unit[3];

    unit[0] = IdSys.unitPtr(0x20, (ID_CLASS)ID_OPTION);
    unit[1] = IdSys.unitPtr(0x23, (ID_CLASS)ID_OPTION);
    unit[2] = IdSys.unitPtr(0x24, (ID_CLASS)ID_OPTION);
    for (int i = 0; i < 3; i++) {
        switch (pSys->field_0x0b) {
        case 0:
        default:
            IdSys.setTime(unit[i], 0);
            unit[i]->field_0xb2 |= 0xF;
            break;
        case 1:
            IdSys.setTime(unit[i], 12);
            unit[i]->field_0xb2 &= 0xF0;
            break;
        }
    }
}

static void keyTypeChange()
{
    ID_UNIT* unit[3];

    unit[0] = IdSys.unitPtr(0x20, (ID_CLASS)ID_OPTION);
    unit[1] = IdSys.unitPtr(0x23, (ID_CLASS)ID_OPTION);
    unit[2] = IdSys.unitPtr(0x24, (ID_CLASS)ID_OPTION);
    for (int i = 0; i < 3; i++) {
        switch (pSys->field_0x0b) {
        case 0:
        default:
            unit[i]->field_0xb2 |= 0xF;
            break;
        case 1:
            unit[i]->field_0xb2 &= 0xF0;
            break;
        }
    }
}

static int keyTypeMove(OptionScreen* opt)
{
    int old = opt->line;
    int i;
    ID_UNIT* unit;
    ID_UNIT* cursor;
    ID_UNIT* on;
    ID_UNIT* off;

    if (Key.trg & KEY_CANCEL) {
        if (old == 1) {
            IdSys.kill(0xFF, (ID_CLASS)ID_OPTION);
            IdSys.set((_ID_FILE_HEADER*)OptData(12), 0xFF, (ID_CLASS)ID_OPTION, 13, 3, 0);
            opt->screen = 1;
            opt->line = 3;
            optionSe(0x39);
            return 0;
        }
        opt->line = 1;
        optionSe(0x39);
    } else if ((Key.trg & KEY_OK) && opt->line == 1) {
        IdSys.kill(0xFF, (ID_CLASS)ID_OPTION);
        IdSys.set((_ID_FILE_HEADER*)OptData(12), 0xFF, (ID_CLASS)ID_OPTION, 13, 3, 0);
        opt->screen = 1;
        opt->line = 3;
        optionSe(0x39);
        return 0;
    } else {
        if (opt->line == 0) {
            old = opt->key_type;
            if (Key.trg & KEY_LEFT) {
                opt->key_type = 0;
            }
            if (Key.trg & KEY_RIGHT) {
                opt->key_type = 1;
            }
            if (old != opt->key_type) {
                switch (opt->key_type) {
                case 0:
                default:
                    pSys->field_0x0b = 0;
                    break;
                case 1:
                    pSys->field_0x0b = 1;
                    break;
                }
                keyTypeChange();
                optionSe(0x35);
                goto disp;
            }
        }
        old = opt->line;
        if (Key.trg & KEY_UP) {
            opt->line--;
        }
        if (Key.trg & KEY_DOWN) {
            opt->line++;
        }
        opt->line = CLAMP(opt->line, 0, 1);
        if (old != opt->line) {
            optionSe(0x34);
        }
    }

disp:
    cursor = IdSys.unitPtr(8, (ID_CLASS)ID_OPTION);
    if (old != opt->line) {
        IdSys.setTime(cursor, 0);
    }
    for (i = 0; i < 2; i++) {
        unit = IdSys.unitPtr(i + 0x15, (ID_CLASS)ID_OPTION);
        if (opt->line == i) {
            setCursorColor(unit, cursor);
        } else {
            setColor(unit, 0xFF, 0xFF, 0xFF, 0xFF);
        }
        if (pG->field_0x7eea != 0 && pG->field_0x7eea != 4 && i == 2) {
            setColor(unit, 0x40, 0x40, 0x40, 0xFF);
        }
    }

    ID_UNIT* gray = IdSys.unitPtr(0xE, (ID_CLASS)ID_OPTION);

    if (opt->key_type) {
        on = IdSys.unitPtr(0x12, (ID_CLASS)ID_OPTION);
        off = IdSys.unitPtr(0x11, (ID_CLASS)ID_OPTION);
    } else {
        off = IdSys.unitPtr(0x12, (ID_CLASS)ID_OPTION);
        on = IdSys.unitPtr(0x11, (ID_CLASS)ID_OPTION);
    }
    if (opt->line == 0) {
        setCursorColor(on, cursor);
    } else {
        setColor(on, 0xFF, 0xFF, 0xFF, 0xFF);
    }
    copyColor(off, gray);
    switch (pSys->field_0x0b) {
    case 0:
    default:
        unitOff(0x14);
        unitOn(0x13);
        break;
    case 1:
        unitOn(0x14);
        unitOff(0x13);
        break;
    }
    return 0;
}

/* A number, one unit for each digit; id is the last digit, the others follow to one side. zero: not in front */
static void dispNumber(int num, int keta, int zero, u8 id, ID_CLASS cls, int left)
{
    char digit[16];
    int on;

    for (int i = 0; i < keta; i++) {
        digit[i] = num % 10;
        num /= 10;
    }
    on = zero != 1;
    for (int i = keta - 1; i >= 0; i--) {
        ID_UNIT* unit;

        if (left == 0) {
            unit = IdSys.unitPtr(id + i, cls);
        } else {
            unit = IdSys.unitPtr(id - i, cls);
        }

        if (!on && digit[i] == 0 && i != 0) {
            unit->field_0x00 &= ~8;
        } else {
            on = 1;
            unit->field_0x00 |= 8;
            unit->field_0xb3 |= 2;
            unit->field_0xa2 = digit[i];
        }
    }
}

void GameResult::init(u32* file)
{
    data = file;
    IdTexRelease((TEX_OWNER)4);
    IdSys.roomInit();
    IdTexDataLoad(DataAdr(data, 4), (TEX_OWNER)7);
    IdSys.set((_ID_FILE_HEADER*)DataAdr(data, 5), 0xFF, (ID_CLASS)ID_RESULT, 13, 6, 0);
    field_0x04[0] = 0;
    field_0x04[1] = 0;
    field_0x04[2] = 0;
    field_0x04[3] = 0;
    time = 0;
}

static u32 result_time = 255;

int GameResult::move()
{
    ID_UNIT* unit;
    int ratio;
    u32 hour, minute, sec;

    if (pG->shot_cnt_all != 0) {
        ratio = (int)((f32)pG->hit_cnt_all * 100.0f / (f32)pG->shot_cnt_all + 0.5f);
    } else {
        ratio = 0;
    }
    dispNumber(ratio, 3, 1, 1, (ID_CLASS)ID_RESULT, 0);
    dispNumber(pG->kill_cnt_all, 4, 1, 0x11, (ID_CLASS)ID_RESULT, 0);
    int cnt = pG->continue_cnt_all;
    if (cnt >= 999) {
        cnt = 999;
    }
    dispNumber(cnt, 3, 1, 0x21, (ID_CLASS)ID_RESULT, 0);
    SecToTime(pG->game_time, &hour, &minute, &sec);
    dispNumber(hour, 2, 0, 0x35, (ID_CLASS)ID_RESULT, 0);
    dispNumber(minute, 2, 0, 0x33, (ID_CLASS)ID_RESULT, 0);
    dispNumber(sec, 2, 0, 0x31, (ID_CLASS)ID_RESULT, 0);
    unit = IdSys.unitPtr(0x30, (ID_CLASS)ID_RESULT);
    unit->field_0x00 |= 8;
    unit->field_0xb3 |= 2;
    unit->field_0xa2 = 11;
    unit = IdSys.unitPtr(0, (ID_CLASS)ID_RESULT);
    unit->field_0x00 &= ~8;
    time++;
    if (time > result_time) {
        time = result_time;
        return 1;
    }
    if (Key.trg & KEY_SKIP) {
        time = result_time;
        IdSys.setTime(IdSys.unitPtr(4, (ID_CLASS)ID_RESULT), result_time);
        IdSys.setTime(IdSys.unitPtr(5, (ID_CLASS)ID_RESULT), result_time);
        IdSys.setTime(IdSys.unitPtr(6, (ID_CLASS)ID_RESULT), result_time);
        IdSys.setTime(IdSys.unitPtr(7, (ID_CLASS)ID_RESULT), result_time);
    }
    return 0;
}

void GameResult::quit()
{
    Cckpt.roomInit();
    Cckpt.move();
}

void GameResult::omake_init(u32* file, bool off)
{
    data = file;
    IdTexRelease((TEX_OWNER)4);
    IdSys.roomInit();
    IdTexRelease((TEX_OWNER)7);
    IdTexDataLoad(DataAdr(data, 4), (TEX_OWNER)7);
    IdSys.set((_ID_FILE_HEADER*)DataAdr(data, 6), 0xFF, (ID_CLASS)ID_RESULT, 13, 6, 0);
    if (off == true) {
        IdSys.unitPtr(0x20, (ID_CLASS)ID_RESULT)->field_0x00 &= ~8;
        IdSys.unitPtr(0x21, (ID_CLASS)ID_RESULT)->field_0x00 &= ~8;
    }
    time = 0;
}

static u32 omake_time = 300;

int GameResult::omake_move()
{
    time++;
    if (time > omake_time) {
        time = omake_time;
        return 1;
    }
    if (Key.trg & (KEY_OK | KEY_CANCEL | KEY_SKIP)) {
        time = omake_time;
    }
    return 0;
}

void ChapterEnd::init(u32* file, CHAPTER_NO no)
{
    data = file;
    IdTexRelease((TEX_OWNER)4);
    IdSys.roomInit();
    IdTexDataLoad(DataAdr(data, 4), (TEX_OWNER)7);
    IdSys.set((_ID_FILE_HEADER*)DataAdr(data, 5), 0xFF, (ID_CLASS)ID_RESULT, 13, 6, 0);
    chapter = no;
}

/* The pictures of the signs behind the ten digits */
static u8 percent_ptn = 10;
static u8 minus_ptn = 11;

/* A number of four digits without zeros in front; id0 to id3 are its units from the last digit on */
static inline void dispKill(int cnt, int id0, int id1, int id2, int id3)
{
    int cls = ID_RESULT;
    int keta = 4;
    int num = cnt;
    int digit[4];
    int on;

    for (int i = 0; i < keta; i++) {
        digit[i] = num % 10;
        num /= 10;
    }
    on = 0;
    for (int i = keta - 1; i >= 0; i--) {
        int id;

        switch (i) {
        case 3:
            id = id3;
            break;
        case 2:
            id = id2;
            break;
        case 1:
            id = id1;
            break;
        case 0:
        default:
            id = id0;
            break;
        }

        ID_UNIT* unit = IdSys.unitPtr(id, (ID_CLASS)cls);

        if (!on && digit[i] == 0 && i != 0) {
            unit->field_0x00 &= ~8;
        } else {
            on = 1;
            unit->field_0x00 |= 8;
            unit->field_0xb3 |= 2;
            unit->field_0xa2 = digit[i];
        }
    }
}

int ChapterEnd::move()
{
    int chap, section;
    int next_chap, next_section;
    int ratio;
    int cnt;
    ID_UNIT* unit;

    getChapterSection((CHAPTER_NO)chapter, chap, section);
    unit = IdSys.unitPtr(0, (ID_CLASS)ID_RESULT);
    unit->field_0xb3 |= 2;
    unit->field_0xa2 = chap;
    unit = IdSys.unitPtr(1, (ID_CLASS)ID_RESULT);
    unit->field_0xb3 |= 2;
    unit->field_0xa2 = minus_ptn;
    unit = IdSys.unitPtr(2, (ID_CLASS)ID_RESULT);
    unit->field_0xb3 |= 2;
    unit->field_0xa2 = section;
    unit = IdSys.unitPtr(0x1A, (ID_CLASS)ID_RESULT);
    unit->field_0xb3 |= 2;
    unit->field_0xa2 = section - 1;
    getChapterSection((CHAPTER_NO)(chapter + 1), next_chap, next_section);
    unit = IdSys.unitPtr(3, (ID_CLASS)ID_RESULT);
    unit->field_0xb3 |= 2;
    unit->field_0xa2 = next_chap;
    unit = IdSys.unitPtr(4, (ID_CLASS)ID_RESULT);
    unit->field_0xb3 |= 2;
    unit->field_0xa2 = minus_ptn;
    unit = IdSys.unitPtr(5, (ID_CLASS)ID_RESULT);
    unit->field_0xb3 |= 2;
    unit->field_0xa2 = next_section;
    if (pG->shot_cnt != 0) {
        ratio = (int)((f32)pG->hit_cnt * 100.0f / (f32)pG->shot_cnt + 0.5f);
    } else {
        ratio = 0;
    }
    dispNumber(ratio, 3, 1, 8, (ID_CLASS)ID_RESULT, 1);
    unit = IdSys.unitPtr(9, (ID_CLASS)ID_RESULT);
    unit->field_0xb3 |= 2;
    unit->field_0xa2 = percent_ptn;
    if (pG->shot_cnt_all != 0) {
        ratio = (int)((f32)pG->hit_cnt_all * 100.0f / (f32)pG->shot_cnt_all + 0.5f);
    } else {
        ratio = 0;
    }
    dispNumber(ratio, 3, 1, 0xC, (ID_CLASS)ID_RESULT, 1);
    unit = IdSys.unitPtr(0xD, (ID_CLASS)ID_RESULT);
    unit->field_0xb3 |= 2;
    unit->field_0xa2 = percent_ptn;
    dispKill(pG->kill_cnt, 0x10, 0xF, 0xE, 0x1B);
    dispKill(pG->kill_cnt_all, 0x13, 0x12, 0x11, 0x1C);
    cnt = pG->continue_cnt;
    if (cnt >= 999) {
        cnt = 999;
    }
    dispNumber(cnt, 3, 1, 0x16, (ID_CLASS)ID_RESULT, 1);
    cnt = pG->continue_cnt_all;
    if (cnt >= 999) {
        cnt = 999;
    }
    dispNumber(cnt, 3, 1, 0x19, (ID_CLASS)ID_RESULT, 1);
    return 0;
}

void ChapterEnd::quit()
{
    Cckpt.roomInit();
    Cckpt.move();
}

void ChapterEnd::skip(u32 time)
{
    IdSys.setTime(NULL, time);
}

static char omake_name[] = "SS/___/omk_s0.dat";

void omakeGet::init()
{
    int id;
    u32 addr;

    setLangExt3(omake_name + 3);
    id = DvdReadN(omake_name, 0, 0, 0, 0, DVD_MODE_BLOCK | DVD_MODE_ALLOC, SOURCE_FILE, 0x921);
    Dvd.ReadCheck(id, NULL, NULL, &addr);
    data = (u32*)addr;
    IdTexRelease((TEX_OWNER)4);
    IdSys.roomInit();
    tex = DataAdr(data, 4);
    this->id = (_ID_FILE_HEADER*)DataAdr(data, 5);
    IdTexDataLoad(tex, (TEX_OWNER)7);
    IdSys.set(this->id, 0xFF, (ID_CLASS)ID_RESULT, 13, 6, 0);
    step = 0;
    time = 0;
    field_0x32[0] = 0;
    field_0x32[1] = 0;
    Flg_on(pSys->field_0x04, 13);
}

int omakeGet::move(u32 mes_no)
{
    switch (step) {
    case 0: {
        FadeKillAll();
        FadeIn(2, 10);
        IdSys.set(id, 0xFF, (ID_CLASS)ID_RESULT, 13, 4, 0);
        step++;
        time = 0;

        Message* mes = cMes.getMes(0);
        int y = 336 - mes->field_0x19;

        y -= mes->getLineSpace();
        SceMesSet(mes_no, 0xF1, 1, 100, y - 1);
        break;
    }
    case 1:
        if (!FadeCheck(2)) {
            time++;
            if (time >= 30) {
                step++;
            }
        }
        break;
    case 2:
        if (Key.trg & KEY_OK) {
            cMes.DeleteAll();
            FadeOut(2, 10);
            step++;
        }
        break;
    case 3:
        if (!FadeCheck(2)) {
            return 0;
        }
        break;
    }
    return 1;
}

void omakeGet::quit()
{
    Cckpt.roomInit();
    Cckpt.move();
}

INCLUDE_DATA
