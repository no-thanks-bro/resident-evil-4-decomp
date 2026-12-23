#ifndef SS_MAIN_H
#define SS_MAIN_H

#include "types.h"
#include "examine.h"
#include "id_sys.h"
#include "model.h"
#include "ss_lib.h"

struct CAMERA;
struct SUB_SCREEN;

/* A door on the map */
struct MAP_DOOR_INFO {
    s8 parts;                        /* 0x00: of the map, where it stands; negative = no model of the map */
    u8 ang;                          /* 0x01: in degrees */
    u8 flag_type;                    /* 0x02: 1 = scenario_flag, 2 = door_flag tells that it is open */
    u8 flag;                         /* 0x03 */
    u8 key;                          /* 0x04: the item that opens it */
};

/* Shows an item from all sides. */
class SsItemExamine : public SWidget {
public:
    u8 step;                         /* 0x10 */
    ItemExamine examine;             /* 0x20 */
    /* size 0xA0 */

    SsItemExamine() : SWidget(1) {}
    virtual void init(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

extern cModInfoMgr sscrnModInfoMgr;
extern cPartsMgr sscrnPartsMgr;

extern MAP_DOOR_INFO St1_door_info[];
extern MAP_DOOR_INFO St2A_door_info[];
extern MAP_DOOR_INFO St2B_door_info[];
extern MAP_DOOR_INFO St2C_door_info[];
extern MAP_DOOR_INFO St3A_door_info[];
extern MAP_DOOR_INFO St3B_door_info[];
extern MAP_DOOR_INFO St3C_door_info[];
extern MAP_DOOR_INFO St3D_door_info[];
extern MAP_DOOR_INFO St3E_door_info[];
extern MAP_DOOR_INFO St3F_door_info[];
extern MAP_DOOR_INFO St4G_door_info[];
extern MAP_DOOR_INFO St5A_door_info[];
extern MAP_DOOR_INFO St5B_door_info[];
extern MAP_DOOR_INFO St5C_door_info[];
extern MAP_DOOR_INFO St5D_door_info[];
extern MAP_DOOR_INFO St5E_door_info[];
extern MAP_DOOR_INFO St5F_door_info[];
extern MAP_DOOR_INFO St5G_door_info[];
extern MAP_DOOR_INFO St5H_door_info[];

void sscrnCameraInit(SUB_SCREEN*, CAMERA*);
bool sscrnKey2Game(SUB_SCREEN*);
void dispScrollBar(u32, u32, u32, ID_UNIT*, ID_UNIT*, ID_UNIT*);
void generalModelAlloc(SUB_SCREEN*);
void sscrnMainMenuInit(SUB_SCREEN*, bool);
int sscrnMainMenu(SUB_SCREEN*);
void idMainMenuFade(SUB_SCREEN*, bool);
void IdSubErase();
void IdNumErase();
void sscrnModelClear(SUB_SCREEN*);
void sscrnModelFree(SUB_SCREEN*);
void sscrnLightClear(SUB_SCREEN*);
void sscrnLightCreate(SUB_SCREEN*, u32);
void numDisp(ID_CLASS, int, tagVec*, u32);
void weaponChangeRequest(u16, u16);
bool weaponChangeReadCheck();
bool weaponChangeMoveCheck();

#endif
