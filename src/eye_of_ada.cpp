#include "eye_of_ada.h"
#include "cockpit.h"
#include "dvd.h"
#include "fade_white.h"
#include "global.h"
#include "id_sys.h"
#include "id_tex.h"
#include "libc.h"
#include "main_mem.h"
#include "main_sub.h"
#include "mes.h"
#include "movie_browser.h"
#include "option.h"
#include "pad.h"
#include "ps2snd.h"
#include "ps2sofdec.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/eye_of_ada.cpp"

enum {
    ID_ADA_RESULT = 0x28,
    ID_ADA_REPORT = 0x2C
};

/* The keys that end a screen. */
#define KEY_SKIP 0xC0010000

#define REPORT_NUM 5
#define LANGUAGE_NUM 6
#define COUNT_MAX 999

static int percent_ptn = 10;
static u32 result_time = 255;
static u32 omake_time = 300;
/* GUESS: nothing reads these bytes; known are only the three numbers. */
static int unused_0 = 15;
static int unused_1 = 0x7461;
static int unused_2 = 0x20000;

/* The pages of each report by language, and its first message. */
static int page_num_tbl[REPORT_NUM][LANGUAGE_NUM] = {
    { 5, 5, 5, 5, 5, 5 },
    { 5, 5, 5, 5, 5, 5 },
    { 5, 5, 5, 5, 5, 5 },
    { 5, 5, 5, 5, 5, 5 },
    { 5, 5, 5, 5, 5, 5 },
};
static u32 mes_no_tbl[REPORT_NUM] = { 0, 5, 10, 15, 20 };

static int select_ok;
static ID_UNIT* mes_unit;
static int mes_x;
static int mes_y;
static u32 mes_attr;
static int page;

static int moveSelect(AdasReport* report);
static int moveMovie(AdasReport* report);
static int moveText(AdasReport* report);

/* Shows a number, one unit for each digit. */
static void setNumber(int num, int digits, bool zero_off, u8 no, ID_CLASS id, bool minus)
{
    s8 digit[10];

    for (int i = 0; i < digits; i++) {
        digit[i] = num % 10;
        num /= 10;
    }
    bool on = zero_off != true;
    for (int i = digits - 1; i >= 0; i--) {
        ID_UNIT* unit;
        if (!minus) {
            unit = IdSys.unitPtr(no + i, id);
        } else {
            unit = IdSys.unitPtr(no - i, id);
        }
        if (!on && digit[i] == 0 && i != 0) {
            unit->be_flag &= ~ID_BE_TRANS;
        } else {
            on = true;
            unit->be_flag |= ID_BE_TRANS;
            unit->anm_flag |= 2;
            unit->ptn_no = digit[i];
        }
    }
}

void IDAdaMissionEnd::init(u32* _data)
{
    data = _data;
    IdTexRelease(TEX_OWNER_COCKPIT);
    IdSys.roomInit();
    IdTexDataLoad(DataAdr(data, 4), TEX_OWNER_7);
    IdSys.set((_ID_FILE_HEADER*)DataAdr(data, 5), 0xFF, (ID_CLASS)ID_ADA_RESULT, 13, 6, 0);
}

int IDAdaMissionEnd::move()
{
    int rate;
    ID_UNIT* unit;

    if (pG->shot_cnt) {
        rate = (int)(pG->hit_cnt * 100.0f / pG->shot_cnt + 0.5f);
    } else {
        rate = 0;
    }
    setNumber(rate, 4, true, 0x01, (ID_CLASS)ID_ADA_RESULT, false);
    unit = IdSys.unitPtr(0x00, (ID_CLASS)ID_ADA_RESULT);
    unit->anm_flag |= 2;
    unit->ptn_no = percent_ptn;
    if (pG->shot_cnt_all) {
        rate = (int)(pG->hit_cnt_all * 100.0f / pG->shot_cnt_all + 0.5f);
    } else {
        rate = 0;
    }
    setNumber(rate, 4, true, 0x11, (ID_CLASS)ID_ADA_RESULT, false);
    unit = IdSys.unitPtr(0x10, (ID_CLASS)ID_ADA_RESULT);
    unit->anm_flag |= 2;
    unit->ptn_no = percent_ptn;
    setNumber(pG->kill_cnt, 4, true, 0x21, (ID_CLASS)ID_ADA_RESULT, false);
    setNumber(pG->kill_cnt_all, 4, true, 0x31, (ID_CLASS)ID_ADA_RESULT, false);
    int cnt = pG->continue_cnt;
    if (cnt >= COUNT_MAX) {
        cnt = COUNT_MAX;
    }
    setNumber(cnt, 4, true, 0x41, (ID_CLASS)ID_ADA_RESULT, false);
    cnt = pG->continue_cnt_all;
    if (cnt >= COUNT_MAX) {
        cnt = COUNT_MAX;
    }
    setNumber(cnt, 4, true, 0x51, (ID_CLASS)ID_ADA_RESULT, false);
    return 0;
}

