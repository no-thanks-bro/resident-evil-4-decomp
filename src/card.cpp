#include "card.h"
#include "cockpit.h"
#include "datactrl.h"
#include "dvd.h"
#include "fade.h"
#include "game.h"
#include "global.h"
#include "hermite.h"
#include "id_sys.h"
#include "id_tex.h"
#include "libc.h"
#include "libmc.h"
#include "main_mem.h"
#include "main_sub.h"
#include "mc.h"
#include "merchant.h"
#include "mes.h"
#include "pad.h"
#include "path.h"
#include "ps2card.h"
#include "ps2os.h"
#include "ps2scheduler.h"
#include "ps2snd.h"
#include "roomdata.h"
#include "sce_com.h"
#include "sscrn.h"
#include "tv_mode.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/card.cpp"

#define KEY_UP 0x1000000
#define KEY_DOWN 0x2000000
#define KEY_CANCEL 0x40000000
#define KEY_OK 0x80000000

/* GLOBAL_WORK::field_0x08 */
enum {
    CARD_SYS_LOADED = 0x1,
    CARD_LOADED = 0x4,
    CARD_NO_FADE_OUT = 0x8,
    CARD_NO_FADE_IN = 0x10,
    CARD_CHAPTER = 0x20,  /* what is saved: the end of a chapter */
    CARD_CLEAR = 0x40,    /* the end of the game */
    CARD_SYS_ONLY = 0x80  /* only the system data, without the list */
};

/* cCard::step */
enum {
    CARD_SLOT_SELECT,
    CARD_SLOT_CHECK,
    CARD_DATA_SELECT,
    CARD_MAIN,
    CARD_EXIT,
    CARD_ERROR,       /* and then back to the start */
    CARD_ERROR_SELECT, /* and then back to the list */
    CARD_STEP_7,
    CARD_SYS_MAIN,    /* writes the system data */
    CARD_TV_MODE
};

/* CARD_SLOT_INFO::flag */
enum {
    SLOT_NO_CARD = 0x2,
    SLOT_NO_SPACE = 0x4,
    SLOT_BROKEN = 0x10,
    SLOT_WRONG_DEVICE = 0x20,
    SLOT_FATAL_ERROR = 0x40,
    SLOT_SECTOR_SIZE = 0x80,
    SLOT_SAVE_FILE = 0x100,
    SLOT_SYSTEM_FILE = 0x200,
    SLOT_NO_SPACE_SYSTEM = 0x400,
    SLOT_NO_SPACE_SAVE = 0x800,
    SLOT_NO_SPACE_NEW = 0x1000
};

/* CARD_SLOT_INFO::file */
enum {
    FILE_EXIST = 0x1,
    FILE_BROKEN = 0x2,
    FILE_OLD = 0x4
};

/* cCard::error, besides the results of the card functions */
enum {
    ERR_SECTOR_SIZE = -0x200,
    ERR_NO_SPACE = -0x201,
    ERR_BROKEN_DATA = -0x202,
    ERR_SAVE = -0x203,
    ERR_LOAD = -0x204,
    ERR_CREATE = -0x205,
    ERR_READ_SYSTEM = -0x206,
    ERR_207 = -0x207,
    ERR_CANCEL = -0x208,
    ERR_NO_SPACE_SYSTEM = -0x20A,
    ERR_NO_SPACE_SAVE = -0x20B,
    ERR_NO_SPACE_NEW = -0x20C
};

/* Units of the screen */
enum {
    ID_CARD_BACK = 0x10,
    ID_CARD_WINDOW = 0x11,
    ID_CARD_LIST = 0x18,
    ID_CARD_LINE = 0x40,
    ID_CARD_ADA_LINE = 0x47
};

enum { LIST_LINE_NUM = 7, MES_FLAG_SELECT = 0x800000 };

#define SAVE_CLUSTER 47 /* of a saved game without its icon */

/* Copies of the points and flags of the mercenaries */
struct SAVE_MERC_POINT {
    u32 point[4];
};
struct SAVE_MERC_FLAG {
    u32 flag[2];
};

/* A text of the screen, -1 = in the middle */
struct CARD_MES {
    s16 x;
    s16 y;
    u16 no;
};

static char save_file_name[] = "ss/cmn/save_j.dat"; /* the letter is that of the language */
static char language_mark[] = "jeegfsie";
static int unit_num = 496;
static cCard* pCard = NULL;
static CardID* pCardID = NULL;
static int saved_valid = 0; /* saved_info is that of the card */
static int no_question = 0;
static int format = 0;      /* the player lets the card be formatted */

static CARD_MES card_mes[] = {
    { -1, -1, 0 },
    { -1, -1, 1 },
    { -1, -1, 2 },
    { -1, -1, 3 },
    { -1, -1, 4 },
    { -1, -1, 5 },
    { -1, -1, 6 },
    { -1, -1, 7 },
    { -1, -1, 8 },
    { -1, -1, 9 },
    { -1, -1, 10 },
    { -1, 205, 11 },
    { -1, 210, 12 },
    { -1, 205, 13 },
    { -1, 210, 14 },
    { -1, -1, 15 },
    { -1, 205, 16 },
    { -1, -1, 17 },
    { -1, 205, 18 },
    { -1, 205, 19 },
    { -1, -1, 20 },
    { -1, -1, 21 },
    { -1, -1, 22 },
    { -1, -1, 23 },
    { -1, -1, 24 },
    { -1, -1, 25 },
    { -1, -1, 26 },
    { -1, -1, 27 },
    { -1, -1, 28 },
    { -1, -1, 29 },
    { -1, -1, 30 },
    { -1, -1, 31 },
    { -1, -1, 32 },
    { -1, -1, 33 },
    { -1, -1, 34 },
    { -1, -1, 35 },
    { -1, -1, 36 },
    { -1, -1, 37 },
    { -1, 205, 38 },
    { -1, -1, 39 },
    { -1, -1, 40 },
    { -1, -1, 41 },
    { -1, -1, 42 },
    { -1, -1, 43 },
    { -1, -1, 44 },
    { -1, -1, 45 },
    { -1, -1, 46 },
    { -1, -1, 38 },
    { -1, 205, 47 },
    { -1, 205, 9 },
    { -1, 205, 48 },
    { -1, 205, 49 },
};

static CARD_MES card_mes_us[] = {
    { -1, -1, 0 },
    { -1, -1, 1 },
    { -1, -1, 2 },
    { -1, -1, 3 },
    { -1, -1, 4 },
    { -1, -1, 5 },
    { -1, -1, 6 },
    { -1, -1, 7 },
    { -1, -1, 8 },
    { -1, -1, 9 },
    { -1, -1, 10 },
    { -1, 205, 11 },
    { -1, 210, 12 },
    { -1, 205, 13 },
    { -1, 210, 14 },
    { -1, -1, 15 },
    { -1, 205, 16 },
    { -1, -1, 17 },
    { -1, 205, 18 },
    { -1, 205, 19 },
    { -1, -1, 20 },
    { -1, -1, 21 },
    { -1, -1, 22 },
    { -1, -1, 23 },
    { -1, -1, 24 },
    { -1, -1, 25 },
    { -1, -1, 26 },
    { -1, -1, 27 },
    { -1, -1, 28 },
    { -1, -1, 29 },
    { -1, -1, 30 },
    { -1, -1, 31 },
    { -1, -1, 32 },
    { -1, -1, 33 },
    { -1, -1, 34 },
    { -1, -1, 35 },
    { -1, -1, 36 },
    { -1, -1, 37 },
    { -1, 205, 38 },
    { -1, -1, 39 },
    { -1, -1, 40 },
    { -1, -1, 41 },
    { -1, -1, 42 },
    { -1, -1, 43 },
    { -1, -1, 44 },
    { -1, -1, 45 },
    { -1, -1, 46 },
    { -1, -1, 38 },
    { -1, 205, 47 },
    { -1, 205, 9 },
    { -1, 205, 48 },
    { -1, 205, 49 },
};

/* For each language */
static CARD_MES* card_mes_tbl[8] = {
    card_mes, card_mes_us, card_mes, card_mes, card_mes, card_mes, card_mes, card_mes
};

static s8 start_file = -1; /* where the list begins after an error */

/* For each step what is done when loading, saving and at the first check */
static void (cCard::*card_func[][3])() = {
    { &cCard::slotSelect, &cCard::slotSelect, &cCard::firstCheck20 },
    { &cCard::inSlotCheck, &cCard::inSlotCheck, &cCard::firstCheck00 },
    { &cCard::dataSelect, &cCard::dataSelect, &cCard::firstCheck10 },
    { &cCard::loadMain, &cCard::saveMain, &cCard::firstCheck30 },
    { &cCard::exit, &cCard::exit, &cCard::exit },
    { &cCard::errorDisp, &cCard::errorDisp, &cCard::errorDisp },
    { &cCard::errorDisp, &cCard::errorDisp, &cCard::errorDisp },
    { NULL, NULL, NULL },
    { NULL, &cCard::saveMain, &cCard::createSysfile },
    { NULL, NULL, &cCard::firstCheck20 },
};

static void (CardID::*card_id_func[])(cCard*) = {
    &CardID::wait, &CardID::start, &CardID::normal, &CardID::up_down, &CardID::up_down, &CardID::save
};

static int check_card; /* the card may be taken out or put in while an error is shown */
FUNC_PATH_PTR* g_p_path_org;
HERMITE_1_PTR* g_p_hrmt_org;
B_SPLINE_3_PTR* g_p_spln_org;
Vec g_pos0_org;
static u8 formatting; /* the card is formatted before it is written to */

/* What stood on the card at the last check */
static u8 saved_info[SAVE_FILE_NUM][0x200];
static s32 saved_file[SAVE_FILE_NUM];
static u32 saved_flag;
static u8 saved_num;

static u32 crc_tbl[256];

static bool isAda(SAVE_INFO* info);
static void dispSaveInfo(int no, SAVE_INFO* info, ID_CLASS cls, int broken);
static void setWindow(u32 no, int on);
static void clearSystemFlag();

/* Which version of the game it is */
static inline bool isVersionJpn() { return pSys->field_0x09 == 0; }
static inline bool isVersionUS() { return pSys->field_0x09 == 1; }
static inline bool isVersionUK() { return pSys->field_0x09 == 2; }
static inline bool isVersionGerman() { return pSys->field_0x09 == 3; }
static inline bool isVersionFrench() { return pSys->field_0x09 == 4; }
static inline bool isVersionSpanish() { return pSys->field_0x09 == 5; }
static inline bool isVersionItalian() { return pSys->field_0x09 == 6; }
static inline bool isVersionEurope()
{
    if (isVersionUK() || isVersionGerman() || isVersionFrench() || isVersionSpanish() || isVersionItalian()) {
        return true;
    }
    return false;
}

static inline void cardSe(u16 no)
{
    CoreSeCall(no, NULL, 0, 0, NULL);
}

static inline void listSe(u16 no)
{
    SndCall(0, no, NULL, 0, 0, NULL);
}

/* The clusters of the icon of a saved game */
#define ICON_CLUSTER() ((CARDGetGameIconSize() + 1023) / 1024)

#define LOOP(x, min, max) ((x) < (min) ? (max) : (max) < (x) ? (min) : (x))
#define CLAMP(x, min, max) ((x) < (min) ? (min) : (x) > (max) ? (max) : (x))

cCard::cCard()
{
}

cCard::~cCard()
{
}

void CardInit()
{
    CARDInit();
    CRCInit();
}

void cCard::slotSelect()
{
    flag = 0;
    switch (step2) {
    case 0:
        if (unmount(0) == 1) {
            for (u32 i = 0; i < SAVE_FILE_NUM; i++) {
                slot[0].file[i] = 0;
                slot[2].file[i] = 0;
            }
            step2++;
        }
        break;
    case 1:
        step = CARD_SLOT_CHECK;
        step2 = 0;
        step3 = 0;
        step4 = 0;
        break;
    }
}

