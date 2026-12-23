/* The screen with the files. */
#include "fade_white.h"
#include "cockpit.h"
#include "debug.h"
#include "dvd.h"
#include "global.h"
#include "id_sys.h"
#include "id_tex.h"
#include "item.h"
#include "libc.h"
#include "light.h"
#include "main_mem.h"
#include "main_sub.h"
#include "mes.h"
#include "model.h"
#include "option.h"
#include "pad.h"
#include "ps2snd.h"
#include "ss_file.h"
#include "ss_lib.h"
#include "ss_main.h"
#include "ss_model.h"
#include "sscrn.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/ss_file.cpp"

#define KEY_CANCEL 0x40000000
#define KEY_DECIDE 0x80000000
#define KEY_FILE 0x20000000          /* opens the file that was just found */
#define KEY_UP 0x8000000
#define KEY_DOWN 0x4000000
#define KEY_LIST_LEFT 0x1000000
#define KEY_LIST_RIGHT 0x2000000

#define CLAMP(x, min, max) ((x) < (min) ? (min) : (x) > (max) ? (max) : (x))

#define ID_FILE ((ID_CLASS)0x19)     /* the list */
#define ID_PAPER ((ID_CLASS)0x1D)    /* what stands behind a file */
#define ID_PAGE ((ID_CLASS)0x1E)     /* the signs around a file */

#define FILE_KIND_NUM 4
#define FILE_LIST_NUM 16             /* files of a kind */
#define FILE_LINE_NUM 5              /* lines that are seen */
#define FILE_NONE 0xFFFF
#define FILE_EX_FIRST 0x106          /* files that came later */
#define FILE_EX_LAST 0x10A
#define TPL_NONE 0xFFFF
#define LOG_NUM 24                   /* talks over the radio */
#define LOG_NONE 0x18

/* The screen with the list of files */
struct SS_FILE_WORK {
    s8 step;                         /* 0x00: 0 = the kind is chosen, 1 = the file, 2 = in the main menu */
    s8 kind;                         /* 0x01 */
    s8 top;                          /* 0x02: first line that is seen */
    s8 line;                         /* 0x03: with the cursor */
    u8 page;                         /* 0x04 */
    u8 mes_no;                       /* 0x05: the text of the first page */
    u8 page_num;                     /* 0x06 */
    u8 color;                        /* 0x07 */
    u32 attr;                        /* 0x08: of the text */
    u8 layout;                       /* 0x0C */
    u8 no;                           /* 0x0D: of the file */
    int is_log;                      /* 0x10: a talk over the radio */
    int is_found;                    /* 0x14: a file that was just found, KEY_FILE leads back too */
    int is_ex;                       /* 0x18: one from FILE_EX_FIRST on, it has no text */
    int is_voice;                    /* 0x1C */
    u32 voice;                       /* 0x20 */
    /* size 0x24 */
};

struct FILE_LIST {
    u16 id;                          /* 0x00 */
    u8 no;                           /* 0x02: when it was found */
};

struct FILE_MSG {
    u8 mes_no;                       /* 0x00 */
    u8 color;                        /* 0x01 */
    u8 attr;                         /* 0x02: see mesAttr */
    u8 layout;                       /* 0x03 */
};

/* The kind of files and the file are chosen. */
class FileSelect : public SWidget {
public:
    int result;                      /* 0x10: 1 = out of the screen, 2 = to the main menu */