void IDAdaMissionEnd::quit()
{
    Cckpt.roomInit();
    Cckpt.move();
}

void IDAdaMissionEnd::skip(u32 time)
{
    IdSys.setTime(NULL, time);
}

void IDAdaResult::init(u32* _data)
{
    data = _data;
    IdTexRelease(TEX_OWNER_COCKPIT);
    IdSys.roomInit();
    IdTexDataLoad(DataAdr(data, 4), TEX_OWNER_7);
    IdSys.set((_ID_FILE_HEADER*)DataAdr(data, 5), 0xFF, (ID_CLASS)ID_ADA_RESULT, 13, 6, 0);
    timer = 0;
}

int IDAdaResult::move()
{
    u32 hour;
    u32 min;
    u32 sec;
    int rate;

    if (pG->shot_cnt_all) {
        rate = (int)(pG->hit_cnt_all * 100.0f / pG->shot_cnt_all + 0.5f);
    } else {
        rate = 0;
    }
    setNumber(rate, 4, true, 0x01, (ID_CLASS)ID_ADA_RESULT, false);
    ID_UNIT* unit = IdSys.unitPtr(0x00, (ID_CLASS)ID_ADA_RESULT);
    unit->anm_flag |= 2;
    unit->ptn_no = 10;
    setNumber(pG->kill_cnt_all, 4, true, 0x21, (ID_CLASS)ID_ADA_RESULT, false);
    int cnt = pG->continue_cnt_all;
    if (cnt >= COUNT_MAX) {
        cnt = COUNT_MAX;
    }
    setNumber(cnt, 4, true, 0x31, (ID_CLASS)ID_ADA_RESULT, false);
    SecToTime(pG->game_time, &hour, &min, &sec);
    setNumber(hour, 2, false, 0x15, (ID_CLASS)ID_ADA_RESULT, false);
    setNumber(min, 2, false, 0x13, (ID_CLASS)ID_ADA_RESULT, false);
    setNumber(sec, 2, false, 0x11, (ID_CLASS)ID_ADA_RESULT, false);
    timer++;
    if (timer > result_time) {
        timer = result_time;
        return 1;
    }
    if (Key.trg & 0x10000) {
        timer = result_time;
    }
    return 0;
}

void IDAdaResult::quit()
{
    Cckpt.roomInit();
    Cckpt.move();
}

void IDAdaResult::omake_init(u32* _data, bool sw)
{
    data = _data;
    IdTexRelease(TEX_OWNER_COCKPIT);
    IdSys.roomInit();
    IdTexRelease(TEX_OWNER_7);
    IdTexDataLoad(DataAdr(data, 4), TEX_OWNER_7);
    IdSys.set((_ID_FILE_HEADER*)DataAdr(data, 6), 0xFF, (ID_CLASS)ID_ADA_RESULT, 13, 6, 0);
    if (sw == true) {
        IdSys.unitPtr(0x20, (ID_CLASS)ID_ADA_RESULT)->be_flag &= ~ID_BE_TRANS;
    }
    timer = 0;
}

int IDAdaResult::omake_move()
{
    timer++;
    if (timer > omake_time) {
        timer = omake_time;
        return 1;
    }
    if (Key.trg & KEY_SKIP) {
        timer = omake_time;
    }
    return 0;
}

/* The last film of the reports by itself.
   GUESS: the game removed this function; known is only the name of the film. */
void AdaMoviePlay()
{
    ScreenReSize(512, 448);
    Sofdec.Initialize("movie/r333s20.sfd", 0);
}

void AdasReport::read()
{
    static char name[] = "SS/___/ada_rep.dat";
    u32 addr;

    setLangExt3(name + 3);
    int id = DvdReadN(name, 0, 0, 0, 0, 5, SOURCE_FILE, 744);
    Dvd.ReadCheck(id, NULL, NULL, &addr);
    data = (u32*)addr;
}