void cCard::inSlotCheck()
{
    int ret;

    if (step2 > 8 && CARDProbeEx(slot_no, NULL, NULL) == CARD_RESULT_NOCARD) {
        errorSet(CARD_RESULT_NOCARD, CARD_ERROR);
        slot[slot_no].flag |= SLOT_NO_CARD;
        return;
    }
    switch (step2) {
    case 0:
        setMsgWindow(1, true);
        if (pG->field_0x08 & CARD_SYS_ONLY) {
            cardMesSet(0x2F, 0, 0);
        } else {
            cardMesSet(0x26, 0, 0);
        }
        if (unmount(0) != 1) {
            break;
        }
        step2++;
    case 1:
        ret = existCheck(slot_no, slot[slot_no]);
        if (ret == 0) {
            break;
        }
        if (ret > 0) {
            step2++;
        } else if (ret < 0) {
            errorSet(result, CARD_ERROR);
            break;
        }
    case 2:
        ret = mount(step3, slot[slot_no]);
        if (ret == 0) {
            break;
        }
        if (ret > 0) {
            step2++;
        } else if (ret < 0) {
            errorSet(result, CARD_ERROR);
            break;
        }
    case 3:
        ret = verifyCheck(step3, slot[slot_no]);
        if (ret == 0) {
            break;
        }
        if (ret > 0) {
            step2++;
        } else if (ret < 0) {
            errorSet(result, CARD_ERROR);
            break;
        }
    case 4:
        if (saveFileCheck(step3, slot[slot_no]) != 1) {
            break;
        }
        step2++;
    case 5:
        if (systemFileCheck(step3, slot[slot_no]) != 1) {
            break;
        }
        step2++;
    case 6:
        ret = freeCheck(step3, slot[slot_no]);
        if (ret == 0) {
            break;
        }
        if (ret > 0) {
            step2++;
        } else if (ret < 0) {
            if (mode == ACCESS_FIRST_CHECK) {
                errorSet(result, CARD_ERROR);
                break;
            }
            step2++;
        }
    case 7:
        if (slot_no != 2) {
            if (pG->field_0x08 & CARD_SYS_ONLY) {
                step2++;
            } else {
                setStep(CARD_DATA_SELECT);
            }
        } else {
            if (pG->field_0x08 & CARD_SYS_ONLY) {
                setStep(CARD_SYS_MAIN);
            } else {
                setStep(CARD_DATA_SELECT);
            }
        }
        break;
    case 8: {
        CARD_SLOT_INFO& info = slot[slot_no];

        if (!(info.flag & SLOT_SYSTEM_FILE) && mcGetFolderCluster(0) >= info.free) {
            errorSet(ERR_NO_SPACE_SYSTEM, CARD_ERROR);
            break;
        }
        if (no_question == 0) {
            setMsgWindow(0, true);
            cardMesSet(0x2B, 0, MES_FLAG_SELECT);
            cMes.setCursor(0, 0);
        }
        step2++;
    }
    case 9:
        if (no_question == 0) {
            switch (cMes.getSelect(0)) {
            case 1:
                cardSe(0x38);
                break;
            case 2:
                cardSe(5);
                setStep(CARD_EXIT);
                cMes.DeleteAll();
                return;
            default:
                return;
            }
        }
        if (CARDIsFormat()) {
            setStep(CARD_SYS_MAIN);
        } else {
            setMsgWindow(0, true);
            cardMesSet(5, 0, MES_FLAG_SELECT);
            cMes.setCursor(0, 1);
            step2++;
    case 10:
            switch (cMes.getSelect(0)) {
            case 1:
                cardSe(0x38);
                setStep(CARD_SYS_MAIN);
                format = 1;
                break;
            case 2:
                cardSe(5);
                step2 = 8;
                cMes.DeleteAll();
                setMsgWindow(0, false);
                break;
            }
        }
        break;
    }
}

/* Is the saved game that is chosen one of the other player? */
#define IS_OTHER_PLAYER()                                                                                            \
    ((pG->r_no != 0 && (slot[slot_no].file[file_no] & FILE_EXIST) && !(slot[slot_no].file[file_no] & FILE_BROKEN)    \
      && ((pG->stage != 5 && info[file_no]->stage == 5) || (pG->stage == 5 && info[file_no]->stage != 5)))           \
     || (pG->r_no == 0 && SYS_CK(SYSTEM_FLAG_13) && info[file_no]->stage != 5))

void cCard::dataSelect()
{
    if (CARDProbeEx(slot_no, NULL, NULL) == CARD_RESULT_NOCARD) {
        errorSet(CARD_RESULT_NOCARD, CARD_ERROR);
        slot[slot_no].flag |= SLOT_NO_CARD;
        return;
    }
    switch (step2) {
    case 0:
        if (start_file >= 0) {
            file_no = start_file;
            start_file = -1;
        } else {
            file_no = pG->field_0x05;
        }
        step2++;
        flag |= 2;
        setMsgWindow(1, false);
        cMes.DeleteAll();
    case 1:
        if (pCardID->action == 0) {
            if (Key.rep & (KEY_UP | KEY_DOWN)) {
                if (Key.rep & KEY_UP) {
                    file_no--;
                    pCardID->setAction(1);
                    listSe(0x2F);
                } else if (Key.rep & KEY_DOWN) {
                    file_no++;
                    pCardID->setAction(2);
                    listSe(0x2C);
                }
                file_no = LOOP(file_no, 0, SAVE_FILE_NUM - 1);
            } else if (Key.trg & KEY_CANCEL) {
                step = CARD_ERROR;
                step2 = 2;
                step3 = 0;
                step4 = 0;
                error = 0;
            } else if (Key.trg & KEY_OK) {
                step2++;
                step3 = 0;
                step4 = 0;
            }
        }
        break;
    case 2: {
        CARD_SLOT_INFO& info = slot[slot_no];

        if (info.file[file_no] != 0) {
            if (mode == ACCESS_SAVE) {
                step2 = 3;
                if (slot_no != 2 && !(info.flag & SLOT_SYSTEM_FILE) && mcGetFolderCluster(0) >= info.free) {
                    errorSet(ERR_NO_SPACE_SYSTEM, CARD_ERROR);
                }
            } else if (info.file[file_no] & FILE_BROKEN) {
                errorSet(ERR_BROKEN_DATA, CARD_ERROR_SELECT);
                start_file = file_no;
            } else {
                step2 = 5;
            }
        } else if (mode == ACCESS_SAVE) {
            if (slot_no == 2) {
                step2 = 4;
            } else {
                step2 = 4;
                if (!(info.flag & SLOT_SYSTEM_FILE)) {
                    int num = mcGetFolderCluster(0);

                    num += SAVE_CLUSTER + ICON_CLUSTER();
                    if (num >= info.free) {
                        errorSet(ERR_NO_SPACE, CARD_ERROR);
                    }
                } else {
                    if (ICON_CLUSTER() + SAVE_CLUSTER >= info.free) {
                        errorSet(ERR_NO_SPACE, CARD_ERROR);
                    }
                }
            }
        } else {
            step2 = 1;
        }
        break;
    }
    case 3:
        setMsgWindow(1, true);
        cardMesSet(0x13, 0, MES_FLAG_SELECT);
        cMes.setCursor(0, 1);
        step2 = 6;
        break;
    case 4:
        setMsgWindow(1, true);
        cardMesSet(0x10, 0, MES_FLAG_SELECT);
        cMes.setCursor(0, 1);
        step2 = 6;
        break;
    case 5:
        setMsgWindow(1, true);
        cardMesSet(0x12, 0, MES_FLAG_SELECT);
        cMes.setCursor(0, 1);
        step2 = 6;
        break;
    case 6:
        switch ((Key.trg & KEY_CANCEL) ? 2 : cMes.getSelect(0)) {
        case 1:
            if (mode == ACCESS_LOAD) {
                cardSe(0x38);
                if (IS_OTHER_PLAYER()) {
                    setMsgWindow(1, true);
                    cardMesSet(0x32, 0, MES_FLAG_SELECT);
                    cMes.setCursor(0, 1);
                    step2 = 8;
                    break;
                }
            } else {
                cardSe(4);
                if (IS_OTHER_PLAYER()) {
                    setMsgWindow(1, true);
                    cardMesSet(0x33, 0, MES_FLAG_SELECT);
                    cMes.setCursor(0, 1);
                    step2 = 8;
                    break;
                }
            }
            if (CARDIsFormat()) {
                setStep(CARD_MAIN);
                pG->field_0x05 = file_no;
                cMes.DeleteAll();
            } else {
                setMsgWindow(1, true);
                if (isSpanish()) {
                    cardMesSet(0x30, 0, 0);
                } else {
                    cardMesSet(0x30, 0, MES_FLAG_SELECT);
                }
                cMes.setCursor(0, 1);
                step2 = 7;
            }
            break;
        case 2:
            cardSe(5);
            step2 = 1;
            cMes.DeleteAll();
            setMsgWindow(1, false);
            break;
        }
        break;
    case 7:
        switch ((Key.trg & KEY_CANCEL) ? 2 : cMes.getSelect(0)) {
        case 1:
            cardSe(4);
            setStep(CARD_MAIN);
            pG->field_0x05 = file_no;
            cMes.DeleteAll();
            format = 1;
            break;
        case 2:
            cardSe(5);
            step2 = 1;
            cMes.DeleteAll();
            setMsgWindow(1, false);
            break;
        }
        break;
    case 8:
        switch ((Key.trg & KEY_CANCEL) ? 2 : cMes.getSelect(0)) {
        case 1:
            cardSe(0x38);
            setStep(CARD_MAIN);
            pG->field_0x05 = file_no;
            cMes.DeleteAll();
            break;
        case 2:
            cardSe(5);
            step2 = 1;
            cMes.DeleteAll();
            setMsgWindow(1, false);
            break;
        }
        break;
    }
    file_no = CLAMP(file_no, 0, SAVE_FILE_NUM - 1);
}

void cCard::loadMain()
{
    SAVE_DATA* save = save_data;
    int ret;

    slot[slot_no].info.fileNo = file_no + 1;
    if (slot[slot_no].file[file_no] & FILE_OLD) {
        errorSet(ERR_BROKEN_DATA, CARD_ERROR);
        return;
    }
    switch (step2) {
    case 0:
        setMsgWindow(1, true);
        SYS_ON(SYSTEM_FLAG_16);
        cardMesSet(0xD, 0, 0);
        step2++;
    case 1:
        switch (sysfileRead(step3, step4, false)) {
        case 0:
            break;
        case 1:
            pSys->field_0x04[0] |= sys_save->save.field_0x04[0];
            *(SAVE_MERC_POINT*)pSys->merc_point = *(SAVE_MERC_POINT*)sys_save->save.merc_point;
            *(SAVE_MERC_FLAG*)pSys->merc_flag = *(SAVE_MERC_FLAG*)sys_save->save.merc_flag;
            pSys->field_0x28 |= sys_save->save.field_0x28;
        case -1:
            retry = 0;
            step2++;
            step3 = 0;
            step4 = 0;
            break;
        }
        break;
    case 2:
        ret = fileOpen(slot[slot_no]);
        if (ret == 0) {
            break;
        }
        if (ret > 0) {
            step2++;
            save_data->crc = 0xFFFFFFFF;
        } else if (ret < 0) {
            errorSet(ERR_LOAD, CARD_ERROR);
        }
        break;
    case 3:
        ret = fileRead(step3, save_data, sizeof(SAVE_DATA), 0, slot[slot_no]);
        if (ret == 0) {
            break;
        }
        if (ret > 0) {
            step2++;
        } else {
            errorSet(ERR_LOAD, CARD_ERROR);
        }
        break;
    case 4:
        if (!CRCVerify((u8*)save_data, sizeof(SAVE_DATA) - 4, save_data->crc)) {
            if (retry == 3) {
                slot[slot_no].file[file_no] |= FILE_BROKEN;
                errorSet(ERR_BROKEN_DATA, CARD_ERROR);
            } else {
                step2 = 3;
                retry++;
            }
        } else if (slot_no == 2) {
            step2 = 6;
        } else {
            step2++;
        }
        break;
    case 5:
        ret = fileClose(slot[slot_no]);
        if (ret == 0) {
            break;
        }
        if (ret > 0) {
            step2++;
        } else if (ret < 0) {
            errorSet(ERR_LOAD, CARD_ERROR);
        }
        break;
    case 6:
        cardMesSet(0xE, 0, 0);
        *pSaveData->global = save->global;
        *pSaveData->item = save->item;
        *pSaveData->room = save->room_head;
        if (save->global.stage == 5) {
            cRoomData* data = &RoomData;

            memcpy(&((ROOM_SAVE_DATA*)pSaveData->room)->room[data->ada_top], save->room, data->ada_num * sizeof(ROOM_SAVE));
        } else {
            cRoomData* data = &RoomData;

            memcpy(&((ROOM_SAVE_DATA*)pSaveData->room)->room[data->leon_top], save->room, data->leon_num * sizeof(ROOM_SAVE));
        }
        memcpy(pSaveData->sscrn, &save->sscrn, SscrnDataSize());
        memcpy(pSaveData->merchant, &save->merchant, MerchantDataSize());
        GameSave.load(pSaveData);
        GameSave.save(pSaveData, pG->field_0xb3b0);
        pG->field_0x08 |= CARD_LOADED;
        SYS_OFF(SYSTEM_FLAG_16);
        setMsgWindow(1, false);
        step++;
        step2 = 0;
        step3 = 0;
        step4 = 0;
        break;
    }
    CARDProbeEx(slot_no, NULL, NULL);
}

