#include "noname.h"
#include "fade_white.h"
#include "flag_rsf.h"
#include "card.h"
#include "cockpit.h"
#include "dvd.h"
#include "eye_of_ada.h"
#include "global.h"
#include "id_sys.h"
#include "id_tex.h"
#include "light.h"
#include "main_mem.h"
#include "main_sub.h"
#include "movie_browser.h"
#include "option.h"
#include "pad.h"
#include "ps2snd.h"
#include "ps2sofdec.h"
#include "sce_sys.h"
#include "sscrn.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/r51f.cpp"

#define ID_MOVIE_BROWSER ((ID_CLASS)0x2C)

#define CLAMP(x, min, max) ((x) < (min) ? (min) : ((x) > (max) ? (max) : (x)))

#define CATEGORY_NUM 7
#define CATEGORY_ADA 5
#define CATEGORY_EXIT 6
#define COLUMN_NUM 3
#define ROW_NUM 3
#define PICTURE_NUM (COLUMN_NUM * ROW_NUM)

struct R51F_WORK {
    u8 field_0x00[0x10];             /* 0x00 */
    MovieBrowser* movie;             /* 0x10 */
    AdasReport* report;              /* 0x14 */
};

/* The units of the pictures of the scenes, and of the row of each category */
static u8 picture_id[PICTURE_NUM] = { 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22 };
static u8 texture_id[CATEGORY_NUM] = { 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F };
/* By category: its rows, the scenes in the last row (0 = it is full), its scenes, and the number behind its last scene */
static int row_num[CATEGORY_NUM - 1] = { 5, 3, 3, 3, 9, 7 };
static int rest_num[CATEGORY_NUM - 1] = { 0, 0, 2, 0, 2, 2 };
static int scene_num[CATEGORY_NUM - 1] = { 15, 9, 8, 9, 26, 20 };
static int list_end[CATEGORY_NUM - 1] = { 15, 24, 32, 41, 67, 87 };

static R51F_WORK* pWork;

static void browserTask();
static void moveCategory(MovieBrowser* movie);
static void moveList(MovieBrowser* movie);

void R51fInit()
{
    pWork = (R51F_WORK*)mem_calloc(sizeof(R51F_WORK), NULL, 0, true, 13, 16);
    if (SYS_CK(SYSTEM_FLAG_08)) {
        pWork->movie = new MovieBrowser;
        pWork->movie->read();
        pWork->movie->room_init();
    }
    if (SYS_CK(SYSTEM_FLAG_11)) {
        pWork->report = new AdasReport;
        pWork->report->read();
        pWork->report->room_init(0);
    }
    SceExec(20, (void*)browserTask, NULL, 0, (SCE_PRIORITY)2, NULL);
}

void R51fMain()
{
}

static void browserTask()
{
    SPF_ON(STOP_FLAG_03);
    SPF_ON(STOP_FLAG_02);
    SPF_ON(STOP_FLAG_13);
    SPF_ON(STOP_FLAG_05);
    SPF_ON(STOP_FLAG_04);
    DPF_ON(DISP_FLAG_00);
    DPF_ON(DISP_FLAG_01);
    DPF_ON(DISP_FLAG_02);
    DPF_ON(DISP_FLAG_03);
    DPF_ON(DISP_FLAG_04);
    DPF_ON(DISP_FLAG_05);
    DPF_ON(DISP_FLAG_06);
    for (;;) {
        SubScreenWait(5);
        if (SYS_CK(SYSTEM_FLAG_08) && !pWork->movie->move()) {
            break;
        }
        if (SYS_CK(SYSTEM_FLAG_11) && !pWork->report->move()) {
            break;
        }
        SceSleep(1);
    }
    pWork->movie->quit();
    FadeOut(0, 0);
    if ((Flg_ck(&pSys->field_0x28, 7) && Flg_ck((u32*)&pG->field_0x14, 7)) ||
        (Flg_ck(&pSys->field_0x28, 8) && Flg_ck((u32*)&pG->field_0x14, 8)) ||
        (Flg_ck(&pSys->field_0x28, 9) && Flg_ck((u32*)&pG->field_0x14, 9))) {
        FadeOut(2, 0);
        SceSleep(2);
        Cckpt.roomInit();
        CardSysSave();
    }
    DPF_OFF(DISP_FLAG_00);
    DPF_OFF(DISP_FLAG_01);
    DPF_OFF(DISP_FLAG_02);
    DPF_OFF(DISP_FLAG_03);
    DPF_OFF(DISP_FLAG_04);
    DPF_OFF(DISP_FLAG_05);
    DPF_OFF(DISP_FLAG_06);
    SPF_OFF(STOP_FLAG_03);
    SPF_OFF(STOP_FLAG_02);
    SPF_OFF(STOP_FLAG_13);
    SPF_OFF(STOP_FLAG_05);
    SPF_OFF(STOP_FLAG_04);
    SYS_ON(SYSTEM_FLAG_05);
    SceExit();
}

