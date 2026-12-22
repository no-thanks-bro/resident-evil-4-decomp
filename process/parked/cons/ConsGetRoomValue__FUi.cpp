/* ConsGetRoomValue: best 84.38%, class regs. All instructions are there; the last block has
   sll v1 / addu v1 / lw v0 where the game has v0 in all three, and "beqz" with the lui in its slot instead of "beql".
   Tried: value as pointer, integer, own variable for the result, inline for the common value and for the flag, goto, one if.
   Next idea: the value of the function in a variable that all paths assign. */
#include "cons.h"

static u32 cons_tbl[] = { 60, 160, 350, 256, 10, 50, 1200, 260, 0xA0000, 10, 20, 30 };

/* Values of a room that replace the common ones: their number, one flag for each that is there, the values */
static u32* pRoom;

int ConsInitRoom(u32 addr)
{
    pRoom = (u32*)addr;
    return 1;
}

u32 ConsGetRoomValue(u32 no)
{
    if (pRoom == NULL) {
        return cons_tbl[no];
    }

    u32 num = *pRoom;
    u32* flag = pRoom + 1;
    u32* value = &pRoom[(num >> 5) + 2];

    if (no >= num) {
        return cons_tbl[no];
    }
    if (flag[no >> 5] & (1 << (no & 0x1F))) {
        return value[no];
    }
    return cons_tbl[no];
}