void cCard::makeSaveData()
{
    SAVE_DATA* save = save_data;
    char title[32];
    int chapter;
    int section;

    pG->field_0x7eba++;
    if (pG->field_0x7eba >= 999) {
        pG->field_0x7eba = 999;
    }
    if (!(pG->field_0x08 & (CARD_CHAPTER | CARD_CLEAR))) {
        SetGameTime();
    }
    if (pG->field_0x08 & CARD_CHAPTER) {
        save->type = SAVE_CHAPTER;
    } else if (pG->field_0x08 & CARD_CLEAR) {
        save->type = SAVE_CLEAR;
    } else {
        save->type = SAVE_NORMAL;
    }
    GameSave.save(pSaveData, save->type);
    save->global = *pSaveData->global;
    save->item = *pSaveData->item;
    save->room_head = *pSaveData->room;
    if (save->global.stage == 5) {
        cRoomData* data = &RoomData;

        memcpy(save->room, &((ROOM_SAVE_DATA*)pSaveData->room)->room[data->ada_top], data->ada_num * sizeof(ROOM_SAVE));
    } else {
        cRoomData* data = &RoomData;

        memcpy(save->room, &((ROOM_SAVE_DATA*)pSaveData->room)->room[data->leon_top], data->leon_num * sizeof(ROOM_SAVE));
    }
    memcpy(&save->sscrn, pSaveData->sscrn, SscrnDataSize());
    memcpy(&save->merchant, pSaveData->merchant, MerchantDataSize());
    save->global.field_0x0e = save->global.level;
    save->version = SAVE_VERSION;
    save->crc_info = CRCCalc((u8*)&save->version, 0x1C);
    save->crc = CRCCalc((u8*)save, sizeof(SAVE_DATA) - 4);
    DCFlushRange(save_data, sizeof(SAVE_DATA));
    int chapter_no = save->global.chapter;
    switch (save->global.field_0x3500) {
    case SAVE_NORMAL:
    case SAVE_CHAPTER:
        if (save->global.field_0x3500 == SAVE_NORMAL && chapter_no == 18) {
            strcpy(title, "Ｆｉｎａｌ　Ｃｈａｐｔｅｒ");
        } else {
            int no;

            if (save->global.field_0x3500 == SAVE_CHAPTER) {
                no = chapter_no - 1;
            } else {
                no = chapter_no;
            }
            getChapterSection((CHAPTER_NO)no, chapter, section);
            if (save->global.stage == 5) {
                strcpy(title, "ＡＤＡ　Ｃｈａｐｔｅｒ０");
                title[23] += section;
            } else {
                strcpy(title, "Ｃｈａｐｔｅｒ０−０");
                title[15] += chapter;
                title[19] += section;
            }
        }
        break;
    case SAVE_CLEAR:
        if (save->global.stage == 5) {
            strcpy(title, "ＡＤＡ　ＮＥＷ　ＲＯＵＮＤ");
        } else {
            strcpy(title, "ＮＥＷ　ＲＯＵＮＤ");
        }
        break;
    default:
        title[0] = '\0';
        break;
    }
    CARDSetComment(title);
}

/* What was unlocked in this game is no longer new. */
static void clearSystemFlag()
{
    for (u32 i = 0; i < 32; i++) {
        if (Flg_ck(&pG->field_0x14, i)) {
            Flg_off(&pSys->field_0x28, i);
        }
    }
}

void cCard::makeSystemSaveData()
{
    SYSTEM_SAVE_DATA* save = sys_save;

    clearSystemFlag();
    save->save = *pSys;
    save->save.field_0x04[0] |= sys_flag;
    save->crc = CRCCalc((u8*)save, sizeof(SYSTEM_SAVE));
    DCFlushRange(save_data, sizeof(SYSTEM_SAVE_DATA));
}

void cCard::saveMain()
{
    void (cCard::*make)();
    void* buf;
    u32 size;
    int next;
    int err;
    int ret;

    if (step == CARD_MAIN) {
        kind = 0;
    } else {
        kind = 1;
    }
    if (kind == 0) {
        slot[slot_no].info.fileNo = file_no + 1;
        err = ERR_SAVE;
        size = save_size;
        buf = save_data;
        make = &cCard::makeSaveData;
        next = CARD_SYS_MAIN;
    } else {
        slot[slot_no].info.fileNo = 0;
        err = ERR_SAVE;
        size = sys_size;
        buf = sys_save;
        next = CARD_EXIT;
        make = &cCard::makeSystemSaveData;
    }
    switch (step2) {
    case 0:
        setMsgWindow(1, true);
        SYS_ON(SYSTEM_FLAG_16);
        if (kind == 0) {
            if (CARDIsFormat()) {
                formatting = 0;
                cardMesSet(0xB, 0, 0);
            } else {
                formatting = 1;
                cardMesSet(0x31, 0, 0);
            }
            step2 = 2;
        } else {
            if (pG->field_0x08 & CARD_SYS_ONLY) {
                if (CARDIsFormat()) {
                    formatting = 0;
                    cardMesSet(0x27, 0, 0);
                } else {
                    formatting = 1;
                    cardMesSet(9, 0, 0);
                }
            }
            step2++;
        }
        step3 = 0;
        step4 = 0;
        break;
    case 1:
        switch (sysfileRead(step3, step4, false)) {
        case 0:
            break;
        case 1:
            sys_flag = sys_save->save.field_0x04[0];
        case -1:
            step2++;
            step3 = 0;
            step4 = 0;
            break;
        }
        break;
    case 2:
        ret = fileOpen(slot[slot_no]);
        if (ret == 0) {
            break;
        }
        if (ret > 0) {
            step2 = 4;
            step3 = 0;
            step4 = 0;
        } else if (ret < 0) {
            errorSet(err, CARD_ERROR);
        }
        break;
    case 4:
        ret = CARDGetStatus(slot_no, slot[slot_no].info.fileNo, &slot[slot_no].stat);
        switch (ret) {
        case CARD_RESULT_BUSY:
            break;
        case CARD_RESULT_READY:
        case CARD_RESULT_NOFILE:
            step2++;
            break;
        default:
            errorSet(err, CARD_ERROR);
            break;
        }
        break;
    case 5:
        slot[slot_no].info.iBlock = IS_OTHER_PLAYER();
        (this->*make)();
        if (kind == 0) {
            if (slot[slot_no].file[file_no] == 0) {
                saved_num++;
            }
            slot[slot_no].file[file_no] = FILE_EXIST;
            *info[file_no] = *(SAVE_INFO*)save_data;
            saved_file[file_no] = slot[slot_no].file[file_no];
            mem_copy(saved_info[file_no], info[file_no], sizeof(SAVE_INFO));
            if (CARDIsFormat()) {
                pCardID->setAction(4);
            }
            flagOff(1);
        }
        step2++;
    case 6:
        ret = fileWrite(step3, buf, size, slot[slot_no]);
        if (ret != 0) {
            if (ret > 0) {
                step2++;
            } else if (ret < 0) {
                if (result == CARD_RESULT_IOERROR) {
                    errorSet(CARD_RESULT_IOERROR, CARD_ERROR);
                } else {
                    errorSet(err, CARD_ERROR);
                }
            }
        }
        if (formatting && CARDIsFormat()) {
            format = 0;
            formatting = 0;
            if (pG->field_0x08 & CARD_SYS_ONLY) {
                cardMesSet(0x27, 0, 0);
            } else {
                cardMesSet(0xB, 0, 0);
                pCardID->setAction(4);
            }
        }
        break;
    case 7:
        makeCardStatus(slot[slot_no]);
        CARDSetStatusAsync(slot_no, slot[slot_no].info.fileNo, &slot[slot_no].stat, NULL);
        step2++;
    case 8:
        switch (ret = CARDGetResultCode(slot_no)) {
        case CARD_RESULT_BUSY:
            break;
        case CARD_RESULT_READY:
            step2++;
            break;
        case CARD_RESULT_IOERROR:
            errorSet(ret, CARD_ERROR);
            break;
        default:
            errorSet(err, CARD_ERROR);
            break;
        }
        break;
    case 9:
        ret = fileClose(slot[slot_no]);
        if (ret == 0) {
            break;
        }
        if (ret > 0) {
            if (step == CARD_MAIN) {
                setStep(next);
            } else {
                if (pG->field_0x08 & CARD_SYS_ONLY) {
                    step2 = 11;
                } else {
                    step2++;
                }
                wait = 15;
                step3 = 0;
                step4 = 0;
            }
        } else if (ret < 0) {
            errorSet(err, CARD_ERROR);
        }
        break;
    case 10:
        flag |= 1;
        cardMesSet(0xC, 0, 0);
        if (Key.trg & (KEY_OK | KEY_CANCEL)) {
            cMes.DeleteAll();
            setMsgWindow(1, false);
            setStep(next);
            wait = 0;
        }
        if (wait == 0) {
            if (SYS_CK(SYSTEM_FLAG_16)) {
                SYS_OFF(SYSTEM_FLAG_16);
            }
        } else {
            wait--;
        }
        break;
    case 11:
        cardMesSet(0x28, 0, 0);
        if (wait == 0) {
            cMes.DeleteAll();
            setMsgWindow(1, false);
            SYS_OFF(SYSTEM_FLAG_16);
            setStep(CARD_EXIT);
        } else {
            wait--;
        }
        break;
    }
    CARDProbeEx(slot_no, NULL, NULL);
}

void cCard::exit()
{
    switch (step2) {
    case 0:
        if (unmount(0) == 1) {
            step2++;
        }
        break;
    case 1:
        cMes.DeleteAll();
        if (mode == ACCESS_FIRST_CHECK) {
            pRK->field_0x3c = 1;
            systemVISetBlack(1);
            workDestroy();
            end = 1;
        } else {
            if (!(pG->field_0x08 & CARD_SYS_ONLY)) {
                FadeOut(0, 10);
            }
            step2++;
        }
        break;
    case 2:
        if (FadeCheck(0)) {
            break;
        }
        if (mode != ACCESS_LOAD) {
            CARDIconFree();
        }
        active = 0;
        if (!(pG->field_0x08 & CARD_SYS_ONLY)) {
            pCardID->quit();
        }
        workDestroy();
        pG->stop_flag[0] = stop_flag;
        TaskSignal(0);
        if (!(pG->field_0x08 & CARD_SYS_ONLY)) {
            pG->disp_flag[0] = disp_flag;
            SndStrReq(snd_id, 4, 200, 0);
            ScreenReSize(screen_w, 448);
            if (mode != ACCESS_LOAD || !(pG->field_0x08 & CARD_LOADED)) {
                if (!(pG->field_0x08 & CARD_NO_FADE_IN)) {
                    FadeSet(0, (_GXColor){ 0, 0, 0, 0xFF }, (_GXColor){ 0, 0, 0, 0 }, 10, 0, 0x80000002);
                }
                for (u32 i = 0; i < 4; i++) {
                    if (bgm[i].id != 0xFFFFFFFF && SndStrStatusCk(bgm[i].id, 0x10)) {
                        SndStrReq(bgm[i].id, 4, 100, bgm[i].vol);
                    }
                }
                if (pG->r_no != 6) {
                    SndSePauseAll(0);
                }
                SndRoomBgmMuteAll(false, -1);
            }
        }
        pG->field_0x08 &= 0x80000007;
        MesData.setAddr(DataAdr(pG->field_0x50, 10), 0);
        end = 1;
        break;
    }
}

void cCard::workDestroy()
{
    if (save_data) {
        Mem_free(save_data);
    }
    if (sys_save) {
        Mem_free(sys_save);
    }
    if (data) {
        Mem_free(data);
    }
    if (info_buf) {
        Mem_free(info_buf);
    }
}