/* The names of the categories; the one that is chosen has another colour and its picture. */
static void setCategory(MovieBrowser* movie, int cursor)
{
    u8 name_id[CATEGORY_NUM] = { 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x05 };
    u8 title_id[CATEGORY_NUM - 1] = { 0x14, 0x15, 0x16, 0x17, 0x18, 0x19 };
    u8 cursor_id[CATEGORY_NUM] = { 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x06 };

    if (!Flg_ck(pSys->field_0x04, 3)) {
        IdSys.unitPtr(name_id[CATEGORY_ADA], ID_MOVIE_BROWSER)->field_0x00 &= ~8;
    } else {
        IdSys.unitPtr(name_id[CATEGORY_ADA], ID_MOVIE_BROWSER)->field_0x00 |= 8;
    }
    ID_UNIT* off = IdSys.unitPtr(0x12, ID_MOVIE_BROWSER);
    ID_UNIT* on = IdSys.unitPtr(0x13, ID_MOVIE_BROWSER);
    for (int i = 0; i < CATEGORY_NUM; i++) {
        ID_UNIT* unit = IdSys.unitPtr(name_id[i], ID_MOVIE_BROWSER);
        if (movie->category == i) {
            unit->field_0x130 = on->field_0x130;
            unit->field_0x131 = on->field_0x131;
            unit->field_0x132 = on->field_0x132;
            unit->field_0x133 = on->field_0x133;
        } else {
            unit->field_0x130 = off->field_0x130;
            unit->field_0x131 = off->field_0x131;
            unit->field_0x132 = off->field_0x132;
            unit->field_0x133 = off->field_0x133;
        }
    }
    for (int i = 0; i < CATEGORY_NUM; i++) {
        ID_UNIT* unit = IdSys.unitPtr(cursor_id[i], ID_MOVIE_BROWSER);
        if (cursor && movie->category == i) {
            unit->field_0x00 |= 8;
        } else {
            unit->field_0x00 &= ~8;
        }
    }
    for (int i = 0; i < CATEGORY_NUM - 1; i++) {
        ID_UNIT* unit = IdSys.unitPtr(title_id[i], ID_MOVIE_BROWSER);
        if (movie->category == i) {
            unit->field_0x00 |= 8;
        } else {
            unit->field_0x00 &= ~8;
        }
    }
}

static void setCursor(MovieBrowser* movie, int on)
{
    ID_UNIT* cursor = IdSys.unitPtr(0x07, ID_MOVIE_BROWSER);

    if (on) {
        int no = movie->cursor_x + (movie->cursor_y - movie->top) * COLUMN_NUM;
        ID_UNIT* unit = IdSys.unitPtr(picture_id[no], ID_MOVIE_BROWSER);
        cursor->field_0xc0 = unit->field_0xc0;
        cursor->field_0x00 |= 8;
    } else {
        cursor->field_0x00 &= ~8;
    }
}

static void restartPictures()
{
    for (int i = 0; i < PICTURE_NUM; i++) {
        ID_UNIT* unit = IdSys.unitPtr(picture_id[i], ID_MOVIE_BROWSER);
        IdSys.setTime(unit, 0);
        unit->field_0xb2 &= ~0xF;
    }
}

/* The pictures of the scenes, and the bar beside them */
static void setPictures(MovieBrowser* movie, int cursor, int restart, int redraw)
{
    int first = movie->top * COLUMN_NUM;
    int no = movie->cursor_x + (movie->cursor_y - movie->top) * COLUMN_NUM;
    ID_UNIT* picture = IdSys.unitPtr(texture_id[movie->category], ID_MOVIE_BROWSER);
    ID_UNIT* empty = IdSys.unitPtr(texture_id[CATEGORY_EXIT], ID_MOVIE_BROWSER);

    for (int i = 0; i < PICTURE_NUM; i++) {
        ID_UNIT* unit = IdSys.unitPtr(picture_id[i], ID_MOVIE_BROWSER);
        if (restart) {
            if (i == no && cursor && movie->list_no < list_end[movie->category]) {
                IdSys.setTime(unit, 0);
                unit->field_0xb2 &= ~0xF;
            } else {
                unit->field_0xb2 |= 0xF;
            }
        }
        unit->field_0xb3 |= 2;
        if (redraw) {
            int scene = first + i;
            if (scene < scene_num[movie->category]) {
                unit->field_0xa2 = scene;
                unit->field_0xa0 = picture->field_0xa0;
            } else {
                unit->field_0xa2 = 0;
                unit->field_0xa0 = empty->field_0xa0;
            }
        }
    }
    if (redraw) {
        ID_UNIT* bar = IdSys.unitPtr(0x02, ID_MOVIE_BROWSER);
        ID_UNIT* upper = IdSys.unitPtr(0x03, ID_MOVIE_BROWSER);
        ID_UNIT* lower = IdSys.unitPtr(0x04, ID_MOVIE_BROWSER);
        if (row_num[movie->category] > ROW_NUM) {
            float rate = (float)ROW_NUM / row_num[movie->category];
            bar->field_0x124 = rate * (upper->field_0xc0.y - lower->field_0xc0.y);
            rate = (float)movie->top / row_num[movie->category];
            bar->field_0xc0.y = upper->field_0xd0.y - rate * (upper->field_0xc0.y - lower->field_0xc0.y);
            bar->field_0x00 |= 8;
        } else {
            bar->field_0x00 &= ~8;
        }
    }
}

