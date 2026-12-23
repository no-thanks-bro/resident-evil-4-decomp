/* The rooms of stage 3, the island: two functions for each room. */
#include "cockpit.h"
#include "datactrl.h"
#include "debug.h"
#include "event.h"
#include "fade_white.h"
#include "noname.h"
#include "game.h"
#include "global.h"
#include "light.h"
#include "mes.h"
#include "player.h"
#include "ps2snd.h"
#include "ps2sofdec.h"
#include "roomdata.h"
#include "read.h"
#include "sce_com.h"
#include "sce_sys.h"
#include "st3.h"
#include "types.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/st3.cpp"

static void setRoomFunc(int no, void (*init)(), void (*main)())
{
    St3_data_tbl[no].init = init;
    St3_data_tbl[no].main = main;
}

static void setRoomFuncAll()
{
    setRoomFunc(0x00, R300Init, R300Main);
    setRoomFunc(0x01, R301Init, R301Main);
    setRoomFunc(0x03, R303Init, R303Main);
    setRoomFunc(0x04, R304Init, R304Main);
    setRoomFunc(0x05, R305Init, R305Main);
    setRoomFunc(0x06, R306Init, R306Main);
    setRoomFunc(0x07, R307Init, R307Main);
    setRoomFunc(0x08, R308Init, R308Main);
    setRoomFunc(0x09, R309Init, R309Main);
    setRoomFunc(0x0A, R30aInit, R30aMain);
    setRoomFunc(0x0B, R30bInit, R30bMain);
    setRoomFunc(0x0C, R30cInit, R30cMain);
    setRoomFunc(0x0D, R30dInit, R30dMain);
    setRoomFunc(0x0E, R30eInit, R30eMain);
    setRoomFunc(0x0F, R30fInit, R30fMain);
    setRoomFunc(0x10, R310Init, R310Main);
    setRoomFunc(0x11, R311Init, R311Main);
    setRoomFunc(0x12, R312Init, R312Main);
    setRoomFunc(0x15, R315Init, R315Main);
    setRoomFunc(0x16, R316Init, R316Main);
    setRoomFunc(0x17, R317Init, R317Main);
    setRoomFunc(0x18, R318Init, R318Main);
    setRoomFunc(0x1A, R31aInit, R31aMain);
    setRoomFunc(0x1B, R31bInit, R31bMain);
    setRoomFunc(0x1C, R31cInit, R31cMain);
    setRoomFunc(0x1D, R31dInit, R31dMain);
    setRoomFunc(0x20, R320Init, R320Main);
    setRoomFunc(0x21, R321Init, R321Main);
    setRoomFunc(0x25, R325Init, R325Main);
    setRoomFunc(0x26, R326Init, R326Main);
    setRoomFunc(0x27, R327Init, R327Main);
    setRoomFunc(0x28, R328Init, R328Main);
    setRoomFunc(0x29, R329Init, R329Main);
    setRoomFunc(0x30, R330Init, R330Main);
    setRoomFunc(0x31, R331Init, R331Main);
    setRoomFunc(0x32, R332Init, R332Main);
    setRoomFunc(0x33, R333Init, R333Main);
    setRoomFunc(0x34, R334Init, R334Main);
}

extern "C" void _prolog()
{
    setRoomFuncAll();
    OSReport("prolog...\n");
}

extern "C" void _epilog()
{
    OSReport("epilog...\n");
}

extern "C" void _unresolved()
{
    OSReport("unresolved...\n");
    HALT(201);
}

/* The time in frames, 30 in a second. */
void st3_setCountDownTimer(int frame)
{
    if (frame < 0) {
        frame = 0;
    }

    CountDown* clock = Cckpt.getCountDown();
    clock->flagOn(CountDown::FLAG_USE);
    clock->initTimeFrame(frame);
    clock->warnTime(0, 10, 0);
    SetFree(SAVE_FREE_WORK_ST3_TIME, clock->getFrame());
}

int st3_getCountDownTimer()
{
    return Cckpt.getCountDown()->getFrame();
}

void st3_startCountDown()
{
    SCF_OFF(SCENARIO_FLAG_56);
    if (!SCF_CK(SCENARIO_FLAG_38)) {
        SCF_ON(SCENARIO_FLAG_38);
        int frame = GetFree(SAVE_FREE_WORK_ST3_TIME);
        CountDown* clock = Cckpt.getCountDown();
        clock->flagOn(CountDown::FLAG_USE);
        clock->initTimeFrame(frame);
        clock->warnTime(0, 10, 0);
        clock->frameIn();
    } else {
        int frame = GetFree(SAVE_FREE_WORK_ST3_TIME);
        CountDown* clock = Cckpt.getCountDown();
        clock->flagOn(CountDown::FLAG_USE);
        clock->initTimeFrame(frame);
        clock->warnTime(0, 10, 0);
        clock->frameIn();
    }
}

/* Saves what is left on the clock; at the end of the time the island blows up. */
void st3_checkCountDown()
{
    if (SCF_CK(SCENARIO_FLAG_38)) {
        CountDown* clock = Cckpt.getCountDown();

        SetFree(SAVE_FREE_WORK_ST3_TIME, clock->getFrame());
        if (clock->isEnd() == true) {
            if (!SCF_CK(SCENARIO_FLAG_56)) {
                SCF_ON(SCENARIO_FLAG_56);
                ScenarioTaskAllOff();
                Sofdec.PlayCancel();
                SceExec(SCE_TASK_ANY, (void*)st3_dieDemoEvent, NULL, 2, SCE_PRIORITY_2, NULL);
            }
        }
    }
}

/* The film of the explosion, then the death of the player. */
void st3_dieDemoEvent()
{
    SceEventStart(false);
    FadeOut(2, 0);
    SceSleep(1);
    Sofdec.DispReset();
    st3_frameOutCountDown();
    st3_endCountDown();
    DC.deleteAll();
    EvtMgr.DelAll();
    cMes.DeleteAll();
    SceSleep(1);
    SndAllStop();
    for (int i = 0; i < 5; i++) {
        SceSleep(1);
    }
    FadeKill(FADE_NO_2);
    Sofdec.Initialize("movie/r333_ev.sfd", 0x2000);
    SceSleep(1);
    st3_endCountDown();
    FadeOut(2, 0);
    SceSleep(1);
    pPL->hp = 0;
    STA_ON(STATUS_FLAG_67);
    STA_ON(STATUS_FLAG_73);
    DiedemoExec(0, 1);
    SceSleep(1);
    SceEventEnd(0);
}

void st3_endCountDown()
{
    SCF_OFF(SCENARIO_FLAG_38);
    Cckpt.getCountDown()->disp(false);
    Cckpt.stopCountDown();
}

void st3_frameOutCountDown()
{
    SCF_OFF(SCENARIO_FLAG_38);
    Cckpt.getCountDown()->frameOut();
}
