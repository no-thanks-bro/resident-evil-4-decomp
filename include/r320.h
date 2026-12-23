#ifndef R320_H
#define R320_H

/* What holds until the player leaves. */
enum R320_ROOM_FLAG {
    RMF_MISSILE_HIT = 0,
    RMF_BREAK2_STARTED = 1,
    RMF_CANCEL_START = 2,
    RMF_BREAK5_STARTED = 3,
    RMF_BREAK6_STARTED = 4,
    RMF_BREAK7_STARTED = 5,
    RMF_TOWER_GATE_SHUT = 35,
    RMF_TOWER_GATE_OPEN = 36,
};

#endif
