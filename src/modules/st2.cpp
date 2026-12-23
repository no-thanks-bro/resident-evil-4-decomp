/* The rooms of stage 2, the castle: two functions for each room. */
#include "debug.h"
#include "roomdata.h"
#include "read.h"
#include "st2.h"
#include "types.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/st2.cpp"

static void setRoomFunc(int no, void (*init)(), void (*main)())
{
    St2_data_tbl[no].init = init;
    St2_data_tbl[no].main = main;
}

static void setRoomFuncAll()
{
    setRoomFunc(0x00, R200Init, R200Main);
    setRoomFunc(0x01, R201Init, R201Main);
    setRoomFunc(0x02, R202Init, R202Main);
    setRoomFunc(0x03, R203Init, R203Main);
    setRoomFunc(0x04, R204Init, R204Main);
    setRoomFunc(0x05, R205Init, R205Main);
    setRoomFunc(0x06, R206Init, R206Main);
    setRoomFunc(0x07, R207Init, R207Main);
    setRoomFunc(0x08, R208Init, R208Main);
    setRoomFunc(0x09, R209Init, R209Main);
    setRoomFunc(0x0A, R20aInit, R20aMain);
    setRoomFunc(0x0B, R20bInit, R20bMain);
    setRoomFunc(0x0C, R20cInit, R20cMain);
    setRoomFunc(0x0D, R20dInit, R20dMain);
    setRoomFunc(0x0E, R20eInit, R20eMain);
    setRoomFunc(0x0F, R20fInit, R20fMain);
    setRoomFunc(0x10, R210Init, R210Main);
    setRoomFunc(0x11, R211Init, R211Main);
    setRoomFunc(0x12, R212Init, R212Main);
    setRoomFunc(0x13, R213Init, R213Main);
    setRoomFunc(0x14, R214Init, R214Main);
    setRoomFunc(0x15, R215Init, R215Main);
    setRoomFunc(0x16, R216Init, R216Main);
    setRoomFunc(0x17, R217Init, R217Main);
    setRoomFunc(0x18, R218Init, R218Main);
    setRoomFunc(0x19, R219Init, R219Main);
    setRoomFunc(0x1A, R21aInit, R21aMain);
    setRoomFunc(0x1B, R21bInit, R21bMain);
    setRoomFunc(0x1D, R21dInit, R21dMain);
    setRoomFunc(0x20, R220Init, R220Main);
    setRoomFunc(0x21, R221Init, R221Main);
    setRoomFunc(0x22, R222Init, R222Main);
    setRoomFunc(0x23, R223Init, R223Main);
    setRoomFunc(0x24, R224Init, R224Main);
    setRoomFunc(0x25, R225Init, R225Main);
    setRoomFunc(0x26, R226Init, R226Main);
    setRoomFunc(0x27, R227Init, R227Main);
    setRoomFunc(0x28, R228Init, R228Main);
    setRoomFunc(0x29, R229Init, R229Main);
    setRoomFunc(0x2A, R22aInit, R22aMain);
    setRoomFunc(0x2B, R22bInit, R22bMain);
    setRoomFunc(0x2C, R22cInit, R22cMain);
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
    HALT(173);
}
