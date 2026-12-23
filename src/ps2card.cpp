#include "ps2card.h"
#include "dvd.h"
#include "global.h"
#include "libc.h"
#include "libmc.h"
#include "main_mem.h"
#include "mc.h"
#include "ps2dvd.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/ps2card.cpp"

/* The folders on the card: the system data, then the saved games */
#define FOLDER_SYSTEM 0
#define FOLDER_NUM 21

/* The files of a folder */
enum {
    FILE_DATA,
    FILE_ICON,
    FILE_DUMMY,
    FILE_ICON_SYS
};

/* Files on the disc */
#define DVD_ICON_ADA 0x473
#define DVD_ICON_GAME 0x474
#define DVD_ICON_SYSTEM 0x475

/* The second line of a title, in bytes */
#define TITLE_LINE 30
#define COMMENT_SIZE 27

#define BLOCKS(size) (((size) + 1023) / 1024)

static sceMcIconSys systemIconSys;
static sceMcIconSys gameIconSys;
static u32 iconSize;
static int maxIconSize;
static int dummySize;
static int dummySizeGame; /* what fills the smaller icon up to the size of the larger */
static int dummySizeAda;
static u8* systemIcon;
static u8* gameIcon;
static u8* dummy;
static char comment[32];

static void initSystemIconSys();
static void initGameIconSys();
static void setTitle(int no);

void CARDInit()
{
    char name[32];
    int sizeGame;
    int sizeAda;

    mcInitSystem();
    mcSetCurrentFolder(FOLDER_SYSTEM, "BASLUS-21134SYS");
    mcSetFileInfo(FOLDER_SYSTEM, FILE_DATA, "BASLUS-21134SYS", 60, 0);
    mcSetFileInfo(FOLDER_SYSTEM, FILE_ICON, "bio4.ico", DVDGetDataSize("icon/sys.ico"), 1);
    mcSetFileInfo(FOLDER_SYSTEM, FILE_DUMMY, "dummy.ico", 0, 1);
    mcSetFileInfo(FOLDER_SYSTEM, FILE_ICON_SYS, "icon.sys", sizeof(sceMcIconSys), 2);
    for (int i = 1; i < FOLDER_NUM; i++) {
        sprintf(name, "BASLUS-21134DATA%02d", i);
        mcSetCurrentFolder(i, name);
        mcSetFileInfo(i, FILE_DATA, name, 0xA560, 0);
        mcSetFileInfo(i, FILE_ICON, "bio4.ico", 0, 1);
        mcSetFileInfo(i, FILE_DUMMY, "dummy.ico", 0, 1);
        mcSetFileInfo(i, FILE_ICON_SYS, "icon.sys", sizeof(sceMcIconSys), 2);
    }
    mcRequestFirstCheck();
    mcExecute();
    initSystemIconSys();
    initGameIconSys();
    systemIcon = gameIcon = dummy = NULL;
    sizeGame = DVDGetDataSize(DVD_ICON_GAME);
    sizeAda = DVDGetDataSize(DVD_ICON_ADA);
    if (sizeGame > sizeAda) {
        maxIconSize = sizeGame;
        dummySizeGame = 0;
        dummySizeAda = (BLOCKS(sizeGame) - BLOCKS(sizeAda)) * 1024;
    } else {
        maxIconSize = sizeAda;
        dummySizeGame = (BLOCKS(sizeGame) - BLOCKS(sizeAda)) * 1024;
        dummySizeAda = 0;
    }
}

s32 CARDProbeEx(s32 chan, s32* memSize, s32* sectorSize)
{
    if (mcCardCheck(0)) {
        return CARD_RESULT_BUSY;
    }
    if (mcIsExistCard(chan) != 1) {
        return CARD_RESULT_NOCARD;
    }
    if (memSize != NULL) {
        *memSize = 0x80000;
    }
    if (sectorSize != NULL) {
        *sectorSize = 0x2000;
    }
    return CARD_RESULT_READY;
}

s32 CARDGetStatus(s32 chan, s32 fileNo, CARDStat* stat)
{
    s32 result;

    if (!mcIsExistCard(0)) {
        result = CARD_RESULT_NOCARD;
    } else if (mcIsFormat(0) && mcIsExistFile(fileNo, FILE_DATA)) {
        result = CARD_RESULT_READY;
        if (mcIsInvalidFile(fileNo, FILE_DATA)) {
            stat->commentAddr = 0xFFFFFFFF;
        } else {
            stat->commentAddr = 0;
        }
    } else {
        result = CARD_RESULT_NOFILE;
    }
    return result;
}

