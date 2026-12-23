/* The rooms of stage 5, Ada's story "Separate Ways": two functions for each room. */
#include "debug.h"
#include "light.h"
#include "roomdata.h"
#include "read.h"
#include "st5.h"
#include "types.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/st5.cpp"

static void setRoomFunc(int no, void (*init)(), void (*main)())
{
    St5_data_tbl[no].init = init;
    St5_data_tbl[no].main = main;
}

static void setRoomFuncAll()
{
    setRoomFunc(0x00, R500Init, R500Main);
    setRoomFunc(0x01, R501Init, R501Main);
    setRoomFunc(0x02, R502Init, R502Main);
    setRoomFunc(0x03, R503Init, R503Main);
    setRoomFunc(0x04, R504Init, R504Main);
    setRoomFunc(0x05, R505Init, R505Main);
    setRoomFunc(0x06, R506Init, R506Main);
    setRoomFunc(0x07, R507Init, R507Main);
    setRoomFunc(0x08, R508Init, R508Main);
    setRoomFunc(0x09, R509Init, R509Main);
    setRoomFunc(0x0A, R50aInit, R50aMain);
    setRoomFunc(0x0B, R50bInit, R50bMain);
    setRoomFunc(0x0C, R50cInit, R50cMain);
    setRoomFunc(0x0D, R50dInit, R50dMain);
    setRoomFunc(0x0E, R50eInit, R50eMain);
    setRoomFunc(0x0F, R50fInit, R50fMain);
    setRoomFunc(0x10, R510Init, R510Main);
    setRoomFunc(0x11, R511Init, R511Main);
    setRoomFunc(0x12, R512Init, R512Main);
    setRoomFunc(0x13, R513Init, R513Main);
    setRoomFunc(0x14, R514Init, R514Main);
    setRoomFunc(0x15, R515Init, R515Main);
    setRoomFunc(0x16, R516Init, R516Main);
    setRoomFunc(0x17, R517Init, R517Main);
    setRoomFunc(0x18, R518Init, R518Main);
    setRoomFunc(0x19, R519Init, R519Main);
    setRoomFunc(0x1A, R51aInit, R51aMain);
    setRoomFunc(0x1B, R51bInit, R51bMain);
    setRoomFunc(0x1C, R51cInit, R51cMain);
    setRoomFunc(0x1D, R51dInit, R51dMain);
    setRoomFunc(0x1E, R51eInit, R51eMain);
    setRoomFunc(0x1F, R51fInit, R51fMain);
    setRoomFunc(0x20, R500Init, R500Main);
    setRoomFunc(0x21, R500Init, R500Main);
    setRoomFunc(0x22, R500Init, R500Main);
    setRoomFunc(0x23, R500Init, R500Main);
    setRoomFunc(0x24, R500Init, R500Main);
    setRoomFunc(0x25, R500Init, R500Main);
    setRoomFunc(0x26, R500Init, R500Main);
    setRoomFunc(0x27, R500Init, R500Main);
    setRoomFunc(0x28, R500Init, R500Main);
    setRoomFunc(0x29, R500Init, R500Main);
    setRoomFunc(0x2A, R500Init, R500Main);
    setRoomFunc(0x2B, R500Init, R500Main);
    setRoomFunc(0x2C, R500Init, R500Main);
    setRoomFunc(0x2D, R500Init, R500Main);
    setRoomFunc(0x2E, R500Init, R500Main);
    setRoomFunc(0x2F, R500Init, R500Main);
    setRoomFunc(0x30, R530Init, R530Main);
    setRoomFunc(0x31, R531Init, R531Main);
    setRoomFunc(0x32, R532Init, R532Main);
    setRoomFunc(0x33, R533Init, R533Main);
    setRoomFunc(0x34, R534Init, R534Main);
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
    HALT(184);
}
