#ifndef SS_MAP_H
#define SS_MAP_H

#include "types.h"
#include "ss_lib.h"

class cSatHeader;

/* The map of a room */
struct MAP_DATA {
    u16 room;                        /* 0x00 */
    u32* data;                       /* 0x04: the file with its models and hit models */
    float ang;                       /* 0x08: how it is turned on the map, in degrees */
};

/* Shows a room only after something has happened */
struct MAP_DISP_FLAG {
    u16 room;                        /* 0x00 */
    int hide_flag;                   /* 0x04: the SCENARIO_FLAG that takes it off the map */
    int show_flag;                   /* 0x08: and the one that shows it although the player was not there */
    int clear_flag;                  /* 0x0C: and the one that makes it ROOM_CLEARED */
};

/* The first state: waits for the data. */
class SsMapInit : public SWidget {
public:
    int step;                        /* 0x10 */

    SsMapInit() : SWidget(1) {}
    virtual void init(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

/* The map screen itself */
class SsMapMain : public SWidget {
public:
    int state;                       /* 0x10: 0 = the map, 1 = the menu of the screens */
    int step;                        /* 0x14 */
    int read_id;                     /* 0x18 */
    SWidget* focus;                  /* 0x1C */
    SWidget* entire;                 /* 0x20 */
    SWidget* zoom_in;                /* 0x24 */
    SWidget* zoom_out;               /* 0x28 */
    SWidget* read;                   /* 0x2C */
    SWidget* mode_select;            /* 0x30 */
    Widget<SUB_SCREEN>* now;         /* 0x34 */

    SsMapMain() : SWidget(5) {}
    virtual void init(SUB_SCREEN*);
    virtual void quit(SUB_SCREEN*);
    virtual void move(SUB_SCREEN*);
};

void mapPositionCheck(cSatHeader*, cSatHeader*, Mtx, Mtx, Mtx, float, u32, u32);
int mapPos2screenPos(Vec*, Vec*);

#endif
