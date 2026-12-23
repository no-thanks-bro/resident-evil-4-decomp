/* Room 22b: no place: the event that ends the chapter */
#include "fade_white.h"
#include "flag_rsf.h"
#include "noname.h"
#include "event.h"
#include "global.h"
#include "main_mem.h"
#include "sce_com.h"
#include "sce_sys.h"

/* What the game remembers of this room. */
enum R22B_SAVE_FLAG {
    RSF_EVENT_S00_DONE = 0
};

struct R22B_WORK {
};

static R22B_WORK* pWork;

void R22bEventS00();
void Evt_R22bS00_Func(Event* evt, u32 arg);

void R22bInit()
{
    pWork = (R22B_WORK*)mem_calloc(sizeof(R22B_WORK), NULL, 0, true, 13, 16);
    EvtMgr.SetFunc("evt_r22bs00_func", (u32)Evt_R22bS00_Func);
    if (!RSF_CK(pG->room_no, RSF_EVENT_S00_DONE)) {
        SceExec(SCE_TASK_ANY, (void*)R22bEventS00, NULL, 2, SCE_PRIORITY_2, NULL);
        EvtMgr.EvtReadMram("event/evd/r22bs00.evd", 0, NULL, (EventMgr::EvtReadBlockType)0, 0);
    }
}

void R22bMain()
{
}

/* The end of the chapter. */
void R22bEventS00()
{
    if (RSF_CK(pG->room_no, RSF_EVENT_S00_DONE)) {
        SceExit();
    }
    RSF_ON(pG->room_no, RSF_EVENT_S00_DONE);
    SYS_ON(SYSTEM_FLAG_15);
    EvtMgr.EvtReadExec("event/evd/r22bs00.evd", 0, 0);
    SceSetChapterEnd((CHAPTER_NO)0xA, 0);
    SYS_ON(SYSTEM_FLAG_15);
    SceExit();
}

void Evt_R22bS00_Func(Event* evt, u32 arg)
{
    switch (evt->func_no) {
    case EVT_FUNC_BEGIN:
        break;
    case EVT_FUNC_MOVE:
        switch (evt->cut) {
        case 0:
            if (evt->frame == 0) {
                FadeIn(2, 25);
            }
            if (evt->frame == 78) {
                FadeOut(2, 12);
            }
            break;
        case 1:
            if (evt->frame == 0) {
                FadeIn(2, 12);
            }
            if (evt->frame == 123) {
                FadeOut(2, 6);
            }
            break;
        case 2:
            if (evt->frame == 0) {
                FadeOut(2, 0);
            }
            if (evt->frame == 6) {
                FadeIn(2, 5);
            }
            break;
        case 5:
            if (evt->frame == 89) {
                FadeOut(2, 25);
            }
            break;
        }
        break;
    case EVT_FUNC_END:
        break;
    }
}
