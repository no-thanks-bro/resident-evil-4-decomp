/* The rooms of stage 1, the village: two functions for each room. */
#include "debug.h"
#include "roomdata.h"
#include "read.h"
#include "st1.h"
#include "types.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/st1.cpp"

static void setRoomFunc(int no, void (*init)(), void (*main)())
{
    St1_data_tbl[no].init = init;
    St1_data_tbl[no].main = main;
}

static void setRoomFuncAll()
{
    setRoomFunc(0x00, R100Init, R100Main);
    setRoomFunc(0x01, R101Init, R101Main);
    setRoomFunc(0x02, R102Init, R102Main);
    setRoomFunc(0x03, R103Init, R103Main);
    setRoomFunc(0x04, R104Init, R104Main);
    setRoomFunc(0x05, R105Init, R105Main);
    setRoomFunc(0x06, R106Init, R106Main);
    setRoomFunc(0x07, R107Init, R107Main);
    setRoomFunc(0x08, R108Init, R108Main);
    setRoomFunc(0x09, R109Init, R109Main);
    setRoomFunc(0x0A, R10aInit, R10aMain);
    setRoomFunc(0x0B, R10bInit, R10bMain);
    setRoomFunc(0x0C, R10cInit, R10cMain);
    setRoomFunc(0x0D, R10dInit, R10dMain);
    setRoomFunc(0x0E, R10eInit, R10eMain);
    setRoomFunc(0x0F, R10fInit, R10fMain);
    setRoomFunc(0x11, R111Init, R111Main);
    setRoomFunc(0x12, R112Init, R112Main);
    setRoomFunc(0x13, R113Init, R113Main);
    setRoomFunc(0x17, R117Init, R117Main);
    setRoomFunc(0x18, R118Init, R118Main);
    setRoomFunc(0x19, R119Init, R119Main);
    setRoomFunc(0x1A, R11aInit, R11aMain);
    setRoomFunc(0x1B, R11bInit, R11bMain);
    setRoomFunc(0x1C, R11cInit, R11cMain);
    setRoomFunc(0x1D, R11dInit, R11dMain);
    setRoomFunc(0x1E, R11eInit, R11eMain);
    setRoomFunc(0x1F, R11fInit, R11fMain);
    setRoomFunc(0x20, R120Init, R120Main);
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
    HALT(148);
}
