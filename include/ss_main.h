#ifndef SS_MAIN_H
#define SS_MAIN_H

#include "types.h"
#include "model.h"

struct SUB_SCREEN;

/* A door on the map */
struct MAP_DOOR_INFO {
    s8 parts;                        /* 0x00: of the map, where it stands; negative = no model of the map */
    u8 ang;                          /* 0x01: in degrees */
    u8 flag_type;                    /* 0x02: 1 = scenario_flag, 2 = door_flag tells that it is open */
    u8 flag;                         /* 0x03 */
    u8 key;                          /* 0x04: the item that opens it */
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

void sscrnMainMenuInit(SUB_SCREEN*, bool);
int sscrnMainMenu(SUB_SCREEN*);
void IdSubErase();
void IdNumErase();
void sscrnModelFree(SUB_SCREEN*);
void sscrnLightClear(SUB_SCREEN*);
void sscrnLightCreate(SUB_SCREEN*, u32);

#endif
