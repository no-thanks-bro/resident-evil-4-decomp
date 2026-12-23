#include "title.h"
#include "vector_at.h"
#include "new.h"
#include "text_max.h"
#include "noname.h"
#include "fade_white.h"
#include "card.h"
#include "debug.h"
#include "dvd.h"
#include "game.h"
#include "global.h"
#include "id_sys.h"
#include "id_tex.h"
#include "item.h"
#include "libc.h"
#include "main.h"
#include "main_mem.h"
#include "main_sub.h"
#include "mercenaries.h"
#include "mes.h"
#include "option.h"
#include "pad.h"
#include "ps2_dealtim2.h"
#include "ps2mtx.h"
#include "ps2scheduler.h"
#include "ps2snd.h"
#include "ps2sofdec.h"
#include "read.h"
#include "vu0math.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/title.cpp"

/* The keys of the menus */
#define KEY_START 0x1000
#define KEY_UP 0x1000000
#define KEY_DOWN 0x2000000
#define KEY_RIGHT 0x4000000
#define KEY_LEFT 0x8000000
#define KEY_CANCEL 0x40000000
#define KEY_OK 0x80000000
#define KEY_SCROLL 0x300000C000ULL /* the keys that move the picture by hand */

enum {
    ID_TITLE = 0x28,
    ID_TITLE_MENU = 0x29,
    ID_EXTRA_STAGE = 0x2A,
    ID_EXTRA = 0x2B,
    ID_TITLE_OPTION = 0x2C,
    ID_TITLE_LOAD = 0x2D
};

/* TITLE_WORK::r_no_0 */
enum {
    TITLE_INIT,
    TITLE_LOAD,
    TITLE_NOP,
    TITLE_LOGO,
    TITLE_WARNING,
    TITLE_MAIN,
    TITLE_EXTRA,
    TITLE_END,
    TITLE_ADA
};

#define DEMO_WAIT 600 /* frames without a key before the film */

/* The state of the title */
struct TITLE_WORK {
    s8 r_no_0;        /* 0x00: the step, and those below it */
    s8 r_no_1;        /* 0x01 */
    s8 r_no_2;        /* 0x02 */
    s8 r_no_3;        /* 0x03 */
    s8 demo_no;       /* 0x04: the film that was shown last */
    s32 se_on;        /* 0x08: the sound of the name of the game is still to come */
    s8 field_0x0c;    /* 0x0C */
    u8 field_0x10[4]; /* 0x10 */
    s32 dvd_id;       /* 0x14: the file that is being read */
    s32 se_id;        /* 0x18: the sound that has to end before the game starts */
    u32* data;        /* 0x1C: the data file, begins with a table of offsets */
    s32 time;         /* 0x20: frames since the first logo */
    s32 num;          /* 0x24: lines of the menu */
    s32 main_line;    /* 0x28: the line that is chosen in each menu */
    s32 level_line;   /* 0x2C */
    s32 lang_line;    /* 0x30 */
    s32 extra_line;   /* 0x34 */
    ID_UNIT* unit[7]; /* 0x38: the lines */
    s32 scroll_key;   /* 0x54: the player moves the picture */
    float speed;      /* 0x58: of the picture */
    s32 field_0x5c;   /* 0x5C */
    u32* extra_data;  /* 0x60: the data file of the extra menu */
    u32 extra_size;   /* 0x64 */
    s8 start_line;    /* 0x68 */
    s8 player;        /* 0x69: the lines in the menu of the mercenaries */
    s8 stage;         /* 0x6A */
    s8 old_r_no_1;    /* 0x6B: where to go on after the extra menu */
    s8 old_r_no_2;    /* 0x6C */
    s8 old_r_no_3;    /* 0x6D */
    s32 old_time;     /* 0x70 */
};

#define TitleData(no) DataAdr(work->data, no)

#define LOOP(x, min, max) ((x) < (min) ? (max) : (max) < (x) ? (min) : (x))
#define CLAMP(x, min, max) ((x) < (min) ? (min) : (x) > (max) ? (max) : (x))

static void titleInit(TITLE_WORK* work);
static void titleLoad(TITLE_WORK* work);
static void titleNop(TITLE_WORK* work);
static void titleLogo(TITLE_WORK* work);
static void titleWarning(TITLE_WORK* work);
static void titleMain(TITLE_WORK* work);
static void titleExtra(TITLE_WORK* work);
static void titleEnd(TITLE_WORK* work);
static void titleAda(TITLE_WORK* work);
static void backInit(TITLE_WORK* work, int time);
static void mainInit(TITLE_WORK* work, int init);
static int mainMove(TITLE_WORK* work);
static void levelInit(TITLE_WORK* work, int init);
static int levelMove(TITLE_WORK* work);
static void levelMesInit(TITLE_WORK* work);
static void levelMesEnd(TITLE_WORK* work);
static void langInit(TITLE_WORK* work, int init);
static int langMove(TITLE_WORK* work);
static void extraInit(TITLE_WORK* work, int init);
static int extraMove(TITLE_WORK* work);
static void scrollInit(TITLE_WORK* work);
static void scrollMove(TITLE_WORK* work);
static void copyColor(int from, int to, ID_CLASS cls);
static void stageLockDisp();
static void stageInit(TITLE_WORK* work);
static int stageMove(TITLE_WORK* work);
static int isExtraNew(u32 no);

static inline int titleSe(u16 no)
{
    return SndCall(0, no, NULL, 0, 0, NULL);
}

static inline int titleVoice(u16 no)
{
    return SndCall(6, no, NULL, 0, 0, NULL);
}

static inline void unitOn(u8 no, int cls)
{
    IdSys.unitPtr(no, (ID_CLASS)cls)->field_0x00 |= 8;
}

static inline void unitOff(u8 no, int cls)
{
    IdSys.unitPtr(no, (ID_CLASS)cls)->field_0x00 &= ~8;
}

/* Only the line that is chosen is lit. */
#define LINE_DISP(line)                              \
    for (int i = 0; i < work->num; i++) {            \
        if (i == work->line) {                       \
            work->unit[i]->field_0x00 |= 8;          \
        } else {                                     \
            work->unit[i]->field_0x00 &= ~8;         \
        }                                            \
    }

/* The light begins from its start when the line changes. */
static inline void lineReset(TITLE_WORK* work)
{
    if (work->num >= 2 && (Key.trg & (KEY_UP | KEY_DOWN))) {
        for (int i = 0; i < work->num; i++) {
            ID_UNIT* unit = work->unit[i];
            unit->field_0xac = 0;
            unit->field_0xa8 = 0;
            unit->field_0xaa = 0;
            unit->field_0xa6 = 0;
        }
    }
}

/* Where the title goes on after the extra menu */
static inline void saveStep(TITLE_WORK* work)
{
    work->old_r_no_1 = work->r_no_1;
    work->old_r_no_2 = work->r_no_2;
    work->old_r_no_3 = work->r_no_3;
    work->old_time = work->time;
}

static inline void loadStep(TITLE_WORK* work)
{
    work->r_no_0 = TITLE_MAIN;
    work->r_no_1 = work->old_r_no_1;
    work->r_no_2 = work->old_r_no_2;
    work->r_no_3 = work->old_r_no_3;
    work->time = work->old_time;
}

/* The times of the logos and the warnings that a key can end */
static int logo_time = 45;
static int warning_time0 = 135;
static int warning_time1 = 245;
static int warning_time2 = 345;

static int demo_wait = 0;

static void (*title_tbl[])(TITLE_WORK*) = {
    titleInit,
    titleLoad,
    titleNop,
    titleLogo,
    titleWarning,
    titleMain,
    titleExtra,
    titleEnd,
    titleAda
};

void Title_task()
{
    pSaveData = GameSave.alloc();
    ItemMgr.init();
    CoreDataRead();
    OptionDataRead();

    TITLE_WORK* work = (TITLE_WORK*)mem_calloc(sizeof(TITLE_WORK), NULL, 0, true, 13, 16);

    while (1) {
        title_tbl[work->r_no_0](work);
        TaskSleep(1);
    }
}

static void titleInit(TITLE_WORK* work)
{
    ScreenReSize(640, 448);
    work->dvd_id = DvdReadN("SS/cmn/title.snd", 0, 0, 0, 0, 0x8000, SOURCE_FILE, 0xBC);
    work->r_no_0 = TITLE_LOAD;
    work->field_0x0c = 0;
    work->r_no_1 = 0;
    work->scroll_key = 0;
    work->speed = 1.5f;
    STA_ON(STATUS_FLAG_50);
    Bg_color_setting(true);
    IdAllocBuffer();
}

