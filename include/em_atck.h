#ifndef EM_ATCK_H
#define EM_ATCK_H

#include "types.h"

struct YARARE_INFO;
class cEm;
class cPlayer;
struct tagVec;

struct ATK_INFO {
    float radius;                    /* 0x00 */
    u32 field_0x04;                  /* 0x04 */
    u16 damage;                      /* 0x08 */
    u16 flag;                        /* 0x0A: 4 = for LifeDownSet2(), 8 = kills */
    u32 field_0x0c;                  /* 0x0C */
    /* size 0x10 */
};

struct tagTARGET_WK {
    cEm* em;             /* 0x00 */
    YARARE_INFO* yarare; /* 0x04: the part of its body */
};

void Em_R0_Scenario(cEm*);
int EmGetDmPos(cEm*, tagVec*, tagVec*);
void EmDmBloodSet(cEm*);
void EmDmBloodSet2(cEm*, u32, u32, u32, u16, u32);
void EmDmBloodSet3(cEm*, u32, u32, u32, u16, u32);
void EmPlBloodSet(cEm*, tagVec*, u32, u8, u8);
void EmPlBloodSet2(cEm*, tagVec*, u32, u8, u8);
void EmSubBloodSet(cEm*, tagVec*, u32, u8, u8);
YARARE_INFO* emLineAtCk(cEm*, tagVec*, tagVec*, float, u16);
YARARE_INFO* emLineAtCk2(cEm*, tagVec*, tagVec*, float, tagVec*, u16);
int emLineCapsuleCrossCk(tagVec*, tagVec*, tagVec*, tagVec*, tagVec*, float);
int emLineCubeCrossCk(tagVec*, tagVec*, float (*)[4], tagVec*, tagVec*, float, float, float);
int GetWepTargetList(tagVec*, tagVec*, tagTARGET_WK*, u32, u16);
int GetWepTargetList2(tagVec*, tagVec*, tagTARGET_WK*, u32, tagVec*, tagVec*, u32&, u16, u32);
int GetWepTargetListBomb(tagVec*, float, tagTARGET_WK*, u32, u16, u32);
int PlBombHitCk(tagVec*, float);
int GetWepTargetPos(tagVec*, tagVec*, u32, u32, cEm**, u32*);
YARARE_INFO* EmYarareContactCk(cEm*, tagVec*, float, tagVec*);
void EmScenario(cEm*);
int LifeDownSet(cEm*, int, int);
int LifeDownSet2(cEm*, int, int, u32);
void PlSetDamage(int, int, u32);
int EmAtkHitCk(ATK_INFO*, tagVec*, tagVec*, u32);
int EmAtkHitCk2(ATK_INFO*, tagVec*, tagVec*);
YARARE_INFO* EmAtkLineHitCk(tagVec*, tagVec*, tagVec*, tagVec*, u32*);
YARARE_INFO* EmAtkLineHitCkSub(tagVec*, tagVec*, tagVec*, tagVec*);
void EmAtkSetDamagePL(YARARE_INFO*, ATK_INFO*, tagVec*, tagVec*);
void EmAtkSetDamageSub(YARARE_INFO*, ATK_INFO*, tagVec*, tagVec*);
YARARE_INFO* EmAtkHitSubCk2(ATK_INFO*, tagVec*, tagVec*);
void EmCatchPLSet(cEm*, float, u32, float, float, float, void (*)(cPlayer*));
void EmCatchSubSet(cEm*, cEm*, float, u32, float, float, float, void (*)());
int EmCatchMotionMove(cEm*, float, float);
int EmRackCk(cEm*, tagVec*, float);
int GetBulletPoint();
int GetDropBulletR11C(u32&, u32&);
int GetDropBullet(u32&, u32&);
int GetRecoveryPoint();
void EmSetDropItem(cEm*);
void EmReserveDropItem(cEm*);
void RandomItemSet(cEm*);
int RandomItemCk(u8, u32&, u32&, u32);
int CheckInWater(cEm*, u32);
int HandgunCk(u16);
void GetPlPos(tagVec*, float, cEm*);
int TrolleyItemSetCk(tagVec*, u16, u32);
int BullItemSetCk(tagVec*, u16, u32);
void adjust_add_set(tagVec);
int VehicleAdjust(tagVec*);

#endif
