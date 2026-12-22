#include "cons.h"
#include "include_asm.h"

static u32 cons_tbl[] = { 60, 160, 350, 256, 10, 50, 1200, 260, 0xA0000, 10, 20, 30 };

/* Values of a room that replace the common ones: their number, one flag for each that is there, the values */
static u32* pRoom;

int ConsInitRoom(u32 addr)
{
    pRoom = (u32*)addr;
    return 1;
}

INCLUDE_ASM(ConsGetRoomValue__FUi);