void cCard::errorDisp()
{
    u32 attr = MES_FLAG_SELECT;
    int card = 0;

    if (slot_no != 2) {
        card = CARDProbeEx(slot_no, NULL, NULL);
    }
    SYS_OFF(SYSTEM_FLAG_16);
    setMsgWindow(1, false);
    switch (step2) {
    case 0:
        cardSe(0x2A);
        check_card = 1;
        switch (error) {
        case CARD_RESULT_NOCARD:
            cMes.setNumber(0, mcGetFolderCluster(0) + ICON_CLUSTER() + SAVE_CLUSTER, 0, 0);
            cMes.setNumber(0, 0xFFFFFFFF, 0, 1);
            if (mode == ACCESS_FIRST_CHECK) {
                mes_no = 0x18;
            } else {
                setMsgWindow(0, true);
                mes_no = 0;
            }
            break;
        case CARD_RESULT_WRONGDEVICE:
        case CARD_RESULT_IOERROR:
        case CARD_RESULT_BROKEN:
        case CARD_RESULT_FATAL_ERROR:
        case ERR_SECTOR_SIZE:
            if (mode == ACCESS_FIRST_CHECK) {
                mes_no = 0x1A;
            } else {
                setMsgWindow(0, true);
                mes_no = 4;
            }
            break;
        case ERR_NO_SPACE:
            cMes.setNumber(0, 0xFFFFFFFF, 0, 1);
            if (slot[0].flag & SLOT_SYSTEM_FILE) {
                cMes.setNumber(0, ICON_CLUSTER() + SAVE_CLUSTER, 0, 0);
            } else {
                cMes.setNumber(0, mcGetFolderCluster(0) + ICON_CLUSTER() + SAVE_CLUSTER, 0, 0);
            }
            if (mode == ACCESS_FIRST_CHECK) {
                mes_no = 0x17;
            } else {
                setMsgWindow(0, true);
                mes_no = 2;
            }
            break;
        case ERR_SAVE:
        case ERR_CREATE:
            if (format) {
                setMsgWindow(0, true);
                mes_no = 0x15;
                format = 0;
            } else if (pG->field_0x08 & CARD_SYS_ONLY) {
                setMsgWindow(0, true);
                mes_no = 0x29;
            } else {
                setMsgWindow(0, true);
                mes_no = 1;
            }
            attr = 0;
            check_card = 0;
            break;
        case ERR_LOAD:
            setMsgWindow(0, true);
            mes_no = 0x14;
            attr = 0;
            check_card = 0;
            break;
        case ERR_BROKEN_DATA:
            setMsgWindow(0, true);
            if (mode == ACCESS_FIRST_CHECK) {
                mes_no = 0x1D;
                attr = 0;
            } else {
                mes_no = 0x16;
                attr = 0;
            }
            break;
        case ERR_READ_SYSTEM:
            mes_no = 0x25;
            check_card = 0;
            break;
        case ERR_207:
            mes_no = 0x1C;
            break;
        case ERR_NO_SPACE_SYSTEM:
            cMes.setNumber(0, mcGetFolderCluster(0), 0, 0);
            cMes.setNumber(0, mcGetFolderCluster(0) + ICON_CLUSTER() + SAVE_CLUSTER, 0, 1);
            if (mode == ACCESS_FIRST_CHECK) {
                mes_no = 0x23;
            } else if (pG->field_0x08 & CARD_SYS_ONLY) {
                mes_no = 0x2A;
            } else {
                setMsgWindow(0, true);
                mes_no = 0x22;
            }
            break;
        case ERR_NO_SPACE_SAVE:
            cMes.setNumber(0, 0xFFFFFFFF, 0, 1);
            if (slot[0].flag & SLOT_SYSTEM_FILE) {
                cMes.setNumber(0, ICON_CLUSTER() + SAVE_CLUSTER, 0, 0);
            } else {
                cMes.setNumber(0, mcGetFolderCluster(0) + ICON_CLUSTER() + SAVE_CLUSTER, 0, 0);
            }
            mes_no = 0x24;
            break;
        case ERR_NO_SPACE_NEW:
            cMes.setNumber(0, ICON_CLUSTER() + SAVE_CLUSTER, 0, 0);
            cMes.setNumber(0, 0xFFFFFFFF, 0, 1);
            mes_no = 0x2D;
            break;
        }
        cardMesSet(mes_no, 0, attr);
        if (attr == 0) {
            step2 = 1;
        } else {
            step2 = 3;
            if (mes_no == 0x2D) {
                cMes.setCursor(0, 0);
            } else {
                cMes.setCursor(0, 1);
            }
        }
        step3 = 0;
        step4 = 0;
        break;
    case 1:
        if (cMes.getMes(0)->flag & 2) {
            step2++;
        }
        break;
    case 2:
        switch (mode) {
        case ACCESS_LOAD:
            if (error == ERR_BROKEN_DATA) {
                setStep(CARD_DATA_SELECT);
                setMsgWindow(0, false);
                cMes.DeleteAll();
                return;
            }
            setMsgWindow(0, true);
            mes_no = 0x11;
            break;
        case ACCESS_SAVE:
            if (pG->field_0x08 & CARD_SYS_ONLY) {
                setStep(CARD_SLOT_SELECT);
                cMes.DeleteAll();
                return;
            }
            setMsgWindow(0, true);
            mes_no = 0xF;
            break;
        case ACCESS_FIRST_CHECK:
            if (error == ERR_CREATE) {
                setStep(CARD_SLOT_CHECK);
            } else {
                setStep(CARD_EXIT);
            }
            cMes.DeleteAll();
            return;
        }
        cardMesSet(mes_no, 0, MES_FLAG_SELECT);
        if (pG->field_0x08 & CARD_SYS_ONLY) {
            cMes.setCursor(0, 0);
        } else {
            cMes.setCursor(0, 1);
        }
        step2++;
        break;
    case 3:
        switch (cMes.getSelect(0)) {
        case 1:
            if (mode == ACCESS_FIRST_CHECK) {
                cardSe(4);
                setStep(CARD_EXIT);
            } else if (mes_no == 0x2B) {
                cardSe(4);
                setStep(CARD_SLOT_SELECT);
            } else {
                cardSe(5);
                setStep(CARD_EXIT);
            }
            cMes.DeleteAll();
            break;
        case 2:
            if (mode == ACCESS_FIRST_CHECK) {
                cardSe(5);
                setStep(CARD_SLOT_CHECK);
            } else if (mes_no == 0x2B) {
                cardSe(5);
                setStep(CARD_EXIT);
            } else {
                cardSe(4);
                setStep(CARD_SLOT_SELECT);
            }
            cMes.DeleteAll();
            break;
        }
        break;
    }
    if (slot_no != 2 && check_card == 1 && card != CARD_RESULT_BUSY) {
        switch (card) {
        case CARD_RESULT_NOCARD:
            if (!(slot[slot_no].flag & SLOT_NO_CARD)) {
                cMes.DeleteAll();
                setStep(CARD_SLOT_CHECK);
                field_0x36c = 0;
            }
            break;
        case CARD_RESULT_READY:
        case CARD_RESULT_WRONGDEVICE:
        case CARD_RESULT_FATAL_ERROR:
            if (slot[slot_no].flag & SLOT_NO_CARD) {
                cMes.DeleteAll();
                setStep(CARD_SLOT_CHECK);
                field_0x36c = 0;
            }
            break;
        }
    }
    if (mode != ACCESS_FIRST_CHECK && step != CARD_ERROR && step != CARD_ERROR_SELECT) {
        setMsgWindow(0, false);
    }
}

void cCard::errorSet(int no, u8 next)
{
    error = no;
    step = next;
    step2 = 0;
}

int cCard::initialize(access_mode m)
{
    mode = m;
    if (isVersionJpn()) {
        save_file_name[12] = language_mark[0];
    } else if (isVersionUS()) {
        save_file_name[12] = language_mark[1];
    } else if (isVersionEurope()) {
        save_file_name[12] = language_mark[pSys->field_0x08];
    } else {
        save_file_name[12] = language_mark[7];
    }
    use_size = getUseMemSize();
    if (use_size == 0) {
        return 0;
    }
    if (m == ACCESS_FIRST_CHECK) {
        if (!initSub()) {
            return 0;
        }
    } else {
        if (m == ACCESS_LOAD) {
            pG->field_0x08 &= 0xFFFFFFFB;
        }
        int heap = MemGetCurrentHeap();
        TaskSuspend(0);
        if (!(pG->field_0x08 & CARD_SYS_ONLY)) {
            /* FAKE: the loop that is none; pG is read again behind it */
            do {
                MemGetHeapStartAddr(heap);
            } while (0);
            if (!(pG->field_0x08 & CARD_NO_FADE_OUT)) {
                FadeOut(0, 10);
            }
            while (FadeCheck(0)) {
                TaskSleep(1);
            }
            disp_flag = pG->disp_flag[0];
            pG->disp_flag[0] = 0xFFFFFFFF;
            DPF_OFF(DISP_FLAG_14);
            DPF_OFF(DISP_FLAG_12);
        }
        stop_flag = pG->stop_flag[0];
        pG->stop_flag[0] = 0xFFFFFFFF;
        SPF_OFF(STOP_FLAG_00);
        SPF_OFF(STOP_FLAG_19);
        if (!initSub()) {
            return 0;
        }
        if (!(pG->field_0x08 & CARD_SYS_ONLY)) {
            pCardID->init(mode, data, this);
            screen_w = (int)Screen.w;
            ScreenReSize(640, 448);
            FadeKillAll();
            FadeIn(0, 10);
            SND_STR* str = Snd.str;
            for (u32 i = 0; i < 4; i++) {
                if (str[i].used == 1 && str[i].stop == 0) {
                    bgm[i].id = str[i].id;
                    bgm[i].vol = str[i].vol;
                    SndStrReq(str[i].id, 4, 100, 1);
                } else {
                    bgm[i].id = 0xFFFFFFFF;
                }
            }
            SndRoomBgmMuteAll(true, -1);
            SndSeAbsPause();
        }
    }
    active = 1;
    CRCInit();
    slot[0].chan = 0;
    slot[1].chan = 1;
    slot[2].chan = 2;
    if (m != ACCESS_LOAD) {
        CARDIconAlloc();
    }
    return 1;
}

int cCard::initSub()
{
    if (!workAlloc()) {
        return 0;
    }
    mes_data = (u32*)SndMem.field_0x98;
    if (!(pG->field_0x08 & CARD_SYS_ONLY)) {
        u32 adr;
        int id = DvdReadN(save_file_name, 0, 0, 0, 0, 4, SOURCE_FILE, 3215);

        while (Dvd.ReadCheck(id, NULL, NULL, &adr) != 1) {
            TaskSleep(1);
        }
        data = (u32*)adr;
    }
    MesData.setAddr(DataAdr(mes_data, 4), 0);
    return 1;
}

int cCard::workAlloc()
{
    sys_save = (SYSTEM_SAVE_DATA*)mem_calloc(sys_size, NULL, 0, true, 13, 16);
    if (sys_save == NULL) {
        OSReport("System Savedata workarea alloc error!!\n");
        return 0;
    }
    if (!(pG->field_0x08 & CARD_SYS_ONLY)) {
        save_data = (SAVE_DATA*)mem_calloc(save_size, NULL, 0, true, 13, 16);
        if (save_data == NULL) {
            OSReport("Savedata workarea alloc error!!\n");
            return 0;
        }
    }
    info_buf = (SAVE_INFO*)mem_calloc(sizeof(SAVE_INFO) * SAVE_FILE_NUM, NULL, 0, true, 13, 16);
    if (info_buf == NULL) {
        OSReport("Savedata Infomation workarea alloc error!!\n");
        return 0;
    }
    for (int i = 0; i < SAVE_FILE_NUM; i++) {
        info[i] = &info_buf[i];
    }
    return 1;
}

int cCard::getUseMemSize()
{
    u32 size = 0;

    sys_size = sizeof(SYSTEM_SAVE_DATA);
    if (!(pG->field_0x08 & CARD_SYS_ONLY)) {
        save_size = sizeof(SAVE_DATA);
        if (Dvd.FileExistCheck(save_file_name, &size) < 0) {
            return 0;
        }
        size += unit_num * sizeof(ID_UNIT);
        size += save_size;
        size += sizeof(SAVE_INFO) * SAVE_FILE_NUM;
    }
    size += sys_size;
    size += 0x2000;
    return size;
}

void cCard::makeCardStatus(CARD_SLOT_INFO& info)
{
}

void cCard::firstCheck00()
{
    int ret;

    switch (step2) {
    case 0:
        step2++;
        slot_no = 0;
        cardMesSet(0x2F, 0, 0);
    case 1:
        if (unmount(slot_no) == 1) {
            step2++;
        }
        break;
    case 2:
        ret = existCheck(slot_no, slot[slot_no]);
        if (ret == 0) {
            break;
        }
        if (ret > 0) {
            step2++;
        } else if (ret < 0) {
            slot_no++;
            step2 = 2;
        }
        break;
    case 3:
        ret = mount(step3, slot[slot_no]);
        if (ret == 0) {
            break;
        }
        if (ret > 0) {
            step2++;
        } else if (ret < 0) {
            slot_no++;
            step2 = 2;
        }
        break;
    case 4:
        ret = verifyCheck(step3, slot[slot_no]);
        if (ret == 0) {
            break;
        }
        if (ret > 0) {
            step2++;
        } else if (ret < 0) {
            slot_no++;
            step2 = 2;
        }
        break;
    case 5:
        if (systemFileCheck(step3, slot[slot_no]) == 1) {
            step2++;
        }
        break;
    case 6:
        if (saveFileCheck(step3, slot[slot_no]) == 1) {
            step2++;
        }
        break;
    case 7:
        if (freeCheck(step3, slot[slot_no]) != 0) {
            slot_no++;
            step2 = 2;
        }
        break;
    }
    if (slot_no == 1) {
        slot_no = 0;
        if (slot[0].flag & SLOT_SYSTEM_FILE) {
            step++;
        } else if (pG->field_0x00 == 1) {
            slot_no = 2;
            step++;
        } else {
            step = CARD_MAIN;
        }
        step2 = 0;
        step3 = 0;
        systemVISetBlack(0);
    }
}

void cCard::firstCheck10()
{
    int ret;

    slot[slot_no].info.fileNo = 0;
    switch (step2) {
    case 0:
        wait = 30;
        if (slot_no != 2) {
            cardMesSet(8, 0, 0);
        }
        retry = 0;
        step2++;
        break;
    case 1:
        ret = sysfileRead(step3, step4, true);
        if (ret == 1) {
            step2++;
        } else if (ret == -1) {
            step2 = 3;
        }
        break;
    case 2:
        pG->field_0x08 |= CARD_SYS_LOADED;
        step2++;
        break;
    case 3:
        if (wait == 0) {
            cMes.DeleteAll();
            if (slot_no == 2) {
                setStep(CARD_MAIN);
            } else {
                setStep(step + 1);
            }
        }
        break;
    }
    if (wait != 0) {
        wait--;
    }
}

