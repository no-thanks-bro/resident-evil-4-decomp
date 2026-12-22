#ifndef EM_ATCK_H
#define EM_ATCK_H

#include "types.h"

struct YARARE_INFO;
class cEm;
class cPlayer;
struct tagVec;

struct ATK_INFO {
    float field_0x00;                /* 0x00 */
    u8 field_0x04[0x4];              /* 0x04 */
    u16 field_0x08;                  /* 0x08 */
    u16 field_0x0a;                  /* 0x0A */
    u8 field_0x0c[0xc];              /* 0x0C */
    /* size 0x18 or more */
};

struct tagTARGET_WK {
    cEm* field_0x00;                 /* 0x00 */
    YARARE_INFO* field_0x04;         /* 0x04 */
    u8 field_0x08[0x4];              /* 0x08 */
    void* field_0x0c;                /* 0x0C */
    u8 field_0x10[0x4];              /* 0x10 */
    void* field_0x14;                /* 0x14 */
    /* size 0x18 or more */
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
int emLineAtCk2(cEm*, tagVec*, tagVec*, float, tagVec*, u16);
int emLineCapsuleCrossCk(tagVec*, tagVec*, tagVec*, tagVec*, tagVec*, float);
int emLineCubeCrossCk(tagVec*, tagVec*, float (*)[4], tagVec*, tagVec*, float, float, float);
int GetWepTargetList(tagVec*, tagVec*, tagTARGET_WK*, u32, u16);
int GetWepTargetList2(tagVec*, tagVec*, tagTARGET_WK*, u32, tagVec*, tagVec*, u32&, u16, u32);
int GetWepTargetListBomb(tagVec*, float, tagTARGET_WK*, u32, u16, u32);
int PlBombHitCk(tagVec*, float);
int GetWepTargetPos(tagVec*, tagVec*, u32, u32, cEm**, u32*);
int EmYarareContactCk(cEm*, tagVec*, float, tagVec*);
void EmScenario(cEm*);
void LifeDownSet(cEm*, int, int);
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