/* Opens the two halves of the frame, or shuts them. */
static void openFrame(int open)
{
    ID_UNIT* upper = IdSys.unitPtr(0x00, ID_MOVIE_BROWSER);
    ID_UNIT* lower = IdSys.unitPtr(0x01, ID_MOVIE_BROWSER);

    if (open) {
        upper->field_0xb2 &= ~0xF;
        lower->field_0xb2 &= ~0xF;
        SndCall(0, 0x1B, NULL, 0, 0, NULL);
    } else {
        upper->field_0xb2 |= 0xF;
        lower->field_0xb2 |= 0xF;
    }
}

static bool isFrameEnd()
{
    ID_UNIT* upper = IdSys.unitPtr(0x00, ID_MOVIE_BROWSER);
    ID_UNIT* lower = IdSys.unitPtr(0x01, ID_MOVIE_BROWSER);

    if ((upper->field_0xb9 & 1) && (lower->field_0xb9 & 1)) {
        return true;
    }
    return false;
}

MovieBrowser::MovieBrowser()
{
}

MovieBrowser::~MovieBrowser()
{
}

void MovieBrowser::read()
{
    static char name[] = "SS/___/id51f.dat";
    u32 addr;

    setLangExt3(name + 3);
    int id = DvdReadN(name, 0, 0, 0, 0, 5, SOURCE_FILE, 564);
    Dvd.ReadCheck(id, NULL, NULL, &addr);
    data = (u32*)addr;
}

void MovieBrowser::room_init()
{
    r_no = 0;
    category = 0;
    list_no = 0;
    cursor_x = 0;
    cursor_y = 0;
    top = 0;
    init();
}

void MovieBrowser::init()
{
    IdTexRoomInit();
    IdSys.roomInit();
    IdTexDataLoad(DataAdr(data, 4), (TEX_OWNER)7);
    IdSys.set((_ID_FILE_HEADER*)DataAdr(data, 5), 0xFF, ID_MOVIE_BROWSER, 13, 6, 0);
    ID_UNIT* unit;
    for (int i = 0; i < PICTURE_NUM; i++) {
        unit = IdSys.unitPtr(picture_id[i], ID_MOVIE_BROWSER);
        unit->field_0xb2 |= 0xF;
    }
    setPictures(this, 0, 0, 1);
    for (int i = 0; i < CATEGORY_NUM; i++) {
        unit = IdSys.unitPtr(texture_id[i], ID_MOVIE_BROWSER);
        unit->field_0x00 &= ~8;
    }
    openFrame(1);
}

int MovieBrowser::move()
{
    int ret = 1;

    switch (r_no) {
    case 0:
        moveCategory(this);
        break;
    case 1:
        moveList(this);
        break;
    case 3:
        if (!FadeCheck(0)) {
            FadeKill((FADE_NO)0);
            quit();
            r_no++;
        }
        break;
    case 4:
        MovieBrowserExec(list_no);
        r_no++;
    case 5:
        if (!Sofdec.isPlay()) {
            FadeKill((FADE_NO)2);
            r_no++;
        }
    case 6:
        FadeIn(0, 5);
        init();
        setCategory(this, 0);
        setCursor(this, 1);
        setPictures(this, 1, 1, 1);
        r_no++;
        break;
    case 7:
        if (!FadeCheck(0)) {
            FadeKill((FADE_NO)0);
            r_no = 1;
        }
        break;
    case 2:
    case 8:
        if (isFrameEnd() == true) {
            FadeOut(0, 5);
            r_no++;
        }
        break;
    case 9:
        if (!FadeCheck(0)) {
            quit();
            ret = 0;
        }
        break;
    }
    return ret;
}

void MovieBrowser::quit()
{
    IdSys.roomInit();
}