/* The picture behind the menus, as it is at this time */
static void backInit(TITLE_WORK* work, int time)
{
    STA_OFF(STATUS_FLAG_72);
    IdSys.kill(0xFF, (ID_CLASS)ID_TITLE);
    if (!Flg_ck(pSys->field_0x04, 0)) {
        IdSys.set((_ID_FILE_HEADER*)TitleData(6), 0xFF, (ID_CLASS)ID_TITLE, 13, 6, 0);
    } else {
        IdSys.set((_ID_FILE_HEADER*)TitleData(7), 0xFF, (ID_CLASS)ID_TITLE, 13, 6, 0);
        scrollInit(work);
    }
    IdSys.setTime(IdSys.unitPtr(0, (ID_CLASS)ID_TITLE), time);
    if (isEnglishUS()) {
        unitOff(0xFD, ID_TITLE);
    }
    if (isEnglishUK()) {
        unitOff(0xFE, ID_TITLE);
    }
}

/* The data file of the title in each language */
static u32 title_file_tbl[] = { 0x8F3, 0x572, 0x572, 0x69C, 0x641, 0x5CD, 0x6F7, 0x572, 0x572 };

/* A file is missing.
   GUESS: the game removed this function; known is only the text of HALT in this place. */
static inline void titleReadError()
{
    HALT(0xF0);
}

static void titleLoad(TITLE_WORK* work)
{
    switch (work->r_no_1) {
    case 0:
        if (CardCheckDone() == 1 && Dvd.ReadCheck(work->dvd_id, NULL, NULL, NULL) == 1) {
            FadeKill(FADE_NO_0);
            systemVISetBlack(0);
            work->r_no_1 = 1;
            if (pRK->field_0x17) {
                STA_ON(STATUS_FLAG_72);
                IdTexRoomInit();
                IdTexDataLoad(DataAdr(pG->field_0x54, 4), (TEX_OWNER)10);
                IdSys.set((_ID_FILE_HEADER*)DataAdr(pG->field_0x54, 15), 0xFF, (ID_CLASS)ID_TITLE_LOAD, 15, 0, 0);
            }
        }
        break;
    case 1:
        work->dvd_id = DvdRead(title_file_tbl[pSys->field_0x08], 0, 0, 0, 0, DVD_MODE_ALLOC, SOURCE_FILE, 0x13B);
        work->r_no_1 = 2;
        break;
    case 2:
        if (Dvd.ReadCheck(work->dvd_id, NULL, NULL, (u32*)&work->data) == 1) {
            pG->field_0x7e04 = 0x20000;
            primInit();
            IdTexRoomInit();
            IdSys.roomInit();
            IdTexDataLoad(TitleData(4), (TEX_OWNER)7);
            work->r_no_1 = 0;
            work->r_no_0 = TITLE_LOGO;
            work->time = 0;
            backInit(work, 0);
            work->field_0x5c = 0;
            work->se_on = 1;
            if (pRK->field_0x17) {
                work->r_no_0 = TITLE_MAIN;
                work->r_no_1 = 0;
                work->time = 0x267;
                backInit(work, 0x267);
                if (SYS_CK(SYSTEM_FLAG_00) || SYS_CK(SYSTEM_FLAG_01)) {
                    work->old_r_no_1 = 12;
                    work->old_r_no_2 = 0;
                    work->old_r_no_3 = 0;
                    work->old_time = work->time;
                    if (SYS_CK(SYSTEM_FLAG_00)) {
                        work->extra_line = 1;
                    }
                    if (SYS_CK(SYSTEM_FLAG_01)) {
                        work->extra_line = 2;
                    }
                    work->r_no_0 = TITLE_EXTRA;
                    work->r_no_1 = 0;
                    work->main_line = 3;
                    FadeOut(0, 0);
                } else if (SYS_CK(SYSTEM_FLAG_13)) {
                    work->old_r_no_1 = 12;
                    work->old_r_no_2 = 0;
                    work->old_r_no_3 = 0;
                    work->old_time = work->time;
                    work->extra_line = 0;
                    work->main_line = 3;
                    work->r_no_0 = TITLE_ADA;
                    work->r_no_1 = 0;
                    FadeOut(0, 0);
                } else if (SYS_CK(SYSTEM_FLAG_08) || SYS_CK(SYSTEM_FLAG_11)) {
                    if (SYS_CK(SYSTEM_FLAG_08)) {
                        work->extra_line = 3;
                    }
                    if (SYS_CK(SYSTEM_FLAG_11)) {
                        work->extra_line = 4;
                    }
                    work->r_no_0 = TITLE_MAIN;
                    work->time = 0x267;
                    work->main_line = 3;
                    work->r_no_1 = 12;
                    extraInit(work, 1);
                }
            }
        }

        CAMERA* cam = &pG->camera;
        C_MTXPerspective(cam->proj, cam->fovy, 4.0f / 3.0f, ZNEAR, ZFAR);
        cam->distance = PSVECDistance(&cam->pos, &cam->target);
        C_MTXLookAt(cam->view, &cam->pos, &cam->up, &cam->target);
        break;
    }
}

static void titleNop(TITLE_WORK* work)
{
}

static void titleLogo(TITLE_WORK* work)
{
    ID_UNIT* unit = IdSys.unitPtr(0, (ID_CLASS)ID_TITLE);

    work->time++;
    switch (work->r_no_1) {
    case 0:
        if (work->time >= 106) {
            work->r_no_0 = TITLE_WARNING;
            work->r_no_1 = 0;
        } else if (work->time > logo_time && work->time < 90 && (Key.trg & KEY_START)) {
            FadeOutWhite(0, 15);
            work->r_no_1 = 1;
        }
        break;
    case 1:
        if (!FadeCheck(0)) {
            FadeKill(FADE_NO_0);
            work->time = 105;
            work->r_no_0 = TITLE_WARNING;
            work->r_no_1 = 0;
            IdSys.setTime(unit, work->time);
        }
        break;
    }
}

static int title_se_time = 400;

static void titleWarning(TITLE_WORK* work)
{
    ID_UNIT* unit = IdSys.unitPtr(0, (ID_CLASS)ID_TITLE);

    work->time++;
    switch (work->r_no_1) {
    case 0:
        if (work->time >= 231) {
            work->r_no_1 = 2;
        } else if (work->time > warning_time0 && work->time < 215 && (Key.trg & KEY_START)) {
            FadeOutWhite(0, 15);
            work->r_no_1 = 1;
        }
        break;
    case 1:
        if (!FadeCheck(0)) {
            FadeKill(FADE_NO_0);
            work->time = 230;
            work->r_no_1 = 2;
            IdSys.setTime(unit, work->time);
        }
        break;
    case 2:
        if (work->time >= 331) {
            work->r_no_1 = 4;
        } else if (work->time > warning_time1 && work->time < 315 && (Key.trg & KEY_START)) {
            FadeOutWhite(0, 15);
            work->r_no_1 = 3;
        }
        break;
    case 3:
        if (!FadeCheck(0)) {
            FadeKill(FADE_NO_0);
            work->time = 330;
            work->r_no_1 = 4;
            IdSys.setTime(unit, work->time);
        }
        break;
    case 4:
        if (work->time >= 586) {
            work->r_no_1 = 6;
        } else if (work->time > warning_time2 && work->time < 570 && (Key.trg & KEY_START)) {
            FadeOutWhite(0, 15);
            work->r_no_1 = 5;
        }
        break;
    case 5:
        if (!FadeCheck(0)) {
            FadeKill(FADE_NO_0);
            work->time = 585;
            work->r_no_1 = 6;
            IdSys.setTime(unit, work->time);
        }
        break;
    case 6:
        if (work->time >= 616) {
            work->r_no_0 = TITLE_MAIN;
            work->r_no_1 = 0;
        }
        break;
    }

    if (work->time > title_se_time && work->se_on == 1) {
        titleVoice(4);
        work->se_on = 0;
    }
}

