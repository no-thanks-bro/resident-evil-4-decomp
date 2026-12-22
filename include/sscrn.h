#ifndef SSCRN_H
#define SSCRN_H

#include "types.h"
#include "mercenaries.h"

enum OpeMdtNo { OpeMdtNo_0 };

enum SS_ATTR_FLAG { SS_ATTR_FLAG_0 };

enum SS_OPEN_FLAG { SS_OPEN_FLAG_0 };

struct SSCRN_SAVE_DATA {
};

struct SUB_SCREEN {
};

int SscrnDataSize();
void SscrnDataSave(SSCRN_SAVE_DATA*);
void SscrnDataLoad(SSCRN_SAVE_DATA*);
void SubScreenAramRead(u8);
void SubScreenDllRead();
void sscrnSetLanguage(SUB_SCREEN*, u8);
void sscrnDataFilename(SUB_SCREEN*, const char*);
void SubScreenGameInit();
void SubScreenRoomInit();
void SubScreenWait(int);
void SubScreenWait2(int);
void SubScreenCall();
int SubScreenOpen(SS_OPEN_FLAG, SS_ATTR_FLAG);
int subscreenOpenSndCk();
void SubScreenExec();
void SubScreenReleaseDll();
void SubScreenExitCore(SUB_SCREEN*);
void SubScreenExit();
void numRetain(int);
int numParent(ID_CLASS);
int OpeGetMdtNo();
void OpeSetMdtNo(OpeMdtNo);
int OpeMdtSetInit();
void OpeOwTypeSet(u8);
void OpeSetOpenTerm(OpeMdtNo, u32, float, float, float, float);
void OpeSetOpenTermCancel();
void OpeSetOpenTermEnd();

#endif
