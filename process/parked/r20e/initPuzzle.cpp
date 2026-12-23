/* PARKED: 83.5% (lane 13), 285 instructions, the original has 281. Same class and same trouble as puzzleEvent.cpp: with *(place[a] + b)
   for the number as well it has the 281 instructions, but the number sits in $v1 instead of $a0 (74.0%, "same operations, other registers").
   The two loops over the start table use the variables of the first loop, so they stand in init() itself. */
inline void cPuzzle20e::setEnd()
{
    int i;
    int j;

    for (i = 0; i < PUZZLE_SIZE; i++) {
        for (j = 0; j < PUZZLE_SIZE; j++) {
            int no = place_end[j][i];
            place[j][i].piece = no;
            if (no != -1) {
                piece[no].setPos((place[j] + i)->pos);
            }
        }
    }
}

inline void cPuzzle20e::init()
{
    int i;
    int j;
    int no = 0;

    for (i = 0; i < PUZZLE_SIZE; i++) {
        for (j = 0; j < PUZZLE_SIZE; j++, no++) {
            cObj* obj = SmdGetObjPtr(piece_smd_no[j][i]);
            if (obj) {
                obj->be_flag |= 0x20;
                (place[j] + i)->pos = obj->pos;
                piece[no].init(obj);
            }
        }
    }
    cursor = SmdGetObjPtr(0x48);
    if (cursor) {
        cursor->be_flag |= 0x20;
        cursor->be_flag &= ~0x2;
        cursor->field_0x154 = 2;
    }
    last = no - 1;
    piece[last].setOff();
    x = PUZZLE_SIZE - 1;
    y = PUZZLE_SIZE - 1;
    (place[PUZZLE_SIZE - 1] + PUZZLE_SIZE - 1)->piece = -1;
    for (i = 0; i < PUZZLE_SIZE; i++) {
        for (j = 0; j < PUZZLE_SIZE; j++) {
            int piece_no = place_start[j][i];
            place[j][i].piece = piece_no;
            if (piece_no != -1) {
                piece[piece_no].setPos((place[j] + i)->pos);
            }
        }
    }
}

static void initPuzzle()
{
    pWork->puzzle.init();
    if (!RSF_CK(pG->room_no, 3)) {
        SceAtDataSet_exec(1, (SCE_LEVEL)0x14, 0, (void*)puzzleEvent, NULL, 1);
        SceAtSetEnable(0xD, false);
        moveDoor(0, 1);
    } else {
        pWork->puzzle.setEnd();
        if (!RSF_CK(pG->room_no, 4)) {
            SceAtDataSet_exec(1, (SCE_LEVEL)0x14, 0, (void*)lookPuzzle, NULL, 1);
            SceExec(20, (void*)pieceTask, NULL, 0, (SCE_PRIORITY)2, NULL);
            moveDoor(0, 1);
        } else {
            pWork->puzzle.showLast();
            moveDoor(1, 1);
            SceAtSetEnable(0x11, false);
        }
    }
}
