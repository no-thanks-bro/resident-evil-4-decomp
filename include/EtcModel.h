#ifndef ETCMODEL_H
#define ETCMODEL_H

#include "types.h"
#include "vec.h"

struct ETS_DATA;
class cEm;
class cEmBarred;
class cEmBarrel;
class cEmBox;
class cEmDoor;
class cEmItem;
class cEmRack;
class cEmSwitch;
class cEmTorch;
class cEmWindow;
class cModel;
class cObjLadder;

enum ETCMODEL_ID { ETCMODEL_ID_0 };

enum ETC_AMB_KIND { ETC_AMB_KIND_0 };

/* One model of a room's list. */
struct ETS_DATA {
    u8 field_0x00[0x10]; /* 0x00 */
    Vec ang;             /* 0x10 */
    Vec pos;             /* 0x20 */
    u16 field_0x30;      /* 0x30 */
    u8 field_0x32;       /* 0x32 */
};

class cEtcTbl {
public:
    s32 field_0x00;                  /* 0x00 */
    ETS_DATA* field_0x04;            /* 0x04 ? */
    s32 field_0x08;                  /* 0x08 */
    s32 field_0x0c;                  /* 0x0C ? */
    s32 field_0x10;                  /* 0x10 ? */
    s32 field_0x14;                  /* 0x14 ? */
    /* size 0x18 or more */

    void Init();    // inline
};

int getRoomEtc(u32, ETCMODEL_ID, void**, int);
u32 GetEtcAddr(u32, char*);
void EtcModelInit();
void EtcModelRoomInit();
int EtcModelDataLoad(u32);
int EtcModelListSet(u32);
int Et01_init(u32, ETS_DATA*, void**);
int Et02_init(u32, ETS_DATA*, void**);
int Et03_init(u32, ETS_DATA*, void**);
int Et04_init(u32, ETS_DATA*, void**);
int Et05_init(u32, ETS_DATA*, void**);
int Et15_init(u32, ETS_DATA*, void**);
int Et06_init(u32, ETS_DATA*, void**);
int Et08_init(u32, ETS_DATA*, void**);
int Et09_init(u32, ETS_DATA*, void**);
int Et0a_init(u32, ETS_DATA*, void**);
int Et0b_init(u32, ETS_DATA*, void**);
int Et0c_init(u32, ETS_DATA*, void**);
int Et0d_init(u32, ETS_DATA*, void**);
int Et10_init(u32, ETS_DATA*, void**);
int Et0e_init(u32, ETS_DATA*, void**);
int Et0f_init(u32, ETS_DATA*, void**);
int Et11_init(u32, ETS_DATA*, void**);
int Et12_init(u32, ETS_DATA*, void**);
int Et13_init(u32, ETS_DATA*, void**);
int Et14_init(u32, ETS_DATA*, void**);
int Et16_init(u32, ETS_DATA*, void**);
int Et17_init(u32, ETS_DATA*, void**);
int Et18_init(u32, ETS_DATA*, void**);
int Et19_init(u32, ETS_DATA*, void**);
int Et1a_init(u32, ETS_DATA*, void**);
int Et1b_init(u32, ETS_DATA*, void**);
int Et1c_init(u32, ETS_DATA*, void**);
int Et1e_init(u32, ETS_DATA*, void**);
int Et1f_init(u32, ETS_DATA*, void**);
int Et20_init(u32, ETS_DATA*, void**);
int Et21_init(u32, ETS_DATA*, void**);
int Et22_init(u32, ETS_DATA*, void**);
int Et23_init(u32, ETS_DATA*, void**);
int Et24_init(u32, ETS_DATA*, void**);
int Et26_init(u32, ETS_DATA*, void**);
int Et27_init(u32, ETS_DATA*, void**);
int Et28_init(u32, ETS_DATA*, void**);
int Et2a_init(u32, ETS_DATA*, void**);
int Et2b_init(u32, ETS_DATA*, void**);
int Et2d_init(u32, ETS_DATA*, void**);
int Et30_init(u32, ETS_DATA*, void**);
int Et2e_init(u32, ETS_DATA*, void**);
int Et2f_init(u32, ETS_DATA*, void**);
int Et31_init(u32, ETS_DATA*, void**);
int Et32_init(u32, ETS_DATA*, void**);
int Et33_init(u32, ETS_DATA*, void**);
int Et34_init(u32, ETS_DATA*, void**);
int Et37_init(u32, ETS_DATA*, void**);
int Et38_init(u32, ETS_DATA*, void**);
int Et39_init(u32, ETS_DATA*, void**);
int Et3a_init(u32, ETS_DATA*, void**);
int Et3b_init(u32, ETS_DATA*, void**);
int Et3c_init(u32, ETS_DATA*, void**);
int Et3d_init(u32, ETS_DATA*, void**);
int Et3e_init(u32, ETS_DATA*, void**);
int Et3f_init(u32, ETS_DATA*, void**);
int Et40_init(u32, ETS_DATA*, void**);
int Et41_init(u32, ETS_DATA*, void**);
int Et42_init(u32, ETS_DATA*, void**);
int Et43_init(u32, ETS_DATA*, void**);
int Et45_init(u32, ETS_DATA*, void**);
int Et46_init(u32, ETS_DATA*, void**);
int Et47_init(u32, ETS_DATA*, void**);
int Et49_init(u32, ETS_DATA*, void**);
int Et4b_init(u32, ETS_DATA*, void**);
int Et4c_init(u32, ETS_DATA*, void**);
int Et4d_init(u32, ETS_DATA*, void**);
int Et4e_init(u32, ETS_DATA*, void**);
int Et4f_init(u32, ETS_DATA*, void**);
int Et59_init(u32, ETS_DATA*, void**);
int Et61_init(u32, ETS_DATA*, void**);
int Et62_init(u32, ETS_DATA*, void**);
int Et63_init(u32, ETS_DATA*, void**);
int Et66_init(u32, ETS_DATA*, void**);
int Et67_init(u32, ETS_DATA*, void**);
int Et68_init(u32, ETS_DATA*, void**);
int Et69_init(u32, ETS_DATA*, void**);
int EtcGetDasAddr(u32, u32*);
u16* GetEtcFlgPtr(u32 no, u16 room);
int getRoomEtcBreak(u32, cEm**, int);
int getRoomEtcOnLight(u32, cEm**, int);
int getRoomEtcWindow(u32, cEmWindow**, int);
int getRoomEtcBox(u32, cEmBox**, int);
int getRoomEtcDoor(u32, cEmDoor**, int);
int getRoomEtcRack(u32, cEmRack**, int);
int getRoomEtcLadder(u32, cObjLadder**, int);
int getRoomEtcTorch(u32, cEmTorch**, int);
int getRoomEtcSwitch(u32, cEmSwitch**, int);
int getRoomEtcBarred(u32, cEmBarred**, int);
int getRoomEtcDram(u32, cEmBarrel**, int);
int getRoomEtcItem(u32, cEmItem**, int);
int GetEtcAmbType();
int GetEm10EyeEffectEnable();
void EtcSetAddAmb(cModel*, ETC_AMB_KIND);

#endif
