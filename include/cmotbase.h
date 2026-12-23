#ifndef CMOTBASE_H
#define CMOTBASE_H

#include "types.h"
#include "vec.h"

class cModel;

/* A place and a direction that the motion of a model starts from: the model comes there in some frames. */
class cMotBase {
public:
    cModel* model;
    Vec pos;      /* 0x10 */
    Vec ang;      /* 0x20 */
    Vec old_pos;  /* 0x30: the model after the last frame */
    Vec old_ang;  /* 0x40 */
    u8 count;     /* 0x50: frames that are left, 0 = it is there, 0xFF = not in use */

    cMotBase();

    void set(cModel*, u32, tagVec&, tagVec&, u8);
    void set(cModel*, tagVec&, tagVec&, u8);
    void adjust();
    void move();
};

#endif
