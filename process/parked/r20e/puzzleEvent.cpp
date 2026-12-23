/* PARKED: 95.4% (lane 13), 654 instructions, the original has 652. The slot of the class in src/modules/r20e.cpp is right.
   Everything matches but the reading in slide(): in the original `no` is read from `j * 32 + (i * 96 + this)` and the place that
   takes the stone from `(i * 96 + this) + j * 32`, two sums that the compiler does not join; ours adds `this` twice.
   Tried: place[a][b], *(place[a] + b), (*(place + a))[b], one index a * 3 + b, inline getPos / getPiece (by value, by reference),
   a pointer for the source or for the goal, `Vec pos` as a variable. *(place[a] + b) for all but `no` is the best.
   The names of the class functions are GUESS: they are all inline in the original. */
inline int cPuzzle20e::isEnd()
{
    for (int i = 0; i < PUZZLE_SIZE; i++) {
        for (int j = 0; j < PUZZLE_SIZE; j++) {
            if ((place[j] + i)->piece != place_end[j][i]) {
                return false;
            }
        }
    }
    return true;
}

inline int cPuzzle20e::movePiece()
{
    int ret;

    for (int i = 0; i < PIECE_NUM; i++) {
        ret = piece[i].move();
    }
    return ret;
}

/* Pushes the stone under the cursor, and those between it and the gap, towards the gap. */
inline void cPuzzle20e::slide()
{
    for (int i = 0; i < PUZZLE_SIZE; i++) {
        if ((place[i] + y)->piece == -1) {
            SndCall(6, 0, NULL, 0, 0, NULL);
            if (i < x) {
                for (int j = i + 1; j <= x; j++) {
                    int no = place[j][y].piece;
                    piece[no].setGoal((place[j - 1] + y)->pos);
                    (place[j - 1] + y)->piece = no;
                    (place[j] + y)->piece = -1;
                }
            } else {
                for (int j = i - 1; j >= x; j--) {
                    int no = place[j][y].piece;
                    piece[no].setGoal((place[j + 1] + y)->pos);
                    (place[j + 1] + y)->piece = no;
                    (place[j] + y)->piece = -1;
                }
            }
            return;
        }
    }
    for (int i = 0; i < PUZZLE_SIZE; i++) {
        if ((place[x] + i)->piece == -1) {
            SndCall(6, 0, NULL, 0, 0, NULL);
            if (i < y) {
                for (int j = i + 1; j <= y; j++) {
                    int no = place[x][j].piece;
                    piece[no].setGoal((place[x] + j - 1)->pos);
                    (place[x] + j - 1)->piece = no;
                    (place[x] + j)->piece = -1;
                }
            } else {
                for (int j = i - 1; j >= y; j--) {
                    int no = place[x][j].piece;
                    piece[no].setGoal((place[x] + j + 1)->pos);
                    (place[x] + j + 1)->piece = no;
                    (place[x] + j)->piece = -1;
                }
            }
            return;
        }
    }
}

#define LIMIT(value, max) ((value) < 0 ? 0 : (value) > (max) ? (max) : (value))

inline int cPuzzle20e::move()
{
    if (isEnd() == true) {
        return true;
    }
    if (Key.rep & 0x4000000) {
        x++;
    }
    if (Key.rep & 0x8000000) {
        x--;
    }
    if (Key.rep & 0x2000000) {
        y++;
    }
    if (Key.rep & 0x1000000) {
        y--;
    }
    x = LIMIT(x, PUZZLE_SIZE - 1);
    y = LIMIT(y, PUZZLE_SIZE - 1);
    if (cursor) {
        Vec pos = (place[x] + y)->pos;
        pos.y += 20.0f;
        cursor->pos = pos;
        cursor->be_flag |= 0x2;
    }
    if (movePiece()) {
        return false;
    }
    if (Key.trg & 0x80000000) {
        if ((place[x] + y)->piece != -1) {
            slide();
        }
    }
    return false;
}

static void puzzleEvent()
{
    SceEventStart(false);
    CamCtrl.CutCall(5);
    SceSleep(1);

    int is_end = false;
    SceMesSet(0, 0x200, 1, 100, mesBottom());
    switch (SceMesGetSelection()) {
    case 0:
    case 1:
        break;
    case -1:
    case 2:
        is_end = true;
        break;
    }
    while (!is_end) {
        if (pWork->puzzle.move() == true) {
            pWork->puzzle.hideCursor();
            for (int i = 0; i < 30; i++) {
                pWork->puzzle.movePiece();
                SceSleep(1);
            }
            RSF_ON(pG->room_no, 3);
            SceAtDataSet_exec(1, (SCE_LEVEL)0x14, 0, (void*)lookPuzzle, NULL, 1);
            SceExec(20, (void*)pieceTask, NULL, 0, (SCE_PRIORITY)2, NULL);
            SceMesSet(1, 0, 1, 100, mesBottom());
            break;
        }
        if (Key.trg & 0x40000000) {
            pWork->puzzle.hideCursor();
            break;
        }
        SceSleep(1);
    }
    CamCtrl.Comeback(0);
    SceEventEnd(0);
    SceExit();
}
