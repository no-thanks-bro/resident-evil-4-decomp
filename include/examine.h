#ifndef EXAMINE_H
#define EXAMINE_H

#include "types.h"
#include "camera.h"

class cLight;
class IDSystem;
class cModel;

class ItemExamine {
public:
    IDSystem* field_0x00;            /* 0x00 */
    s32 field_0x04;                  /* 0x04 */
    u8 field_0x08[0x28];             /* 0x08 */
    u8 field_0x30;                   /* 0x30 */
    u8 field_0x31;                   /* 0x31 */
    s8 field_0x32;                   /* 0x32 */
    s8 field_0x33;                   /* 0x33 */
    s8 field_0x34;                   /* 0x34 */
    s8 field_0x35;                   /* 0x35 */
    u8 field_0x36[0x2];              /* 0x36 */
    s32 field_0x38;                  /* 0x38 */
    u8 field_0x3c[0x24];             /* 0x3C */
    u16 field_0x60;                  /* 0x60 */
    u8 field_0x62[0x2];              /* 0x62 */
    cModel* field_0x64;              /* 0x64 */
    void* field_0x68;                /* 0x68 */
    cLight* field_0x6c;              /* 0x6C */
    /* size 0x70 or more */

    void setup();
    void idSet();
    void init(u16, cModel*, int);
    void level(s8, s8, s8, s8);
    void move();
    void trans();
    void quit();
    void reset();
};

extern CAMERA itemCamera; /* the camera that shows the item */

#endif
