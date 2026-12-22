#ifndef ESP1A_H
#define ESP1A_H

#include "types.h"
#include "vec.h"
#include "esp_array.h"

struct cEspSeqTbl;
struct tagVec;

struct ESP1A_WORK {
    Vec shake;        /* 0x00: what was added to the position */
    float width;      /* 0x10: how far it shakes */
    float height;     /* 0x14 */
    float near_ofs;   /* 0x18: nearer to the camera by this */
};

/* Comes out of the line between two parts of a model. */
class cEsp1a : public cEsp {
public:
    ESP1A_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp1a_Create();
void get_angle(const tagVec&, float&, float&);

#endif
