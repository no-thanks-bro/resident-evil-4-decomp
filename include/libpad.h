#ifndef LIBPAD_H
#define LIBPAD_H

#include "types.h"

/* What scePadGetState() returns */
enum {
    scePadStateDiscon = 0,
    scePadStateFindPad = 1,
    scePadStateFindCTP1 = 2,
    scePadStateExecCmd = 5,
    scePadStateStable = 6,
    scePadStateError = 7
};

/* What scePadGetReqState() returns */
enum {
    scePadReqStateComplete = 0,
    scePadReqStateFaild = 1,
    scePadReqStateBusy = 2
};

/* What scePadInfoMode() is asked for */
enum {
    InfoModeCurID = 1,
    InfoModeCurExID = 2,
    InfoModeCurExOffs = 3,
    InfoModeIdTable = 4
};

extern "C" {
int scePadInit(int mode);
int scePadPortOpen(int port, int slot, void* work);
int scePadGetState(int port, int slot);
int scePadGetReqState(int port, int slot);
int scePadRead(int port, int slot, u8* data);
int scePadInfoMode(int port, int slot, int term, int offs);
int scePadSetMainMode(int port, int slot, int offs, int lock);
int scePadSetActDirect(int port, int slot, const u8* data);
int scePadSetActAlign(int port, int slot, const u8* data);
int scePadInfoPressMode(int port, int slot);
int scePadEnterPressMode(int port, int slot);
}

#endif