    FileSelect() : SWidget(1) {}
    virtual void init(SUB_SCREEN*);
    virtual void quit(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

/* A file is read. */
class MessageDisplay : public SWidget {
public:
    u8 step;                         /* 0x10 */
    u8 tpl_step;                     /* 0x11: of the picture: 0 = it is there, 1 = asks for it, 2 = is read, 3 = none */
    u8 is_wait;                      /* 0x12: no picture yet */
    s16 x;                           /* 0x14 */
    s16 y;                           /* 0x16 */
    int result;                      /* 0x18: 1 = out of the screen */

    MessageDisplay() : SWidget(1) {}
    virtual void init(SUB_SCREEN*);
    virtual void quit(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

static void fileListDisp(SUB_SCREEN*, int);

FILE_MSG file_msg_tbl[] = {
    { 0x00, 0, 2, 1 },
    { 0x05, 0, 1, 0 },
    { 0x0C, 0, 2, 1 },
    { 0x10, 0, 1, 0 },
    { 0x15, 0, 1, 0 },
    { 0x17, 0, 1, 0 },
    { 0x1C, 0, 1, 0 },
    { 0x22, 0, 1, 0 },
    { 0x26, 0, 2, 1 },
    { 0x2B, 0, 1, 0 },
    { 0x32, 0, 1, 0 },
    { 0x37, 0, 1, 0 },
    { 0x3B, 0, 1, 0 },
    { 0x3F, 0, 1, 0 },
    { 0x46, 0, 1, 0 },
    { 0x50, 0, 1, 0 },
    { 0x58, 0, 1, 0 },
    { 0x5D, 0, 1, 0 },
    { 0x63, 0, 1, 0 },
    { 0x67, 0, 1, 0 },
    { 0x6C, 0, 1, 0 },
    { 0x74, 0, 1, 0 },
    { 0x78, 0, 1, 0 },
    { 0x7F, 0, 1, 0 },
    { 0x81, 0, 1, 0 },
    { 0x85, 0, 1, 0 },
    { 0x8C, 0, 1, 0 },
    { 0x90, 0, 1, 0 },
    { 0x96, 0, 1, 0 },
    { 0x9C, 0, 1, 0 },
    { 0x9C, 0, 1, 0 },
    { 0x9C, 0, 1, 0 },
    { 0x9C, 0, 1, 0 },
    { 0x9C, 0, 1, 0 },
};

/* Pages of each file, in Japanese, English, German, French, Spanish and Italian */
u8 file_pages[][6] = {
    { 5, 5, 5, 5, 5, 5 },
    { 6, 7, 7, 7, 7, 7 },
    { 4, 4, 4, 4, 4, 4 },
    { 5, 5, 5, 5, 5, 5 },
    { 2, 2, 2, 2, 2, 2 },
    { 5, 5, 5, 5, 5, 5 },
    { 6, 6, 6, 6, 6, 6 },
    { 4, 4, 4, 4, 4, 4 },
    { 5, 5, 5, 5, 5, 5 },
    { 6, 7, 7, 7, 7, 7 },
    { 5, 5, 5, 5, 5, 5 },
    { 4, 4, 4, 4, 4, 4 },
    { 4, 4, 4, 4, 4, 4 },
    { 4, 7, 7, 7, 7, 7 },
    { 6, 10, 10, 10, 10, 10 },
    { 7, 8, 8, 8, 8, 8 },
    { 5, 5, 5, 5, 5, 5 },
    { 5, 6, 6, 6, 6, 6 },
    { 4, 4, 4, 4, 4, 4 },
    { 4, 5, 5, 5, 5, 5 },
    { 6, 8, 8, 8, 8, 8 },
    { 3, 4, 4, 4, 4, 4 },
    { 6, 7, 7, 7, 7, 7 },
    { 2, 2, 2, 2, 2, 2 },
    { 4, 4, 4, 4, 4, 4 },
    { 5, 7, 7, 7, 7, 7 },
    { 4, 4, 4, 4, 4, 4 },
    { 4, 6, 6, 6, 6, 6 },
    { 5, 6, 6, 6, 6, 6 },
    { 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1 },
};

/* How many pictures a file has, and the first page of each */
u8 tpl_page_JPN[][8] = {
    { 5, 1, 2, 3, 4, 5, 0, 0 },
    { 2, 1, 5, 0, 0, 0, 0, 0 },
    { 4, 1, 2, 3, 4, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 2, 1, 5, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 5, 1, 2, 3, 4, 5, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 2, 1, 3, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 2, 1, 5, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 2, 1, 4, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
};

u8 tpl_page_USA[][8] = {
    { 5, 1, 2, 3, 4, 5, 0, 0 },
    { 2, 1, 5, 0, 0, 0, 0, 0 },
    { 4, 1, 2, 3, 4, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 2, 1, 5, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 5, 1, 2, 3, 4, 5, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 2, 1, 3, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 2, 1, 6, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 2, 1, 4, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 },
};

static FILE_LIST file_list[FILE_KIND_NUM][FILE_LIST_NUM];
u32 log_addr[34];

/* Files of a kind */
static int fileNum(u32 kind)
{
    int num;

    switch (kind) {
    case 0:
        num = 12;
        break;
    case 1:
        if (pG->level <= 3) {
            num = 9;
        } else {
            num = 10;
        }
        break;
    case 2:
        num = 7;
        break;
    case 3:
        num = 5;
        break;
    default:
        num = 0;
        break;
    }
    return num;
}

/* Lines of a kind: the one of the chapter has the last talk over the radio in front. */
static int fileLineNum(int kind)
{
    SUB_SCREEN* wk = &SubScreenWk;
    int num = fileNum(kind);

    if (!SYS_CK(SYSTEM_FLAG_13)) {
        if (kind == wk->map_no - 1) {
            num++;
        }
    }
    return num;
}

static int fileCompare(const void* a, const void* b)
{
    return ((FILE_LIST*)a)->no - ((FILE_LIST*)b)->no;
}

/* The files that the player has, in the order in which he found them */
static void fileListInit()
{
    u16 id[FILE_KIND_NUM][FILE_LIST_NUM] = {
        { 0xAC, 0xAD, 0xAE, 0xAF, 0xB0, 0xB1, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6, 0xB7 },
        { 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x50, 0xF4, 0x4F },
        { 0xF5, 0xF6, 0xF7, 0xF8, 0xF9, 0xFA, 0xFB },
        { 0x106, 0x107, 0x108, 0x109, 0x10A },
    };

    for (int i = 0; i < FILE_KIND_NUM; i++) {
        for (int j = 0; j < fileNum(i); j++) {
            cItem* item = ItemMgr.search(id[i][j]);

            if (item) {
                file_list[i][j].id = item->id;
                file_list[i][j].no = item->file_no;
            } else {
                file_list[i][j].id = FILE_NONE;
                file_list[i][j].no = 0xFF;
            }
        }
        qsort(file_list[i], fileNum(i), sizeof(FILE_LIST), fileCompare);
    }
}

static u16 fileId(int kind, int no) { return file_list[kind][no].id; }

static int filePageNum(int no)
{
    int num;

    if (isJapanese()) {
        num = file_pages[no][0];
    } else if (isEnglishUS()) {
        num = file_pages[no][1];
    } else if (isGerman()) {
        num = file_pages[no][2];
    } else if (isFrench()) {
        num = file_pages[no][3];
    } else if (isSpanish()) {
        num = file_pages[no][4];
    } else if (isItalian()) {
        num = file_pages[no][5];
    } else {
        num = file_pages[no][1];
    }
    return num;
}

static u32 mesAttr(u32 type)
{
    u32 attr = 0;

    switch (type) {
    case 1:
        attr = 0x30054;
        break;
    case 2:
        attr = 0x80054;
        break;
    case 3:
        attr = 0x3010054;
        break;
    }
    return attr;
}

/* The picture behind a page, from 1 on */
static int tplNo(int no, int page)
{
    int ret = 0;

    if (no < 0) {
        return 1;
    }
    if (no >= 0x32) {
        no -= 0x15;
    }
    if (isJapanese()) {
        int num = tpl_page_JPN[no][0];

        for (int i = 0; i < num; i++) {
            if (page + 1 >= tpl_page_JPN[no][1 + i]) {
                ret++;
            } else {
                break;
            }
        }
    } else {
        int num = tpl_page_USA[no][0];

        for (int i = 0; i < num; i++) {
            if (page + 1 >= tpl_page_USA[no][1 + i]) {
                ret++;
            } else {
                break;
            }
        }
    }
    return ret;
}

static void logAddrInit(SUB_SCREEN* wk)
{
    u32* adr = log_addr;

    *adr++ = DataAdr(wk->file_data, 10);
    *adr++ = DataAdr(wk->file_data, 11);
    *adr++ = DataAdr(wk->file_data, 12);
    *adr++ = DataAdr(wk->file_data, 13);
    *adr++ = DataAdr(wk->file_data, 14);
    *adr++ = DataAdr(wk->file_data, 15);
    *adr++ = DataAdr(wk->file_data, 16);
    *adr++ = DataAdr(wk->file_data, 17);
    *adr++ = DataAdr(wk->file_data, 18);
    *adr++ = DataAdr(wk->file_data, 19);
    *adr++ = DataAdr(wk->file_data, 20);
    *adr++ = DataAdr(wk->file_data, 21);
    *adr++ = DataAdr(wk->file_data, 22);
    *adr++ = DataAdr(wk->file_data, 23);
    *adr++ = DataAdr(wk->file_data, 24);
    *adr++ = DataAdr(wk->file_data, 25);
    *adr++ = DataAdr(wk->file_data, 26);
    *adr++ = DataAdr(wk->file_data, 27);
    *adr++ = DataAdr(wk->file_data, 28);
    *adr++ = DataAdr(wk->file_data, 29);
    *adr++ = DataAdr(wk->file_data, 30);
    *adr++ = DataAdr(wk->file_data, 31);
    *adr++ = DataAdr(wk->file_data, 32);
    *adr++ = DataAdr(wk->file_data, 33);
}

static void fileCameraInit(SUB_SCREEN* wk, CAMERA* camera) { sscrnCameraInit(wk, camera); }

void SsFileInit::init(SUB_SCREEN* wk)
{
    if (wk->open_flag == SS_OPEN_FILE) {
        step = 2;
    } else {
        step = 0;
    }
}

void SsFileInit::move(SUB_SCREEN* wk)
{
    static int time = 0;
    static int read_id;
    u32 mram_size;
    u32 aram_size;

    switch (step) {
    case 0:
        if (wk->exit_func(wk) == 1) {
            if (wk->old_screen_no == 2) {
                wk->model_off = 1;
            }
            IdSubErase();
            IdNumErase();
            IdFreeBuffer();
            IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->cmmn_data, 12), 0xFF, (ID_CLASS)0x14, 5, 6, 0);
            time = 0;
            step++;
        }
        break;
    case 1:
        time--;
        if (time < 0) {
            step++;
        }
        break;
    case 2:
        IdSys.dispSw(ID_LIFE_METER, true);
        IdSys.dispSw(ID_WEAPON, true);
        IdSub.dispSw(ID_SS_MONEY, true);
        sscrnDataFilename(wk, "ss_file.dat");
        read_id = DvdReadN(wk->path, (u32)wk->read_buff, 0, 0, 0, 0, SOURCE_FILE, 0x269);
        if (read_id <= 0) {
            break;
        }
        if (wk->old_screen_no == 2 && wk->open_flag != SS_OPEN_FILE) {
            sscrnModelFree(wk);
            generalModelAlloc(wk);
            playerModelInit();
            sscrnLightClear(wk);
            LifeMeter* life = &Cckpt.life_meter;
            life->fix(1);
            life->frameIn();
        } else {
            sscrnModelClear(wk);
        }
        wk->model_off = 0;
        step++;
    case 3:
        if (Dvd.ReadCheck(read_id, &mram_size, &aram_size, NULL) != 1) {
            break;
        }
        wk->file_data = wk->read_buff;
        step++;
    case 4:
        if (wk->open_flag == SS_OPEN_FILE) {
            FadeIn(0, 5);
        }
        change(0, wk);
        break;
    }
    if (wk->old_screen_no == 2 && wk->open_flag != SS_OPEN_FILE) {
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

/* The number of a file, from 1 on */
static int fileNo(u16 id)
{
    if (id >= 0xAC && id < 0xB8) {
        return id - 0xAB;
    }
    if (id >= 0x48 && id < 0x51) {
        return id - 0x3B;
    }
    if (id >= 0xF4 && id < 0xFE) {
        return id - 0xDE;
    }
    if (id >= FILE_EX_FIRST && id <= FILE_EX_LAST) {
        return id - 0xE8;
    }
    return 0;
}

static bool isExFile(u16 id)
{
    bool ret = false;

    switch (id) {
    case ITEM_FILE_MISSION_DIRECTIVES_1:
    case ITEM_FILE_MISSION_DIRECTIVES_2:
    case ITEM_FILE_MISSION_DIRECTIVES_3:
    case ITEM_FILE_MISSION_DIRECTIVES_4:
    case ITEM_FILE_MISSION_DIRECTIVES_5:
        ret = true;
        break;
    }
    return ret;
}

/* The kind that is shown first, by the chapter */
static int firstKind(int chapter)
{
    if (SYS_CK(SYSTEM_FLAG_13)) {
        return 3;
    }
    switch (chapter) {
    case 1:
    case 2:
    case 3:
        return chapter - 1;
    case 5:
        return 3;
    }
    return 0;
}

/* The file that is read next */
#define FILE_SET(file, file_no)                                                        \
    {                                                                                  \
        FILE_MSG* msg = &file_msg_tbl[(file_no) - 1];                                  \
        (file)->mes_no = msg->mes_no;                                                  \
        (file)->color = msg->color;                                                    \
        (file)->attr = mesAttr(msg->attr);                                             \
        (file)->layout = msg->layout;                                                  \
        (file)->page_num = filePageNum((file_no) - 1);                                 \
        (file)->page = 0;                                                              \
    }

void SsFileMain::init(SUB_SCREEN* wk)
{
    select = new FileSelect;
    display = new MessageDisplay;
    select->setChild(0, display);
    display->setChild(0, select);
    fileCameraInit(wk, &pG->camera);
    IdTexDataLoad(DataAdr(wk->file_data, 6), TEX_OWNER_SS);
    if (!IdSub.setCk((ID_CLASS)0x14)) {
        IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->cmmn_data, 12), 0xFF, (ID_CLASS)0x14, 5, 6, 0);
    }
    IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->file_data, 7), 0xFF, ID_FILE, 3, 2, 0);
    IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->file_data, 9), 0xFF, ID_PAPER, 13, 4, 0);
    IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->file_data, 8), 0xFF, ID_PAGE, 13, 2, 0);
    IdSub.unitPtr(0, ID_PAPER)->be_flag &= ~ID_BE_TRANS;
    IdSub.unitPtr(0, ID_PAGE)->be_flag &= ~ID_BE_TRANS;
    IdSub.unitPtr(0, ID_PAGE)->stop_flag |= 0xF;
    IdSub.unitPtr(4, ID_PAGE)->be_flag &= ~ID_BE_TRANS;
    sscrnLightCreate(wk, DataAdr(wk->cmmn_data, 18));
    if (wk->old_screen_no == 2 && wk->open_flag != SS_OPEN_FILE) {
        wk->pl_fade_out = 0;
        wk->pl_fade_time = 10;
    }
    MesData.setAddr(DataAdr(wk->cmmn_data, 5), 0, 1);
    MesData.setAddr(DataAdr(wk->file_data, 5), 2, 1);
    sscrnMainMenuInit(wk, false);
    step = 0;
    wk->file = (SS_FILE_WORK*)mem_alloc(sizeof(SS_FILE_WORK), NULL, 0, true, 13, 16);
    wk->file->step = 0;
    wk->file->kind = firstKind(wk->map_no);
    wk->file->line = 0;
    wk->file->top = 0;
    wk->file->is_log = 0;
    wk->file->is_found = 0;
    wk->file->is_ex = 0;
    wk->file_tpl = (s32)mem_alloc(0x20800, NULL, 0, true, 13, 16);
    cMes.setLayout(0, MessageControl::LAYOUT_TYPE_SUB_SCREEN);
    if (wk->open_flag == SS_OPEN_FILE) {
        int no = fileNo(wk->get_id);

        ItemMgr.get(wk->get_id, 0);
        wk->is_got = 1;
        switch (wk->get_id) {
        case 0xAC:
        case 0xAE:
        case 0xB4:
            wk->file->is_found = 1;
            break;
        }
        if (pSys->language == 0) {
            cMes.setupFont(0x1C, 0x1C, (u8*)DataAdr(wk->file_data, 4), 2);
        }
        FILE_SET(wk->file, no);
        wk->file->is_log = 0;
        wk->file->no = no;
        if (isEnglishUS() && wk->file->mes_no == 0x3F) {
            wk->file->mes_no = 0x9D;
        }
        if (isExFile(wk->get_id)) {
            wk->file->is_ex = 1;
        } else {
            wk->file->is_ex = 0;
        }
        switch (wk->get_id) {
        case 0x106:
        case 0x107:
        case 0x108:
        case 0x109:
        case 0x10A:
            wk->file->is_voice = 1;
            wk->file->voice = SndStrReq(0, 0x44, 0x80000003, 0, 0, 0.0f);
            break;
        default:
            wk->file->is_voice = 0;
            break;
        }
        now = display;
        now->init(wk);
        is_begin = 0;
    } else {
        now = select;
        SndCall(0, 0x1E, NULL, 0, 0, NULL);
        is_begin = 1;
        time = 0;
        wk->file->is_voice = 0;
    }
    fileListInit();
}

