#ifndef EM_WEP_H
#define EM_WEP_H

#include "types.h"
#include "vec.h"
#include "em_cloth.h"
#include "em.h"

class cModel;
struct ATK_INFO;
class cEm;
struct tagVec;

class cEmWep : public cEm {
public:
    s32 field_0x4d0;                 /* 0x4D0 */
    s32 field_0x4d4;                 /* 0x4D4 */
    s32 field_0x4d8;                 /* 0x4D8 */
    u8 field_0x4dc[0x4];             /* 0x4DC */
    s32 field_0x4e0;                 /* 0x4E0 */
    u8 field_0x4e4[0xc];             /* 0x4E4 */
    s32 field_0x4f0;                 /* 0x4F0 */
    CLOTH_INFO field_0x4f4;          /* 0x4F4 */
    cModel* field_0x554;             /* 0x554 */
    cModel* field_0x558;             /* 0x558 ? */
    s32 field_0x55c;                 /* 0x55C */
    s32 field_0x560;                 /* 0x560 */
    s32 field_0x564;                 /* 0x564 */
    s32 field_0x568;                 /* 0x568 */
    s32 field_0x56c;                 /* 0x56C ? */
    s32 field_0x570;                 /* 0x570 ? */
    s32 field_0x574;                 /* 0x574 ? */
    s32 field_0x578;                 /* 0x578 ? */
    u8 field_0x57c[0x144];           /* 0x57C */
    Vec field_0x6c0;                 /* 0x6C0 */
    u8 field_0x6d0;                  /* 0x6D0 */
    u8 field_0x6d1[0x1];             /* 0x6D1 */
    u16 field_0x6d2;                 /* 0x6D2 */
    s16 field_0x6d4;                 /* 0x6D4 ? */
    u8 field_0x6d6[0x2];             /* 0x6D6 */
    float field_0x6d8;               /* 0x6D8 */
    u8 field_0x6dc[0x14];            /* 0x6DC */
    Vec field_0x6f0[3];              /* 0x6F0 ? */
    Vec field_0x720;                 /* 0x720 */
    u8 field_0x730;                  /* 0x730 ? */
    u8 field_0x731;                  /* 0x731 ? */
    u8 field_0x732;                  /* 0x732 ? */
    u8 field_0x733;                  /* 0x733 ? */
    u8 field_0x734;                  /* 0x734 ? */
    u8 field_0x735;                  /* 0x735 */
    u8 field_0x736;                  /* 0x736 */
    u8 field_0x737;                  /* 0x737 */
    u8 field_0x738;                  /* 0x738 */
    u8 field_0x739;                  /* 0x739 */
    u8 field_0x73a;                  /* 0x73A */
    u8 field_0x73b;                  /* 0x73B */
    u8 field_0x73c;                  /* 0x73C */
    u8 field_0x73d;                  /* 0x73D */
    u8 field_0x73e;                  /* 0x73E */
    u8 field_0x73f;                  /* 0x73F */
    u8 field_0x740;                  /* 0x740 */
    u8 field_0x741;                  /* 0x741 */
    u8 field_0x742;                  /* 0x742 */
    u8 field_0x743;                  /* 0x743 */
    u8 field_0x744;                  /* 0x744 */
    u8 field_0x745;                  /* 0x745 */
    u8 field_0x746;                  /* 0x746 */
    u8 field_0x747;                  /* 0x747 ? */
    u8 field_0x748;                  /* 0x748 ? */
    u8 field_0x749;                  /* 0x749 */
    u8 field_0x74a;                  /* 0x74A */
    u8 field_0x74b;                  /* 0x74B */
    u8 field_0x74c;                  /* 0x74C */
    u8 field_0x74d;                  /* 0x74D */
    u8 field_0x74e;                  /* 0x74E */
    u8 field_0x74f;                  /* 0x74F */
    u8 field_0x750;                  /* 0x750 */
    u8 field_0x751;                  /* 0x751 */
    u8 field_0x752;                  /* 0x752 */
    u8 field_0x753;                  /* 0x753 ? */
    ATK_INFO* field_0x754;           /* 0x754 */
    /* size 0x760 or more */

    virtual void beginEvent(u32);
    virtual void move();

    void setParent(cEm*, u32, u32);
    void setFall(u8, tagVec*, float);
    void setThrow(tagVec*, ATK_INFO*, float);
    void setThrowScythe(tagVec*, ATK_INFO*);
    void setShot(tagVec*, ATK_INFO*);
    void setShotArrow(tagVec*, ATK_INFO*);
    void setRocket(cEm*, tagVec*, ATK_INFO*);
    void setBombThrow(tagVec*, u32);
    void setFlashThrow(tagVec*, u32);
    void setGrenadeThrow(tagVec*, u32, u32, u32, u32, u32);
    void setSeFall(u8, u8, u8);
    void setSeDamage(u8, u8, u8);
    void setSeHit(u8, u8, u8);
    void setSeHitWall(u8, u8, u8);
    void setSeThrow(u8, u8, u8, u8);
    void setSeAlways(u8, u8, u8, u8);
    void setEffFall(u8, u8);
    void setEffDamage(u8, u8);
    void setEffHit(u8, u8);
    void setEffWater(u8, u8);
    void setEffAlways(u8, u8);
    void setEffAlways2(u8, u8, u8, tagVec*, short);
    void setYarare(float, float, tagVec*);
    void setYarareCube(float, float, float, tagVec*);
    void setTransMode(u32);
    void setAtNo(int);
    void setLost();
    void setWaitDrop();
    void setCloth(cEm*);
    void moveCloth();
    void setParentMatCalc(u32);
};

cEmWep* SetWeapon(u32, u32, tagVec*, tagVec*, u8);
int emWepShotHitVaseCk(tagVec*, tagVec*);
int emWepShotHitWindowCk(tagVec*, tagVec*);

#endif