void AdasReport::room_init(u32 _mode)
{
    mode = _mode;
    switch (mode) {
    case 0:
        r_no[0] = 0;
        r_no[1] = 4;
        r_no[2] = 0;
        r_no[3] = 0;
        break;
    case 1:
        r_no[0] = 1;
        r_no[1] = 0;
        r_no[2] = 0;
        r_no[3] = 0;
        break;
    }
    report_no = 0;
    select_id = (_ID_FILE_HEADER*)DataAdr(data, 7);
    movie_id = (_ID_FILE_HEADER*)DataAdr(data, 8);
    text_id = (_ID_FILE_HEADER*)DataAdr(data, 9);
    start_id = (_ID_FILE_HEADER*)DataAdr(data, 10);
    font = DataAdr(data, 4);
    mes = DataAdr(data, 5);
    first = 1;
    timer = 0;
    init();
}

void AdasReport::init()
{
    IdTexRoomInit();
    IdSys.roomInit();
    IdTexDataLoad(DataAdr(data, 6), TEX_OWNER_7);
    IDSystem::m_wrap_mode = 1;
}

int AdasReport::move()
{
    int ret = 1;

    switch (r_no[0]) {
    case 0:
        switch (moveSelect(this)) {
        case 1:
            r_no[0] = 1;
            r_no[1] = 0;
            break;
        case 2:
            FadeOut(0, 10);
            r_no[0] = 3;
            r_no[1] = 0;
            break;
        }
        break;
    case 1:
        if (moveMovie(this) == 1) {
            r_no[0] = 2;
            r_no[1] = 0;
        }
        break;
    case 2:
        if (moveText(this) == 1) {
            r_no[0] = 0;
            r_no[1] = 0;
        }
        break;
    case 3:
        if (!FadeCheck(0)) {
            ret = 0;
        }
        break;
    }
    timer++;
    return ret;
}

void AdasReport::quit()
{
    IdSys.roomInit();
    IDSystem::m_wrap_mode = 0;
}

void AdasReport::dump()
{
    quit();
    Mem_free(data);
}

void AdasReport::setReportNo(int no)
{
    SYSTEM_SAVE* save = &SystemSave;

    report_no = no;
    if (report_no > save->report_no) {
        save->report_no = no;
    }
}

/* Puts the cursor on the report; those that are not found yet are dark. */
static void moveCursor(AdasReport* report, bool restart)
{
    static s16 scroll_time[2] = { 300, 500 };
    SYSTEM_SAVE* save = &SystemSave;
    ID_UNIT* unit;

    for (int i = 0; i < REPORT_NUM + 1; i++) {
        unit = IdSys.unitPtr(i + 1, (ID_CLASS)ID_ADA_REPORT);
        if (Flg_ck(pSys->extra_flag, 3) || i <= save->report_no) {
            unit->be_flag &= ~ID_BE_TRANS;
        } else {
            unit->be_flag |= ID_BE_TRANS;
        }
        if (i == report->report_no) {
            ID_UNIT* cursor = IdSys.unitPtr(0, (ID_CLASS)ID_ADA_REPORT);
            cursor->pos = unit->pos;
            if (restart) {
                IdSys.setTime(cursor, 0);
            }
        }
    }
    for (int i = 0; i < 2; i++) {
        unit = IdSys.unitPtr(i - 3, (ID_CLASS)ID_ADA_REPORT);
        int dir = i == 0 ? -1 : 1;
        unit->v0 = dir * ((float)(report->timer % scroll_time[i]) / scroll_time[i]);
        unit->v1 = unit->v0 + 1.0f;
    }
}

