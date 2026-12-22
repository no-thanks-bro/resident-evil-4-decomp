#ifndef EFF_SYS_H
#define EFF_SYS_H

#include "types.h"

struct TEXHeader;
struct _GXColor;
struct cAnm;
class cEsp;
class cModel;
struct tagVec;

enum ESP_DATALOAD_FLG { ESP_DATALOAD_FLG_0 };

class cEspSystem {
public:
    int GetTexObjFlag(u32);
    void SetTexObjFlag(u32, int);
};

void EspInit();
void EspRoomInit();
int EspPullTexObj(u32);
int EspDataLoad(u32, u32, ESP_DATALOAD_FLG);
int EffAreaDataLoad(u32);
int EspDataRelease(u32, int, int);
int EspGetTexWk(u8, int);
int EspTexSet(u8, u32, cEsp*);
int EspTexSetShimmer(u8, u32, cEsp*, int (*)[4], tagVec*, int);
int EspGetTexObj(u8, u32);
int EspGetTplAddr(u8, u32*);
int EspGetAnmAddr(u8, cAnm**);
int EspChkTexId(u8);
int EspGetEstAddr(u32, u8, int);
int EspGetPathAddr(u32, u8);
int EspGetEfmAddr(u8, u32*, u32*);
int EspGetEfmTplAddr(u8, u32*);
int EspGetEfmMotAddr(u8, u32, u32*);
int EspPullCoreKind();
int EspPushCoreKind(u8);
int EspGenGetMoveLoop();
void EspGenSetMoveLoop(u32);
void EspGenLoopMove();
int EffIsSetFinalCol();
void EffGetFinalCol(_GXColor&);
void EffSetFinalCol(u8, u8, u8, u8);
int EffGetAreaState(u32);
void EffSetAreaState(u32, int);
int EffGetToolState();
void EffClearToolState();
void EffSetToolStateCallBack(u8, void (*)(), void (*)());
void EffCallToolStateCallBack();
void RoomEfmRegist(cModel*, u8);
int create_screen_tex(cEsp*, TEXHeader*, int (*)[4], tagVec*);
int create_screen_tex_sci(cEsp*, TEXHeader*, int (*)[4], tagVec*, int);

#endif
