#ifndef ESP06_H
#define ESP06_H

#include "types.h"
#include "vec.h"
#include "esp_array.h"

struct tagPATH_HEADER;
struct cEspSeqTbl;

struct ESP06_WORK {
    u8 path_no;           /* 0x00 */
    u8 flag;              /* 0x01: 1 = again from the start, 2 = stays at the end, 4 = is there, 0x80 = mat is used */
    u16 eff_no;           /* 0x02: the effect file with the path */
    u16 key;              /* 0x04: where in the path it was */
    tagPATH_HEADER* path; /* 0x08 */
    float len;            /* 0x0C: the way so far */
    Vec ofs;              /* 0x10 */
    Mtx mat;              /* 0x20: turns and scales the path */
    float speed;          /* 0x60 */
    float accel;          /* 0x64 */
    u8 wait;              /* 0x68: time between two rounds */
    u8 wait_rand;         /* 0x69 */
    u8 wait_count;        /* 0x6A */
};

/* Moves along a path. */
class cEsp06 : public cEsp {
public:
    ESP06_WORK work; /* 0x150 */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);

    bool isEnd()
    {
        if (work.flag & 4) {
            return true;
        }
        return false;
    }
};

cEsp* Esp06_Create();

#endif