/* The choice. 1 = a report was chosen, 2 = leave. */
static int moveSelect(AdasReport* report)
{
    static int cnt = 0;
    SYSTEM_SAVE* save = &SystemSave;
    int ret = 0;

    switch (report->r_no[1]) {
    case 0:
        if (FadeCheck(0)) {
            break;
        }
        FadeIn(0, 10);
        if (report->first) {
            report->r_no[1] = 4;
            break;
        }
        report->r_no[1]++;
    case 1:
        report->init();
        IdSys.set(report->select_id, 0xFF, (ID_CLASS)ID_ADA_REPORT, 13, 6, 0);
        if (report->first == 0) {
            IdSys.setTime(IdSys.unitPtr(0xF9, (ID_CLASS)ID_ADA_REPORT), 45);
            IdSys.setTime(IdSys.unitPtr(0xFA, (ID_CLASS)ID_ADA_REPORT), 45);
            IdSys.setTime(IdSys.unitPtr(0xFB, (ID_CLASS)ID_ADA_REPORT), 45);
            IdSys.setTime(IdSys.unitPtr(0xFC, (ID_CLASS)ID_ADA_REPORT), 45);
            report->first = 0;
        } else {
            SndCall(0, 0x1B, NULL, 0, 0, NULL);
            report->first = 0;
        }
        IdSys.unitPtr(0x07, (ID_CLASS)ID_ADA_REPORT)->be_flag &= ~ID_BE_TRANS;
        report->r_no[1]++;
    case 2: {
        int old = report->report_no;
        if (Key.trg & 0x40000000) {
            if (old == REPORT_NUM) {
                report->r_no[1] = 3;
                select_ok = 0;
                SndCall(0, 3, NULL, 0, 0, NULL);
                break;
            }
            report->report_no = REPORT_NUM;
        } else if (Key.trg & 0x80000000) {
            if (report->report_no == REPORT_NUM) {
                report->r_no[1] = 3;
                select_ok = 0;
                SndCall(0, 3, NULL, 0, 0, NULL);
                break;
            }
            report->r_no[1] = 3;
            select_ok = 1;
            SndCall(0, 4, NULL, 0, 0, NULL);
            report->wait = 0;
            ID_UNIT* unit = IdSys.unitPtr(0x07, (ID_CLASS)ID_ADA_REPORT);
            unit->be_flag |= ID_BE_TRANS;
            IdSys.setTime(unit, 0);
        } else if (Key.rep & 0x1000000) {
            if (report->report_no == REPORT_NUM) {
                report->report_no = save->report_no;
            } else if (report->report_no > 0) {
                report->report_no--;
            }
        } else if (Key.rep & 0x2000000) {
            if (report->report_no == save->report_no) {
                report->report_no = REPORT_NUM;
            } else if (report->report_no < REPORT_NUM) {
                report->report_no++;
            }
        }
        moveCursor(report, old != report->report_no);
        if (old != report->report_no) {
            SndCall(0, 6, NULL, 0, 0, NULL);
        }
        break;
    }
    case 3:
        if (select_ok == 0) {
            ret = 2;
        } else {
            ret = 1;
        }
        break;
    case 4:
        report->init();
        IdSys.set(report->start_id, 0xFF, (ID_CLASS)ID_ADA_REPORT, 13, 6, 0);
        report->r_no[1]++;
        cnt = 0;
        SndCall(0, 2, NULL, 0, 0, NULL);
    case 5:
        cnt++;
        if (cnt >= 30) {
            report->r_no[1] = 1;
        }
        break;
    }
    return ret;
}

/* The film of the report. 1 = it is over. */
static int moveMovie(AdasReport* report)
{
    static int cnt = 0;
    int ret = 0;
    ID_UNIT* unit;

    switch (report->r_no[1]) {
    case 0:
        if (report->first) {
            if (FadeCheck(0)) {
                break;
            }
            FadeIn(0, 10);
            report->r_no[1] = 6;
            break;
        }
        report->wait++;
        if (report->wait <= 16) {
            break;
        }
        report->r_no[1]++;
    case 1:
        report->init();
        IdSys.set(report->movie_id, 0xFF, (ID_CLASS)ID_ADA_REPORT, 13, 6, 0);
        report->r_no[1]++;
    case 2:
        if (FadeCheck(0)) {
            break;
        }
        report->r_no[1]++;
        cnt = 0;
    case 3:
        cnt++;
        if (cnt < 2) {
            break;
        }
        report->r_no[1]++;
    case 4:
        IdSys.unitPtr(0x00, (ID_CLASS)ID_ADA_REPORT)->be_flag &= ~ID_BE_TRANS;
        MovieBrowserExec(GetMovieBrowserListNo(6, report->report_no));
        report->r_no[1]++;
    case 5:
        if (Sofdec.flag & 1) {
            break;
        }
        FadeKill(FADE_NO_2);
        ret = 1;
        break;
    case 6:
        report->init();
        IdSys.set(report->start_id, 0xFF, (ID_CLASS)ID_ADA_REPORT, 13, 6, 0);
        report->r_no[1]++;
        cnt = 0;
        SndCall(0, 2, NULL, 0, 0, NULL);
    case 7:
        cnt++;
        if (cnt < 30) {
            break;
        }
        report->r_no[1] = 8;
        break;
    case 8:
        report->init();
        IdSys.set(report->select_id, 0xFF, (ID_CLASS)ID_ADA_REPORT, 13, 6, 0);
        unit = IdSys.unitPtr(0xF8, (ID_CLASS)ID_ADA_REPORT);
        unit->be_flag &= ~ID_BE_TRANS;
        unit = IdSys.unitPtr(0xF9, (ID_CLASS)ID_ADA_REPORT);
        unit->be_flag &= ~ID_BE_TRANS;
        unit = IdSys.unitPtr(0xFA, (ID_CLASS)ID_ADA_REPORT);
        unit->be_flag &= ~ID_BE_TRANS;
        unit = IdSys.unitPtr(0xFB, (ID_CLASS)ID_ADA_REPORT);
        unit->be_flag &= ~ID_BE_TRANS;
        unit = IdSys.unitPtr(0xFC, (ID_CLASS)ID_ADA_REPORT);
        unit->be_flag &= ~ID_BE_TRANS;
        report->first = 0;
        report->wait = 0;
        report->r_no[1] = 0;
        break;
    }
    return ret;
}

