#ifndef PL_KLAUSER_H
#define PL_KLAUSER_H

#include "global_data.h"
#include "model.h"
#include "motion.h"
#include "player.h"

/* Krauser, who can turn his left arm into a blade for a while */
class cPlKlauser : public cPlayer {
public:
    cModelInfo* arm;                 /* 0x9A0: his left arm */
    cModelInfo* parasite;            /* 0x9A4: the arm that is a blade */
    u8 field_0x9a8[0x4];             /* 0x9A8 */
    cModelInfo* arrow;               /* 0x9AC: the arrows on his back */
    s32 field_0x9b0;                 /* 0x9B0 ? */
    MOTION_INFO parasite_motion;     /* 0x9C0: the motion of the blade */
    s32 parasite_step;               /* 0xAB0: what parasiteMove() is at */
    s32 parasite_time;               /* 0xAB4: how long he still has the blade, -1 = he turns back */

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
        if (IsValidAdr(arrow)) {
            if (off) {
                arrow->be_flag |= INFO_BE_TRANS;
            } else {
                arrow->be_flag &= ~INFO_BE_TRANS;
            }
        }
    }
};

#endif