s32 CARDSetStatusAsync(s32 chan, s32 fileNo, CARDStat* stat, void* callback)
{
    return 1;
}

s32 CARDGetResultCode(s32 chan)
{
    s32 result;

    switch ((u32)mcGetStatus()) {
    case 0:
        if (mcIsExistCard(0)) {
            result = CARD_RESULT_READY;
            break;
        }
    case 0x4000000A:
    case 0x80000005:
        result = CARD_RESULT_NOCARD;
        break;
    case 0x4000001D:
    case 0x80000008:
        result = CARD_RESULT_NOFILE;
        break;
    case 0x4000000D:
    case 0x8000000B:
        result = CARD_RESULT_ENCODING;
        break;
    case 0x48000010:
    case 0x48000018:
    case 0x48000021:
    case 0x80000022:
        result = CARD_RESULT_FATAL_ERROR;
        break;
    default:
        result = CARD_RESULT_BUSY;
        break;
    }
    return result;
}

s32 CARDMountAsync(s32 chan, void* workArea, void* detachCallback, void* attachCallback)
{
    mcRequestFirstCheck();
    return 1;
}

s32 CARDUnmount(s32 chan)
{
    return CARD_RESULT_READY;
}

s32 CARDCheckAsync(s32 chan, void* callback)
{
    return 1;
}

s32 CARDFreeBlocks(s32 chan, s32* byteNotUsed, s32* filesNotUsed)
{
    s32 result;

    if (mcIsExistCard(0)) {
        if (mcIsFormat(0)) {
            s32 size = mcGetFreeSize(0);

            result = size;
            if (size != CARD_RESULT_BUSY) {
                *byteNotUsed = size;
                result = CARD_RESULT_READY;
            }
        } else {
            *byteNotUsed = 8000;
            result = CARD_RESULT_READY;
        }
    } else {
        result = CARD_RESULT_NOCARD;
    }
    return result;
}

s32 CARDOpen(s32 chan, const char* fileName, CARDFileInfo* info)
{
    s32 result;

    if (mcIsExistCard(0)) {
        if (mcIsExistFile(info->fileNo, FILE_DATA)) {
            result = CARD_RESULT_READY;
        } else {
            result = CARD_RESULT_NOFILE;
        }
    } else {
        result = CARD_RESULT_NOCARD;
    }
    return result;
}

s32 CARDClose(CARDFileInfo* info)
{
    return CARD_RESULT_READY;
}

s32 CARDReadAsync(CARDFileInfo* info, void* buf, s32 length, s32 offset, void* callback)
{
    return mcRequestLoad(info->fileNo, FILE_DATA, (u8*)buf, length) == 1;
}

s32 CARDWriteAsync(CARDFileInfo* info, void* buf, s32 length, s32 offset, void* callback)
{
    if (!mcIsExistFile(info->fileNo, FILE_DATA) || (info->iBlock != 0 && info->fileNo != FOLDER_SYSTEM)) {
        if (!mcIsExistFile(info->fileNo, FILE_DATA)) {
            mcSetSaveMode(2);
        } else {
            mcSetSaveMode(1);
        }
    }
    if (info->fileNo == FOLDER_SYSTEM) {
        mcSetSaveBuff(FILE_ICON, systemIcon);
    } else {
        mcSetSaveBuff(FILE_ICON, gameIcon);
        mcSetFileInfo(info->fileNo, FILE_ICON, "bio4.ico", iconSize, 1);
        mcSetSaveBuff(FILE_DUMMY, dummy);
        mcSetFileInfo(info->fileNo, FILE_DUMMY, "dummy.ico", dummySize, 1);
    }
    if (info->fileNo == FOLDER_SYSTEM) {
        mcSetSaveBuff(FILE_ICON_SYS, (u8*)&systemIconSys);
    } else {
        setTitle(info->fileNo);
        mcSetSaveBuff(FILE_ICON_SYS, (u8*)&gameIconSys);
    }
    return mcRequestSave(info->fileNo, FILE_DATA, (u8*)buf, 0) == 1;
}

int CARDIsFormat()
{
    return mcIsFormat(0);
}