void SsFileMain::move(SUB_SCREEN* wk)
{
    switch (step) {
    case 0:
        after = now->exec(wk);
        if (now == select) {
            switch (((FileSelect*)now)->result) {
            case 2:
                step = 1;
                wk->exit_flag |= 0x10;
                sscrnMainMenuInit(wk, true);
                SndCall(0, 0xA, NULL, 0, 0, NULL);
                break;
            case 1:
                wk->exit_flag |= 0x10;
                change(4, wk);
                break;
            }
        }
        if (now == display) {
            if (((MessageDisplay*)now)->result == 1) {
                wk->exit_flag |= 0x10;
                change(4, wk);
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
                change(1, wk);
                break;
            case 3:
                wk->file->step = 0;
                sscrnMainMenuInit(wk, false);
                step = 0;
                break;
            case 2:
                change(3, wk);
                break;
            case 4:
                change(4, wk);
                break;
            }
        }
        if (Key.trg & KEY_LIST_RIGHT) {
            wk->file->step = 0;
            sscrnMainMenuInit(wk, false);
            step = 0;
            SndCall(0, 0x20, NULL, 0, 0, NULL);
        }
        fileListDisp(wk, FILE_LINE_NUM);
        break;
    }
    if (is_begin) {
        time++;
        if (time > 10) {
            is_begin = 0;
            SndCall(0, 0x1F, NULL, 0, 0, NULL);
        }
    }
}

