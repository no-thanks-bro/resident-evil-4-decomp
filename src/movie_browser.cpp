#include "movie_browser.h"
#include "datactrl.h"
#include "event.h"
#include "fade.h"
#include "global.h"
#include "include_asm.h"
#include "ps2snd.h"
#include "sce_com.h"

/* What belongs to a scene besides its events */
struct MOVIE_BROWSER_ETC {
    u32 flag;     /* 0x00: for the last event */
    u16 bgm;      /* 0x04: the room whose music it has */
    int no_div;   /* 0x08 */
};

const char* MovieBrowserEventTbl[][8] = {
    { "event/evd/r120s99.evd" },
    { "event/evd/r120s00.evd", "event/evd/r120s01.evd", "event/evd/r100s40.evd" },
    { "event/evd/r100s03.evd" },
    { "event/evd/r100s20.evd" },
    { "event/evd/r100s30.evd" },
    { "event/evd/r101s21.evd" },
    { "event/evd/r101s30.evd" },
    { "event/evd/r106s00.evd" },
    { "event/evd/r104s00.evd", "event/evd/r104s01.evd" },
    { "event/evd/r104s20.evd" },
    { "event/evd/r105s00.evd" },
    { "event/evd/r105s10.evd" },
    { "event/evd/r10bs00.evd" },
    { "event/evd/r10bs10.evd" },
    { "event/evd/r10bs20.evd", "event/evd/r10bs22.evd" },
    { "event/evd/r11bs00.evd" },
    { "event/evd/r119s00.evd" },
    { "event/evd/r119s10.evd" },
    { "event/evd/r117s00.evd" },
    { "event/evd/r117s10.evd" },
    { "event/evd/r11cs00.evd" },
    { "event/evd/r11cs10.evd" },
    { "event/evd/r11fs00.evd", "event/evd/r11fs02.evd" },
    { "event/evd/r200s00.evd" },
    { "event/evd/r203s00.evd" },
    { "event/evd/r201s00.evd" },
    { "event/evd/r204s00.evd" },
    { "event/evd/r209s00.evd" },
    { "event/evd/r20bs00.evd" },
    { "event/evd/r206s00.evd" },
    { "event/evd/r206s10.evd" },
    { "event/evd/r206s20.evd" },
    { "event/evd/r212s00.evd" },
    { "event/evd/r213s00.evd" },
    { "event/evd/r214s00.evd" },
    { "event/evd/r215s00.evd", "event/evd/r215s01.evd" },
    { "event/evd/r221s00.evd" },
    { "event/evd/r22bs00.evd" },
    { "event/evd/r227s00.evd", "event/evd/r227s01.evd" },
    { "event/evd/r228s00.evd", "event/evd/r228s01.evd", "event/evd/r228s02.evd" },
    { "event/evd/r22as00.evd" },
    { "event/evd/r300s00.evd" },
    { "event/evd/r304s00.evd" },
    { "event/evd/r30as10.evd" },
    { "event/evd/r30cs00.evd" },
    { "event/evd/r30bs00.evd" },
    { "event/evd/r310s00.evd" },
    { "event/evd/r316s00.evd" },
    { "event/evd/r30as00.evd" },
    { "event/evd/r317s00.evd", "event/evd/r317s07.evd", "event/evd/r317s09.evd", "event/evd/r317s11.evd", "event/evd/r317s01.evd", "event/evd/r317s03.evd", "event/evd/r317s13.evd", "event/evd/r317s05.evd" },
    { "event/evd/r31bs00.evd" },
    { "event/evd/r31cs00.evd" },
    { "event/evd/r31cs02.evd" },
    { "event/evd/r31cs01.evd" },
    { "event/evd/r320s00.evd", "event/evd/r320s01.evd" },
    { "event/evd/r321s00.evd" },
    { "event/evd/r325s00.evd" },
    { "event/evd/r329s00.evd" },
    { "event/evd/r330s00.evd" },
    { "event/evd/r331s00.evd" },
    { "event/evd/r332s00.evd" },
    { "event/evd/r332s20.evd" },
    { "event/evd/r332s41.evd", "event/evd/r332s30.evd" },
    { "event/evd/r331s10.evd" },
    { "event/evd/r333s00.evd" },
    { "event/evd/r333s10.evd" },
    { "event/evd/r333s20.evd" },
    { "event/evd/r500s10.evd", "event/evd/r500s03.evd" },
    { "event/evd/r503s00.evd" },
    { "event/evd/r506s00.evd" },
    { "event/evd/r507s00.evd" },
    { "event/evd/r506s10.evd" },
    { "event/evd/r506s11.evd", "event/evd/r508s00.evd", "event/evd/r508s01.evd" },
    { "event/evd/r509s00.evd" },
    { "event/evd/r50es00.evd", "event/evd/r50es01.evd" },
    { "event/evd/r510s00.evd" },
    { "event/evd/r50cs00.evd", "event/evd/r206s00.evd", "event/evd/r50cs01.evd" },
    { "event/evd/r30as00.evd", "event/evd/r511s00.evd" },
    { "event/evd/r517s01.evd", "event/evd/r317s05.evd" },
    { "event/evd/r518s00.evd" },
    { "event/evd/r325s00.evd" },
    { "event/evd/r51cs00.evd" },
    { "event/evd/r51cs10.evd" },
    { "event/evd/r329s00.evd" },
    { "event/evd/r51ds00.evd", "event/evd/r51es00.evd" },
    { "event/evd/r51es10.evd" },
    { "event/evd/r51es20.evd" },
    { "event/evd/r503s10.evd" },
    { "event/evd/r509s10.evd" },
    { "event/evd/r50cs10.evd" },
    { "event/evd/r517s10.evd" },
    { "event/evd/r51es30.evd" },
};

