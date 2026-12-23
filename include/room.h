#ifndef ROOM_H
#define ROOM_H

#include "types.h"
#include "global_data.h"

/* The game is played at the easiest level: some rooms are shorter then. */
inline bool isEasy() { return pG->field_0x7ec9 == 0; }

#endif
