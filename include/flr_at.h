#ifndef FLR_AT_H
#define FLR_AT_H

#include "types.h"
#include "area.h"

struct tagVec;

/* A part of the floor that has something of its own, by its type: the sound of steps for example. */
struct FLR_AT {
    u8 flag;            /* 0x00: 1 = on */
    u8 type;            /* 0x01 */
    u8 id;              /* 0x02 */
    u8 field_0x03;      /* 0x03: must be the same as in FLR_SYS */
    u8 field_0x04[0x10];
    AREA_HIT_DATA area; /* 0x14 */
    u8 field_0x44[3];
    u8 mask;            /* 0x47: of type 0: for whom */
    u8 field_0x48[0x3C];
};

/* The file "FSE" of a room */
struct FLR_AT_FILE {
    char id[4];
    u16 version;      /* 0x4 */
    u16 num;          /* 0x6 */
    u8 field_0x08[8];
    FLR_AT item[1];   /* 0x10 */
};

struct FLR_SYS {
    FLR_AT_FILE* file;
    FLR_AT* item;         /* 0x04 */
    u8 field_0x08;        /* 0x08: 0xFF = any */
    u8 field_0x09[0x41];  /* 0x09: values without an area, the last one is the general one */
    u8 field_0x4a[0x41];  /* 0x4A */
};

struct FLR_SYS_PTR {
    FLR_SYS* p;

    void operator=(FLR_SYS* sys) { p = sys; }
    operator FLR_SYS*() { return p; }
    FLR_SYS* operator->() { return p; }
};

extern FLR_SYS_PTR pFlrSys;

void FlrAtInit();
FLR_AT* FlrAtCheck(u8 type, tagVec* pos, u8 mask);
int FlrAtSetOnOff(u32 id, u8 on);
FLR_AT* GetFlrAtPtr(u32 id);
int FlrAtSetDefVal(u8 no, u8, u8);

#endif