/* The choice of a category */
static void moveCategory(MovieBrowser* movie)
{
    int restart = 0;
    bool here = true;
    int redraw = 0;

    if (Key.trg & 0x40000000) {
        if (movie->category == CATEGORY_EXIT) {
            movie->r_no = 8;
            SndCall(0, 0x39, NULL, 0, 0, NULL);
        } else {
            movie->category = CATEGORY_EXIT;
            SndCall(0, 6, NULL, 0, 0, NULL);
        }
    } else if ((Key.trg & 0x80000000) || (Key.rep & 0x4000000)) {
        if (movie->category == CATEGORY_EXIT) {
            if (!(Key.rep & 0x4000000)) {
                movie->r_no = 8;
                SndCall(0, 0x39, NULL, 0, 0, NULL);
            }
        } else {
            movie->r_no = 1;
            restart = 1;
            here = false;
            SndCall(0, 6, NULL, 0, 0, NULL);
        }
    } else if (Key.rep & 0x3000000) {
        int old = movie->category;
        if (Key.rep & 0x2000000) {
            movie->category++;
        }
        if (Key.rep & 0x1000000) {
            movie->category--;
        }
        if (!Flg_ck(pSys->field_0x04, 3) && movie->category == CATEGORY_ADA) {
            if (Key.rep & 0x2000000) {
                movie->category = CATEGORY_EXIT;
            }
            if (Key.rep & 0x1000000) {
                movie->category--;
            }
        }
        movie->category = CLAMP(movie->category, 0, CATEGORY_EXIT);
        if (movie->category != old) {
            movie->cursor_x = 0;
            movie->cursor_y = 0;
            movie->top = 0;
            if (movie->category != CATEGORY_EXIT) {
                redraw = 1;
            }
            SndCall(0, 10, NULL, 0, 0, NULL);
        }
    }
    setCategory(movie, 1);
    setCursor(movie, !here);
    setPictures(movie, !here, restart, redraw);
}

/* The choice of a scene */
static void moveList(MovieBrowser* movie)
{
    int restart = 0;
    int cursor = 1;

    if (Key.trg & 0x40000000) {
        movie->r_no = 0;
        cursor = 0;
        restart = 1;
        SndCall(0, 10, NULL, 0, 0, NULL);
    } else if (Key.trg & 0x80000000) {
        if (movie->list_no < list_end[movie->category]) {
            openFrame(0);
            movie->r_no = 2;
            SndCall(0, 8, NULL, 0, 0, NULL);
        }
    } else {
        if (Key.rep & 0xC000000) {
            if (Key.rep & 0x8000000) {
                if (movie->cursor_x == 0) {
                    movie->r_no = 0;
                    cursor = 0;
                    restart = 1;
                    SndCall(0, 10, NULL, 0, 0, NULL);
                } else {
                    movie->cursor_x--;
                }
                goto moved; /* FAKE: the two `goto`; nested `if` and `else` do not give the same code */
            }
            if (Key.rep & 0x4000000) {
                movie->cursor_x++;
                if (movie->cursor_y == row_num[movie->category] - 1) {
                    if (rest_num[movie->category] != 0) {
                        movie->cursor_x = CLAMP(movie->cursor_x, 0, rest_num[movie->category] - 1);
                    } else {
                        movie->cursor_x = CLAMP(movie->cursor_x, 0, COLUMN_NUM - 1);
                    }
                } else {
                    movie->cursor_x = CLAMP(movie->cursor_x, 0, COLUMN_NUM - 1);
                }
                goto moved;
            }
        }
        if (Key.rep & 0x3000000) {
            if (Key.rep & 0x2000000) {
                movie->cursor_y++;
            }
            if (Key.rep & 0x1000000) {
                movie->cursor_y--;
            }
            movie->cursor_y = CLAMP(movie->cursor_y, 0, row_num[movie->category] - 1);
            if (movie->cursor_y == row_num[movie->category] - 1 && rest_num[movie->category] != 0) {
                movie->cursor_x = CLAMP(movie->cursor_x, 0, rest_num[movie->category] - 1);
            }
            if (movie->top + ROW_NUM - 1 < movie->cursor_y) {
                movie->top = movie->cursor_y - (ROW_NUM - 1);
                restartPictures();
            }
            if (movie->cursor_y < movie->top) {
                movie->top = movie->cursor_y;
                restartPictures();
            }
        }
    }
moved:
    int old = movie->list_no;
    movie->list_no = GetMovieBrowserListNo(movie->category, movie->cursor_y * COLUMN_NUM + movie->cursor_x);
    if (movie->list_no != old) {
        restart = 1;
        SndCall(0, 6, NULL, 0, 0, NULL);
    }
    setCategory(movie, 0);
    setCursor(movie, cursor);
    setPictures(movie, cursor, restart, 1);
}