static void fileFadeOut(SUB_SCREEN*);
static int fileExit(SUB_SCREEN*);

void SsFileMain::quit(SUB_SCREEN* wk)
{
    delete select;
    delete display;
    Mem_free((void*)wk->file_tpl);
    Mem_free(wk->file);
    fileFadeOut(wk);
    wk->exit_func = fileExit;
}

static void fileFadeOut(SUB_SCREEN* wk)
{
    IdSub.unitPtr(0, ID_FILE)->stop_flag |= 1;
    if (wk->menu_cursor == 2) {
        Cckpt.life_meter.frameOut();
        wk->pl_fade_out = 1;
    }
}

static int fileExit(SUB_SCREEN* wk) { return IdSub.unitPtr(0, ID_FILE)->end_flag & 1; }

/* Is the key pressed that leads back from a file that was just found? */
static int isFoundKey(SUB_SCREEN* wk)
{
    if (wk->file->is_found && (Key.trg & KEY_FILE)) {
        return 1;
    }
    return 0;
}

/* The colour of a unit becomes one of the texts. */
#define MES_COLOR_SET(no, unit)                                \
    {                                                          \
        mes_col_tbl[no] = (u8)(unit)->r << 24;       \
        mes_col_tbl[no] |= (u8)(unit)->g << 16;      \
        mes_col_tbl[no] |= (u8)(unit)->b << 8;       \
        mes_col_tbl[no] |= (u8)(unit)->a;            \
    }