void cCard::firstCheck20()
{
    CARDProbeEx(slot_no, NULL, NULL);
    switch (step2) {
    case 0:
        SetTvModePS2();
        step2++;
        break;
    case 1:
        if (!GetTvModeStatus()) {
            MesData.setAddr(DataAdr(mes_data, 4), 0);
            setStep(step + 1);
        }
        break;
    }
}

void cCard::firstCheck30()
{
    CARD_SLOT_INFO* info = &slot[0];

    if (info->flag & SLOT_NO_CARD) {
        errorSet(CARD_RESULT_NOCARD, CARD_ERROR);
        return;
    }
    if (pG->field_0x08 & CARD_SYS_LOADED) {
        sys_save->save.field_0x08 = pSys->field_0x08;
        *pSys = sys_save->save;
        SndSetOutputMode(pSys->field_0x0c, 1);
    }
    if (info->flag & SLOT_NO_SPACE) {
        if (info->flag & SLOT_NO_SPACE_SYSTEM) {
            errorSet(ERR_NO_SPACE_SYSTEM, CARD_ERROR);
        } else if (info->flag & SLOT_NO_SPACE_SAVE) {
            errorSet(ERR_NO_SPACE_SAVE, CARD_ERROR);
        } else if (info->flag & SLOT_NO_SPACE_NEW) {
            errorSet(ERR_NO_SPACE_NEW, CARD_ERROR);
        } else {
            errorSet(ERR_NO_SPACE, CARD_ERROR);
        }
    } else if (info->flag & SLOT_FATAL_ERROR) {
        errorSet(CARD_RESULT_IOERROR, CARD_ERROR);
    } else if (info->flag & SLOT_BROKEN) {
        errorSet(CARD_RESULT_BROKEN, CARD_ERROR);
    } else if (info->flag & SLOT_WRONG_DEVICE) {
        errorSet(CARD_RESULT_WRONGDEVICE, CARD_ERROR);
    } else if (info->flag & SLOT_SECTOR_SIZE) {
        errorSet(CARD_RESULT_WRONGDEVICE, CARD_ERROR);
    } else if (info->flag & SLOT_SYSTEM_FILE) {
        setStep(CARD_EXIT);
    } else {
        setStep(CARD_SYS_MAIN);
    }
}

int CardCheckDone()
{
    return pRK->field_0x3c == 1;
}

void cCard::MainLoop(access_mode m)
{
    if (!pCard->initialize(m)) {
        step = CARD_EXIT;
        step2 = 2;
    }
    CARDProbeEx(slot_no, NULL, NULL);
    while (end == 0) {
        if (mode != ACCESS_FIRST_CHECK && snd_wait == 0) {
            snd_id = SndStrReq(0, 0x1D, 0x80000003, 0, 0, 0.0f);
            snd_wait = 2700;
        }
        TaskSleep(1);
        (this->*card_func[step][m])();
        int on = 1; /* FAKE: the 1 stays in a register for the whole loop */

        if (active == on) {
            screenTrans();
        }
        mcExecute();
    }
}

void CardMainTask(cCard::access_mode mode)
{
    STA_ON(STATUS_FLAG_74);
    if (mode == cCard::ACCESS_SAVE) {
        DC.active = false;
    }
    pCard = new cCard;
    pCardID = new CardID;
    cMes.setLanguage(pSys->field_0x08);
    cMes.setLayout(0, (MessageControl::LAYOUT_TYPE)3);
    cMes.setLayout(1, (MessageControl::LAYOUT_TYPE)3);
    cMes.setLayout(2, (MessageControl::LAYOUT_TYPE)3);
    pCard->MainLoop(mode);
    delete pCard;
    pCard = NULL;
    delete pCardID;
    pCardID = NULL;
    cMes.setLayout(0, (MessageControl::LAYOUT_TYPE)0);
    cMes.setLayout(1, (MessageControl::LAYOUT_TYPE)0);
    cMes.setLayout(2, (MessageControl::LAYOUT_TYPE)0);
    if (mode == cCard::ACCESS_SAVE) {
        DC.active = true;
    }
    STA_OFF(STATUS_FLAG_74);
    TaskExit();
}

int CardLoad()
{
    int ret = 0;

    systemVISetBlack(0);
    TaskExec(1, (void*)CardMainTask, (void*)cCard::ACCESS_LOAD);
    TaskSleep(1);
    if (pG->field_0x08 & CARD_LOADED) {
        SndAllFadeOut(2);
        ret = 1;
    }
    return ret;
}

void CardSave(u32 no, u32 attr)
{
    if (attr & 2) {
        pG->field_0x08 |= CARD_NO_FADE_OUT;
    }
    if (attr & 4) {
        pG->field_0x08 |= CARD_NO_FADE_IN;
    }
    if (attr & 8) {
        pG->field_0x08 |= CARD_CHAPTER;
    }
    if (attr & 0x10) {
        pG->field_0x08 |= CARD_CLEAR;
    }
    if (attr & 0x20) {
        pG->field_0x08 |= CARD_SYS_ONLY | CARD_NO_FADE_OUT | CARD_NO_FADE_IN;
    }
    pG->field_0x7ec8 = no;
    TaskExec(1, (void*)CardMainTask, (void*)cCard::ACCESS_SAVE);
    TaskSleep(1);
}

void CardSysSave()
{
    pG->field_0x08 |= CARD_SYS_ONLY | CARD_NO_FADE_OUT | CARD_NO_FADE_IN;
    TaskExec(1, (void*)CardMainTask, (void*)cCard::ACCESS_SAVE);
    TaskSleep(1);
}

void CardFirstCheck()
{
    if (CardCheckDone()) {
        TaskExit();
    }
    TaskChain((void*)CardMainTask, (void*)cCard::ACCESS_FIRST_CHECK);
}

void CardReset()
{
    pG->field_0x08 &= 0x80000007;
}

int cCard::existCheck(int no, CARD_SLOT_INFO& info)
{
    int ret = 0;
    int r;

    r = CARDProbeEx(no, &info.mem_size, &info.sector_size);
    result = r;
    switch (r) {
    case CARD_RESULT_BUSY:
        break;
    case CARD_RESULT_READY:
        if (info.sector_size == 0x2000) {
            ret = 1;
        } else {
            ret = -1;
            info.flag |= SLOT_SECTOR_SIZE;
            result = ERR_SECTOR_SIZE;
        }
        break;
    case CARD_RESULT_NOCARD:
        ret = -1;
        info.flag |= SLOT_NO_CARD;
        break;
    case CARD_RESULT_WRONGDEVICE:
        ret = -1;
        info.flag |= SLOT_WRONG_DEVICE;
        break;
    case CARD_RESULT_FATAL_ERROR:
        info.flag |= SLOT_FATAL_ERROR;
        ret = -1;
        break;
    }
    return ret;
}

int cCard::mount(u8& no, CARD_SLOT_INFO& info)
{
    int ret = 0;
    int r;

    if (info.chan == 2) {
        return 1;
    }
    switch (no) {
    case 0:
        CARDMountAsync(info.chan, NULL, NULL, NULL);
        no++;
    case 1:
        r = CARDGetResultCode(info.chan);
        result = r;
        switch (r) {
        case CARD_RESULT_BUSY:
            break;
        case CARD_RESULT_READY:
        case CARD_RESULT_BROKEN:
        case CARD_RESULT_ENCODING:
            ret = 1;
            break;
        case CARD_RESULT_NOCARD:
            ret = -1;
            info.flag |= SLOT_NO_CARD;
            break;
        case CARD_RESULT_WRONGDEVICE:
            ret = -1;
            info.flag |= SLOT_WRONG_DEVICE;
            break;
        case CARD_RESULT_IOERROR:
        case CARD_RESULT_FATAL_ERROR:
            ret = -1;
            info.flag |= SLOT_FATAL_ERROR;
            break;
        }
        break;
    }
    if (ret != 0) {
        no = 0;
    }
    return ret;
}

int cCard::unmount(int no)
{
    int ret = 0;

    int r = CARDUnmount(no);
    result = r;
    switch (r) {
    case CARD_RESULT_BUSY:
        break;
    case CARD_RESULT_READY:
        ret = 1;
        break;
    default:
        ret = 1;
        break;
    }
    if (ret == 1) {
        slot[no].flag = 0;
    }
    return ret;
}

int cCard::verifyCheck(u8& no, CARD_SLOT_INFO& info)
{
    int ret = 0;
    int r;

    if (info.chan == 2) {
        return 1;
    }
    switch (no) {
    case 0:
        CARDCheckAsync(info.chan, NULL);
        no++;
    case 1:
        r = CARDGetResultCode(info.chan);
        result = r;
        switch (r) {
        case CARD_RESULT_BUSY:
            break;
        case CARD_RESULT_READY:
            ret = 1;
            no = 0;
            break;
        case CARD_RESULT_BROKEN:
        case CARD_RESULT_ENCODING:
            ret = -1;
            info.flag |= SLOT_BROKEN;
            break;
        case CARD_RESULT_NOCARD:
            ret = -1;
            info.flag |= SLOT_NO_CARD;
            break;
        case CARD_RESULT_IOERROR:
        case CARD_RESULT_FATAL_ERROR:
            ret = -1;
            info.flag |= SLOT_FATAL_ERROR;
            break;
        }
        break;
    }
    if (ret != 0) {
        no = 0;
    }
    return ret;
}

int cCard::freeCheck(u8& no, CARD_SLOT_INFO& info)
{
    int ret = 0;

    if (info.chan == 2) {
        return 1;
    }
    switch (no) {
    case 0:
        switch (CARDFreeBlocks(info.chan, &info.free, NULL)) {
        case CARD_RESULT_BUSY:
            break;
        case CARD_RESULT_READY:
            no++;
            break;
        case CARD_RESULT_BROKEN:
            ret = -1;
            info.flag |= SLOT_BROKEN;
            break;
        case CARD_RESULT_NOCARD:
            ret = -1;
            info.flag |= SLOT_NO_CARD;
            break;
        case CARD_RESULT_FATAL_ERROR:
            ret = -1;
            info.flag |= SLOT_FATAL_ERROR;
            break;
        }
        break;
    case 1:
        if ((info.flag & (SLOT_SYSTEM_FILE | SLOT_SAVE_FILE)) == SLOT_SYSTEM_FILE) {
            if (ICON_CLUSTER() + SAVE_CLUSTER < info.free) {
                ret = 1;
            } else {
                ret = -1;
                result = ERR_NO_SPACE;
                info.flag |= SLOT_NO_SPACE | SLOT_NO_SPACE_SAVE;
            }
        } else if ((info.flag & (SLOT_SYSTEM_FILE | SLOT_SAVE_FILE)) == SLOT_SAVE_FILE) {
            if (mcGetFolderCluster(0) < info.free) {
                ret = 1;
            } else {
                ret = -1;
                result = ERR_NO_SPACE;
                info.flag |= SLOT_NO_SPACE | SLOT_NO_SPACE_SYSTEM;
            }
        } else if ((info.flag & (SLOT_SYSTEM_FILE | SLOT_SAVE_FILE)) == 0) {
            int num = mcGetFolderCluster(0);

            num += SAVE_CLUSTER + ICON_CLUSTER();
            if (num < info.free) {
                ret = 1;
            } else {
                ret = -1;
                result = ERR_NO_SPACE;
                info.flag |= SLOT_NO_SPACE;
            }
        } else if (file_num == SAVE_FILE_NUM) {
            ret = 1;
        } else {
            if (ICON_CLUSTER() + SAVE_CLUSTER < info.free) {
                ret = 1;
            } else {
                ret = -1;
                result = ERR_NO_SPACE;
                info.flag |= SLOT_NO_SPACE | SLOT_NO_SPACE_NEW;
            }
        }
        break;
    }
    if (ret != 0) {
        no = 0;
    }
    return ret;
}

int cCard::fileOpen(CARD_SLOT_INFO& info)
{
    int ret = 0;
    int r;

    r = CARDOpen(info.chan, file_name, &info.info);
    result = r;
    switch (r) {
    case CARD_RESULT_BUSY:
        break;
    case CARD_RESULT_READY:
    case CARD_RESULT_NOFILE:
        ret = 1;
        break;
    case CARD_RESULT_FATAL_ERROR:
        ret = -1;
        info.flag |= SLOT_FATAL_ERROR;
        break;
    case CARD_RESULT_NOCARD:
        ret = -1;
        info.flag |= SLOT_NO_CARD;
        break;
    case CARD_RESULT_BROKEN:
    case CARD_RESULT_NOPERM:
        ret = -1;
        break;
    }
    return ret;
}