MOVIE_BROWSER_ETC MovieBrowserEtcTbl[] = {
    { 0, 0x120, 1 },
    { 0, 0x120, 1 },
    { 0, 0x100, 1 },
    { 0, 0x100, 1 },
    { 0, 0x100, 1 },
    { 0, 0x101, 1 },
    { 0, 0x101, 1 },
    { 0, 0x106, 1 },
    { 0, 0x104, 1 },
    { 0, 0x104, 1 },
    { 0x10, 0x105, 1 },
    { 0, 0x105, 1 },
    { 0, 0x10B, 1 },
    { 0, 0x10B, 1 },
    { 0x10, 0x10B, 1 },
    { 0, 0x11B, 1 },
    { 0, 0x119, 1 },
    { 0, 0x119, 1 },
    { 0, 0x117, 1 },
    { 0, 0x117, 1 },
    { 0, 0x11C, 1 },
    { 0x10, 0x11C, 1 },
    { 0, 0x11F, 1 },
    { 0x10, 0x200, 1 },
    { 0, 0x203, 1 },
    { 0, 0x201, 1 },
    { 0x10, 0x204, 1 },
    { 0, 0x209, 1 },
    { 0, 0x20B, 1 },
    { 0, 0x206, 1 },
    { 0, 0x206, 1 },
    { 0, 0x206, 1 },
    { 0, 0x212, 1 },
    { 0, 0x213, 1 },
    { 0, 0x214, 1 },
    { 0, 0x215, 1 },
    { 0, 0x221, 1 },
    { 0, 0x22B, 1 },
    { 0, 0x227, 1 },
    { 0, 0x228, 1 },
    { 0x10, 0x22A, 1 },
    { 0, 0x300, 1 },
    { 0, 0x304, 1 },
    { 0, 0x30A, 1 },
    { 0, 0x30C, 1 },
    { 0, 0x30B, 1 },
    { 0, 0x310, 1 },
    { 0, 0x316, 1 },
    { 0, 0x30A, 1 },
    { 0, 0x317, 0 },
    { 0, 0x31B, 1 },
    { 0, 0x31C, 1 },
    { 0, 0x31C, 1 },
    { 0, 0x31C, 1 },
    { 0, 0x320, 1 },
    { 0, 0x321, 1 },
    { 0, 0x325, 1 },
    { 0, 0x329, 1 },
    { 0, 0x330, 1 },
    { 0, 0x331, 1 },
    { 0, 0x332, 1 },
    { 0, 0x332, 1 },
    { 0, 0x332, 1 },
    { 0, 0x331, 1 },
    { 0, 0x333, 1 },
    { 0, 0x333, 1 },
    { 0, 0x333, 1 },
    { 0, 0x500, 1 },
    { 0, 0x503, 1 },
    { 0, 0x506, 1 },
    { 0, 0x507, 1 },
    { 0, 0x506, 1 },
    { 0, 0x506, 1 },
    { 0, 0x509, 1 },
    { 0, 0x50E, 1 },
    { 0, 0x510, 1 },
    { 0, 0x50C, 1 },
    { 0, 0x30A, 1 },
    { 0, 0x517, 1 },
    { 0, 0x518, 1 },
    { 0, 0x325, 1 },
    { 0, 0x51C, 1 },
    { 0, 0x51C, 1 },
    { 0, 0x329, 1 },
    { 0, 0x51D, 1 },
    { 0, 0x51E, 1 },
    { 0, 0x51E, 1 },
    { 0, 0x503, 1 },
    { 0, 0x509, 1 },
    { 0, 0x50C, 1 },
    { 0, 0x517, 1 },
    { 0, 0x51E, 1 },
};

u32 movie_str;

/* The number of a scene in the list from its chapter and its place there */
int GetMovieBrowserListNo(int chapter, int no)
{
    u8 top[] = { 0, 15, 24, 32, 41, 67, 87 };

    return top[chapter] + no;
}

