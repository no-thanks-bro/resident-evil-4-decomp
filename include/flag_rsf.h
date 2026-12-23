/* The flags of the room that the game remembers. */
#ifndef FLAG_RSF_H
#define FLAG_RSF_H

#include "types.h"
#include "debug.h"
#include "flag.h"
#include "roomdata.h"

inline void RoomSaveFlagOn(int no, u16 room_no)
{
    if (no >= 32) {
        HALT_IN("D:/ps2/Bio4/Prog/flag_rsf.h", 17);
    }
    Flg_on(RoomData.getRoomSavePtr(room_no)->flag, no);
}

inline void RoomSaveFlagOff(int no, u16 room_no)
{
    if (no >= 32) {
        HALT_IN("D:/ps2/Bio4/Prog/flag_rsf.h", 21);
    }
    Flg_off(RoomData.getRoomSavePtr(room_no)->flag, no);
}

inline u32 RoomSaveFlagCk(int no, u16 room_no)
{
    if (no >= 32) {
        HALT_IN("D:/ps2/Bio4/Prog/flag_rsf.h", 25);
    }
    return Flg_ck(RoomData.getRoomSavePtr(room_no)->flag, no);
}

#define RSF_ON(room_no, no) RoomSaveFlagOn(no, room_no)
#define RSF_OFF(room_no, no) RoomSaveFlagOff(no, room_no)
#define RSF_CK(room_no, no) RoomSaveFlagCk(no, room_no)

#endif