/* The list; disp_num lines of it are seen. */
static void fileListDisp(SUB_SCREEN* wk, int disp_num)
{
    static int font_w = 0x11;
    static int font_h = 0x13;
    static int font_space = 0;
    static int line_font_w = 0x11;
    static int line_font_h = 0x13;
    static int line_font_space = 0;
    SS_FILE_WORK* file = wk->file;
    int top = file->top;
    int n = 0;
    int num = fileLineNum(file->kind);

    dispScrollBar(top, disp_num, num, IdSub.unitPtr(0xFC, ID_FILE), IdSub.unitPtr(0xFE, ID_FILE), IdSub.unitPtr(0xFD, ID_FILE));
    if (file->step == 2) {
        IdSub.unitPtr(1, ID_FILE)->be_flag &= ~ID_BE_TRANS;
    } else {
        IdSub.unitPtr(1, ID_FILE)->be_flag |= ID_BE_TRANS;
    }
    if (file->step == 0) {
        ID_UNIT* unit = IdSub.unitPtr(0x10, ID_FILE);
        IdSub.unitPtr(1, ID_FILE)->pos = unit->pos;
    }
    /* the colours of the texts are those of two units */
    ID_UNIT* color_unit = IdSub.unitPtr(0xF9, ID_FILE);
    MES_COLOR_SET(8, color_unit);
    color_unit = IdSub.unitPtr(0xF8, ID_FILE);
    MES_COLOR_SET(9, color_unit);

    ID_UNIT* title = IdSub.unitPtr(0x20, ID_FILE);
    int title_x = (int)((title->pos.x + 320.0f) * 0.8f);
    int title_y = (int)((240.0f - title->pos.y) * 0.8f);
    cMes.setFontSize(4, font_w, font_h);
    cMes.setCharSpace(4, font_space);
    cMes.setLineSpace(4, 0);
    int mes;
    switch (file->kind) {
    case 0:
    default:
        mes = 3;
        break;
    case 1:
        mes = 4;
        break;
    case 2:
        mes = 5;
        break;
    case 3:
        mes = 0x40;
        break;
    }
    cMes.MesSet(mes, title_x, title_y, 0x20081, 4, 8, 3);

    for (int i = top; i < top + disp_num; i++, n++) {
        int id = 0;
        u8 color;
        u8 no;

        if (file->step == 1) {
            ID_UNIT* unit = IdSub.unitPtr(n + 0x11, ID_FILE);
            if (i == file->line) {
                IdSub.unitPtr(1, ID_FILE)->pos = unit->pos;
            }
        }
        if (i == 0 && fileNum(file->kind) != fileLineNum(file->kind)) {
            color = 9;
            if (OpeGetMdtNo() != LOG_NONE) {
                color = 8;
            }
        } else {
            if (fileNum(file->kind) != fileLineNum(file->kind)) {
                id = fileId(file->kind, i - 1);
            } else {
                id = fileId(file->kind, i);
            }
            if (id == FILE_NONE) {
                continue;
            }
            color = 8;
        }
        ID_UNIT* pos = IdSub.unitPtr(n + 0x21, ID_FILE);
        int x = (int)((pos->pos.x + 320.0f) * 0.8f);
        int y = (int)((240.0f - pos->pos.y) * 0.8f);
        no = n + 8;
        cMes.setFontSize(no, line_font_w, line_font_h);
        cMes.setCharSpace(no, line_font_space);
        cMes.setLineSpace(no, 0);
        if (i == 0 && fileNum(file->kind) != fileLineNum(file->kind)) {
            cMes.MesSet(2, x, y, 0x20081, no, color, 3);
        } else {
            cMes.MesSet(id, x, y, 0x20088, no, color, 4);
        }
    }
}

