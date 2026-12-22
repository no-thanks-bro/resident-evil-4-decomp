#ifndef EM_CLOTH_H
#define EM_CLOTH_H

#include "types.h"

class cObjChain;
class cEm;

struct CLOTH_INFO {
    s32 field_0x00;                  /* 0x00 */
    s32 field_0x04;                  /* 0x04 */
    s32 field_0x08;                  /* 0x08 */
    s32 field_0x0c;                  /* 0x0C */
    s32 field_0x10;                  /* 0x10 */
    s32 field_0x14;                  /* 0x14 */
    s32 field_0x18;                  /* 0x18 */
    s32 field_0x1c;                  /* 0x1C */
    s32 field_0x20;                  /* 0x20 */
    s32 field_0x24;                  /* 0x24 */
    s32 field_0x28;                  /* 0x28 */
    s32 field_0x2c;                  /* 0x2C */
    s32 field_0x30;                  /* 0x30 */
    s32 field_0x34;                  /* 0x34 */
    s32 field_0x38;                  /* 0x38 */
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