/* The menu: new game, load, options, and what the player has reached */
static void mainInit(TITLE_WORK* work, int init)
{
    IdSys.kill(0xFF, (ID_CLASS)ID_TITLE_MENU);
    if (palger != 2 && Flg_ck(pSys->field_0x04, 0)) {
        IdSys.set((_ID_FILE_HEADER*)TitleData(9), 0xFF, (ID_CLASS)ID_TITLE_MENU, 13, 5, 0);
        if (isEurope()) {
            work->num = 5;
        } else {
            work->num = 4;
        }
        work->unit[0] = IdSys.unitPtr(1, (ID_CLASS)ID_TITLE_MENU);
        work->unit[1] = IdSys.unitPtr(3, (ID_CLASS)ID_TITLE_MENU);
        work->unit[2] = IdSys.unitPtr(5, (ID_CLASS)ID_TITLE_MENU);
        work->unit[3] = IdSys.unitPtr(7, (ID_CLASS)ID_TITLE_MENU);
        work->unit[4] = IdSys.unitPtr(11, (ID_CLASS)ID_TITLE_MENU);
        if (!isEurope()) {
            unitOff(11, ID_TITLE_MENU);
            unitOff(12, ID_TITLE_MENU);
        }
        if (init) {
            work->main_line = 1;
        }

        ID_UNIT* unit = IdSys.unitPtr(0xFE, (ID_CLASS)ID_TITLE_MENU);
        if (isExtraNew(0) || isExtraNew(1) || isExtraNew(2)) {
            unit->field_0x00 |= 8;
        } else {
            unit->field_0x00 &= ~8;
        }
        unit = IdSys.unitPtr(0xFD, (ID_CLASS)ID_TITLE_MENU);
        if (isExtraNew(3)) {
            unit->field_0x00 |= 8;
        } else {
            unit->field_0x00 &= ~8;
        }
    } else {
        IdSys.set((_ID_FILE_HEADER*)TitleData(8), 0xFF, (ID_CLASS)ID_TITLE_MENU, 13, 5, 0);
        if (isEurope()) {
            work->num = 4;
        } else {
            work->num = 3;
        }
        work->unit[0] = IdSys.unitPtr(1, (ID_CLASS)ID_TITLE_MENU);
        work->unit[1] = IdSys.unitPtr(5, (ID_CLASS)ID_TITLE_MENU);
        work->unit[2] = IdSys.unitPtr(3, (ID_CLASS)ID_TITLE_MENU);
        work->unit[3] = IdSys.unitPtr(11, (ID_CLASS)ID_TITLE_MENU);
        if (!isEurope()) {
            unitOff(11, ID_TITLE_MENU);
            unitOff(12, ID_TITLE_MENU);
        }
        if (init) {
            if (!SYS_CK(SYSTEM_FLAG_1D)) {
                work->main_line = 0;
            } else {
                work->main_line = 1;
            }
        }
    }

    work->speed = 1.5f;
    work->scroll_key = 0;
    LINE_DISP(main_line);
    demo_wait = DEMO_WAIT;
}

/* Returns what was chosen: 1 new game, 2 load, 3 options, 4 the level, 5 the language, 6 the extra menu */
static int mainMove(TITLE_WORK* work)
{
    int ret = 0;

    if (Key.trg & (KEY_OK | KEY_START)) {
        if (palger != 2 && Flg_ck(pSys->field_0x04, 0)) {
            switch (work->main_line) {
            case 0:
                ret = 4;
                break;
            case 1:
                ret = 2;
                break;
            case 2:
                ret = 3;
                break;
            case 3:
                ret = 6;
                break;
            case 4:
                ret = 5;
                break;
            }
        } else if (isJapanese() == true) {
            switch (work->main_line) {
            case 0:
                ret = 4;
                break;
            case 1:
                ret = 2;
                break;
            case 2:
                ret = 3;
                break;
            case 3:
                ret = 5;
                break;
            }
        } else {
            switch (work->main_line) {
            case 0:
                ret = 1;
                break;
            case 1:
                ret = 2;
                break;
            case 2:
                ret = 3;
                break;
            case 3:
                ret = 5;
                break;
            }
        }
        return ret;
    }

    int old = work->main_line;
    if (Key.trg & KEY_UP) {
        work->main_line--;
    }
    if (Key.trg & KEY_DOWN) {
        work->main_line++;
    }
    work->main_line = LOOP(work->main_line, 0, work->num - 1);
    if (old != work->main_line) {
        titleSe(10);
    }
    LINE_DISP(main_line);
    lineReset(work);
    return 0;
}

/* The menu of the levels */
static void levelInit(TITLE_WORK* work, int init)
{
    IdSys.kill(0xFF, (ID_CLASS)ID_TITLE_MENU);
    IdSys.set((_ID_FILE_HEADER*)TitleData(10), 0xFF, (ID_CLASS)ID_TITLE_MENU, 13, 5, 0);

    ID_UNIT* unit = IdSys.unitPtr(0xFE, (ID_CLASS)ID_TITLE_MENU);
    if (isExtraNew(0)) {
        unit->field_0x00 |= 8;
    } else {
        unit->field_0x00 &= ~8;
    }

    if (isJapanese()) {
        work->unit[0] = IdSys.unitPtr(1, (ID_CLASS)ID_TITLE_MENU);
        work->unit[1] = IdSys.unitPtr(3, (ID_CLASS)ID_TITLE_MENU);
        work->unit[2] = IdSys.unitPtr(5, (ID_CLASS)ID_TITLE_MENU);
        unitOff(7, ID_TITLE_MENU);
        unitOff(8, ID_TITLE_MENU);
    } else {
        work->unit[0] = IdSys.unitPtr(1, (ID_CLASS)ID_TITLE_MENU);
        work->unit[1] = IdSys.unitPtr(3, (ID_CLASS)ID_TITLE_MENU);
        work->unit[2] = IdSys.unitPtr(5, (ID_CLASS)ID_TITLE_MENU);
    }

    if (isEnglishUS()) {
        unitOff(5, ID_TITLE_MENU);
        unitOff(6, ID_TITLE_MENU);
        work->num = 2;
        if (init) {
            work->level_line = 1;
        }
    } else {
        if (!Flg_ck(pSys->field_0x04, 1)) {
            unitOff(1, ID_TITLE_MENU);
            unitOff(2, ID_TITLE_MENU);
        }
        work->num = 3;
        if (init) {
            work->level_line = 1;
        }
    }
    LINE_DISP(level_line);
}

/* Returns 1 when a level was chosen. */
static int levelMove(TITLE_WORK* work)
{
    if (Key.trg & (KEY_OK | KEY_START)) {
        if (isJapanese() == true) {
            switch (work->level_line) {
            case 0:
                pG->field_0x7ec5 = 6;
                break;
            case 1:
                pG->field_0x7ec5 = 5;
                break;
            default:
            case 2:
                pG->field_0x7ec5 = 3;
                break;
            }
        } else if (isEnglishUS() == true) {
            if (work->level_line == 0) {
                pG->field_0x7ec5 = 6;
            } else {
                pG->field_0x7ec5 = 5;
            }
        } else {
            switch (work->level_line) {
            default:
                pG->field_0x7ec5 = 5;
                break;
            case 0:
                pG->field_0x7ec5 = 6;
                break;
            case 1:
                pG->field_0x7ec5 = 5;
                break;
            case 2:
                pG->field_0x7ec5 = 3;
                break;
            }
        }
        return 1;
    }

    int old = work->level_line;
    if (Key.trg & KEY_UP) {
        work->level_line--;
    }
    if (Key.trg & KEY_DOWN) {
        work->level_line++;
    }
    if (isJapanese()) {
        if (Flg_ck(pSys->field_0x04, 1)) {
            work->level_line = LOOP(work->level_line, 0, work->num - 1);
        } else {
            work->level_line = LOOP(work->level_line, 1, work->num - 1);
        }
    } else {
        work->level_line = LOOP(work->level_line, 0, work->num - 1);
    }
    if (old != work->level_line) {
        titleSe(10);
    }
    LINE_DISP(level_line);
    lineReset(work);
    return 0;
}

static int level_mes_w = 23;
static int level_mes_h = 25;
static int level_mes_char_space = 0;
static int level_mes_line_space = 27;

/* The question whether this level is right */
static void levelMesInit(TITLE_WORK* work)
{
    int mes_no;

    IdSys.kill(0xFF, (ID_CLASS)ID_TITLE_MENU);
    IdSys.set((_ID_FILE_HEADER*)TitleData(14), 0xFF, (ID_CLASS)ID_TITLE_MENU, 13, 5, 0);
    switch (work->level_line) {
    default:
    case 0:
        mes_no = 0xAA;
        break;
    case 1:
        mes_no = 0xA9;
        break;
    case 2:
        mes_no = 0xA8;
        break;
    }
    MesData.adr[2] = DataAdr(pG->field_0x50, 10);
    MesData.field_0x18[2] = 0;
    cMes.setFontSize(0, level_mes_w, level_mes_h);
    cMes.setCharSpace(0, level_mes_char_space);
    cMes.setLineSpace(0, level_mes_line_space);

    ID_UNIT* unit = IdSys.unitPtr(0, (ID_CLASS)ID_TITLE_MENU);
    int x = (int)((unit->field_0xc0.x + 320.0f) * 0.8f);
    int y = (int)((240.0f - unit->field_0xc0.y) * 0.8f);
    cMes.MesSet(mes_no, x, y - cMes.getMes(0)->getHeight() / 2, 0x20054, 0, 0, 0);
}

static void levelMesEnd(TITLE_WORK* work)
{
    IdSys.kill(0xFF, (ID_CLASS)ID_TITLE_MENU);
    cMes.Delete(0);
}