void FileSelect::init(SUB_SCREEN* wk) {}

void FileSelect::move(SUB_SCREEN* wk)
{
    SS_FILE_WORK* file = wk->file;
    bool is_disp = true;

    result = 0;
    if (sscrnKey2Game(wk) || isFoundKey(wk)) {
        if (file->is_voice) {
            SndStrReq(file->voice, 4, 0xC8, 0);
        }
        result = 1;
    } else {
        switch (file->step) {
        case 0:
            if (Key.trg & (KEY_CANCEL | KEY_LIST_LEFT)) {
                if (wk->open_flag != SS_OPEN_FILE) {
                    file->step = 2;
                    result = 2;
                }
            } else if (Key.trg & (KEY_DECIDE | KEY_LIST_RIGHT)) {
                file->step = 1;
                SndCall(0, 0x20, NULL, 0, 0, NULL);
            } else if (!SYS_CK(SYSTEM_FLAG_13)) {
                s8 old = file->kind;

                if (Key.rep & KEY_UP) {
                    file->kind--;
                }
                if (Key.rep & KEY_DOWN) {
                    file->kind++;
                }
                if (pG->clear_cnt) {
                    file->kind = CLAMP(file->kind, 0, 2);
                } else if (wk->map_no > 0) {
                    file->kind = CLAMP(file->kind, 0, wk->map_no - 1);
                } else {
                    file->kind = 0;
                }
                if (old != file->kind) {
                    file->top = 0;
                    file->line = 0;
                    SndCall(0, 0x21, NULL, 0, 0, NULL);
                }
            }
            break;
        case 1:
            if ((Key.trg & KEY_CANCEL) || ((Key.trg & KEY_LIST_LEFT) && file->line == 0)) {
                file->step = 0;
                SndCall(0, 0x20, NULL, 0, 0, NULL);
            } else if (Key.trg & KEY_DECIDE) {
                int is_ok = 0;

                if (file->line == 0 && fileNum(file->kind) != fileLineNum(file->kind)) {
                    int no = OpeGetMdtNo();

                    if (no != LOG_NONE) {
                        cMes.DeleteAll();
                        logAddrInit(wk);
                        MesData.setAddr(log_addr[no], 2, 1);
                        file->mes_no = 0;
                        file->color = 0;
                        file->attr = mesAttr(3);
                        file->layout = 2;
                        file->page_num = MesData.getMesNum(2);
                        file->page = 0;
                        file->no = 0;
                        file->is_log = 1;
                        is_ok = 1;
                    }
                } else {
                    u16 id;

                    if (fileNum(file->kind) != fileLineNum(file->kind)) {
                        id = fileId(file->kind, file->line - 1);
                    } else {
                        id = fileId(file->kind, file->line);
                    }
                    if (id != FILE_NONE) {
                        cMes.DeleteAll();
                        MesData.setAddr(DataAdr(wk->file_data, 5), 2, 1);
                        int no = fileNo(id);
                        FILE_SET(file, no);
                        file->no = no;
                        file->is_log = 0;
                        if (isEnglishUS() && wk->file->mes_no == 0x3F) {
                            wk->file->mes_no = 0x9D;
                        }
                        if (isExFile(id)) {
                            wk->file->is_ex = 1;
                        } else {
                            wk->file->is_ex = 0;
                        }
                        is_ok = 1;
                    }
                }
                if (is_ok == 1) {
                    change(0, wk);
                    SndCall(0, 4, NULL, 0, 0, NULL);
                    is_disp = false;
                } else {
                    SndCall(0, 0x24, NULL, 0, 0, NULL);
                }
            } else {
                s8 old = file->line;

                if (Key.rep & KEY_LIST_LEFT) {
                    file->line--;
                }
                if (Key.rep & KEY_LIST_RIGHT) {
                    file->line++;
                }
                file->line = CLAMP(file->line, 0, fileLineNum(file->kind) - 1);
                if (old != file->line) {
                    SndCall(0, 0x20, NULL, 0, 0, NULL);
                }
                if (file->line > file->top + FILE_LINE_NUM - 1) {
                    file->top = file->line - (FILE_LINE_NUM - 1);
                }
                if (file->line < file->top) {
                    file->top = file->line;
                }
            }
            break;
        }
    }
    if (is_disp) {
        fileListDisp(wk, FILE_LINE_NUM);
    }
}

