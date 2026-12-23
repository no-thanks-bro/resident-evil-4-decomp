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

/* The models of a room; the number is that of the files (et07.eff) and of the function Et07_init() */
enum ETCMODEL_ID {
    ETCMODEL_WINDOW_00, ETCMODEL_BOX_01, ETCMODEL_BOX_02, ETCMODEL_DOOR_03, ETCMODEL_RACK_04, ETCMODEL_RACK_05,
    ETCMODEL_LADDER_06, ETCMODEL_WINDOW_07, ETCMODEL_LADDER_08, ETCMODEL_DOOR_09, ETCMODEL_TORCH_0A,
    ETCMODEL_TORCH_0B, ETCMODEL_TORCH_0C, ETCMODEL_DOOR_0D, ETCMODEL_SWITCH_0E, ETCMODEL_BARRED_0F,
    ETCMODEL_TORCH_10, ETCMODEL_BOX_11, ETCMODEL_DRUM_12, ETCMODEL_DOOR_13, ETCMODEL_TORCH_14, ETCMODEL_RACK_15,
    ETCMODEL_DOOR_16, ETCMODEL_DOOR_17, ETCMODEL_DOOR_18, ETCMODEL_TORCH_19, ETCMODEL_ITEM_1A, ETCMODEL_BARRED_1B,
    ETCMODEL_TORCH_1C, ETCMODEL_WINDOW_1D, ETCMODEL_BOX_1E, ETCMODEL_BOX_1F, ETCMODEL_DOOR_20, ETCMODEL_DOOR_21,
    ETCMODEL_DOOR_22, ETCMODEL_DOOR_23, ETCMODEL_DOOR_24, ETCMODEL_WINDOW_25, ETCMODEL_BARRED_26, ETCMODEL_DOOR_27,
    ETCMODEL_BARRED_28, ETCMODEL_WINDOW_29, ETCMODEL_DOOR_2A, ETCMODEL_DOOR_2B, ETCMODEL_WINDOW_2C, ETCMODEL_DRUM_2D,
    ETCMODEL_BOX_2E, ETCMODEL_BOX_2F, ETCMODEL_RACK_30, ETCMODEL_DOOR_31, ETCMODEL_DOOR_32, ETCMODEL_DOOR_33,
    ETCMODEL_DOOR_34, ETCMODEL_WINDOW_35, ETCMODEL_WINDOW_36, ETCMODEL_DOOR_37, ETCMODEL_TORCH_38, ETCMODEL_DOOR_39,
    ETCMODEL_BARRED_3A, ETCMODEL_DOOR_3B, ETCMODEL_DRUM_3C, ETCMODEL_DOOR_3D, ETCMODEL_DOOR_3E, ETCMODEL_DOOR_3F,
    ETCMODEL_DOOR_40, ETCMODEL_DOOR_41, ETCMODEL_42, ETCMODEL_BARRED_43, ETCMODEL_WINDOW_44, ETCMODEL_DOOR_45,
    ETCMODEL_DOOR_46, ETCMODEL_DOOR_47, ETCMODEL_WINDOW_48, ETCMODEL_DOOR_49, ETCMODEL_WINDOW_4A, ETCMODEL_BARRED_4B,
    ETCMODEL_BARRED_4C, ETCMODEL_DOOR_4D, ETCMODEL_DOOR_4E, ETCMODEL_BARRED_4F, ETCMODEL_WINDOW_50,
    ETCMODEL_WINDOW_51, ETCMODEL_WINDOW_52, ETCMODEL_WINDOW_53, ETCMODEL_WINDOW_54, ETCMODEL_WINDOW_55,
    ETCMODEL_WINDOW_56, ETCMODEL_WINDOW_57, ETCMODEL_WINDOW_58, ETCMODEL_DOOR_59, ETCMODEL_WINDOW_5A,
    ETCMODEL_WINDOW_5B, ETCMODEL_WINDOW_5C, ETCMODEL_WINDOW_5D, ETCMODEL_WINDOW_5E, ETCMODEL_WINDOW_5F,
    ETCMODEL_WINDOW_60, ETCMODEL_BARRED_61, ETCMODEL_DOOR_62, ETCMODEL_DOOR_63, ETCMODEL_WINDOW_64,
    ETCMODEL_WINDOW_65, ETCMODEL_RACK_66, ETCMODEL_BARRED_67, ETCMODEL_DOOR_68, ETCMODEL_DOOR_69
};

enum ETC_AMB_KIND {
    ETC_AMB_KIND_TORCH,
    ETC_AMB_KIND_BARREL,             /* and boxes of the types 3 and 5 */
    ETC_AMB_KIND_DOOR,
    ETC_AMB_KIND_BOX,
    ETC_AMB_KIND_ITEM,
    ETC_AMB_KIND_HIT,
    ETC_AMB_KIND_RACK = 8,
    ETC_AMB_KIND_BOX_4,              /* a box of the type 4 */
    ETC_AMB_KIND_BARREL_0,           /* a barrel of the type 0 */
    ETC_AMB_KIND_BOX_6,              /* a box of the type 6 or 7 */
    ETC_AMB_KIND_TORCH_5,            /* a torch of the type 5 */
    ETC_AMB_KIND_BAR,
    ETC_AMB_KIND_MAX = 18
};

enum {
    ETC_MODEL_MAX = 64,              /* models in a room */
    ETC_KIND_MAX = 0x6A              /* kinds of models: ETCMODEL_ID */
};

/* One model of a room's list. */
struct ETS_DATA {
    u8 field_0x00[0x10]; /* 0x00 */
    Vec ang;             /* 0x10 */
    Vec pos;             /* 0x20 */
    u16 id;              /* 0x30: ETCMODEL_ID */
    u16 no;              /* 0x32 */
    u8 field_0x34[0xC];  /* 0x34 */
};

struct ETS_HEAD {
    u16 num;             /* 0x00 */
    u8 field_0x02[0xE];  /* 0x02 */
    ETS_DATA data[1];    /* 0x10 */
};

/* A model that is there */
class cEtcTbl {
public:
    u32 be_flag;                     /* 0x00: 1 = in use */
    ETS_DATA* set;                   /* 0x04 */
    cModel* model;                   /* 0x08 */
    /* size 0xC */

    cEtcTbl() { Init(); }
    void Init()
    {
        be_flag = 0;
        set = NULL;
        model = NULL;
    }
    bool isAlive() { return be_flag == 1; }
    void Set(cModel* model_, ETS_DATA* set_)
    {
        if (be_flag != 1) {
            model = model_;
            set = set_;
            be_flag = 1;
        }
    }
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