/* The menu of the languages */
static void langInit(TITLE_WORK* work, int init)
{
    IdSys.kill(0xFF, (ID_CLASS)ID_TITLE_MENU);
    IdSys.set((_ID_FILE_HEADER*)TitleData(15), 0xFF, (ID_CLASS)ID_TITLE_MENU, 13, 5, 0);
    work->unit[0] = IdSys.unitPtr(1, (ID_CLASS)ID_TITLE_MENU);
    work->unit[1] = IdSys.unitPtr(5, (ID_CLASS)ID_TITLE_MENU);
    work->unit[2] = IdSys.unitPtr(3, (ID_CLASS)ID_TITLE_MENU);
    work->unit[3] = IdSys.unitPtr(9, (ID_CLASS)ID_TITLE_MENU);
    work->unit[4] = IdSys.unitPtr(7, (ID_CLASS)ID_TITLE_MENU);
    switch (pSys->field_0x08) {
    case 3:
        work->lang_line = 1;
        break;
    case 4:
        work->lang_line = 2;
        break;
    case 5:
        work->lang_line = 3;
        break;
    case 6:
        work->lang_line = 4;
        break;
    case 2:
    default:
        work->lang_line = 0;
        break;
    }
    work->num = 5;
    LINE_DISP(lang_line);
}

/* Returns 1 when a language was chosen. */
static int langMove(TITLE_WORK* work)
{
    if (Key.trg & (KEY_OK | KEY_START)) {
        switch (work->lang_line) {
        case 1:
            pSys->field_0x08 = 3;
            break;
        case 2:
            pSys->field_0x08 = 4;
            break;
        case 3:
            pSys->field_0x08 = 5;
            break;
        case 4:
            pSys->field_0x08 = 6;
            break;
        case 0:
        default:
            pSys->field_0x08 = 2;
            break;
        }
        return 1;
    }

    int old = work->lang_line;
    if (Key.trg & KEY_UP) {
        work->lang_line--;
    }
    if (Key.trg & KEY_DOWN) {
        work->lang_line++;
    }
    work->lang_line = LOOP(work->lang_line, 0, work->num - 1);
    if (old != work->lang_line) {
        titleSe(10);
    }
    LINE_DISP(lang_line);
    lineReset(work);
    return 0;
}

/* The menu of what comes after the game */
static void extraInit(TITLE_WORK* work, int init)
{
    IdSys.kill(0xFF, (ID_CLASS)ID_TITLE_MENU);
    IdSys.set((_ID_FILE_HEADER*)TitleData(16), 0xFF, (ID_CLASS)ID_TITLE_MENU, 13, 5, 0);
    work->unit[0] = IdSys.unitPtr(1, (ID_CLASS)ID_TITLE_MENU);
    work->unit[1] = IdSys.unitPtr(3, (ID_CLASS)ID_TITLE_MENU);
    work->unit[2] = IdSys.unitPtr(5, (ID_CLASS)ID_TITLE_MENU);
    work->unit[3] = IdSys.unitPtr(7, (ID_CLASS)ID_TITLE_MENU);
    work->unit[4] = IdSys.unitPtr(9, (ID_CLASS)ID_TITLE_MENU);
    work->num = 5;
    if (!Flg_ck(pSys->field_0x04, 15)) {
        unitOff(9, ID_TITLE_MENU);
        unitOff(10, ID_TITLE_MENU);
        work->num = 4;
    }

    ID_UNIT* unit = IdSys.unitPtr(0xFE, (ID_CLASS)ID_TITLE_MENU);
    if (isExtraNew(4)) {
        unit->field_0x00 |= 8;
    } else {
        unit->field_0x00 &= ~8;
    }
    unit = IdSys.unitPtr(0xFD, (ID_CLASS)ID_TITLE_MENU);
    if (isExtraNew(5)) {
        unit->field_0x00 |= 8;
    } else {
        unit->field_0x00 &= ~8;
    }
    unit = IdSys.unitPtr(0xFC, (ID_CLASS)ID_TITLE_MENU);
    if (isExtraNew(6)) {
        unit->field_0x00 |= 8;
    } else {
        unit->field_0x00 &= ~8;
    }
    unit = IdSys.unitPtr(0xFB, (ID_CLASS)ID_TITLE_MENU);
    if (isExtraNew(7) || isExtraNew(8)) {
        unit->field_0x00 |= 8;
    } else {
        unit->field_0x00 &= ~8;
    }
    unit = IdSys.unitPtr(0xFA, (ID_CLASS)ID_TITLE_MENU);
    if (isExtraNew(9)) {
        unit->field_0x00 |= 8;
    } else {
        unit->field_0x00 &= ~8;
    }
    LINE_DISP(extra_line);
}

/* Returns the number of what was chosen, 0 = nothing. */
static int extraMove(TITLE_WORK* work)
{
    if (Key.trg & (KEY_OK | KEY_START)) {
        switch (work->extra_line) {
        case 0:
            return 1;
        case 1:
            return 4;
        case 2:
            return 5;
        case 3:
            return 3;
        case 4:
            return 2;
        }
    }

    int old = work->extra_line;
    if (Key.trg & KEY_UP) {
        work->extra_line--;
    }
    if (Key.trg & KEY_DOWN) {
        work->extra_line++;
    }
    work->extra_line = LOOP(work->extra_line, 0, work->num - 1);
    if (old != work->extra_line) {
        titleSe(10);
    }
    LINE_DISP(extra_line);
    lineReset(work);
    return 0;
}

