#ifndef EM_CLOTH_H
#define EM_CLOTH_H

#include "types.h"
#include "vec.h"

class cObjChain;
class cEm;
class cParts;

/* What keeps a cloth or chain away from the body: a ball between two parts, or a stick from one to the other. */
struct CLOTH_AT {
    u16 type;                        /* 0x00: 0 = ball, 1 = stick */
    u8 parts0;                       /* 0x02 */
    u8 parts1;                       /* 0x03 */
    float ratio;                     /* 0x04: how far the ball is from the one to the other */
    float radius;                    /* 0x08 */
    Vec ofs;                         /* 0x10: as the first part sees it */
    Vec ofs1;                        /* 0x20: as the second part sees it */
};

struct CLOTH_INFO {
    u32 num;                         /* 0x00: how many parts hang */
    u8* parts_no;                    /* 0x04: the parts */
    u8* left;                        /* 0x08: the neighbours of each part, 0xFF = none */
    u8* right;                       /* 0x0C */
    u8* left2;                       /* 0x10: the neighbours one further */
    u8* right2;                      /* 0x14 */
    u8* parent_no;                   /* 0x18: what each part hangs on */
    u8* child_no;                    /* 0x1C: what hangs on it */
    float* gravity_tbl;              /* 0x20: for each part, instead of gravity */
    float* resist_tbl;               /* 0x24: for each part, instead of resist */
    float* limit_ang;                /* 0x28: how far each part may turn */
    float* wind_phase;               /* 0x2C */
    float* wind_rate;                /* 0x30 */
    CLOTH_AT* at;                    /* 0x34: what the cloth can not go through */
    u32 at_num;                      /* 0x38 */
    float gravity;                   /* 0x3C */
    float resist;                    /* 0x40: how much of the speed is kept */
    u32 repeat;                      /* 0x44: how often the lengths are corrected */
    float wind_ang;                  /* 0x48 */
    float spring;                    /* 0x4C */
    float move_rate;                 /* 0x50: how much the cloth goes along with the model */
    cParts** parts;                  /* 0x54: the parts, if they are not those of the model */
    cEm* at_em;                      /* 0x58: the model of at, NULL = the same one */
    u32 flag;                        /* 0x5C */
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
