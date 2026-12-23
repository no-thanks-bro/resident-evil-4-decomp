/* The houses of the village by day (r103.cpp); the room by night, r113, uses a part of it. */
#ifndef R103_H
#define R103_H

#include "types.h"

/* A cupboard with two doors: the numbers of the doors in the scenery */
struct _SHELF_SMD {
    u8 left;                         /* 0x00 */
    u8 right;                        /* 0x01 */
};

/* The cesspit with the medallion over it */
struct _DATA_WORK {
    int lid_smd;                     /* 0x00: the numbers in the scenery */
    int cover_smd;                   /* 0x04 */
    u32 item_at;                     /* 0x08: the numbers of the places */
    u32 dirty_item_at;               /* 0x0C */
    u32 pit_at;                      /* 0x10 */
    u32 closed_at;                   /* 0x14 */
    u32 close_at;                    /* 0x18 */
};

void r103_initCesspit(_DATA_WORK* work);
void r103_setSubMissionTarget(u32 smd_no);

#endif
