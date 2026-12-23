#ifndef EM_OBJ_H
#define EM_OBJ_H

#include "types.h"
#include "vec.h"
#include "em.h"

class cSat;
struct tagVec;

struct EM_OBJ_WORK {
    u32 flag;                        /* 0x00: 1 = has a motion, 2 = has a wall, 4 = has a wall for shots */
    u8 field_0x04[0x290];            /* 0x04 */
    cSat* sat;                       /* 0x294 */
    cSat* eat;                       /* 0x298 */
    u8 field_0x29c[0x4];             /* 0x29C */
    Vec sat_pos;                     /* 0x2A0: middle of the wall */
    Vec eat_pos;                     /* 0x2B0 */
    Vec sat_size;                    /* 0x2C0: half the width, the height, half the depth */
    Vec eat_size;                    /* 0x2D0 */
    u32 sat_attr;                    /* 0x2E0 */
    u32 eat_attr;                    /* 0x2E4 */
    u32 sat_flag;                    /* 0x2E8 */
    u32 eat_flag;                    /* 0x2EC */
    u8 eff;                          /* 0x2F0 */
    u8 etc;                          /* 0x2F1 */
    u8 field_0x2f2[0xe];             /* 0x2F2 */
    /* what follows is only for windows */
    u32 no;                          /* 0x300: the list of models it comes from */
    u32 etc_flag[3];                 /* 0x304: cEmWindow::EtfWindow, the first one is the highest bit */
    int field_at[2];                 /* 0x310: the places where one can go through */
    u8 field_0x318[0x30];            /* 0x318 */
    s32 shake;                       /* 0x348: how long it still shakes */
    Vec ang;                         /* 0x350: the angle it has at rest */
    u8 floor;                        /* 0x360: no ground on one side */
    u8 dir;                          /* 0x361: how the player goes through, see cEmWindow::ChkBreakDir */
};

/* A thing that stands in a room and can be a wall. */
class cEmObj : public cEm {
public:
    EM_OBJ_WORK wk;                  /* 0x4D0 */

    void EmObjInit();
    void EmObjMove();
    void setSat(float w, float h, float d, tagVec* pos, u32 attr, u32 flag, u32);
    void setSatMain();
    void clrSat();
    void setEat(float w, float h, float d, tagVec* pos, u32 attr, u32 flag, u32);
    void setEatMain();
    void clrEat();
    void setYarare(u32, float, float, float, tagVec*, u32, u32);
    void setEff(u8);
    u8 getEff();
    void setEtc(u8);
    u8 getEtc();
};

#endif
