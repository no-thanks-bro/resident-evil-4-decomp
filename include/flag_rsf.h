/* The flags of the room that the game remembers. */
#ifndef FLAG_RSF_H
#define FLAG_RSF_H

#include "types.h"
#include "debug.h"
#include "flag.h"
#include "roomdata.h"

inline void RSF_ON(u16 room_no, int no)
{
    if (no >= 32) {
        HALT_IN("D:/ps2/Bio4/Prog/flag_rsf.h", 17);
    }
    Flg_on(RoomData.getRoomSavePtr(room_no)->flag, no);
}

inline void RSF_OFF(u16 room_no, int no)
{
    if (no >= 32) {
        HALT_IN("D:/ps2/Bio4/Prog/flag_rsf.h", 21);
    }
    Flg_off(RoomData.getRoomSavePtr(room_no)->flag, no);
}

inline u32 RSF_CK(u16 room_no, int no)
{
    if (no >= 32) {
        HALT_IN("D:/ps2/Bio4/Prog/flag_rsf.h", 25);
    }
    return Flg_ck(RoomData.getRoomSavePtr(room_no)->flag, no);
}

#endif
