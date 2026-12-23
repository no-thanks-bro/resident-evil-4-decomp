#ifndef EM_SET_H
#define EM_SET_H

#include "types.h"

class cEm;

/* An enemy as the lists of the rooms and a saved game hold it. */
struct EM_LIST {
    u8 flag;                         /* 0x00: 1 = alive, 2 = was made, 4 = made once, 8 = made more than once */
    u8 id;                           /* 0x01: 0 = the line is free */
    u8 type;                         /* 0x02 */
    u8 set_no;                       /* 0x03: the values for cEm */
    u32 em_flag;                     /* 0x04 */
    s16 hp;                          /* 0x08 */
    u8 field_0x0a;                   /* 0x0A */
    u8 character;                    /* 0x0B */
    s16 pos_x;                       /* 0x0C: in units of 10 */
    s16 pos_y;                       /* 0x0E */
    s16 pos_z;                       /* 0x10 */
    s16 ang_x;                       /* 0x12: 0x4000 = 180 degrees */
    s16 ang_y;                       /* 0x14 */
    s16 ang_z;                       /* 0x16 */
    u16 room_no;                     /* 0x18: the stage in the high byte */
    s16 guard_r;                     /* 0x1A: in units of 1000 */
    u8 field_0x1c[0x4];              /* 0x1C */
};

void EmSetFromList();
cEm* EmSetFromList2(u32, u32);
cEm* EmSetEvent(EM_LIST*);
cEm* GetEmPtrFromList(u32);
EM_LIST* GetListPtrFromEm(cEm*);
int GetEmIdFromList(u32);
void EmListSetAlive(u32, bool);
int EmListIsAlive(u32);
void EmSetDie(cEm*);
void EmSetDieCnt(cEm*);
void EmSetRoomInit();
void EmListWaitDelete();

#endif
