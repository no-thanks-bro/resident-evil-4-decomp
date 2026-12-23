#ifndef PL_KLAUSER_H
#define PL_KLAUSER_H

#include "global_data.h"
#include "model.h"
#include "motion.h"
#include "player.h"

/* Krauser, who can turn his left arm into a blade for a while */
class cPlKlauser : public cPlayer {
public:
    cModelInfo* field_0x9a0;         /* 0x9A0: his left arm */
    cModelInfo* field_0x9a4;         /* 0x9A4: the arm that is a blade */
    u8 field_0x9a8[0x4];             /* 0x9A8 */
    cModelInfo* field_0x9ac;         /* 0x9AC: the arrows on his back */
    s32 field_0x9b0;                 /* 0x9B0 ? */
    MOTION_INFO field_0x9c0;         /* 0x9C0: the motion of the blade */
    s32 field_0xab0;                 /* 0xAB0: what the blade does */
    s32 field_0xab4;                 /* 0xAB4: how long he keeps it */

    cPlKlauser();
    virtual void setMotion();
    virtual void move();
    virtual void moveMatCalcBefore();
    virtual int checkXbutton();
    virtual void setModel();
    virtual void setRightHand(u32);
    virtual void setLeftHand(u32);
    virtual void setFace(FACE_TYPE);
    virtual void setHead(u32);
    virtual void setHead(u32, u32);
    virtual void initCloth() {}
    virtual void moveCloth() {}

    void transMove();
    void parasiteMove();
    /* Hides the arrows on his back. */
    void setArrowCase(bool off)
    {
        if (IsValidAdr(field_0x9ac)) {
            if (off) {
                field_0x9ac->be_flag |= 8;
            } else {
                field_0x9ac->be_flag &= ~8;
            }
        }
    }
};

#endif