static void titleMain(TITLE_WORK* work)
{
    pRK->field_0x17 = 1;
    if (!SYS_CK(SYSTEM_FLAG_17) && work->r_no_1 != 5 && Flg_ck(pSys->field_0x04, 0)) {
        scrollMove(work);
    }

    switch (work->r_no_1) {
    case 0:
        mainInit(work, 1);
        work->r_no_1 = 1;
        break;
    case 1:
        switch (mainMove(work)) {
        case 1:
            if (!isJapanese()) {
                work->r_no_1 = 4;
                pG->field_0x7ec5 = 5;
            }
            break;
        case 4:
            levelInit(work, 1);
            work->r_no_1 = 2;
            titleSe(4);
            break;
        case 6:
            extraInit(work, 1);
            work->extra_line = 0;
            work->r_no_1 = 12;
            titleSe(4);
            Flg_on(&pG->field_0x14, 3);
            break;
        case 2:
            work->r_no_1 = 8;
            titleSe(4);
            break;
        case 3:
            IdTexRelease((TEX_OWNER)7);
            IdSys.kill(0xFF, (ID_CLASS)ID_TITLE);
            IdSys.kill(0xFF, (ID_CLASS)ID_TITLE_MENU);
            MesData.adr[2] = DataAdr(pG->field_0x50, 10);
            MesData.field_0x18[2] = 0;
            OptScrn.init(1);
            IdTexDataLoad(DataAdr(pG->field_0x50, 29), (TEX_OWNER)4);
            IdTexDataLoad(TitleData(12), (TEX_OWNER)6);
            IdSys.set((_ID_FILE_HEADER*)TitleData(13), 0xFF, (ID_CLASS)ID_TITLE_OPTION, 13, 5, 0);
            work->r_no_1 = 5;
            work->old_time = work->time;
            titleSe(0x33);
            break;
        case 5:
            langInit(work, 0);
            work->r_no_1 = 10;
            titleSe(4);
            break;
        }

        /* A film when nobody touches the controller */
        if (work->r_no_1 == 1 && !SYS_CK(SYSTEM_FLAG_1C)) {
            if (Key.trg & (KEY_UP | KEY_DOWN)) {
                demo_wait = DEMO_WAIT;
            }
            if (demo_wait > 0) {
                demo_wait--;
                if (demo_wait == 0) {
                    FadeOut(0, 15);
                    work->r_no_1 = 7;
                    work->r_no_2 = 0;
                }
            } else {
                demo_wait = DEMO_WAIT;
            }
        }
        break;
    case 2:
        if (Key.trg & KEY_CANCEL) {
            mainInit(work, 0);
            work->r_no_1 = 1;
            titleSe(5);
        } else if (levelMove(work)) {
            if (isJapanese()) {
                levelMesInit(work);
                work->r_no_1 = 3;
                titleSe(4);
            } else {
                work->r_no_1 = 4;
            }
        }
        break;
    case 3: {
        int back = 0;

        if (Key.trg & KEY_CANCEL) {
            back = 1;
        } else {
            switch (cMes.mes[0].result) {
            case 0:
                break;
            case 1:
                levelMesEnd(work);
                work->r_no_1 = 4;
                break;
            default:
                back = 1;
                break;
            }
        }
        if (back) {
            levelMesEnd(work);
            levelInit(work, 0);
            work->r_no_1 = 2;
            titleSe(5);
        }
        break;
    }
    case 4:
        if (!SYS_CK(SYSTEM_FLAG_17) && !SYS_CK(SYSTEM_FLAG_11) && !SYS_CK(SYSTEM_FLAG_08)) {
            Snd.field_0x90 = 1;
            if (isJapanese() == true) {
                work->se_id = titleVoice(0);
            } else {
                work->se_id = titleVoice(2);
            }
            VibSetData(DataAdr(pG->field_0x50, 7), 0x10, 1);
            FadeOut(0, 90);
        }
        if (SYS_CK(SYSTEM_FLAG_11) || SYS_CK(SYSTEM_FLAG_08)) {
            FadeOut(0, 15);
        }
        work->r_no_0 = TITLE_END;
        break;
    case 5:
        if (OptScrn.move() == 1) {
            IdTexRelease((TEX_OWNER)4);
            IdTexRelease((TEX_OWNER)6);
            IdSys.kill(0xFF, (ID_CLASS)ID_TITLE_OPTION);
            OptScrn.quit();
            IdTexDataLoad(TitleData(4), (TEX_OWNER)7);
            backInit(work, work->time);
            mainInit(work, 1);
            work->r_no_0 = TITLE_MAIN;
            work->r_no_1 = 1;
            work->main_line = 2;
            work->time = work->old_time;
            demo_wait = DEMO_WAIT;
        }
        break;
    case 10:
        if (Key.trg & KEY_CANCEL) {
            mainInit(work, 0);
            work->r_no_1 = 1;
            titleSe(5);
        } else if (langMove(work)) {
            work->r_no_1 = 11;
            titleSe(4);
            FadeOut(0, 15);
            return;
        }
        break;
    case 11:
        if (!FadeCheck(0)) {
            SYS_ON(SYSTEM_FLAG_05);
            return;
        }
        break;
    case 6:
        switch (work->r_no_2) {
        case 0:
            if (!FadeCheck(0)) {
                work->r_no_2++;
            }
            break;
        case 1:
            systemVISetBlack(1);
            FadeKill(FADE_NO_0);
            ScreenReSize(512, 448);
            Sofdec.Initialize("movie/e3_jpn.sfd", 0);
            work->r_no_2++;
            break;
        case 2:
            if (!Sofdec.isPlay()) {
                systemVISetBlack(1);
                ScreenReSize(640, 448);
                systemVISetBlack(0);
                FadeIn(0, 15);
                work->r_no_2++;
            }
            break;
        case 3:
            if (!FadeCheck(0)) {
                work->r_no_1 = 1;
                work->r_no_2 = 0;
            }
            break;
        }
        break;
    case 7:
        switch (work->r_no_2) {
        case 0:
            if (!FadeCheck(0)) {
                work->r_no_2++;
                work->demo_no = !work->demo_no;
            }
            break;
        case 1:
            systemVISetBlack(1);
            FadeKill(FADE_NO_0);
            ScreenReSize(512, 448);
            if (work->demo_no) {
                Sofdec.Initialize("movie/demo1.sfd", 0);
            } else {
                Sofdec.Initialize("movie/demo1.sfd", 0);
            }
            work->r_no_2++;
            break;
        case 2:
            SPF_OFF(STOP_FLAG_00);
            if (!Sofdec.isPlay()) {
                work->r_no_2++;
            } else if (Key.trg & KEY_START) {
                Sofdec.PlayCancel();
            }
            break;
        case 3:
            if (!FadeCheck(0)) {
                work->r_no_1 = 1;
            }
            break;
        }
        break;
    case 8:
        if (CardLoad() == 1) {
            work->r_no_1 = 4;
            SYS_ON(SYSTEM_FLAG_17);
        } else {
            SYS_ON(SYSTEM_FLAG_05);
            return;
        }
        break;
    case 12:
        SYS_OFF(SYSTEM_FLAG_00);
        SYS_OFF(SYSTEM_FLAG_01);
        SYS_OFF(SYSTEM_FLAG_13);
        SYS_OFF(SYSTEM_FLAG_08);
        SYS_OFF(SYSTEM_FLAG_11);
        if (Key.trg & KEY_CANCEL) {
            mainInit(work, 0);
            work->r_no_1 = 1;
            titleSe(5);
        } else {
            int ret = extraMove(work);

            switch (ret) {
            case 4:
            case 5:
                switch (ret) {
                case 4:
                    SYS_ON(SYSTEM_FLAG_00);
                    Flg_on(&pG->field_0x14, 5);
                    break;
                case 5:
                    SYS_ON(SYSTEM_FLAG_01);
                    Flg_on(&pG->field_0x14, 6);
                    break;
                }
                saveStep(work);
                work->r_no_0 = TITLE_EXTRA;
                work->r_no_1 = 0;
                work->player = 0;
                titleSe(4);
                break;
            case 1:
                SYS_ON(SYSTEM_FLAG_13);
                Flg_on(&pG->field_0x14, 4);
                work->r_no_0 = TITLE_ADA;
                saveStep(work);
                work->r_no_1 = 0;
                titleSe(4);
                break;
            case 3:
                SYS_ON(SYSTEM_FLAG_08);
                Flg_on(&pG->field_0x14, 7);
                Flg_on(&pG->field_0x14, 8);
                saveStep(work);
                work->r_no_1 = 4;
                titleSe(4);
                break;
            case 2:
                SYS_ON(SYSTEM_FLAG_11);
                Flg_on(&pG->field_0x14, 9);
                saveStep(work);
                work->r_no_1 = 4;
                titleSe(4);
                break;
            }
        }
        break;
    case 9:
        switch (work->r_no_2) {
        case 0: {
            ID_UNIT* unit = IdSys.unitPtr(0, (ID_CLASS)ID_TITLE);

            if (work->time < 0x267) {
                work->time = 0x2A3;
            }
            IdSys.setTime(unit, work->time);
            work->field_0x5c = 1;
            work->r_no_2++;
        }
        case 1:
            if (Joy[0].trg & 0x1100) {
                work->r_no_0 = TITLE_END;
                if (SYS_CK(SYSTEM_FLAG_00) || SYS_CK(SYSTEM_FLAG_01)) {
                    saveStep(work);
                    work->r_no_0 = TITLE_EXTRA;
                    work->r_no_1 = 0;
                } else {
                    Snd.field_0x90 = 1;
                    if (isJapanese() == true) {
                work->se_id = titleVoice(0);
            } else {
                work->se_id = titleVoice(2);
            }
                    FadeOut(0, 90);
                }
            }
            break;
        }
        break;
    }

    if (work->time > 0xD2F0) {
        work->time = 0xD2F0;
    }
}

/* The picture behind the menu is five pieces wide and goes round. */
static void scrollInit(TITLE_WORK* work)
{
    IdSys.unitPtr(1, (ID_CLASS)ID_TITLE)->field_0xc0.x = 0.0f;
    IdSys.unitPtr(2, (ID_CLASS)ID_TITLE)->field_0xc0.x = 900.0f;
    IdSys.unitPtr(3, (ID_CLASS)ID_TITLE)->field_0xc0.x = -900.0f;
    IdSys.unitPtr(4, (ID_CLASS)ID_TITLE)->field_0xc0.x = -1800.0f;
    IdSys.unitPtr(5, (ID_CLASS)ID_TITLE)->field_0xc0.x = 1800.0f;
    IDSystem::m_wrap_mode = 0;
}

static float scroll_z_max = 170.0f;

static void scrollMove(TITLE_WORK* work)
{
    scrollInit(work);

    ID_UNIT* unit = IdSys.unitPtr(6, (ID_CLASS)ID_TITLE);

    if (!work->scroll_key) {
        unit->field_0xc0.x -= work->speed;
        if (Key.on & KEY_SCROLL) {
            work->scroll_key = 1;
        }
    } else {
        float stick = Key.substick_x;

        if (stick != 0.0f) {
            stick = stick / 59.0f * 3.0f;
            unit->field_0xc0.x -= stick;
            if (ABSF(Key.substick_x) > 3.0f) {
                work->speed = stick;
            }
        } else {
            unit->field_0xc0.x -= work->speed;
        }
        if (Key.on & 0x8000) {
            unit->field_0xc0.z -= 5.0f;
        }
        if (Key.on & 0x4000) {
            unit->field_0xc0.z += 5.0f;
        }
        unit->field_0xc0.z = CLAMP(unit->field_0xc0.z, 0.0f, scroll_z_max);
    }
    if (unit->field_0xc0.x > 1800.0f) {
        unit->field_0xc0.x -= 2700.0f;
    }
    if (unit->field_0xc0.x < -900.0f) {
        unit->field_0xc0.x += 2700.0f;
    }

    /* Only the pieces that can be seen */
    for (int i = 0; i < 5; i++) {
        unit = IdSys.unitPtr(i + 1, (ID_CLASS)ID_TITLE);

        unit->field_0x00 |= 8;
        float x = unit->field_0x90->field_0xc0.x + unit->field_0xc0.x;
        if (x > 780.0f) {
            unit->field_0x00 &= ~8;
        }
        if (x < -780.0f) {
            unit->field_0x00 &= ~8;
        }
    }
}

