#ifndef SSPRIM_H
#define SSPRIM_H

#include "types.h"

class SsPrim {
public:
    s32 field_0x00;                  /* 0x00 */
    s32 field_0x04;                  /* 0x04 */
    u8 field_0x08;                   /* 0x08 */
    u8 field_0x09[0x3];              /* 0x09 */
    s32 field_0x0c;                  /* 0x0C */
    /* size 0x10 or more */

    void init(int);
    void quit();
    void setBuff();
    int getBuff(int);
};

#endif