void FileSelect::quit(SUB_SCREEN* wk) {}

/* Whose words are read in a talk over the radio */
void OpeMesName(SUB_SCREEN* wk)
{
    static float name_x = -192.0f;
    static float name_y = -72.0f;
    ID_UNIT* unit = IdSub.unitPtr(0xFE, ID_PAGE);
    int x = 0;
    int y = 0;

    if (unit) {
        x = (int)((name_x + 320.0f) * 0.8f);
        y = (int)((name_y + 240.0f) * 0.8f);
    }
    u32 name[4] = { 0x3B, 0x3C, 0x3D, 0x3E };
    s8 no = cMes.getMes(0)->speaker;

    if (no == -1) {
        return;
    }
    if (no != wk->speaker) {
        if (no < 4) {
            u32 attr = wk->file->attr;

            attr &= ~4;
            attr |= 0x20001;
            attr &= ~0x10000;
            cMes.MesSet(name[no], x, y, attr, 1, wk->file->color, 3);
        }
        wk->speaker = no;
    }
}

static int isLastPage(SUB_SCREEN* wk)
{
    SS_FILE_WORK* file = wk->file;

    if (file->is_log == 1) {
        if (file->page >= file->page_num - 1 && (cMes.getMes(0)->flag & 2)) {
            return 1;
        }
    } else {
        if (file->page >= file->page_num - 1) {
            return 1;
        }
    }
    return 0;
}

void MessageDisplay::init(SUB_SCREEN* wk)
{
    ID_UNIT* pos = IdSub.unitPtr(0xFE, ID_PAGE);
    ID_UNIT* unit;

    x = (int)((pos->pos.x + 320.0f) * 0.8f);
    y = (int)((240.0f - pos->pos.y) * 0.8f);
    if (pSys->language == 0) {
        cMes.setupFont(0x1C, 0x1C, (u8*)DataAdr(wk->file_data, 4), 2);
    }
    switch (wk->file->layout) {
    case 0:
        cMes.setLayout(0, MessageControl::LAYOUT_TYPE_FILE_0);
        break;
    case 1:
        cMes.setLayout(0, MessageControl::LAYOUT_TYPE_FILE_1);
        break;
    case 2:
        cMes.setLayout(0, MessageControl::LAYOUT_TYPE_TALK);
        cMes.setLayout(1, MessageControl::LAYOUT_TYPE_TALK);
        wk->speaker = -1;
        cMes.setSpeaker(0, -1);
        break;
    }
    if (!wk->file->is_ex) {
        cMes.MesSet(wk->file->mes_no + wk->file->page, x, y, wk->file->attr, 0, wk->file->color, 2);
    }
    IdSub.unitPtr(0, ID_PAPER)->be_flag |= ID_BE_TRANS;
    IdSub.unitPtr(0, ID_PAGE)->be_flag |= ID_BE_TRANS;
    IdSub.unitPtr(0, ID_PAGE)->stop_flag &= 0xF0;
    unit = IdSub.unitPtr(0xFC, ID_PAGE);
    if (wk->file->layout == 1) {
        unit->pos = IdSub.unitPtr(0xFD, ID_PAGE)->pos;
    } else {
        unit->pos = IdSub.unitPtr(0xFB, ID_PAGE)->pos;
    }
    step = 0;
    tpl_step = 0;
    is_wait = 1;
}

/* A digit of the numbers of the pages */
#define PAGE_DIGIT(unit_no, digit)                     \
    {                                                  \
        unit = IdSub.unitPtr(unit_no, ID_PAGE);        \
        unit->anm_flag |= 2;                         \
        unit->ptn_no = digit;                      \
    }

/* No more pictures: the file goes away. */
#define TPL_CANCEL                                     \
    if (tpl_step == 2) {                               \
        Dvd.ReadCancel(tpl_id, 0x40);                  \
    } else {                                           \
        tpl_step = 3;                                  \
        is_wait = 0;                                   \
    }

