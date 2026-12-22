#ifndef ESP11_H
#define ESP11_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

class cEsp11 : public cEsp {
public:
    u8 field_0x150;                  /* 0x150 ? */
    u8 field_0x151;                  /* 0x151 ? */
    u8 field_0x152;                  /* 0x152 ? */
    u8 field_0x153;                  /* 0x153 ? */
    u8 field_0x154[0x8];             /* 0x154 */
    u8 field_0x15c;                  /* 0x15C ? */
    u8 field_0x15d[0x3];             /* 0x15D */
    /* size 0x160 or more */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
    virtual void Destruct();
};

int Esp11_Create();
void Esp11_Trans(cEsp*);

#endif
