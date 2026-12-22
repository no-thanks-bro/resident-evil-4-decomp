#ifndef EM_SET_H
#define EM_SET_H

#include "types.h"

class cEm;

struct EM_LIST {
    u8 field_0x00;                   /* 0x00 ? */
    u8 field_0x01;                   /* 0x01 ? */
    u8 field_0x02;                   /* 0x02 ? */
    u8 field_0x03;                   /* 0x03 ? */
    s32 field_0x04;                  /* 0x04 ? */
    u16 field_0x08;                  /* 0x08 ? */
    u8 field_0x0a[0x1];              /* 0x0A */
    u8 field_0x0b;                   /* 0x0B ? */
    s16 field_0x0c;                  /* 0x0C ? */
    s16 field_0x0e;                  /* 0x0E ? */
    s16 field_0x10;                  /* 0x10 ? */
    s16 field_0x12;                  /* 0x12 ? */
    s16 field_0x14;                  /* 0x14 ? */
    s16 field_0x16;                  /* 0x16 ? */
    u8 field_0x18[0x2];              /* 0x18 */
    s16 field_0x1a;                  /* 0x1A ? */
    u8 field_0x1c[0x4];              /* 0x1C */
    /* size 0x20 */
};

void EmSetFromList();
cEm* EmSetFromList2(u32, u32);
cEm* EmSetEvent(EM_LIST*);
cEm* GetEmPtrFromList(u32);
int GetListPtrFromEm(cEm*);
int GetEmIdFromList(u32);
void EmListSetAlive(u32, bool);
int EmListIsAlive(u32);
void EmSetDie(cEm*);
void EmSetDieCnt(cEm*);
void EmSetRoomInit();
void EmListWaitDelete();

#endif
