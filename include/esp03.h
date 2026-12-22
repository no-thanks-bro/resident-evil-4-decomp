#ifndef ESP03_H
#define ESP03_H

#include "types.h"
#include "esp_array.h"

class cEsp;
struct cEspSeqTbl;

class cEsp03 : public cEsp {
public:
    u8 field_0x150;                  /* 0x150 ? */
    u8 field_0x151;                  /* 0x151 */
    u8 field_0x152[0x7];             /* 0x152 */
    u8 field_0x159;                  /* 0x159 */
    u16 field_0x15a;                 /* 0x15A ? */
    void* field_0x15c;               /* 0x15C */
    /* size 0x160 or more */

    virtual void move();
    virtual int SetFreeWork(cEspSeqTbl*, u32*);
};

cEsp* Esp03_Create();
void Esp03_Trans(cEsp*);

#endif
