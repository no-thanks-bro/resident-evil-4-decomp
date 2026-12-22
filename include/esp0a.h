#ifndef ESP0A_H
#define ESP0A_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

class cEsp0a : public cEsp {
public:
    u8 field_0x150;                  /* 0x150 */
    u8 field_0x151;                  /* 0x151 */
    u8 field_0x152[0xe];             /* 0x152 */
    /* size 0x160 or more */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp0a_Create();
void Esp0a_Trans(cEsp*);

#endif
