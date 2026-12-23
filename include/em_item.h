#ifndef EM_ITEM_H
#define EM_ITEM_H

#include "types.h"
#include "em.h"

struct tagVec;

/* EM_ITEM_WORK::status */
enum { EM_ITEM_OK, EM_ITEM_FELL, EM_ITEM_BROKEN, EM_ITEM_HIT };

/* EM_ITEM_WORK::rot_type */
enum { EM_ITEM_ROT_NONE, EM_ITEM_ROT_SWING, EM_ITEM_ROT_KEEP };

struct EM_ITEM_WORK {
    u32 flag;                        /* 0x00 */
    s32 time;                        /* 0x04 */
    u8 field_0x08[0x4];              /* 0x08 */
    s32 status;                      /* 0x0C: EM_ITEM_... */
    cEm* parent;                     /* 0x10 */
    u32 parent_parts;                /* 0x14 */
    u32 parent_scale;                /* 0x18: 1 = takes the size of the parent too */
    u8 field_0x1c[0x284];            /* 0x1C */
    Vec speed;                       /* 0x2A0 */
    float w;                         /* 0x2B0 */
    float h;                         /* 0x2B4 */
    float d;                         /* 0x2B8 */
    float rot_x;                     /* 0x2BC: phase of the swinging */
    float rot_y;                     /* 0x2C0 */
    float rot_z;                     /* 0x2C4 */
    float speed_x;                   /* 0x2C8 */
    float speed_y;                   /* 0x2CC */
    float speed_z;                   /* 0x2D0 */
    float max_x;                     /* 0x2D4 */
    float max_y;                     /* 0x2D8 */
    float max_z;                     /* 0x2DC */
    u8 rot_type;                     /* 0x2E0: EM_ITEM_ROT_... */
    u8 eff;                          /* 0x2E1 */
    u8 no;                           /* 0x2E2: number of its flag */
};

/* A thing that hangs or stands and falls when it is shot at. */
class cEmItem : public cEm {
public:
    EM_ITEM_WORK wk;                /* 0x4D0 */

    virtual void move();

    void setEff(u8);
    int ckStatus();
    void setParent(cEm* parent, u32 parts, u32 scale);
    void setRotType(u8);
};

cEmItem* SetEmItem(u32, u32, tagVec*, tagVec*, u8, u8);

#endif