/* How many pages a report has. */
static int pageNum(int no)
{
    switch (pSys->language) {
    case 0:
        return page_num_tbl[no][0];
    case 1:
        return page_num_tbl[no][1];
    case 2:
        return page_num_tbl[no][1];
    case 3:
        return page_num_tbl[no][2];
    case 4:
        return page_num_tbl[no][3];
    case 5:
        return page_num_tbl[no][4];
    case 6:
        return page_num_tbl[no][5];
    }
    return 0;
}

/* The number of the page and the arrows. */
static void dispPage(AdasReport* report, int no)
{
    int now_digit[2];
    int num_digit[2];
    int num = pageNum(report->report_no);
    ID_UNIT* unit;

    int n = no + 1;
    for (int i = 0; i < 2; i++) {
        now_digit[i] = n % 10;
        n /= 10;
    }
    n = num;
    for (int i = 0; i < 2; i++) {
        num_digit[i] = n % 10;
        n /= 10;
    }
    if (num < 10) {
        IdSys.unitPtr(0x10, (ID_CLASS)ID_ADA_REPORT)->be_flag &= ~ID_BE_TRANS;
        IdSys.unitPtr(0x13, (ID_CLASS)ID_ADA_REPORT)->be_flag &= ~ID_BE_TRANS;
        unit = IdSys.unitPtr(0x11, (ID_CLASS)ID_ADA_REPORT);
        unit->anm_flag |= 2;
        unit->ptn_no = now_digit[0];
        unit = IdSys.unitPtr(0x12, (ID_CLASS)ID_ADA_REPORT);
        unit->anm_flag |= 2;
        unit->ptn_no = num_digit[0];
    }
    unit = IdSys.unitPtr(0x01, (ID_CLASS)ID_ADA_REPORT);
    if (no == 0) {
        unit->be_flag &= ~ID_BE_TRANS;
    } else {
        unit->be_flag |= ID_BE_TRANS;
    }
    ID_UNIT* next = IdSys.unitPtr(0x02, (ID_CLASS)ID_ADA_REPORT);
    ID_UNIT* end = IdSys.unitPtr(0x03, (ID_CLASS)ID_ADA_REPORT);
    if (no == num - 1) {
        next->be_flag &= ~ID_BE_TRANS;
        end->be_flag |= ID_BE_TRANS;
    } else {
        next->be_flag |= ID_BE_TRANS;
        end->be_flag &= ~ID_BE_TRANS;
    }
}

/* The text of the report, page by page. 1 = it is over. */
static int moveText(AdasReport* report)
{
    int ret = 0;

    switch (report->r_no[1]) {
    case 0:
        FadeIn(0, 10);
        report->r_no[1]++;
    case 1:
        report->init();
        IdSys.set(report->text_id, 0xFF, (ID_CLASS)ID_ADA_REPORT, 13, 6, 0);
        mes_unit = IdSys.unitPtr(0xFE, (ID_CLASS)ID_ADA_REPORT);
        mes_x = (int)((mes_unit->pos.x + 320.0f) * 0.8f);
        mes_y = (int)((240.0f - mes_unit->pos.y) * 0.8f);
        if (isJapanese()) {
            cMes.setupFont(28, 28, (u8*)report->font, 3);
        }
        MesData.adr[2] = report->mes;
        MesData.single[2] = 0;
        cMes.setLayout(1, MessageControl::LAYOUT_TYPE_FILE_0);
        mes_attr = 0x1030054;
        page = -1;
        report->r_no[1]++;
    case 2: {
        if (Key.trg & 0x40000000) {
            cMes.Delete(1);
            report->r_no[1]++;
            break;
        }
        int old = page;
        if ((Key.trg & 0x80000000) || ((Key.trg & 0x4000000) && page != pageNum(report->report_no) - 1)) {
            page++;
        } else if (Key.trg & 0x8000000) {
            page--;
        }
        page = page < 0 ? 0 : (page > pageNum(report->report_no) - 1 ? pageNum(report->report_no) - 1 : page);
        if (old != page) {
            cMes.MesSet(mes_no_tbl[report->report_no] + page, mes_x, mes_y, mes_attr, 1, 0, 3);
            SndCall(0, 0x22, NULL, 0, 0, NULL);
        }
        dispPage(report, page);
        break;
    }
    case 3:
        FadeOut(0, 10);
        ret = 1;
        break;
    }
    return ret;
}

