/* The rooms of stage 4, the Mercenaries and Ada's mission for the five samples: two functions for each room. */
#include "cockpit.h"
#include "debug.h"
#include "game.h"
#include "global.h"
#include "light.h"
#include "ps2snd.h"
#include "roomdata.h"
#include "read.h"
#include "sce_com.h"
#include "st4.h"
#include "types.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/st4.cpp"

static void setRoomFunc(int no, void (*init)(), void (*main)())
{
    St4_data_tbl[no].init = init;
    St4_data_tbl[no].main = main;
}

static void setRoomFuncAll()
{
    setRoomFunc(0x00, R400Init, R400Main);
    setRoomFunc(0x02, R402Init, R402Main);
    setRoomFunc(0x03, R403Init, R403Main);
    setRoomFunc(0x04, R404Init, R404Main);
    setRoomFunc(0x05, R405Init, R405Main);
    setRoomFunc(0x06, R406Init, R406Main);
    setRoomFunc(0x0A, R40aInit, R40aMain);
    setRoomFunc(0x0B, R40bInit, R40bMain);
    setRoomFunc(0x0C, R40cInit, R40cMain);
    setRoomFunc(0x0D, R40dInit, R40dMain);
    setRoomFunc(0x0E, R40eInit, R40eMain);
    setRoomFunc(0x0F, R40fInit, R40fMain);
    setRoomFunc(0x10, R410Init, R410Main);
    setRoomFunc(0x11, R411Init, R411Main);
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
    HALT(125);
}

void st4_initAdaGame()
{
    if (!SCF_CK(SCENARIO_FLAG_42)) {
        SCF_ON(SCENARIO_FLAG_42);
    }
}

/* Starts the clock, or goes on with the time that is saved. */
void st4_setCountDown()
{
    if (!SCF_CK(SCENARIO_FLAG_37)) {
        SCF_ON(SCENARIO_FLAG_37);
        if (SYS_CK(SYSTEM_FLAG_00)) {
            Cckpt.startCountDown(10, 0, 0);
        } else {
            Cckpt.startCountDown(5, 0, 0);
        }
    } else {
        int time = GetFree(SAVE_FREE_WORK_ST4_TIME);
        int sec = time / 100;
        int csec = time % 100;
        int min = sec / 60;

        sec = sec % 60;
        Cckpt.startCountDown(min, sec, csec);
    }
    Cckpt.getCountDown()->frameIn();
    SndRoomStrStart(1, 0, true);
}

/* Saves what is left on the clock; at the end of the time the player dies. */
void st4_checkCountDown()
{
    if (SCF_CK(SCENARIO_FLAG_37)) {
        CountDown* clock = Cckpt.getCountDown();
        int min, sec, csec;

        clock->getTime(min, sec, csec);
        SetFree(SAVE_FREE_WORK_ST4_TIME, min * 6000 + sec * 100 + csec);
        if (clock->isEnd() == true) {
            SndRoomStrStop(0);
            DiedemoExec(0, 2);
        }
    }
}