static void copyColor(int from, int to, ID_CLASS cls)
{
    ID_UNIT* src = IdSys.unitPtr(from, cls);
    ID_UNIT* dst = IdSys.unitPtr(to, cls);

    dst->field_0x130 = src->field_0x130;
    dst->field_0x131 = src->field_0x131;
    dst->field_0x132 = src->field_0x132;
    dst->field_0x133 = src->field_0x133;
    dst->field_0x1a8 = src->field_0x1a8;
}

/* The number in the name is that of the menu. */
static char extra_name[] = "SS/___/omk_tX.dat";
static u32* extra_data = NULL;
static u8 stage_voice_time = 7;
static u32 extra_str_id;

/* The colours of the players say who can be chosen. */
static inline void playerDisp()
{
    if (!Flg_ck(pSys->field_0x04, 4)) {
        copyColor(0xFD, 1, (ID_CLASS)ID_EXTRA_STAGE);
    } else {
        copyColor(0xFC, 1, (ID_CLASS)ID_EXTRA_STAGE);
    }
    if (!Flg_ck(pSys->field_0x04, 6)) {
        copyColor(0xFD, 2, (ID_CLASS)ID_EXTRA_STAGE);
    } else {
        copyColor(0xFC, 2, (ID_CLASS)ID_EXTRA_STAGE);
    }
    if (!Flg_ck(pSys->field_0x04, 5)) {
        copyColor(0xFD, 3, (ID_CLASS)ID_EXTRA_STAGE);
    } else {
        copyColor(0xFC, 3, (ID_CLASS)ID_EXTRA_STAGE);
    }
    if (!Flg_ck(pSys->field_0x04, 7)) {
        copyColor(0xFD, 4, (ID_CLASS)ID_EXTRA_STAGE);
    } else {
        copyColor(0xFC, 4, (ID_CLASS)ID_EXTRA_STAGE);
    }
}

/* Ada's assignment and the mercenaries: start, then who and where */
static void titleExtra(TITLE_WORK* work)
{
    u32 player_flag[] = { 4, 4, 6, 5, 7 };

    switch (work->r_no_1) {
    case 0:
        if (SYS_CK(SYSTEM_FLAG_00)) {
            extra_name[12] = '0';
        } else if (SYS_CK(SYSTEM_FLAG_01)) {
            extra_name[12] = '1';
        }
        setLangExt3(extra_name + 3);
        extra_data = NULL;
        work->dvd_id = DvdReadN(extra_name, 0, 0, 0, 0, DVD_MODE_ALLOC, SOURCE_FILE, 0x99E);
        if (work->dvd_id) {
            FadeOut(0, 0);
            work->r_no_1++;
        }
        break;
    case 1:
        if (Dvd.ReadCheck(work->dvd_id, &work->extra_size, NULL, (u32*)&work->extra_data)) {
            extra_data = work->extra_data;
            work->r_no_1++;
            if (SYS_CK(SYSTEM_FLAG_00)) {
                extra_str_id = SndStrReq(0, 0x3C, 0x80000003, 0, 0, 0.0f);
            } else if (SYS_CK(SYSTEM_FLAG_01)) {
                extra_str_id = SndStrReq(0, 0x37, 0x80000003, 0, 0, 0.0f);
            }
        }
        break;
    case 2:
        if (!FadeCheck(0)) {
            work->r_no_1++;
        }
        break;
    case 3:
        FadeIn(0, 5);
        IdTexDataLoad(DataAdr(extra_data, 4), (TEX_OWNER)6);
        IdSys.kill(0xFF, (ID_CLASS)ID_TITLE);
        IdSys.kill(0xFF, (ID_CLASS)ID_TITLE_MENU);
        IdSys.set((_ID_FILE_HEADER*)DataAdr(extra_data, 5), 0xFF, (ID_CLASS)ID_EXTRA, 13, 5, 0);
        IdSys.set((_ID_FILE_HEADER*)DataAdr(extra_data, 6), 0xFF, (ID_CLASS)ID_EXTRA_STAGE, 13, 4, 0);
        if (SYS_CK(SYSTEM_FLAG_01)) {
            if (!Flg_ck(pSys->field_0x04, 4)) {
                unitOff(4, ID_EXTRA);
            }
            if (!Flg_ck(pSys->field_0x04, 6)) {
                unitOff(1, ID_EXTRA);
            }
            if (!Flg_ck(pSys->field_0x04, 5)) {
                unitOff(2, ID_EXTRA);
            }
            if (!Flg_ck(pSys->field_0x04, 7)) {
                unitOff(3, ID_EXTRA);
            }
        }
        work->start_line = 0;
        work->r_no_1++;
        break;
    case 4:
        if (Key.trg & KEY_CANCEL) {
            FadeOut(0, 5);
            work->r_no_1++;
            titleSe(5);
            SndStrReq(extra_str_id, 4, 200, 0);
        } else if (Key.trg & (KEY_OK | KEY_START)) {
            if (work->start_line == 0) {
                if (SYS_CK(SYSTEM_FLAG_00)) {
                    work->r_no_0 = TITLE_END;
                    FadeOut(0, 90);
                    pG->field_0x7eea = 2;
                    pG->field_0x7eeb = 1;
                    work->se_id = titleVoice(6);
                    SndStrReq(extra_str_id, 4, 200, 0);
                } else if (SYS_CK(SYSTEM_FLAG_01)) {
                    if (!Flg_ck(pSys->field_0x04, 9)) {
                        Flg_on(pSys->field_0x04, 9);
                        for (int i = 0; i < 4; i++) {
                            pSys->merc_point[i] = 0;
                        }
                        for (int i = 0; i < 2; i++) {
                            pSys->merc_flag[i] = 0;
                        }
                    }
                    FadeOut(0, 5);
                    work->player = 0;
                    work->r_no_1 = 6;
                    titleSe(0x3C);
                }
            } else {
                FadeOut(0, 5);
                work->r_no_1++;
                titleSe(5);
                SndStrReq(extra_str_id, 4, 200, 0);
            }
        } else if (Key.trg & (KEY_UP | KEY_DOWN)) {
            s8 old = work->start_line;

            if (Key.trg & KEY_UP) {
                work->start_line--;
            } else {
                work->start_line++;
            }
            work->start_line = CLAMP(work->start_line, 0, 1);
            if (old != work->start_line) {
                titleSe(10);
            }
        }
        if (work->start_line == 0) {
            unitOn(0, ID_EXTRA_STAGE);
            unitOff(1, ID_EXTRA_STAGE);
        } else {
            unitOff(0, ID_EXTRA_STAGE);
            unitOn(1, ID_EXTRA_STAGE);
        }
        break;
    case 5:
        if (!FadeCheck(0)) {
            IdTexRelease((TEX_OWNER)6);
            IdSys.kill(0xFF, (ID_CLASS)ID_EXTRA);
            IdSys.kill(0xFF, (ID_CLASS)ID_EXTRA_STAGE);
            Mem_free(work->extra_data);
            FadeIn(0, 5);
            loadStep(work);
            backInit(work, work->time);
            mainInit(work, 0);
            extraInit(work, 0);
        }
        break;
    case 6:
        if (!FadeCheck(0)) {
            IdTexRelease((TEX_OWNER)6);
            IdSys.kill(0xFF, (ID_CLASS)ID_EXTRA);
            IdSys.kill(0xFF, (ID_CLASS)ID_EXTRA_STAGE);
            work->r_no_1++;
        }
        break;
    case 7:
        FadeIn(0, 5);
        IdTexDataLoad(DataAdr(extra_data, 4), (TEX_OWNER)6);
        IdSys.set((_ID_FILE_HEADER*)DataAdr(extra_data, 7), 0xFF, (ID_CLASS)ID_EXTRA_STAGE, 13, 4, 0);
        for (int i = 0; i < 5; i++) {
            ID_UNIT* unit = IdSys.unitPtr(i, (ID_CLASS)ID_EXTRA_STAGE);
            unit->field_0xa2 = i;
            unit->field_0xb3 |= 2;
        }
        work->r_no_1++;
        playerDisp();
        break;
    case 8: {
        playerDisp();
        if (Key.trg & KEY_CANCEL) {
            FadeOut(0, 5);
            work->r_no_1++;
            titleSe(5);
        } else if (Key.trg & (KEY_OK | KEY_START)) {
            if (work->player != 0 && !Flg_ck(pSys->field_0x04, player_flag[work->player])) {
                titleSe(5);
                break;
            }
            switch (work->player) {
            case 0:
                pG->field_0x7eea = 0;
                pG->field_0x7eeb = 1;
                break;
            case 1:
                pG->field_0x7eea = 2;
                pG->field_0x7eeb = 0;
                break;
            case 2:
                pG->field_0x7eea = 4;
                pG->field_0x7eeb = 0;
                break;
            case 3:
                pG->field_0x7eea = 3;
                pG->field_0x7eeb = 0;
                break;
            case 4:
                pG->field_0x7eea = 5;
                pG->field_0x7eeb = 0;
                break;
            }
            work->stage = 0;
            work->r_no_1 = 10;
            FadeOut(0, 15);
            titleSe(0x3F);
        } else if (Key.rep & (KEY_LEFT | KEY_RIGHT)) {
            s8 old = work->player;

            if (Key.rep & KEY_LEFT) {
                work->player--;
            } else {
                work->player++;
            }
            work->player = LOOP(work->player, 0, 4);
            if (old != work->player) {
                titleSe(0x3E);
            }
        }

        s8 no = work->player;
        ID_UNIT* unit = IdSys.unitPtr(no, (ID_CLASS)ID_EXTRA_STAGE);
        ID_UNIT* cursor = IdSys.unitPtr(0xFE, (ID_CLASS)ID_EXTRA_STAGE);
        cursor->field_0xc0 = unit->field_0xc0;
        ID_UNIT* name;
        name = IdSys.unitPtr(5, (ID_CLASS)ID_EXTRA_STAGE);
        name->field_0xa2 = no;
        name->field_0xb3 |= 2;
        name = IdSys.unitPtr(6, (ID_CLASS)ID_EXTRA_STAGE);
        name->field_0xa2 = no;
        name->field_0xb3 |= 2;
        if (work->player == 0 || Flg_ck(pSys->field_0x04, player_flag[work->player])) {
            copyColor(0xFC, 5, (ID_CLASS)ID_EXTRA_STAGE);
        } else {
            copyColor(0xFD, 5, (ID_CLASS)ID_EXTRA_STAGE);
            IdSys.unitPtr(6, (ID_CLASS)ID_EXTRA_STAGE)->field_0xa2 = 5;
        }
        break;
    }
    case 9:
        if (!FadeCheck(0)) {
            IdTexRelease((TEX_OWNER)6);
            IdSys.kill(0xFF, (ID_CLASS)ID_EXTRA);
            IdSys.kill(0xFF, (ID_CLASS)ID_EXTRA_STAGE);
            work->r_no_1 = 3;
        }
        break;
    case 10:
        if (!FadeCheck(0)) {
            IdSys.kill(0xFF, (ID_CLASS)ID_EXTRA);
            IdSys.kill(0xFF, (ID_CLASS)ID_EXTRA_STAGE);
            work->r_no_1 = 11;
        }
        break;
    case 11:
        FadeIn(0, 15);
        work->r_no_1 = 12;
        stageInit(work);
        break;
    case 12:
        if (stageMove(work)) {
            work->r_no_1 = 13;
            work->r_no_2 = 0;
        }
        if (Key.trg & KEY_CANCEL) {
            work->r_no_1 = 6;
            titleSe(5);
        }
        break;
    case 13:
        work->r_no_2++;
        if (work->r_no_2 == stage_voice_time) {
            work->se_id = titleVoice(8);
        }
        if (work->r_no_2 > 30) {
            work->r_no_0 = TITLE_END;
            FadeOut(0, 60);
            SndStrReq(extra_str_id, 4, 200, 0);
        }
        break;
    }
}