void MessageDisplay::move(SUB_SCREEN* wk)
{
    static char tpl_name[] = "SS/___/f00a.tpl";
    static int tpl_x = 0;
    static int tpl_y = 0x38;
    static u32 tpl_id;
    static u16 tpl_now;
    SS_FILE_WORK* file = wk->file;
    int no = file->page;
    ID_UNIT* unit;

    if (file->layout == 2) {
        OpeMesName(wk);
    }
    result = 0;
    switch (step) {
    case 0:
        if ((Key.trg & KEY_CANCEL) || isFoundKey(wk)) {
            TPL_CANCEL
            if (isFoundKey(wk)) {
                result = 1;
            }
            step = 1;
            return;
        }
        if ((Key.trg & KEY_DECIDE) || (!isLastPage(wk) && (Key.trg & KEY_DOWN))) {
            if (file->is_log == 1) {
                cMes.WaitEnd(0);
                if (cMes.getMes(0)->flag & 2) {
                    file->page++;
                    if (file->page >= file->page_num) {
                        TPL_CANCEL
                        step = 1;
                        return;
                    }
                }
            } else {
                if (isLastPage(wk)) {
                    TPL_CANCEL
                    step = 1;
                    return;
                }
                file->page++;
                goto page_set;
            }
        }
        if (Key.trg & KEY_UP) {
            if (file->is_log != 1 && file->page) {
                file->page--;
            }
        }
    page_set:
        if (no != file->page) {
            cMes.MesSet(file->mes_no + file->page, x, y, file->attr, 0, file->color, 2);
            SndCall(0, 0x22, NULL, 0, 0, NULL);
        }
        break;
    case 1:
        IdSub.unitPtr(0, ID_PAGE)->stop_flag |= 0xF;
        SndCall(0, 0x23, NULL, 0, 0, NULL);
        step = 2;
        break;
    case 2:
        if (IdSub.unitPtr(0, ID_PAGE)->color_frame == 0) {
            change(0, wk);
        }
        break;
    }

    if (is_wait == 1) {
        tpl_now = TPL_NONE;
    }
    if (wk->file->is_ex == 1) {
        no = file->no + 0x15;
    } else {
        no = file->no;
    }
    u16 tpl = tplNo(no - 1, file->page);
    switch (tpl_step) {
    case 0:
        if (tpl_now != tpl || is_wait == 1) {
            tpl_step = 1;
        }
        if (!is_wait) {
            if (tpl != TPL_NONE) {
                float w = Screen.w;

                ss_Draw_tpl(wk->file_tpl, 0, tpl_x, tpl_y, (int)w, 0x150, 13, 3);
            }
        }
        break;
    case 1:
        if (is_wait == 1) {
            is_wait = 0;
        }
        sprintf(tpl_name, "SS/___/f%02dA.tpl", no);
        setLangExt3(&tpl_name[3]);
        tpl_name[10] = tpl + 'a' - 1;
        tpl_id = DvdReadN(tpl_name, wk->file_tpl, 0, 0, 0, 0, SOURCE_FILE, 0x7A1);
        tpl_step = 2;
        tpl_now = tpl;
        break;
    case 2:
        if (Dvd.ReadCheck(tpl_id, NULL, NULL, NULL)) {
            is_wait = 0;
            tpl_step = 0;
        } else if (tpl_now != tpl) {
            Dvd.ReadCancel(tpl_id, 0x40);
            tpl_step = 1;
        }
        break;
    }

    if (file->is_log || file->is_ex) {
        IdSub.unitPtr(0xFC, ID_PAGE)->be_flag &= ~ID_BE_TRANS;
    } else {
        int page_digit[2];
        int num_digit[2];
        int num;

        IdSub.unitPtr(0xFC, ID_PAGE)->be_flag |= ID_BE_TRANS;
        num = file->page + 1;
        for (int i = 0; i < 2; i++) {
            page_digit[i] = num % 10;
            num /= 10;
        }
        num = file->page_num;
        for (int i = 0; i < 2; i++) {
            num_digit[i] = num % 10;
            num /= 10;
        }
        if (file->page_num < 10) {
            IdSub.unitPtr(0x10, ID_PAGE)->be_flag &= ~ID_BE_TRANS;
            IdSub.unitPtr(0x13, ID_PAGE)->be_flag &= ~ID_BE_TRANS;
            PAGE_DIGIT(0x11, page_digit[0])
            PAGE_DIGIT(0x12, num_digit[0])
        } else {
            IdSub.unitPtr(0x10, ID_PAGE)->be_flag |= ID_BE_TRANS;
            IdSub.unitPtr(0x13, ID_PAGE)->be_flag |= ID_BE_TRANS;
            PAGE_DIGIT(0x10, page_digit[1])
            PAGE_DIGIT(0x11, page_digit[0])
            PAGE_DIGIT(0x12, num_digit[1])
            PAGE_DIGIT(0x13, num_digit[0])
        }
    }

    ID_UNIT* prev = IdSub.unitPtr(1, ID_PAGE);
    if (file->page == 0) {
        prev->be_flag &= ~ID_BE_TRANS;
    } else {
        prev->be_flag |= ID_BE_TRANS;
    }
    ID_UNIT* next_page = IdSub.unitPtr(2, ID_PAGE);
    ID_UNIT* end = IdSub.unitPtr(3, ID_PAGE);
    if (isLastPage(wk)) {
        next_page->be_flag &= ~ID_BE_TRANS;
        end->be_flag |= ID_BE_TRANS;
    } else {
        next_page->be_flag |= ID_BE_TRANS;
        end->be_flag &= ~ID_BE_TRANS;
    }
    if (file->is_log == 1) {
        prev->be_flag &= ~ID_BE_TRANS;
    }
}

void MessageDisplay::quit(SUB_SCREEN* wk)
{
    cMes.DeleteAll();
    IdSub.unitPtr(0, ID_PAPER)->be_flag &= ~ID_BE_TRANS;
}
