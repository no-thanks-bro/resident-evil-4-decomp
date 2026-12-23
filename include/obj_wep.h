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
    u32 rest_mot;                    /* 0x3F0: the motion at rest, with bullets */
    u32 empty_mot;                   /* 0x3F4: and without */
    float shake_x;                   /* 0x3F8: setAbility(): how far it trembles */
    float shake_y;                   /* 0x3FC */
    float shake_speed_x;             /* 0x400 */
    float shake_speed_y;             /* 0x404 */
    u8 shot_frame[4];                /* 0x408: when it can shoot again, for each level */
    u8 field_0x40c[0x4];             /* 0x40C */
    cModel* parent_model;            /* 0x410: who holds it */
    u16 item_id;                     /* 0x414 ? */
    u8 mode;                         /* 0x416: what it does: ready, fire, reload, ... */
    u8 step;                         /* 0x417: how far it is with that */
    u8 wep_flag;                     /* 0x418: 0x1 = with its laser, 0x2 = it had it in this frame, 0x4 to 0x10 = setDisp() */
    u8 state_flag;                   /* 0x419: what the flags mean is up to the weapon */
    s8 count;                        /* 0x41A: of frames or reloads, up to the weapon */
    u8 field_0x41b[0x1];             /* 0x41B */
    s32 snd_id;                      /* 0x41C */
    Vec aim_pos;                     /* 0x420: the end of its laser */
    cEm* target_em;                  /* 0x430: whom it points at */
    u32 voice_id;                    /* 0x434: the voice while Leon reloads the Chicago typewriter, 0xFFFFFFFF = none */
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
        shake_x = a * DEG_TO_RAD;
        shake_y = b * DEG_TO_RAD;
        shake_speed_x = c * DEG_TO_RAD;
        shake_speed_y = d * DEG_TO_RAD;
    }
    void getAbility(float& a, float& b, float& c, float& d)
    {
        a = shake_x;
        b = shake_y;
        c = shake_speed_x;
        d = shake_speed_y;
    }
    float getAbility(u32 no) { return (&shake_x)[no]; }
    virtual void interrupt();
    virtual void endReload(int);
    virtual int reloadable();
    virtual int keyKamae() { return (Key.on & 0x10) != 0; }
    virtual void fire() {}
    virtual void beginReload() {}

    bool ckFlag(u32 bits) { return (wep_flag & bits) != 0; }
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
