#ifndef EXAMINE_H
#define EXAMINE_H

#include "types.h"
#include "camera.h"
#include "vec.h"

class cCoord;
class cLight;
class IDSystem;
class cModel;

/* How an item is shown */
struct EXAMINE_DATA {
    u16 id;                          /* 0x00 */
    float ang[3];                    /* 0x04: in degrees */
    float scale;                     /* 0x10: the greater, the nearer */
    s32 light_type;                  /* 0x14 */
    s32 axis_type[2];                /* 0x18: by mode: 0 = turns round the y axis of the screen, 1 = round its own */
    /* size 0x20 */
};

/* Shows an item in the middle of the screen, where it can be turned. */
class ItemExamine {
public:
    IDSystem* id_sys;                /* 0x00 */
    u32 model_flag;                  /* 0x04: these are the values of the model from before */
    u8 field_0x08[0x8];              /* 0x08 */
    Vec model_pos;                   /* 0x10 */
    Vec model_ang;                   /* 0x20 */
    u8 model_field_0x157;            /* 0x30 */
    u8 mode;                         /* 0x31: 0 = when it is found, 1 = in the list, 2 = a figure */
    s8 level_no[4];                  /* 0x32: of a weapon: power, speed, reload, bullets */
    cCoord* parts_parent;            /* 0x38 */
    Vec parts_pos;                   /* 0x40 */
    Vec parts_ang;                   /* 0x50 */
    u16 id;                          /* 0x60 */
    cModel* model;                   /* 0x64 */
    EXAMINE_DATA* data;              /* 0x68 */
    cLight* light[3];                /* 0x6C */
    /* size 0x80 */

    void setup();
    void idSet();
    void init(u16, cModel*, int);
    void level(s8, s8, s8, s8);
    void move();
    void trans();
    void quit();
    void reset();
};

extern ItemExamine itemExam;
extern CAMERA itemCamera; /* the camera that shows the item */

#endif
