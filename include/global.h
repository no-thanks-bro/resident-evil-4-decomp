#ifndef GLOBAL_H
#define GLOBAL_H

#include "types.h"
#include "vec.h"
#include "camera.h"

enum STATUS_FLAG { STATUS_FLAG_0, STATUS_FLAG_03 = 0x03, STATUS_FLAG_0B = 0x0B, STATUS_FLAG_23 = 0x23, STATUS_FLAG_2E = 0x2E };
enum DEBUG_FLAG { DEBUG_FLAG_0 };

/* The state of the game that all files share. */
struct GLOBAL_WORK {
    u8 field_0x00[0x18];     /* 0x00 */
    u8 r_no;                 /* 0x18: 3 = in a room */
    u8 field_0x19[3];        /* 0x19 */
    u32 field_0x1c;          /* 0x1C */
    u8 field_0x20[0x28];     /* 0x20 */
    u32* room_data;          /* 0x48: a file that holds the files of the room */
    u32* field_0x4c;         /* 0x4C: a data file, begins with a table of offsets */
    u32* field_0x50;         /* 0x50: a data file, begins with a table of offsets */
    u8 field_0x54[0x14];     /* 0x54 */
    u32 debug_flag[2];       /* 0x68: at least this long */
    u8 field_0x70[0x10];     /* 0x70 */
    CAMERA camera;           /* 0x80 */
    u8 field_0x1c0[4];       /* 0x1C0 */
    u32 field_0x1c4;         /* 0x1C4 */
    u8 field_0x1c8[0x7D88];  /* 0x1C8 */
    u32 status_flag[4];      /* 0x7F50: at least this long */
    u8 field_0x7f60[0x3460]; /* 0x7F60 */
    /* size 0xB3C0 or less */
};

extern GLOBAL_WORK Global;
extern GLOBAL_WORK* pG;

/* Flags are numbered from the highest bit of the first word. */
inline void Flg_on(u32* flg, u32 no) { flg[no >> 5] |= 0x80000000 >> (no & 31); }
inline void Flg_off(u32* flg, u32 no) { flg[no >> 5] &= ~(0x80000000 >> (no & 31)); }
inline u32 Flg_ck(const u32* flg, u32 no) { return flg[no >> 5] & (0x80000000 >> (no & 31)); }

inline void STA_ON(STATUS_FLAG no) { Flg_on(pG->status_flag, no); }
inline void STA_OFF(STATUS_FLAG no) { Flg_off(pG->status_flag, no); }
inline u32 STA_CK(STATUS_FLAG no) { return Flg_ck(pG->status_flag, no); }
inline void DBG_ON(DEBUG_FLAG no) { Flg_on(pG->debug_flag, no); }
inline void DBG_OFF(DEBUG_FLAG no) { Flg_off(pG->debug_flag, no); }
inline u32 DBG_CK(DEBUG_FLAG no) { return Flg_ck(pG->debug_flag, no); }

#endif
