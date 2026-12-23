#ifndef ROOM_H
#define ROOM_H

#include "types.h"
#include "vec.h"
#include "model.h"

/* Small helpers that the files of the rooms share. */

inline void SetPosAng(cModel* model, const tagVec& pos, const tagVec& ang)
{
    model->setPos(pos);
    model->setAng(ang);
}

inline void SetPosAng(cModel* model, const tagVec& pos, float ang_y)
{
    model->setPos(pos);
    model->setAng(0.0f, ang_y, 0.0f);
}

#endif
