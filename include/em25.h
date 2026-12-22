#ifndef EM25_H
#define EM25_H

#include "types.h"
#include "vec.h"
#include "em.h"

/* The parasite that sits on an enemy or walks on its own. */
class cEm25 : public cEm {
public:
    u8 field_0x4d0[0x490];           /* 0x4D0 */
    /* size 0x960 or more */

    virtual ~cEm25() {}
    virtual void move();
    virtual int ckParent();
    virtual void setParent(cEm*, u32, tagVec*, tagVec*);
    virtual void setWait();
    virtual void setAtk();
    virtual int ckAtkHit();
    virtual void setPoison();
    virtual int ckAtkEnd();
    virtual void setDie();
    virtual int ckDie();
    virtual void setGoOut(u32);
    virtual void setHide();
    virtual int ckHide();
    virtual void setBirth(tagVec*, float);
    virtual int ckAtkEnable();
    virtual void setDamage();
    virtual int ckLock();
};

#endif
