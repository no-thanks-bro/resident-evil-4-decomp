#ifndef ESP46_H
#define ESP46_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

class cEsp46 : public cEsp {
public:
    s32 field_0x150;                 /* 0x150 ? */
    u8 field_0x154;                  /* 0x154 ? */
    u8 field_0x155;                  /* 0x155 ? */
    u8 field_0x156[0xa];             /* 0x156 */
    /* size 0x160 or more */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp46_Create();
void Esp46_Trans(cEsp*);

#endif
