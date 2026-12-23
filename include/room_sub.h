/* Small helpers that several rooms use. */
#ifndef ROOM_SUB_H
#define ROOM_SUB_H

#include "atari.h"
#include "em_wrap.h"
#include "flag.h"
#include "global_data.h"
#include "mes.h"
#include "model.h"

/* The height at which a message of one line stands. */
#define mesBottom() (336 - cMes.getMes(0)->getLineSpace() - cMes.getMes(0)->getHeight() - 1)

/* Is this enemy of a list dead? */
inline u32 ckEmDie(int list, u32 no) { return Flg_ck(pG->em_die_flag[list], no); }

/* A hit model is in use or not. */
inline void setSat(cSat* sat, bool on)
{
    if (sat) {
        if (on) {
            sat->flag |= 0x4;
        } else {
            sat->flag &= ~0x4;
        }
    }
}

/* Puts a model at a place, looking into a direction. */
inline void setPosAng(cModel* model, const Vec& pos, float ang_y)
{
    Vec ang;

    model->setPos(pos);
    ang.x = 0.0f;
    ang.y = ang_y;
    ang.z = 0.0f;
    model->setAng(ang);
}

inline void setPosAng(cModel* model, const Vec& pos, const Vec& ang)
{
    model->setPos(pos);
    model->setAng(ang);
}

inline void setPosAng(cModel* model, float x, float y, float z, float ang_y)
{
    Vec v;

    v.x = x;
    v.y = y;
    v.z = z;
    model->setPos(v);
    v.x = 0.0f;
    v.y = ang_y;
    v.z = 0.0f;
    model->setAng(v);
}

inline void setPosAng(cEmWrap* em, const Vec& pos, float ang_y)
{
    em->setPos(pos);
    em->setAng(0.0f, ang_y, 0.0f);
}

inline void setPosAng(cEmWrap* em, float x, float y, float z, float ang_y)
{
    Vec v;

    v.x = x;
    v.y = y;
    v.z = z;
    em->setPos(v);
    v.x = 0.0f;
    v.y = ang_y;
    v.z = 0.0f;
    em->setAng(v);
}

#endif
