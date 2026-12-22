#ifndef ID_TEX_H
#define ID_TEX_H

#include "types.h"
#include "TexSys.h"

struct ID_UNIT;
struct cAnm;
struct tagVec;

void IdTexGameInit();
void IdTexRoomInit();
void IdTexRelease(TEX_OWNER);
int IdTexDataLoad(u32, TEX_OWNER);
int IdTexSet(u8, u32, ID_UNIT*);
int IdGetAnmAddr(u8, cAnm**);
TEX_WORK* IdGetTexWk(u8, int);
int IdTexSetShimmer(u8, u32, ID_UNIT*, int (*)[4], tagVec*);

#endif
