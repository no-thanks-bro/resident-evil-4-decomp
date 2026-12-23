/* What a giant (em2b) or a rock (em_rock) breaks: flags of the rooms r119, r11e and r50a that hold until the player leaves.
   The one who hits something sets the flag, the room lets it break. */
#ifndef GIANT_ROOM_H
#define GIANT_ROOM_H

/* Room 119: the three huts, broken at once or first a part of the wall */
enum R119_BREAK_FLAG {
    RMF_BREAK_HUT_0 = 0,
    RMF_BREAK_HUT_1 = 1,
    RMF_BREAK_HUT_2 = 2,
    RMF_CRACK_HUT_0 = 3,
    RMF_CRACK_HUT_1 = 4,
    RMF_CRACK_HUT_2 = 5
};

/* Room 11e: the walls and the doors. Room 50a has two gates in place of these walls, two walls in place of these doors. */
enum R11E_BREAK_FLAG {
    RMF_BREAK_WALL_0 = 0,
    RMF_BREAK_WALL_1 = 1,
    RMF_BREAK_DOOR_0 = 2,
    RMF_BREAK_DOOR_1 = 3
};

#endif