/* Shows a scene: all its events, one after the other. */
void MovieBrowserExec(int no)
{
    int num;
    int i;

    STA_ON(STATUS_FLAG_56);
    SceEventStart(true);
    STA_OFF(STATUS_FLAG_67);
    EvtMgr.SetFunc("evt_r10bs10_func", (u32)MovieBrowser_Evt_R10bS10_Func);
    EvtMgr.SetFunc("evt_r317s00_func", (u32)MovieBrowser_Evt_R317S00_Func);
    EvtMgr.SetFunc("evt_r317s03_func", (u32)MovieBrowser_Evt_R317S03_Func);
    EvtMgr.SetFunc("evt_r209s00_func", (u32)MovieBrowser_Evt_R209S00_Func);
    EvtMgr.SetFunc("evt_r320s00_func", (u32)MovieBrowser_Evt_R320S00_Func);
    EvtMgr.SetFunc("evt_r320s01_func", (u32)MovieBrowser_Evt_R320S01_Func);
    for (num = 0; num < 8; num++) {
        if (MovieBrowserEventTbl[no][num] == NULL) {
            break;
        }
    }
    for (i = 0; i < num; i++) {
        EvtMgr.EvtReadMram(MovieBrowserEventTbl[no][i], 0, NULL, (EventMgr::EvtReadBlockType)0, 0);
    }
    if (MovieBrowserEtcTbl[no].no_div == 0) {
        EvtMgr.DivEvent(true);
    }
    movie_str = 0xFFFFFFFF;
    SndBgmTblSet2(MovieBrowserEtcTbl[no].bgm, 0);
    for (i = 0; i < num; i++) {
        if (STA_CK(STATUS_FLAG_67)) {
            break;
        }
        u32 flag = 0;
        if (i + 1 == num) {
            flag = MovieBrowserEtcTbl[no].flag;
        }
        EvtMgr.EvtReadExec(MovieBrowserEventTbl[no][i], 0, flag | 0x80);
    }
    if (STA_CK(STATUS_FLAG_67)) {
        SndAllStop();
    } else {
        SndAllFadeOut(1);
    }
    if (MovieBrowserEtcTbl[no].no_div == 0) {
        EvtMgr.DivEvent(false);
    }
    for (i = 0; i < num; i++) {
        EvtMgr.EvtFree(MovieBrowserEventTbl[no][i]);
    }
    DC.deleteAll();
    STA_OFF(STATUS_FLAG_67);
    SndBgmTblSet(0x51F, 0);
    SceEventEnd(0);
    STA_OFF(STATUS_FLAG_56);
}

void MovieBrowser_Evt_R317S00_Func(Event* event, u32)
{
    switch (event->func_no) {
    case EVT_FUNC_BEGIN:
        break;
    case EVT_FUNC_MOVE:
        if (event->cut == 3 && event->frame == 1) {
            movie_str = SndStrReq(0, 71, 0x80000003, 0, 0, 0.0f);
        }
        break;
    case EVT_FUNC_END:
        break;
    }
}

void MovieBrowser_Evt_R317S03_Func(Event* event, u32)
{
    switch (event->func_no) {
    case EVT_FUNC_BEGIN:
        break;
    case EVT_FUNC_MOVE:
        if (event->cut == 5 && event->frame == 1) {
            movie_str = SndStrReq(0, 72, 0x80000003, 0, 0, 0.0f);
        }
        break;
    case EVT_FUNC_END:
        break;
    }
}

void MovieBrowser_Evt_R10bS10_Func(Event* event, u32)
{
    switch (event->func_no) {
    case EVT_FUNC_BEGIN:
        break;
    case EVT_FUNC_MOVE:
        if (event->cut == 6 && event->frame == 10) {
            movie_str = SndStrReq(0, 4, 0x80000003, 0, 0, 0.0f);
        }
        break;
    case EVT_FUNC_END:
        break;
    }
}

void MovieBrowser_Evt_R209S00_Func(Event* event, u32)
{
    switch (event->func_no) {
    case EVT_FUNC_BEGIN:
        SndBgmTblSet2(0x209, 1);
        break;
    case EVT_FUNC_MOVE:
        if (event->cut == 0 && event->frame == 0) {
        }
        break;
    case EVT_FUNC_END:
        break;
    }
}

void MovieBrowser_Evt_R320S00_Func(Event* event, u32)
{
    switch (event->func_no) {
    case EVT_FUNC_BEGIN:
        break;
    case EVT_FUNC_MOVE:
        if (event->cut == 7 && event->frame == 120) {
            FadeOut(2, event->max_frame - 120);
        }
        break;
    case EVT_FUNC_END:
        break;
    }
}

void MovieBrowser_Evt_R320S01_Func(Event* event, u32)
{
    switch (event->func_no) {
    case EVT_FUNC_BEGIN:
        break;
    case EVT_FUNC_MOVE:
        if (event->cut == 0 && event->frame == 0) {
            FadeIn(2, 30);
        }
        break;
    case EVT_FUNC_END:
        FadeOut(2, 0);
        break;
    }
}

INCLUDE_DATA
