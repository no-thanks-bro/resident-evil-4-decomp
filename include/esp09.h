#ifndef ESP09_H
#define ESP09_H

#include "types.h"
#include "vec.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;
struct tagVec;

enum { ESP09_TRACE_MAX = 6 };

struct ESP09_WORK {
    s8 num;         /* 0x00: places that are kept */
    u8 flag;        /* 0x01: 1 = the places are on the screen, 2 = keeps every second frame */
    u8 field_0x02[0xA]; /* 0x02 */
    u8 hide;        /* 0x0C: something stands in front of it */
    u8 no;          /* 0x0D: the newest place */
    Vec trace[ESP09_TRACE_MAX]; /* 0x10 */
};

/* Something bright that leaves a trace. */
class cEsp09 : public cEsp {
public:
    ESP09_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp09_Create();
void Esp09_Trans(cEsp*);
void Esp09_HideCheck(cEsp*, tagVec*, tagVec*);

#endif