void AdaMissionStart::read()
{
    static char name[] = "SS/___/ada_sub.dat";
    u32 addr;

    setLangExt3(name + 3);
    int id = DvdReadN(name, 0, 0, 0, 0, 5, SOURCE_FILE, 1436);
    Dvd.ReadCheck(id, NULL, NULL, &addr);
    data = (u32*)addr;
}

void AdaMissionStart::dump()
{
    Mem_free(data);
}

void AdaMissionStart::init(CHAPTER_NO chapter)
{
    ID_UNIT* unit;

    IdSys.roomInit();
    IdTexRoomInit();
    IdTexDataLoad(DataAdr(data, 4), TEX_OWNER_6);
    IdSys.set((_ID_FILE_HEADER*)DataAdr(data, 5), 0xFF, (ID_CLASS)ID_ADA_REPORT, 13, 6, 0);
    u8 name_no[] = { 0x01, 0x02, 0x03, 0x04, 0x05 };
    u8 picture_no[] = { 0x11, 0x12, 0x13, 0x14, 0x15 };
    int no = chapter - 20;
    int num = sizeof(name_no);
    for (int i = 1; i < num; i++) {
        ID_UNIT* name = IdSys.unitPtr(name_no[i], (ID_CLASS)ID_ADA_REPORT);
        ID_UNIT* picture = IdSys.unitPtr(picture_no[i], (ID_CLASS)ID_ADA_REPORT);
        if (i == no) {
            name->be_flag |= ID_BE_TRANS;
            picture->be_flag |= ID_BE_TRANS;
        } else {
            name->be_flag &= ~ID_BE_TRANS;
            picture->be_flag &= ~ID_BE_TRANS;
        }
    }
    unit = IdSys.unitPtr(0xFE, (ID_CLASS)ID_ADA_REPORT);
    unit->be_flag &= ~ID_BE_TRANS;
    unit = IdSys.unitPtr(0xFD, (ID_CLASS)ID_ADA_REPORT);
    unit->be_flag &= ~ID_BE_TRANS;
    unit->stop_flag |= 0xF;
    timer = 0;
    r_no = 0;
    str_id = SndStrReq(0, 80, 0x80000003, 0, 0, 0.0f);
}

int AdaMissionStart::move()
{
    u8 name_no[] = { 0x01, 0x02, 0x03, 0x04, 0x05 };
    ID_UNIT* unit;

    timer++;
    switch (r_no) {
    case 0:
        if (timer < 162) {
            if (!(Key.trg & KEY_SKIP)) {
                break;
            }
            unit = IdSys.unitPtr(0xFD, (ID_CLASS)ID_ADA_REPORT);
            unit->be_flag |= ID_BE_TRANS;
            unit->stop_flag &= ~0xF;
            for (u32 i = 1; i < sizeof(name_no); i++) {
                IdSys.setTime(IdSys.unitPtr(name_no[i], (ID_CLASS)ID_ADA_REPORT), 162);
            }
            unit = IdSys.unitPtr(0x10, (ID_CLASS)ID_ADA_REPORT);
            unit->be_flag &= ~ID_BE_TRANS;
        }
        r_no = 1;
        break;
    case 1:
        if (Key.trg & KEY_SKIP) {
            unit = IdSys.unitPtr(0xFE, (ID_CLASS)ID_ADA_REPORT);
            unit->be_flag |= ID_BE_TRANS;
            IdSys.setTime(unit, 0);
            timer = 0;
            r_no = 2;
            SndStrReq(str_id, 4, 400, 0);
        }
        break;
    case 2:
        if (timer >= 45) {
            return 0;
        }
        break;
    }
    return 1;
}

void AdaMissionStart::quit()
{
    Cckpt.roomInit();
}
