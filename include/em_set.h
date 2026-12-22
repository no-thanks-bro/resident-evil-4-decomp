#ifndef EM_SET_H
#define EM_SET_H

#include "types.h"

class cEm;

struct EM_LIST {
};

void EmSetFromList();
int EmSetFromList2(u32, u32);
int EmSetEvent(EM_LIST*);
int GetEmPtrFromList(u32);
int GetListPtrFromEm(cEm*);
int GetEmIdFromList(u32);
void EmListSetAlive(u32, bool);
int EmListIsAlive(u32);
void EmSetDie(cEm*);
void EmSetDieCnt(cEm*);
void EmSetRoomInit();
void EmListWaitDelete();

#endif