/* Loads the icons, for the game of now. */
void CARDIconAlloc()
{
    Dvd.ReadCheck(DvdRead(DVD_ICON_SYSTEM, 0, 0, 0, 0, 5, SOURCE_FILE, 430), NULL, NULL, (u32*)&systemIcon);
    if (pG->r_no != 0) {
        u16 no;

        if (pG->stage == 5) {
            no = DVD_ICON_ADA;
            dummySize = dummySizeAda;
        } else {
            no = DVD_ICON_GAME;
            dummySize = dummySizeGame;
        }
        if (dummySize != 0) {
            dummy = (u8*)mem_alloc(dummySize, NULL, 0, true, 13, 16);
            memset(dummy, 0, dummySize);
        } else {
            dummy = (u8*)mem_alloc(16, NULL, 0, true, 13, 16);
        }
        Dvd.ReadCheck(DvdRead(no, 0, 0, 0, 0, 5, SOURCE_FILE, 460), NULL, NULL, (u32*)&gameIcon);
        iconSize = DVDGetDataSize(no);
    }
}

void CARDIconFree()
{
    if (systemIcon != NULL) {
        Mem_free(systemIcon);
        systemIcon = NULL;
    }
    if (gameIcon != NULL) {
        Mem_free(gameIcon);
        Mem_free(dummy);
        dummy = NULL;
        gameIcon = NULL;
    }
}

int CARDGetGameIconSize()
{
    return maxIconSize;
}

/* The text behind the number in the title of a saved game. */
void CARDSetComment(char* text)
{
    if (strlen(text) < COMMENT_SIZE) {
        strcpy(comment, text);
    }
}

int CARDIsNew()
{
    return mcIsNewCard(0);
}

int CARDIsExist()
{
    return mcIsExistCard(0);
}

/* Fills the icon.sys of the system data. */
static void initSystemIconSys()
{
    memset(&systemIconSys, 0, sizeof(systemIconSys));
    systemIconSys.Head[0] = 'P';
    systemIconSys.Head[1] = 'S';
    systemIconSys.Head[2] = '2';
    systemIconSys.Head[3] = 'D';
    systemIconSys.OffsLF = TITLE_LINE;
    systemIconSys.TransRate = 128;
    systemIconSys.BgColor[0][0] = 0;
    systemIconSys.BgColor[0][1] = 0;
    systemIconSys.BgColor[0][2] = 0;
    systemIconSys.BgColor[0][3] = 0;
    systemIconSys.BgColor[1][0] = 64;
    systemIconSys.BgColor[1][1] = 64;
    systemIconSys.BgColor[1][2] = 64;
    systemIconSys.BgColor[1][3] = 0;
    systemIconSys.BgColor[2][0] = 64;
    systemIconSys.BgColor[2][1] = 64;
    systemIconSys.BgColor[2][2] = 64;
    systemIconSys.BgColor[2][3] = 0;
    systemIconSys.BgColor[3][0] = 128;
    systemIconSys.BgColor[3][1] = 128;
    systemIconSys.BgColor[3][2] = 128;
    systemIconSys.BgColor[3][3] = 0;
    systemIconSys.LightDir[0][0] = 0.5f;
    systemIconSys.LightDir[0][1] = 0.5f;
    systemIconSys.LightDir[0][2] = 0.5f;
    systemIconSys.LightDir[0][3] = 0.0f;
    systemIconSys.LightDir[1][0] = 0.0f;
    systemIconSys.LightDir[1][1] = -0.4f;
    systemIconSys.LightDir[1][2] = -0.1f;
    systemIconSys.LightDir[1][3] = 0.0f;
    systemIconSys.LightDir[2][0] = -0.5f;
    systemIconSys.LightDir[2][1] = -0.5f;
    systemIconSys.LightDir[2][2] = 0.5f;
    systemIconSys.LightDir[2][3] = 0.0f;
    systemIconSys.LightColor[0][0] = 0.48f;
    systemIconSys.LightColor[0][1] = 0.48f;
    systemIconSys.LightColor[0][2] = 0.03f;
    systemIconSys.LightColor[0][3] = 0.0f;
    systemIconSys.LightColor[1][0] = 0.5f;
    systemIconSys.LightColor[1][1] = 0.33f;
    systemIconSys.LightColor[1][2] = 0.2f;
    systemIconSys.LightColor[1][3] = 0.0f;
    systemIconSys.LightColor[2][0] = 0.14f;
    systemIconSys.LightColor[2][1] = 0.14f;
    systemIconSys.LightColor[2][2] = 0.38f;
    systemIconSys.LightColor[2][3] = 0.0f;
    systemIconSys.Ambient[0] = 0.5f;
    systemIconSys.Ambient[1] = 0.5f;
    systemIconSys.Ambient[2] = 0.5f;
    systemIconSys.Ambient[3] = 0.0f;
    strcpy(systemIconSys.TitleName, "ｒｅｓｉｄｅｎｔ　ｅｖｉｌ　４ＳＹＳＴＥＭ　ＤＡＴＡ");
    strcpy(systemIconSys.FnameView, "bio4.ico");
    strcpy(systemIconSys.FnameCopy, "bio4.ico");
    strcpy(systemIconSys.FnameDel, "bio4.ico");
}

