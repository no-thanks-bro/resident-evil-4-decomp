//@ CseInit CseSetSoundMode cseInitSoundEngine cseExecServer
#include "sample.h"
static int mode;
struct { u32 cnt; u32 st[16]; } D_00457B80;
int CseInit(void) { cseInitSoundEngine(0); mlSysSetMono(0); mlSeSetMMIX(0, 0xfc0); return mlSeSetMMIX(1, 0xfcf); }
void CseSetSoundMode(int m)
{
    switch (m) {
    case 0: mode = 0; mlSysSetMono(1); break;
    case 1: mode = 2; mlSysSetMono(0); break;
    case 2: mode = 2; mlSysSetMono(0); break;
    }
}
int cseInitSoundEngine(int a)
{
    u32 i;
    flSifRpcInit(); mlRpcQueueInit(); mlGuidInit(); mlSysInitSoundEngine(a); mlTsbInit();
    D_00457B80.cnt = 0;
    for (i = 0; i < 16; i++) D_00457B80.st[i] = 0xffffffff;
    return 0;
}
int cseExecServer(void)
{
    mlTsbExecServer();
    if (QueryIntrContext()) mlRpcQueueSendIntr(); else mlRpcQueueSend();
    D_00457B80.cnt++;
    return 0;
}
