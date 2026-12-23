#ifndef EMMARK_H
#define EMMARK_H

#include "types.h"
#include "at_check.h"
#include "em.h"

/* What a target does next. A list of them ends with MARK_END; the number is also its state r_no[0]. */
enum MARK_INSTRUCTION {
    MARK_STAND_UP,      /* nothing more */
    MARK_FALL,          /* nothing more */
    MARK_WAIT,          /* the time */
    MARK_GO,            /* x, y, z, the way in one frame */
    MARK_END,
};

/* A target of the shooting range (field_0x11d 0 to 5: a figure, 10 and more: a piece of the wall). */
class cEmMark : public cEm {
public:
    YARARE_INFO parts_yarare[4];     /* 0x4D0 */
    int* instruction;                /* 0x5D0 */
    int wait;                        /* 0x5D4 */
    u8 field_0x5d8[0x1c];            /* 0x5D8 */
    int time;                        /* 0x5F4: how long it is there */
    int down_wait;                   /* 0x5F8 */

    cEmMark();

    void init(int* data);
    void init(u8 type, float x, float y, float z, int* list);
    virtual void move();
    void downCheck();
    void damageCheck();
    int setEff(bool down, int part);
    int setEffWall();
    int setEffWallNormal();
    void headBomb();
    void setNextInstruction();
    void standSpring();
    void setDown();
};

#endif
