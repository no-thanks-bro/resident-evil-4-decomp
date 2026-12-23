#ifndef EM_HIT_H
#define EM_HIT_H

#include "types.h"
#include "at_check.h"
#include "em.h"

struct tagVec;

struct EM_HIT_WORK {
    u32 flag;                        /* 0x00 */
    s32 time;                        /* 0x04 */
    u8 field_0x08[0x4];              /* 0x08 */
    s32 status;                      /* 0x0C: 1 = was hit */
    cEm* parent;                     /* 0x10 */
    u32 parent_parts;                /* 0x14 */
    u32 parent_scale;                /* 0x18: 1 = takes the size of the parent too */
    u8 field_0x1c[0x4];              /* 0x1C */
    YARARE_INFO yarare[10];          /* 0x20: more parts that can be hit */
    Vec speed;                       /* 0x2A0 */
    float w;                         /* 0x2B0 */
    float h;                         /* 0x2B4 */
    float d;                         /* 0x2B8 */
    void* motion[3];                 /* 0x2BC: of a beetle: sits, starts, flies */
    u8 eff;                          /* 0x2C8 */
};

/* A thing to shoot at, alone or on a part of another one. */
class cEmHit : public cEm {
public:
    EM_HIT_WORK wk;                  /* 0x4D0 */

    virtual void move();

    int ckStatus();
    u8 ckDmgWeapon();
    void clearDmgWeapon();
    void setParent(cEm* parent, u32 parts, u32 scale);
    void setBeetle(u32, u32, u32);
};

cEmHit* SetEmHit(u32, u32, tagVec*, tagVec*, u8);

#endif