/* The stages show the players that were won there. */
static void stageLockDisp()
{
    ID_UNIT* unit0 = IdSys.unitPtr(1, (ID_CLASS)ID_EXTRA_STAGE);
    if (!Flg_ck(pSys->field_0x04, 4)) {
        unit0->field_0x00 &= ~8;
    } else {
        unit0->field_0x00 |= 8;
    }
    unit0->field_0xa2 = 0;
    unit0->field_0xb3 |= 2;

    ID_UNIT* unit1 = IdSys.unitPtr(2, (ID_CLASS)ID_EXTRA_STAGE);
    if (!Flg_ck(pSys->field_0x04, 6)) {
        unit1->field_0x00 &= ~8;
    } else {
        unit1->field_0x00 |= 8;
    }
    unit1->field_0xa2 = 1;
    unit1->field_0xb3 |= 2;

    ID_UNIT* unit2 = IdSys.unitPtr(3, (ID_CLASS)ID_EXTRA_STAGE);
    if (!Flg_ck(pSys->field_0x04, 5)) {
        unit2->field_0x00 &= ~8;
    } else {
        unit2->field_0x00 |= 8;
    }
    unit2->field_0xa2 = 2;
    unit2->field_0xb3 |= 2;

    ID_UNIT* unit3 = IdSys.unitPtr(4, (ID_CLASS)ID_EXTRA_STAGE);
    if (!Flg_ck(pSys->field_0x04, 7)) {
        unit3->field_0x00 &= ~8;
    } else {
        unit3->field_0x00 |= 8;
    }
    unit3->field_0xa2 = 3;
    unit3->field_0xb3 |= 2;
}

static void stageInit(TITLE_WORK* work)
{
    u32* data = work->extra_data;

    IdSys.kill(0xFF, (ID_CLASS)ID_EXTRA_STAGE);
    IdSys.set((_ID_FILE_HEADER*)DataAdr(data, 8), 0xFF, (ID_CLASS)ID_EXTRA_STAGE, 13, 4, 0);
    work->stage = 0;
    stageLockDisp();
}

/* Returns 1 when a stage was chosen. */
static int stageMove(TITLE_WORK* work)
{
    MercSysSaveWork save;
    ID_UNIT* unit;
    int ret = 0;

    if (Key.trg & KEY_CANCEL) {
    } else if (Key.trg & (KEY_OK | KEY_START)) {
        ret = 1;
    } else if (Key.rep & (KEY_UP | KEY_DOWN | KEY_LEFT | KEY_RIGHT)) {
        s8 old = work->stage;

        if (Key.rep & KEY_UP) {
            if (work->stage >= 2) {
                work->stage -= 2;
            }
        } else if (Key.rep & KEY_DOWN) {
            if (work->stage < 2) {
                work->stage += 2;
            }
        } else if (Key.rep & KEY_LEFT) {
            if (work->stage % 2) {
                work->stage--;
            }
        } else if (Key.rep & KEY_RIGHT) {
            if (work->stage % 2 == 0) {
                work->stage++;
            }
        }
        work->stage = LOOP(work->stage, 0, 3);
        if (old != work->stage) {
            titleSe(0x3E);
        }
    }

    for (int i = 0; i < 4; i++) {
        unit = IdSys.unitPtr(i + 0x11, (ID_CLASS)ID_EXTRA_STAGE);
        unit->field_0xa2 = i;
        unit->field_0xb3 |= 2;
    }
    for (int i = 0; i < 4; i++) {
        unit = IdSys.unitPtr(i + 0x21, (ID_CLASS)ID_EXTRA_STAGE);
        if (work->stage == i) {
            unit->field_0x00 &= ~8;
        } else {
            unit->field_0x00 |= 8;
        }
    }
    unitOff(0x31, ID_EXTRA_STAGE);
    unitOff(0x32, ID_EXTRA_STAGE);
    unitOff(0x33, ID_EXTRA_STAGE);
    unitOff(0x34, ID_EXTRA_STAGE);
    if (ret == 1) {
        ID_UNIT* unit = IdSys.unitPtr(work->stage + 0x31, (ID_CLASS)ID_EXTRA_STAGE);
        unit->field_0x00 |= 8;
        IdSys.setTime(unit, 0);
    }
    stageLockDisp();

    /* What this player has reached in each stage */
    MercSysGetSaveWork(&save);

    int player = 0;
    u8 type = pG->field_0x7eea;
    if (type == 0) {
        player = 0;
    }
    if (type == 2) {
        player = 1;
    }
    if (type == 4) {
        player = 2;
    }
    if (type == 3) {
        player = 3;
    }
    if (type == 5) {
        player = 4;
    }
    for (int i = 0; i < 4; i++) {
        int rank = save.rank[player][i];

        if (rank == 0) {
            unitOff(i * 16 + 0x40, ID_EXTRA_STAGE);
        } else {
            unitOn(i * 16 + 0x40, ID_EXTRA_STAGE);
        }
        for (int j = 0; j < 5; j++) {
            if (j < rank) {
                unitOn(i * 16 + 0x41 + j, ID_EXTRA_STAGE);
            } else {
                unitOff(i * 16 + 0x41 + j, ID_EXTRA_STAGE);
            }
        }
        if (save.best[i].point == 0) {
            for (int j = 0; j < 8; j++) {
                unitOff(i * 16 + 0x80 + j, ID_EXTRA_STAGE);
            }
        } else {
            ID_UNIT* unit = IdSys.unitPtr(i * 16 + 0x88, (ID_CLASS)ID_EXTRA_STAGE);
            unit->field_0x00 |= 8;
            unit->field_0xb3 |= 2;
            IdSetNum(&IdSys, i * 16 + 0x81, (ID_CLASS)ID_EXTRA_STAGE, save.best[i].point, 9999999, 7, 0);
        }
    }
    return ret;
}

