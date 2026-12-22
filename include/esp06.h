#ifndef ESP06_H
#define ESP06_H

#include "types.h"
#include "vec.h"
#include "esp_array.h"

struct tagPATH_HEADER;
struct cEspSeqTbl;

class cEsp06 : public cEsp {
public:
    u8 field_0x150;                  /* 0x150 ? */
    u8 field_0x151;                  /* 0x151 ? */
    u16 field_0x152;                 /* 0x152 ? */
    u8 field_0x154[0x4];             /* 0x154 */
    tagPATH_HEADER* field_0x158;     /* 0x158 ? */
    float field_0x15c;               /* 0x15C ? */
    Vec field_0x160;                 /* 0x160 */
    Mtx field_0x170;                 /* 0x170 */
    float field_0x1b0;               /* 0x1B0 ? */
    float field_0x1b4;               /* 0x1B4 ? */
    u8 field_0x1b8;                  /* 0x1B8 ? */
    u8 field_0x1b9;                  /* 0x1B9 ? */
    /* size 0x1C0 or more */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp06_Create();

#endif
