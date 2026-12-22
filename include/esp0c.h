#ifndef ESP0C_H
#define ESP0C_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

class cEsp0c : public cEsp {
public:
    u8 field_0x150;                  /* 0x150 */
    u8 field_0x151;                  /* 0x151 */
    u8 field_0x152;                  /* 0x152 */
    u8 field_0x153;                  /* 0x153 */
    s32 field_0x154;                 /* 0x154 */
    u8 field_0x158[0x8];             /* 0x158 */
    /* size 0x160 or more */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

int Esp0c_Create();
void Esp0c_Trans(cEsp*);

#endif
