#ifndef OBJ_WEP_H
#define OBJ_WEP_H

#include "types.h"
#include "vec.h"
#include "obj.h"
#include "angle.h"
#include "pad.h"

class cEm;
class cModel;
class cPlayer;
struct tagVec;

class cObjWep : public cObj {
public:
    u32 field_0x3f0;                 /* 0x3F0: the motion at rest, with bullets */
    u32 field_0x3f4;                 /* 0x3F4: and without */
    float field_0x3f8;               /* 0x3F8 */
    float field_0x3fc;               /* 0x3FC */
    float field_0x400;               /* 0x400 */
    float field_0x404;               /* 0x404 */
    u8 field_0x408;                  /* 0x408 ? */
    u8 field_0x409;                  /* 0x409 ? */
    u8 field_0x40a;                  /* 0x40A ? */
    u8 field_0x40b;                  /* 0x40B ? */
    u8 field_0x40c[0x4];             /* 0x40C */
    cModel* parent_model;            /* 0x410: who holds it */
    u16 field_0x414;                 /* 0x414 ? */
    u8 mode;                         /* 0x416: what it does: ready, fire, reload, ... */
    u8 step;                         /* 0x417: how far it is with that */
    u8 field_0x418;                  /* 0x418 */
    u8 field_0x419;                  /* 0x419 */
    s8 field_0x41a;                  /* 0x41A ? */
    u8 field_0x41b[0x1];             /* 0x41B */
    s32 snd_id;                      /* 0x41C */
    Vec field_0x420;                 /* 0x420 */
    cEm* target_em;                  /* 0x430: whom it points at */
    u32 field_0x434;                 /* 0x434 */
    /* size 0x440 or more */

    cObjWep();
    virtual void move();
    virtual void moveAll() {}
    virtual void moveStay() {}
    virtual void moveReady() {}
    virtual void moveSet() {}
    virtual void moveFire() {}
    virtual void moveDown() {}
    virtual void moveReload() {}
    virtual void moveDrop() {}
    virtual void init(const cModel*) { setAbility(5.73f, 2.86f, 0.2864f, 0.2864f); }
    virtual void setMotion(cPlayer*) {}
    virtual void setHand() {}
    void setMode(u8 mode)
    {
        this->mode = mode;
        step = 0;
    }
    void setAbility(float a, float b, float c, float d)
    {
        field_0x3f8 = a * DEG_TO_RAD;
        field_0x3fc = b * DEG_TO_RAD;
        field_0x400 = c * DEG_TO_RAD;
        field_0x404 = d * DEG_TO_RAD;
    }
    void getAbility(float& a, float& b, float& c, float& d)
    {
        a = field_0x3f8;
        b = field_0x3fc;
        c = field_0x400;
        d = field_0x404;
    }
    float getAbility(u32 no) { return (&field_0x3f8)[no]; }
    virtual void interrupt();
    virtual void endReload(int);
    virtual int reloadable();
    virtual int keyKamae() { return (Key.on & 0x10) != 0; }
    virtual void fire() {}
    virtual void beginReload() {}

    bool ckFlag(u32 bits) { return (field_0x418 & bits) != 0; }
    void setDisp(int, bool);
    void parentSet(const cModel*, u32, tagVec*, tagVec*);
    void parentRelease();
    void resetMotion();
    void trigger();
    int bulletNum();
    void drawLaserSight(bool, bool, bool);
    void getMarkerPos(tagVec&, tagVec&);
};

class cObjHand : public cObjWep {
public:
    virtual void setMotion(cPlayer*);
    virtual void setHand();
    virtual int keyKamae();
};

void Draw_line3d_222(const tagVec&, const tagVec&, u32, u32);

#endif
