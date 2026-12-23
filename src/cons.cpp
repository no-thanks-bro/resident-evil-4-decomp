#include "cons.h"

static u32 cons_tbl[] = { 60, 160, 350, 256, 10, 50, 1200, 260, 0xA0000, 10, 20, 30 };

/* Values of a room that replace the common ones: their number, one flag for each that is there, the values */
static u32* pRoom;

int ConsInitRoom(u32 addr)
{
    pRoom = (u32*)addr;
    return 1;
}

/* The value of the room, or the common one where it has none. */
u32 ConsGetRoomValue(u32 no)
{
    if (pRoom == NULL) {
        return cons_tbl[no];
    }

    u32 num = *pRoom;
    u32* flag = pRoom + 1;
    u32* value = &pRoom[(num >> 5) + 2];
    u32 ret;

    if (no >= num || !(flag[no >> 5] & (1 << (no & 0x1F)))) {
        ret = cons_tbl[no];
    } else {
        ret = value[no];
    }
    return ret;
}
