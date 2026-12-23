/* Small helpers that several rooms use. */
#ifndef ROOM_SUB_H
#define ROOM_SUB_H

#include "mes.h"
#include "model.h"

/* The height at which a message of one line stands. */
#define mesBottom() (336 - cMes.getMes(0)->getLineSpace() - cMes.getMes(0)->getHeight() - 1)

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

#endif