int cCard::fileClose(CARD_SLOT_INFO& info)
{
    int ret = 0;
    int r;

    r = CARDClose(&info.info);
    result = r;
    switch (r) {
    case CARD_RESULT_BUSY:
        break;
    case CARD_RESULT_READY:
        ret = 1;
        break;
    case CARD_RESULT_NOCARD:
        ret = -1;
        info.flag |= SLOT_NO_CARD;
        break;
    case CARD_RESULT_FATAL_ERROR:
        ret = -1;
        info.flag |= SLOT_FATAL_ERROR;
        break;
    }
    return ret;
}

int cCard::saveFileCheck(u8& no, CARD_SLOT_INFO& info)
{
    int ret = 0;
    int r;

    switch (no) {
    case 0:
        SYS_OFF(SYSTEM_FLAG_1D);
        file_no = 0;
        if (!CARDIsExist()) {
            memset(info.file, 0, sizeof(info.file));
            file_num = 0;
            ret = 1;
            break;
        }
        if (!CARDIsNew() && saved_valid) {
            mem_copy(info.file, saved_file, sizeof(info.file));
            info.flag = saved_flag;
            for (int i = 0; i < SAVE_FILE_NUM; i++) {
                mem_copy(this->info[i], saved_info[i], sizeof(SAVE_INFO));
            }
            file_num = saved_num;
            ret = 1;
            break;
        }
        saved_valid = 0;
        memset(info.file, 0, sizeof(info.file));
        retry = 0;
        file_num = 0;
        no++;
    case 1:
        if (file_no != 0) {
            saved_file[file_no - 1] = info.file[file_no - 1];
            mem_copy(saved_info[file_no - 1], this->info[file_no - 1], sizeof(SAVE_INFO));
        }
        if (file_no == SAVE_FILE_NUM) {
            int found = 0;
            u32 i;

            for (i = 0; i < SAVE_FILE_NUM; i++) {
                if (slot[slot_no].file[i] & FILE_EXIST) {
                    file_no = i;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                file_no = 0;
            } else {
                for (i = file_no + 1; i < SAVE_FILE_NUM; i++) {
                    if ((slot[slot_no].file[i] & FILE_EXIST) && cmpSaveTime(file_no + 1, i + 1) < 0) {
                        file_no = i;
                    }
                }
            }
            pG->field_0x05 = file_no;
            ret = 1;
            file_no = 0;
            saved_valid = 1;
            saved_num = file_num;
            saved_flag = info.flag;
            no = 0;
            break;
        }
        if (info.chan == 2) {
            file_no++;
            break;
        }
        info.info.fileNo = file_no + 1;
        if (!mcIsExistFile(info.info.fileNo, 0)) {
            no = 1;
            file_no++;
            break;
        }
        r = fileOpen(info);
        if (r == 0) {
            break;
        }
        if (r > 0) {
            if (result == CARD_RESULT_READY) {
                SYS_ON(SYSTEM_FLAG_1D);
                info.file[file_no] |= FILE_EXIST;
                info.flag |= SLOT_SAVE_FILE;
                file_num++;
                if (mode == ACCESS_FIRST_CHECK) {
                    no = 3;
                } else {
                    no++;
                }
            } else {
                file_no++;
                retry = 0;
            }
        } else if (r < 0) {
            if (mode == ACCESS_FIRST_CHECK) {
                step = CARD_SLOT_CHECK;
                step2 = 0;
            } else {
                errorSet(result, CARD_ERROR);
            }
        }
        break;
    case 2:
        slot[slot_no].info.fileNo = file_no + 1;
        r = CARDGetStatus(slot_no, slot[slot_no].info.fileNo, &slot[slot_no].stat);
        if (r == CARD_RESULT_BUSY) {
            break;
        }
        if (r == CARD_RESULT_READY) {
            if (info.stat.commentAddr == -1) {
                info.file[file_no] |= FILE_BROKEN;
                no = 4;
            } else {
                no++;
            }
        } else {
            errorSet(r, CARD_ERROR);
        }
        break;
    case 3:
        r = fileRead(step4, this->info[file_no], sizeof(SAVE_INFO), 0, info);
        if (r == 0) {
            break;
        }
        if (r > 0) {
            SAVE_INFO* p = this->info[file_no];

            if (!CRCVerify((u8*)&p->version, 0x1C, p->crc)) {
                if (retry == 3) {
                    info.file[file_no] |= FILE_BROKEN;
                    no++;
                } else {
                    retry++;
                }
            } else {
                no++;
                if (this->info[file_no]->version != SAVE_VERSION) {
                    info.file[file_no] |= FILE_BROKEN | FILE_OLD;
                }
            }
        } else {
            if (retry == 3) {
                info.file[file_no] |= FILE_BROKEN;
                no++;
            } else {
                retry++;
            }
        }
        break;
    case 4:
        if (fileClose(info)) {
            no = 1;
            file_no++;
            retry = 0;
        }
        break;
    }
    return ret;
}

int cCard::systemFileCheck(u8& no, CARD_SLOT_INFO& info)
{
    int ret = 0;
    int r;

    if (info.chan == 2) {
        return 1;
    }
    switch (no) {
    case 0:
        file_no = 0;
        info.info.fileNo = 0;
        no++;
    case 1:
        r = fileOpen(info);
        if (r == 0) {
            break;
        }
        if (r > 0) {
            if (result == CARD_RESULT_READY) {
                no++;
                info.flag |= SLOT_SYSTEM_FILE;
            } else {
                ret = 1;
                no = 0;
            }
        } else if (r < 0) {
            if (mode == ACCESS_FIRST_CHECK) {
                step = CARD_SLOT_CHECK;
                step2 = 0;
            } else {
                errorSet(result, CARD_ERROR);
            }
        }
        break;
    case 2:
        if (fileClose(info)) {
            ret = 1;
            no = 0;
        }
        break;
    }
    return ret;
}

int cCard::fileRead(u8& no, void* buf, u32 size, u32 offset, CARD_SLOT_INFO& info)
{
    int ret = 0;
    int r;

    switch (no) {
    case 0:
        if (!CARDReadAsync(&info.info, buf, size, offset, NULL)) {
            break;
        }
        no++;
    case 1:
        r = CARDGetResultCode(info.chan);
        result = r;
        switch (r) {
        case CARD_RESULT_BUSY:
            break;
        case CARD_RESULT_READY:
            ret = 1;
            break;
        default:
            ret = -1;
            break;
        }
        break;
    }
    if (ret != 0) {
        DCFlushRange(buf, size);
        no = 0;
    }
    return ret;
}

int cCard::fileWrite(u8& no, void* buf, u32 size, CARD_SLOT_INFO& info)
{
    int ret = 0;
    int r;

    switch (no) {
    case 0:
        if (!CARDWriteAsync(&info.info, buf, 0, 0, NULL)) {
            break;
        }
        no++;
    case 1:
        r = CARDGetResultCode(info.chan);
        result = r;
        switch (r) {
        case CARD_RESULT_BUSY:
            break;
        case CARD_RESULT_READY:
            ret = 1;
            break;
        default:
            ret = -1;
            break;
        }
        break;
    }
    if (ret != 0) {
        no = 0;
    }
    return ret;
}

int cCard::sysfileRead(u8& no, u8& read_no, bool disp)
{
    int ret = 0;
    int r;

    slot[slot_no].info.fileNo = 0;
    switch (no) {
    case 0:
        if (slot_no == 2) {
            no = 2;
            break;
        }
        r = fileOpen(slot[slot_no]);
        if (r == 0) {
            break;
        }
        if (r > 0) {
            no++;
        } else if (r < 0) {
            if (disp) {
                errorSet(ERR_READ_SYSTEM, CARD_ERROR);
                return 0;
            }
            ret = -1;
        }
        break;
    case 1:
        r = CARDGetStatus(slot_no, slot[slot_no].info.fileNo, &slot[slot_no].stat);
        if (r == CARD_RESULT_BUSY) {
            break;
        }
        if (r == CARD_RESULT_READY) {
            if (slot[slot_no].stat.commentAddr == 0xFFFFFFFF) {
                if (disp) {
                    if (mode == ACCESS_FIRST_CHECK) {
                        errorSet(ERR_READ_SYSTEM, CARD_ERROR);
                    } else {
                        errorSet(ERR_BROKEN_DATA, CARD_ERROR);
                    }
                    return 0;
                }
                ret = -1;
            } else {
                no++;
            }
        } else {
            if (disp) {
                errorSet(ERR_READ_SYSTEM, CARD_ERROR);
                return 0;
            }
            ret = -1;
        }
        break;
    case 2:
        r = fileRead(read_no, sys_save, sys_size, 0, slot[slot_no]);
        if (r == 0) {
            break;
        }
        if (r > 0) {
            no++;
        } else {
            if (disp) {
                errorSet(ERR_READ_SYSTEM, CARD_ERROR);
                return 0;
            }
            ret = -1;
        }
        break;
    case 3:
        if (!CRCVerify((u8*)sys_save, sizeof(SYSTEM_SAVE), sys_save->crc)) {
            if (retry == 3) {
                if (disp) {
                    if (mode == ACCESS_FIRST_CHECK) {
                        errorSet(ERR_READ_SYSTEM, CARD_ERROR);
                    } else {
                        errorSet(ERR_BROKEN_DATA, CARD_ERROR);
                    }
                    return 0;
                }
                ret = -1;
            } else {
                read_no = 1;
                retry++;
            }
        } else if (slot_no == 2) {
            ret = 1;
        } else {
            no++;
        }
        break;
    case 4:
        r = fileClose(slot[slot_no]);
        if (r == 0) {
            break;
        }
        if (r > 0) {
            ret = 1;
        } else if (r < 0) {
            if (disp) {
                errorSet(ERR_READ_SYSTEM, CARD_ERROR);
                return 0;
            }
            ret = -1;
        }
        break;
    }
    if (ret != 0) {
        no = 0;
        read_no = 0;
    }
    return ret;
}

void cCard::createSysfile()
{
    int ret;

    slot[slot_no].info.fileNo = 0;
    switch (step2) {
    case 0:
        cardMesSet(0x2C, 0, MES_FLAG_SELECT);
        cMes.setCursor(0, 1);
        step2++;
    case 1:
        switch (cMes.getSelect(0)) {
        case 1:
            cardSe(4);
            step2++;
            break;
        case 2:
            cardSe(5);
            error = ERR_CANCEL;
            step = CARD_ERROR;
            step2 = 2;
            step3 = 0;
            step4 = 0;
            cMes.DeleteAll();
            break;
        }
        break;
    case 2:
        step2++;
    case 3:
        ret = fileOpen(slot[slot_no]);
        if (ret == 0) {
            break;
        }
        if (ret > 0) {
            step2++;
            step3 = 0;
            step4 = 0;
        } else if (ret < 0) {
            if (result == CARD_RESULT_IOERROR) {
                errorSet(CARD_RESULT_IOERROR, CARD_ERROR);
            } else {
                errorSet(ERR_CREATE, CARD_ERROR);
            }
        }
        break;
    case 4:
        ret = CARDGetStatus(slot_no, slot[slot_no].info.fileNo, &slot[slot_no].stat);
        switch (ret) {
        case CARD_RESULT_BUSY:
            break;
        case CARD_RESULT_READY:
        case CARD_RESULT_NOFILE:
            if (CARDIsFormat()) {
                step2++;
            } else {
                cardMesSet(5, 0, MES_FLAG_SELECT);
                cMes.setCursor(0, 1);
                step2 = 20;
            }
            break;
        default:
            errorSet(ERR_CREATE, CARD_ERROR);
            break;
        }
        break;
    case 5:
        if (CARDIsFormat()) {
            formatting = 0;
            cardMesSet(0x27, 0, 0);
        } else {
            formatting = 1;
            cardMesSet(9, 0, 0);
        }
        SYS_ON(SYSTEM_FLAG_16);
        makeSystemSaveData();
        step2++;
    case 6:
        ret = fileWrite(step3, sys_save, sys_size, slot[slot_no]);
        if (ret != 0) {
            if (ret > 0) {
                step2++;
            } else if (ret < 0) {
                if (result == CARD_RESULT_IOERROR) {
                    errorSet(CARD_RESULT_IOERROR, CARD_ERROR);
                } else {
                    errorSet(ERR_CREATE, CARD_ERROR);
                }
            }
        }
        if (formatting && CARDIsFormat()) {
            format = 0;
            formatting = 0;
            cardMesSet(0x27, 0, 0);
        }
        break;
    case 7:
        makeCardStatus(slot[slot_no]);
        CARDSetStatusAsync(slot_no, slot[slot_no].info.fileNo, &slot[slot_no].stat, NULL);
        step2++;
    case 8:
        switch (ret = CARDGetResultCode(slot_no)) {
        case CARD_RESULT_BUSY:
            break;
        case CARD_RESULT_READY:
            step2++;
            break;
        case CARD_RESULT_IOERROR:
            errorSet(ret, CARD_ERROR);
            break;
        default:
            errorSet(ERR_CREATE, CARD_ERROR);
            break;
        }
        break;
    case 9:
        ret = fileClose(slot[slot_no]);
        if (ret == 0) {
            break;
        }
        if (ret > 0) {
            step2++;
            wait = 15;
            cardMesSet(0x28, 0, 0);
        } else if (ret < 0) {
            errorSet(ERR_CREATE, CARD_ERROR);
        }
        break;
    case 10:
        if (wait == 0) {
            cMes.DeleteAll();
            SYS_OFF(SYSTEM_FLAG_16);
            setStep(CARD_EXIT);
        } else {
            wait--;
        }
        break;
    case 20:
        switch ((Key.trg & KEY_CANCEL) ? 2 : cMes.getSelect(0)) {
        case 1:
            cardSe(4);
            step2 = 5;
            format = 1;
            break;
        case 2:
            cardSe(5);
            step2 = 0;
            break;
        }
        break;
    }
    if (CARDProbeEx(slot_no, NULL, NULL) == CARD_RESULT_NOCARD) {
        setStep(CARD_SLOT_CHECK);
    }
}

void cCard::screenTrans()
{
    if (mode != ACCESS_FIRST_CHECK && !(pG->field_0x08 & CARD_SYS_ONLY)) {
        pCardID->move(this);
        pCardID->ids.move();
        pCardID->ids.trans();
    }
}

void cCard::cardMesSet(u32 no, u32 sel, u32 attr)
{
    CARD_MES* mes = &card_mes_tbl[pSys->field_0x08][no];

    if (mes->x != -1) {
        attr |= 0x20000;
    }
    if (mes->y == -1) {
        attr |= 0x10000;
    }
    cMes.MesSet(mes->no, mes->x, mes->y, attr | 0x21000051, sel, 0, 4);
}

void cCard::setMsgWindow(u32 no, bool on)
{
    if (mode == ACCESS_FIRST_CHECK) {
        return;
    }
    if (pG->field_0x08 & CARD_SYS_ONLY) {
        Cckpt.msgWindow(on);
    } else {
        setWindow(no, on);
    }
}

/* Returns 1 when the first of the two is newer, -1 when the second one is. */
int cCard::cmpSaveTime(int no0, int no1)
{
    sceMcStDateTime* time0 = (sceMcStDateTime*)mcGetSaveTime(no0, 0);
    sceMcStDateTime* time1 = (sceMcStDateTime*)mcGetSaveTime(no1, 0);

    if (time0->Year > time1->Year) {
        return 1;
    }
    if (time0->Year < time1->Year) {
        return -1;
    }
    if (time0->Month > time1->Month) {
        return 1;
    }
    if (time0->Month < time1->Month) {
        return -1;
    }
    if (time0->Day > time1->Day) {
        return 1;
    }
    if (time0->Day < time1->Day) {
        return -1;
    }
    if (time0->Hour > time1->Hour) {
        return 1;
    }
    if (time0->Hour < time1->Hour) {
        return -1;
    }
    if (time0->Min > time1->Min) {
        return 1;
    }
    if (time0->Min < time1->Min) {
        return -1;
    }
    if (time0->Sec > time1->Sec) {
        return 1;
    }
    if (time0->Sec < time1->Sec) {
        return -1;
    }
    return 0;
}

void CRCInit()
{
    for (u32 i = 0; i < 256; i++) {
        u32 crc = i << 24;

        for (u32 j = 0; j < 8; j++) {
            if (crc & 0x80000000) {
                crc = (crc << 1) ^ 0x04C11DB7;
            } else {
                crc <<= 1;
            }
        }
        crc_tbl[i] = crc;
    }
}

int CRCCalc(u8* data, u32 size)
{
    u32 crc = 0;

    for (u32 i = 0; i < size; i++) {
        u32 no = (crc >> 24) ^ data[i];

        crc = (crc << 8) ^ crc_tbl[no];
    }
    return crc;
}

int CRCVerify(u8* data, u32 size, u32 saved)
{
    int ret;
    u32 crc = CRCCalc(data, size);

    if (saved != crc) {
        OSReport("CRCVerifyCRC Error: CRCs doesn't match!!\nSaved CRC  = 0x%x\nActual CRC = 0x%x\n", saved, crc);
        ret = 0;
    } else {
        ret = 1;
    }
    return ret;
}

static inline void unitOn(IDSystem* ids, u8 no, ID_CLASS cls)
{
    ids->unitPtr(no, cls)->field_0x00 |= 8;
}

static inline void unitOff(IDSystem* ids, u8 no, ID_CLASS cls)
{
    ids->unitPtr(no, cls)->field_0x00 &= ~8;
}

/* Fills in a line of the list. */
static void dispSaveInfo(int no, SAVE_INFO* info, ID_CLASS cls, int broken)
{
    IDSystem* ids = &pCardID->ids;
    ID_UNIT* unit;
    int num[3];
    int chapter;
    int section;
    u32 hour;
    u32 min;
    u32 sec;
    int n;

    n = no + 1;
    for (int i = 0; i < 2; i++) {
        num[i] = n % 10;
        n /= 10;
        unit = ids->unitPtr(2 - i, cls);
        unit->field_0xb3 |= 2;
        unit->field_0xa2 = num[i];
    }
    unit = ids->unitPtr(0x16, cls);
    if (info == NULL) {
        unit->field_0x00 &= ~8;
        return;
    }
    unit->field_0x00 |= 8;

    int no_chapter = 0;
    int chapter_no = info->chapter;

    unitOff(ids, 0x20, cls);
    unitOff(ids, 7, cls);
    unitOff(ids, 6, cls);
    unitOff(ids, 0x21, cls);
    unitOff(ids, 0x19, cls);
    if (broken) {
        unit = ids->unitPtr(0x20, cls);
        unit->field_0x00 |= 8;
    } else {
        switch (info->type) {
        case SAVE_NORMAL:
            if (chapter_no == 18) {
                unit = ids->unitPtr(0x19, cls);
                unit->field_0x00 |= 8;
                no_chapter = 1;
            } else {
                unit = ids->unitPtr(7, cls);
                unit->field_0x00 |= 8;
            }
            break;
        case SAVE_CHAPTER:
            unit = ids->unitPtr(6, cls);
            unit->field_0x00 |= 8;
            chapter_no--;
            break;
        case SAVE_CLEAR:
            unit = ids->unitPtr(0x21, cls);
            unit->field_0x00 |= 8;
            no_chapter = 1;
            break;
        }
    }
    getChapterSection((CHAPTER_NO)chapter_no, chapter, section);
    unit = ids->unitPtr(5, cls);
    unit->field_0xb3 |= 2;
    unit->field_0xa2 = section;
    unit = ids->unitPtr(3, cls);
    unit->field_0xb3 |= 2;
    unit->field_0xa2 = chapter;
    if (broken || no_chapter) {
        unitOff(ids, 3, cls);
        unitOff(ids, 4, cls);
        unitOff(ids, 5, cls);
    } else {
        unitOn(ids, 3, cls);
        unitOn(ids, 4, cls);
        unitOn(ids, 5, cls);
    }

    n = info->save_cnt;
    for (int i = 0; i < 3; i++) {
        num[i] = n % 10;
        n /= 10;
        unit = ids->unitPtr(10 - i, cls);
        unit->field_0xb3 |= 2;
        unit->field_0xa2 = num[i];
    }
    if (broken) {
        unitOff(ids, 8, cls);
        unitOff(ids, 9, cls);
        unitOff(ids, 10, cls);
    } else {
        unitOn(ids, 8, cls);
        unitOn(ids, 9, cls);
        unitOn(ids, 10, cls);
    }

    SecToTime(info->game_time, &hour, &min, &sec);
    n = hour;
    for (int i = 0; i < 2; i++) {
        num[i] = n % 10;
        n /= 10;
        unit = ids->unitPtr(12 - i, cls);
        unit->field_0xb3 |= 2;
        unit->field_0xa2 = num[i];
    }
    unit = ids->unitPtr(13, cls);
    unit->field_0xb3 |= 2;
    unit->field_0xa2 = 11;
    n = min;
    for (int i = 0; i < 2; i++) {
        num[i] = n % 10;
        n /= 10;
        unit = ids->unitPtr(15 - i, cls);
        unit->field_0xb3 |= 2;
        unit->field_0xa2 = num[i];
    }
    unit = ids->unitPtr(16, cls);
    unit->field_0xb3 |= 2;
    unit->field_0xa2 = 11;
    n = sec;
    for (int i = 0; i < 2; i++) {
        num[i] = n % 10;
        n /= 10;
        unit = ids->unitPtr(18 - i, cls);
        unit->field_0xb3 |= 2;
        unit->field_0xa2 = num[i];
    }
    if (broken) {
        unitOff(ids, 11, cls);
        unitOff(ids, 12, cls);
        unitOff(ids, 13, cls);
        unitOff(ids, 14, cls);
        unitOff(ids, 15, cls);
        unitOff(ids, 16, cls);
        unitOff(ids, 17, cls);
        unitOff(ids, 18, cls);
    } else {
        unitOn(ids, 11, cls);
        unitOn(ids, 12, cls);
        unitOn(ids, 13, cls);
        unitOn(ids, 14, cls);
        unitOn(ids, 15, cls);
        unitOn(ids, 16, cls);
        unitOn(ids, 17, cls);
        unitOn(ids, 18, cls);
    }

    n = info->field_0x1c;
    n++;
    if (info->type == SAVE_CLEAR) {
        n--;
    }
    if (n > 99) {
        n = 99;
    }
    for (int i = 0; i < 2; i++) {
        num[i] = n % 10;
        n /= 10;
        unit = ids->unitPtr(20 - i, cls);
        unit->field_0xb3 |= 2;
        unit->field_0xa2 = num[i];
    }
    if (broken) {
        unitOff(ids, 19, cls);
        unitOff(ids, 20, cls);
    } else {
        unitOn(ids, 19, cls);
        unitOn(ids, 20, cls);
    }

    unitOff(ids, 0x22, cls);
    unitOff(ids, 0x17, cls);
    unitOff(ids, 0x18, cls);
    if (isJapanese()) {
        unitOff(ids, 0x23, cls);
    }
    if (broken) {
        return;
    }
    if (isJapanese()) {
        ID_UNIT* color = ids->unitPtr(0x25, cls);

        switch (info->level) {
        case 3:
            unitOn(ids, 0x22, cls);
            ids->unitPtr(0x24, cls)->field_0x130 = 0xFF;
            ids->unitPtr(0x24, cls)->field_0x131 = 0xFF;
            ids->unitPtr(0x24, cls)->field_0x132 = 0xFF;
            ids->unitPtr(0x24, cls)->field_0x133 = 0xFF;
            break;
        case 5:
            unitOn(ids, 0x17, cls);
            ids->unitPtr(0x24, cls)->field_0x130 = 0xFF;
            ids->unitPtr(0x24, cls)->field_0x131 = 0xFF;
            ids->unitPtr(0x24, cls)->field_0x132 = 0xFF;
            ids->unitPtr(0x24, cls)->field_0x133 = 0xFF;
            break;
        case 6:
            unitOn(ids, 0x23, cls);
            ids->unitPtr(0x24, cls)->field_0x130 = (u8)color->field_0x138;
            ids->unitPtr(0x24, cls)->field_0x131 = (u8)color->field_0x13c;
            ids->unitPtr(0x24, cls)->field_0x132 = (u8)color->field_0x140;
            ids->unitPtr(0x24, cls)->field_0x133 = (u8)color->field_0x144;
            break;
        }
    } else if (isEnglishUS()) {
        switch (info->level) {
        case 5:
        default:
            unitOn(ids, 0x17, cls);
            break;
        case 6:
            unitOn(ids, 0x18, cls);
            break;
        }
    } else {
        switch (info->level) {
        case 3:
            unitOn(ids, 0x22, cls);
            break;
        case 5:
        default:
            unitOn(ids, 0x17, cls);
            break;
        case 6:
            unitOn(ids, 0x18, cls);
            break;
        }
    }
}

/* Is it a saved game of Ada's part? */
static bool isAda(SAVE_INFO* info)
{
    int chapter;
    int section;

    bool ret;

    if (info != NULL) {
        getChapterSection((CHAPTER_NO)info->chapter, chapter, section);
        ret = chapter == 7;
    } else {
        ret = false;
    }
    return ret;
}

void CardID::updateSaveInfo(cCard* card)
{
    for (int i = 0; i < LIST_LINE_NUM; i++) {
        int top = card->file_no - 3;
        int no = top + i;
        ID_CLASS cls = (ID_CLASS)(ID_CARD_LINE + i);
        int slot_no = card->getSlotNo();
        SAVE_INFO* info = NULL;
        bool broken = false;
        ID_UNIT* unit;

        if (no < 0) {
            no += SAVE_FILE_NUM;
        }
        if (no >= SAVE_FILE_NUM) {
            no -= SAVE_FILE_NUM;
        }
        int file = card->getSlot(slot_no)->file[no];
        ID_CLASS ada_cls = (ID_CLASS)(ID_CARD_ADA_LINE + i);
        if (file & FILE_EXIST) {
            if (file & FILE_BROKEN) {
                broken = true;
            } else {
                broken = false;
            }
            info = card->getInfo(no);
        }
        if (isAda(info) && broken != true) {
            unit = pCardID->ids.unitPtr(0x15, ada_cls);
            unit->field_0x00 |= 8;
            unit = pCardID->ids.unitPtr(0x15, cls);
            unit->field_0x00 &= ~8;
            dispSaveInfo(no, info, ada_cls, broken);
        } else {
            unit = pCardID->ids.unitPtr(0x15, ada_cls);
            unit->field_0x00 &= ~8;
            unit = pCardID->ids.unitPtr(0x15, cls);
            unit->field_0x00 |= 8;
            dispSaveInfo(no, info, cls, broken);
        }
    }
}

#define FileAdr(data, no) ((u8*)(data) + (data)[no])

void CardID::init(int m, u32* data, cCard* card)
{
    mode = m;
    tex_data = (u32)FileAdr(data, 4);
    save_id = (_ID_FILE_HEADER*)FileAdr(data, 5);
    line_id = (_ID_FILE_HEADER*)FileAdr(data, 6);
    list_id = (_ID_FILE_HEADER*)FileAdr(data, 7);
    load_id = (_ID_FILE_HEADER*)FileAdr(data, 8);
    window_id = (_ID_FILE_HEADER*)FileAdr(data, 9);
    ada_line_id = (_ID_FILE_HEADER*)FileAdr(data, 10);
    ids.gameInit(unit_num);
    IdTexRoomInit();
    IdTexDataLoad(tex_data, (TEX_OWNER)6);
    IdSys.kill(0xFF, (ID_CLASS)0x28);
    IdSys.kill(0xFF, (ID_CLASS)0x29);
    IdSys.kill(0xFF, (ID_CLASS)0x21);
    IdSys.kill(0xFF, (ID_CLASS)0x20);
    IdSys.kill(0xFF, (ID_CLASS)0x23);
    IdSys.kill(0xFF, (ID_CLASS)0x30);
    IdSys.kill(0xFF, (ID_CLASS)0x2B);
    IdSys.kill(0xFF, (ID_CLASS)0x2A);
    IdSys.kill(0xFF, (ID_CLASS)0x33);
    ids.set(list_id, 0xFF, (ID_CLASS)ID_CARD_LIST, 3, 3, 0);
    for (int i = 0; i < LIST_LINE_NUM; i++) {
        ids.set(line_id, 0xFF, (ID_CLASS)(ID_CARD_LINE + i), 5, 6, 0);
    }
    for (int i = 0; i < LIST_LINE_NUM; i++) {
        ids.set(ada_line_id, 0xFF, (ID_CLASS)(ID_CARD_ADA_LINE + i), 5, 6, 0);
    }
    if (mode == cCard::ACCESS_SAVE) {
        IdSys.set(save_id, 0xFF, (ID_CLASS)ID_CARD_BACK, 8, 2, 0);
        IdSys.unitPtr(1, (ID_CLASS)ID_CARD_BACK)->field_0xb2 |= 0xF;
    } else if (mode == cCard::ACCESS_LOAD) {
        IdSys.set(load_id, 0xFF, (ID_CLASS)ID_CARD_BACK, 8, 2, 0);
    }
    IdSys.set(window_id, 0xFF, (ID_CLASS)ID_CARD_WINDOW, 8, 1, 0);
    IdSys.unitPtr(0, (ID_CLASS)ID_CARD_WINDOW)->field_0x00 &= ~8;
    IdSys.unitPtr(0, (ID_CLASS)ID_CARD_WINDOW)->field_0xb2 |= 0xF;
    IdSys.unitPtr(1, (ID_CLASS)ID_CARD_WINDOW)->field_0x00 &= ~8;
    IdSys.unitPtr(1, (ID_CLASS)ID_CARD_WINDOW)->field_0xb2 |= 0xF;
    for (int i = 0; i < LIST_LINE_NUM; i++) {
        ID_UNIT* unit = pCardID->ids.unitPtr(0x15, (ID_CLASS)(ID_CARD_LINE + i));
        ID_UNIT* list = pCardID->ids.unitPtr(i + 0x10, (ID_CLASS)ID_CARD_LIST);
        list->field_0x04 = 1;
        unit->field_0xc0.x = unit->field_0xc0.y = unit->field_0xc0.z = 0.0f;
        pCardID->ids.unitParent(list, unit);
    }
    for (int i = 0; i < LIST_LINE_NUM; i++) {
        ID_UNIT* unit = pCardID->ids.unitPtr(0x15, (ID_CLASS)(ID_CARD_ADA_LINE + i));
        ID_UNIT* list = pCardID->ids.unitPtr(i + 0x10, (ID_CLASS)ID_CARD_LIST);
        list->field_0x04 = 1;
        unit->field_0xc0.x = unit->field_0xc0.y = unit->field_0xc0.z = 0.0f;
        pCardID->ids.unitParent(list, unit);
    }
    ID_UNIT* unit = pCardID->ids.unitPtr(0, (ID_CLASS)ID_CARD_LIST);
    g_p_path_org = unit->field_0x198;
    g_p_hrmt_org = unit->field_0x1a0;
    g_p_spln_org = unit->field_0x19c;
    g_pos0_org = unit->field_0xc0;
    ID_UNIT* list = pCardID->ids.unitPtr(10, (ID_CLASS)ID_CARD_LIST);
    unit->field_0x198 = NULL;
    unit->field_0x1a0 = NULL;
    unit->field_0x19c = NULL;
    unit->field_0xc0 = list->field_0xc0;
    unit->field_0xb2 |= 0xF;
    IdSys.unitPtr(5, (ID_CLASS)ID_CARD_BACK)->field_0xb2 |= 0xF;
    ID_UNIT* mark = IdSys.unitPtr(2, (ID_CLASS)ID_CARD_BACK);
    mark->field_0xb3 |= 2;
    mark->field_0xa2 = 0;
    state = 0;
    step = 0;
    field_0x7e = 0;
    field_0x7f = 0;
}

/* The unit takes the way of another one. */
static inline void copyPath(ID_UNIT* unit, ID_UNIT* from)
{
    unit->field_0x198 = from->field_0x198;
    unit->field_0x1a0 = from->field_0x1a0;
    unit->field_0x19c = from->field_0x19c;
    unit->field_0xc0 = from->field_0xc0;
    FuncPathParametrize(unit->field_0x198, unit->field_0x19c);
}

void CardID::move(cCard* card)
{
    (this->*card_id_func[state])(card);
    if (card->getStep() == CARD_ERROR) {
        ID_UNIT* unit = ids.unitPtr(0, (ID_CLASS)ID_CARD_LIST);
        ID_UNIT* from = ids.unitPtr(10, (ID_CLASS)ID_CARD_LIST);

        if (!(unit->field_0xb2 & 0xF)) {
            listSe(0x2A);
            copyPath(unit, from);
            ids.setTime(unit, (s8)unit->field_0x1a0->point[unit->field_0x1a0->num - 1].time);
            unit->field_0xb2 |= 0xF;
            setAction(0);
            IdSys.unitPtr(5, (ID_CLASS)ID_CARD_BACK)->field_0xb2 |= 0xF;
            state = 0;
        }
    }
}

void CardID::wait(cCard* card)
{
    if (card->flag & 2) {
        card->flag &= ~2;
        ID_UNIT* unit = pCardID->ids.unitPtr(0, (ID_CLASS)ID_CARD_LIST);
        ID_UNIT* from = pCardID->ids.unitPtr(10, (ID_CLASS)ID_CARD_LIST);
        copyPath(unit, from);
        IdSys.setTime(unit, 0);
        unit->field_0xb2 &= 0xF0;
        IdSys.unitPtr(5, (ID_CLASS)ID_CARD_BACK)->field_0xb2 &= 0xF0;
        updateSaveInfo(card);
        state = 1;
        listSe(0x2D);
    }
}

void CardID::start(cCard* card)
{
    state = 2;
    if (ids.unitPtr(0, (ID_CLASS)ID_CARD_LIST)->field_0xb9 & 1) {
        state = 2;
    }
}

void CardID::normal(cCard* card)
{
    ID_UNIT* unit;

    if (action & 4) {
        unit = IdSys.unitPtr(1, (ID_CLASS)ID_CARD_BACK);
        unit->field_0xb2 &= 0xF0;
        IdSys.setTime(unit, 0);
        state = 5;
        listSe(0x2D);
    } else if (action & 1) {
        state = 3;
        updateSaveInfo(card);
        up_down(card);
    } else if (action & 2) {
        state = 4;
        updateSaveInfo(card);
        up_down(card);
    } else {
        unit = IdSys.unitPtr(2, (ID_CLASS)ID_CARD_BACK);
        unit->field_0xb3 |= 2;
    }
}

void CardID::up_down(cCard* card)
{
    ID_UNIT* unit;
    ID_UNIT* from;
    ID_UNIT* mark;

    switch (step) {
    case 0:
        unit = ids.unitPtr(0, (ID_CLASS)ID_CARD_LIST);
        setAction(8);
        if (state == 4) {
            u8 no[2];

            from = ids.unitPtr(8, (ID_CLASS)ID_CARD_LIST);
            if (mode == cCard::ACCESS_SAVE) {
                no[0] = 3;
                no[1] = 4;
            } else {
                no[0] = 1;
                no[1] = 3;
            }
            for (int i = 0; i < 2; i++) {
                IdSys.setTime(IdSys.unitPtr(no[0], (ID_CLASS)ID_CARD_BACK), 0);
                IdSys.setTime(IdSys.unitPtr(no[1], (ID_CLASS)ID_CARD_BACK), 0);
            }
            mark = IdSys.unitPtr(2, (ID_CLASS)ID_CARD_BACK);
            mark->field_0xb3 |= 2;
            mark->field_0xa4 = 0;
        } else {
            from = ids.unitPtr(9, (ID_CLASS)ID_CARD_LIST);
            mark = IdSys.unitPtr(2, (ID_CLASS)ID_CARD_BACK);
            mark->field_0xb3 &= ~2;
            mark->field_0xa4 = 0;
        }
        copyPath(unit, from);
        IdSys.setTime(unit, 0);
        step++;
        break;
    case 1:
        if (ids.unitPtr(0, (ID_CLASS)ID_CARD_LIST)->field_0xb9 & 1) {
            ID_UNIT* unit = ids.unitPtr(0, (ID_CLASS)ID_CARD_LIST);
            unit->field_0x198 = g_p_path_org;
            unit->field_0x1a0 = g_p_hrmt_org;
            unit->field_0x19c = g_p_spln_org;
            unit->field_0xc0 = g_pos0_org;
            FuncPathParametrize(unit->field_0x198, unit->field_0x19c);
            IdSys.setTime(unit, 0);
            setAction(0);
            state = 2;
            step = 0;
        } else if (action & 1) {
            state = 3;
            step = 0;
        } else if (action & 2) {
            state = 4;
            step = 0;
        }
        if (state == 3) {
            mark = IdSys.unitPtr(2, (ID_CLASS)ID_CARD_BACK);
            if (mark->field_0xa4 >= 5) {
                mark->field_0xb3 |= 2;
                mark->field_0xa4 = 0;
            }
        }
        break;
    }
}

void CardID::save(cCard* card)
{
    ID_UNIT* unit = IdSys.unitPtr(1, (ID_CLASS)ID_CARD_BACK);
    HERMITE_1_PTR* curve = unit->field_0x1a0;
    s8 num = curve->num;

    if (card->getStep() == CARD_ERROR) {
        unit->field_0xb2 |= 0xF;
    } else if (unit->field_0xb9 & 1) {
        setAction(0);
    } else {
        for (int i = 0; i < num; i++) {
            if ((s8)curve->point[i].time == unit->field_0xa6) {
                switch (i) {
                case 0:
                    break;
                case 1:
                    updateSaveInfo(card);
                    break;
                case 2:
                case 3:
                    break;
                default:
                    listSe(0x2E);
                    break;
                }
                break;
            }
        }
    }
}

void CardID::quit()
{
    ids.free();
    if (!STA_CK(STATUS_FLAG_50)) {
        Cckpt.roomInit();
    }
}

void CardID::setAction(u32 no)
{
    action = no;
}

/* The window behind a text comes or goes. */
static void setWindow(u32 no, int on)
{
    ID_UNIT* unit;

    if (no == 0) {
        unit = IdSys.unitPtr(0, (ID_CLASS)ID_CARD_WINDOW);
    } else {
        unit = IdSys.unitPtr(1, (ID_CLASS)ID_CARD_WINDOW);
    }
    switch (on) {
    case 1:
        unit->field_0x00 |= 8;
        unit->field_0xb2 &= 0xF0;
        break;
    case 0:
        unit->field_0xb2 |= 0xF;
        break;
    }
}