/* Fills the icon.sys of the saved games; setTitle() writes the second line. */
static void initGameIconSys()
{
    memset(&gameIconSys, 0, sizeof(gameIconSys));
    gameIconSys.Head[0] = 'P';
    gameIconSys.Head[1] = 'S';
    gameIconSys.Head[2] = '2';
    gameIconSys.Head[3] = 'D';
    gameIconSys.OffsLF = TITLE_LINE;
    gameIconSys.TransRate = 128;
    gameIconSys.BgColor[0][0] = 0;
    gameIconSys.BgColor[0][1] = 0;
    gameIconSys.BgColor[0][2] = 0;
    gameIconSys.BgColor[0][3] = 0;
    gameIconSys.BgColor[1][0] = 64;
    gameIconSys.BgColor[1][1] = 64;
    gameIconSys.BgColor[1][2] = 64;
    gameIconSys.BgColor[1][3] = 0;
    gameIconSys.BgColor[2][0] = 64;
    gameIconSys.BgColor[2][1] = 64;
    gameIconSys.BgColor[2][2] = 64;
    gameIconSys.BgColor[2][3] = 0;
    gameIconSys.BgColor[3][0] = 128;
    gameIconSys.BgColor[3][1] = 128;
    gameIconSys.BgColor[3][2] = 128;
    gameIconSys.BgColor[3][3] = 0;
    gameIconSys.LightDir[0][0] = 0.5f;
    gameIconSys.LightDir[0][1] = 0.5f;
    gameIconSys.LightDir[0][2] = 0.5f;
    gameIconSys.LightDir[0][3] = 0.0f;
    gameIconSys.LightDir[1][0] = 0.0f;
    gameIconSys.LightDir[1][1] = -0.4f;
    gameIconSys.LightDir[1][2] = -0.1f;
    gameIconSys.LightDir[1][3] = 0.0f;
    gameIconSys.LightDir[2][0] = -0.5f;
    gameIconSys.LightDir[2][1] = -0.5f;
    gameIconSys.LightDir[2][2] = 0.5f;
    gameIconSys.LightDir[2][3] = 0.0f;
    gameIconSys.LightColor[0][0] = 0.48f;
    gameIconSys.LightColor[0][1] = 0.48f;
    gameIconSys.LightColor[0][2] = 0.03f;
    gameIconSys.LightColor[0][3] = 0.0f;
    gameIconSys.LightColor[1][0] = 0.5f;
    gameIconSys.LightColor[1][1] = 0.33f;
    gameIconSys.LightColor[1][2] = 0.2f;
    gameIconSys.LightColor[1][3] = 0.0f;
    gameIconSys.LightColor[2][0] = 0.14f;
    gameIconSys.LightColor[2][1] = 0.14f;
    gameIconSys.LightColor[2][2] = 0.38f;
    gameIconSys.LightColor[2][3] = 0.0f;
    gameIconSys.Ambient[0] = 0.5f;
    gameIconSys.Ambient[1] = 0.5f;
    gameIconSys.Ambient[2] = 0.5f;
    gameIconSys.Ambient[3] = 0.0f;
    strcpy(gameIconSys.TitleName, "ｒｅｓｉｄｅｎｔ　ｅｖｉｌ　４");
    strcpy(gameIconSys.FnameView, "bio4.ico");
    strcpy(gameIconSys.FnameCopy, "bio4.ico");
    strcpy(gameIconSys.FnameDel, "bio4.ico");
}

/* Writes the number and the comment into the title of a saved game. */
static void setTitle(int no)
{
    char number[] = "００　";
    int tens = no / 10;
    int ones = no % 10;
    char* title;

    number[3] += ones;
    number[1] += tens;
    title = gameIconSys.TitleName;
    strcpy(&title[TITLE_LINE], number);
    strcat(title, comment);
}
