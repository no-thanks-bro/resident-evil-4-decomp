#ifndef EM_CLOTH_H
#define EM_CLOTH_H

#include "types.h"
#include "vec.h"

class cObjChain;
class cEm;

/* A ball that keeps a cloth or chain away from the body: between two of its parts. */
struct CLOTH_AT {
    u16 field_0x00;                  /* 0x00 */
    u8 parts0;                       /* 0x02 */
    u8 parts1;                       /* 0x03 */
    float ratio;                     /* 0x04: how far from the one to the other */
    float radius;                    /* 0x08 */
    Vec ofs;                         /* 0x10 */
    Vec field_0x20;                  /* 0x20 */
};

struct CLOTH_INFO {
    s32 field_0x00;                  /* 0x00 */
    u8* field_0x04;                  /* 0x04 */
    s32 field_0x08;                  /* 0x08 */
    s32 field_0x0c;                  /* 0x0C */
    s32 field_0x10;                  /* 0x10 */
    s32 field_0x14;                  /* 0x14 */
    u8* field_0x18;                  /* 0x18 */
    u8* field_0x1c;                  /* 0x1C */
    s32 field_0x20;                  /* 0x20 */
    s32 field_0x24;                  /* 0x24 */
    float* field_0x28;               /* 0x28 */
    s32 field_0x2c;                  /* 0x2C */
    s32 field_0x30;                  /* 0x30 */
    CLOTH_AT* at;                    /* 0x34 */
    s32 at_num;                      /* 0x38 */
    float field_0x3c;                /* 0x3C */
    float field_0x40;                /* 0x40 */
    s32 field_0x44;                  /* 0x44 */
    float field_0x48;                /* 0x48 */
    float field_0x4c;                /* 0x4C */
    float field_0x50;                /* 0x50 */
    s32 field_0x54;                  /* 0x54 */
    cEm* field_0x58;                 /* 0x58 */
    s32 field_0x5c;                  /* 0x5C */
    /* size 0x60 or more */
};

void Em34ClothSet1(cEm*, CLOTH_INFO*);
void Em34ClothMove1(cEm*, CLOTH_INFO*);
void Em34ClothReset(cEm*);
void Em34ClothSet2(cEm*, CLOTH_INFO*);
void Em34ClothMove2(cEm*, CLOTH_INFO*);
void Em18ClothSet(cEm*, CLOTH_INFO*, u32);
void Em18ClothMove(cEm*, CLOTH_INFO*);
void Em37HairSet(cEm*, CLOTH_INFO*);
void Em37HairMove(cEm*, CLOTH_INFO*);
void Em37ClothReset(cEm*);
void Em37CoatSet(cEm*, CLOTH_INFO*);
void Em37CoatMove(cEm*, CLOTH_INFO*);
void Em33ClothSet(cEm*, CLOTH_INFO*, u32);
void Em33ClothMove(cEm*, CLOTH_INFO*);
void Em33ClothSet2(cEm*, CLOTH_INFO*, u32);
void Em33ClothMove2(cEm*, CLOTH_INFO*);
void Em33ClothReset(cEm*);
cObjChain* Em2bShortRopeSet(cEm*, CLOTH_INFO*, u32, u32);
void Em30ClothSet1(cEm*, CLOTH_INFO*);
void Em30ClothMove1(cEm*, CLOTH_INFO*);
void Em30ClothSet2(cEm*, CLOTH_INFO*);
void Em30ClothMove2(cEm*, CLOTH_INFO*);
void Em30ClothReset(cEm*);
void Em3fClothSet1(cEm*, CLOTH_INFO*);
void Em3fClothMove1(cEm*, CLOTH_INFO*);
void Em3fClothSet2(cEm*, CLOTH_INFO*);
void Em3fClothMove2(cEm*, CLOTH_INFO*);
void Em3fClothReset(cEm*);
int GetWepDmVal(cEm*, u32, u32);

#endif