static inline void setStart(u16 room, float x, float y, float z, float ang)
{
    pG->room_no = room;
    pG->field_0x7ed1 = 0;
    pG->field_0x7ed0 = 0;
    pG->start_pos.x = x;
    pG->start_pos.y = y;
    pG->start_pos.z = z;
    pG->start_ang = ang;
}

/* The title is over: where the game begins */
static void titleEnd(TITLE_WORK* work)
{
    if (!SYS_CK(SYSTEM_FLAG_00) && !SYS_CK(SYSTEM_FLAG_13) && !SYS_CK(SYSTEM_FLAG_01)) {
        pG->field_0x7eea = 0;
        pG->field_0x7eed = 0;
    }
    if (pG->field_0x7ec5 >= 4) {
        pG->field_0x7ec9 = 1;
    } else {
        pG->field_0x7ec9 = 0;
    }
    DBG_OFF(DEBUG_FLAG_6A);
    if (!SYS_CK(SYSTEM_FLAG_17)) {
        SYS_ON(SYSTEM_FLAG_12);
    }
    pG->room_no_old = 0xFFF;
    pG->em_list_no = -1;
    if (SYS_CK(SYSTEM_FLAG_00)) {
        setStart(0x405, 28450.0f, -16798.0f, -40000.0f, -2.49f);
    } else if (SYS_CK(SYSTEM_FLAG_01)) {
        switch (work->stage) {
        case 0:
            setStart(0x400, -12400.0f, 2576.0f, 31080.0f, 2.486f);
            break;
        case 1:
            setStart(0x402, 21035.0f, 3065.0f, -26370.0f, -1.53f);
            break;
        case 2:
            setStart(0x403, 31558.0f, 8314.0f, 38823.0f, 2.345f);
            break;
        case 3:
            setStart(0x404, -640.0f, 0.0f, -15890.0f, 3.13f);
            break;
        }
    } else if (SYS_CK(SYSTEM_FLAG_13)) {
        setStart(0x500, 26161.0f, 1111.0f, 1115.0f, -1.82f);
    } else if (SYS_CK(SYSTEM_FLAG_11) || SYS_CK(SYSTEM_FLAG_08)) {
        pG->room_no = 0x51F;
        pG->field_0x7ed1 = 0;
        pG->field_0x7ed0 = 0;
    } else {
        pG->start_pos = pG->next_pos;
        pG->start_ang = pG->next_ang;
        pG->room_no = pG->next_room_no;
        pG->field_0x7ed0 = pG->field_0x22;
    }

    if (SYS_CK(SYSTEM_FLAG_00) || SYS_CK(SYSTEM_FLAG_01) || SYS_CK(SYSTEM_FLAG_13) || SYS_CK(SYSTEM_FLAG_08)
        || SYS_CK(SYSTEM_FLAG_11)) {
        while (FadeCheck(0)) {
            TaskSleep(1);
        }
    } else if (work->se_id) {
        while (!SndEndCheck(work->se_id)) {
            TaskSleep(1);
        }
    }

    IdTexRelease((TEX_OWNER)7);
    IdTexRelease((TEX_OWNER)6);
    IdSys.roomInit();
    primFree();
    if (work->data) {
        Mem_free(work->data);
        work->data = NULL;
    }
    if (SYS_CK(SYSTEM_FLAG_00) || SYS_CK(SYSTEM_FLAG_01) || SYS_CK(SYSTEM_FLAG_13)) {
        Mem_free(work->extra_data);
    }
    STA_OFF(STATUS_FLAG_50);
    IdFreeBuffer();
    Mem_free(work);
    systemVISetBlack(1);
    ScreenReSize(512, 448);
    Bg_color_setting(false);
    TaskChain((void*)GameTask, NULL);
}

static char ada_name[] = "SS/___/ada_ttl.dat";
static u32* ada_data = NULL;
static u32 ada_time = 0;
static u32 ada_str_id;

/* The story of Ada: start, load or back */
static void titleAda(TITLE_WORK* work)
{
    s8 line_unit[] = { 1, 3, 5 };

    switch (work->r_no_1) {
    case 0:
        setLangExt3(ada_name + 3);
        ada_data = NULL;
        work->dvd_id = DvdReadN(ada_name, 0, 0, 0, 0, DVD_MODE_ALLOC, SOURCE_FILE, 0xF1F);
        if (work->dvd_id) {
            FadeOut(0, 0);
            work->r_no_1++;
        }
        break;
    case 1:
        if (Dvd.ReadCheck(work->dvd_id, &work->extra_size, NULL, (u32*)&work->extra_data)) {
            ada_data = work->extra_data;
            work->r_no_1++;
            ada_str_id = SndStrReq(0, 0x43, 0x80000003, 0, 0, 0.0f);
        }
        break;
    case 2:
        if (!FadeCheck(0)) {
            work->r_no_1++;
        }
        break;
    case 3:
        FadeIn(0, 5);
        IdTexDataLoad(DataAdr(ada_data, 4), (TEX_OWNER)6);
        IdSys.kill(0xFF, (ID_CLASS)ID_TITLE);
        IdSys.kill(0xFF, (ID_CLASS)ID_TITLE_MENU);
        IdSys.set((_ID_FILE_HEADER*)DataAdr(ada_data, 5), 0xFF, (ID_CLASS)ID_EXTRA, 13, 5, 0);
        work->r_no_1++;
        work->start_line = 0;
        ada_time = 0;
        break;
    case 4:
        ada_time++;
        for (int i = 0; i < 3; i++) {
            unitOff(line_unit[i], ID_EXTRA);
        }
        if (ada_time > 120) {
            work->r_no_1++;
        } else if (Key.trg & KEY_START) {
            IdSys.setTime(IdSys.unitPtr(0, (ID_CLASS)ID_EXTRA), 120);
            work->r_no_1++;
        }
        break;
    case 5:
        if (Key.trg & KEY_CANCEL) {
            FadeOut(0, 5);
            work->r_no_1++;
            titleSe(5);
            SndStrReq(ada_str_id, 4, 200, 0);
        } else if (Key.trg & (KEY_OK | KEY_START)) {
            switch (work->start_line) {
            case 0:
                pG->stage = 5;
                pG->room = 0;
                pG->next_room_no = 0x500;
                work->r_no_0 = TITLE_END;
                FadeOut(0, 90);
                pG->field_0x7eea = 2;
                pG->field_0x7eed = 2;
                pG->field_0x7eeb = 3;
                pG->field_0x7ebf = 20;
                if (isJapanese()) {
                    work->se_id = titleVoice(6);
                } else {
                    work->se_id = titleVoice(9);
                }
                SndStrReq(ada_str_id, 4, 200, 0);
                break;
            case 1:
                work->r_no_1 = 7;
                titleSe(4);
                break;
            case 2:
                FadeOut(0, 5);
                work->r_no_1++;
                titleSe(5);
                SndStrReq(ada_str_id, 4, 200, 0);
                break;
            }
        } else if (Key.trg & (KEY_UP | KEY_DOWN)) {
            s8 old = work->start_line;

            if (Key.trg & KEY_UP) {
                work->start_line--;
            } else {
                work->start_line++;
            }
            work->start_line = CLAMP(work->start_line, 0, 2);
            if (old != work->start_line) {
                titleSe(10);
            }
        }
        for (int i = 0; i < 3; i++) {
            unitOff(line_unit[i], ID_EXTRA);
        }
        unitOn(line_unit[work->start_line], ID_EXTRA);
        break;
    case 6:
        if (!FadeCheck(0)) {
            IdTexRelease((TEX_OWNER)6);
            IdSys.kill(0xFF, (ID_CLASS)ID_EXTRA);
            IdSys.kill(0xFF, (ID_CLASS)ID_EXTRA_STAGE);
            Mem_free(work->extra_data);
            FadeIn(0, 5);
            loadStep(work);
            backInit(work, work->time);
            mainInit(work, 0);
            extraInit(work, 0);
        }
        break;
    case 7:
        if (CardLoad() == 1) {
            work->r_no_0 = TITLE_MAIN;
            work->r_no_1 = 4;
            SYS_ON(SYSTEM_FLAG_17);
        } else {
            SYS_ON(SYSTEM_FLAG_05);
        }
        break;
    }
}

/* Is it open, and was it never chosen? */
static int isExtraNew(u32 no)
{
    if (Flg_ck(&pSys->field_0x28, no) && !Flg_ck(&pG->field_0x14, no)) {
        return 1;
    }
    return 0;
}
