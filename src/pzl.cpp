#include "pzl.h"
#include "global.h"
#include "item.h"
#include "main_mem.h"
#include "model.h"
#include "pad.h"
#include "vu0math.h"
#include "include_asm.h"

/* How big the pieces are, and which cells of w * h they fill. */
ITEM_PIECE_INFO piece_info[] = {
    { 0x03, { 5, 2, 2.0f, 0.5f, "1111111111" } },
    { 0x21, { 3, 2, 1.0f, 0.5f, "111111" } },
    { 0x40, { 3, 2, 1.0f, 0.5f, "111111" } },
    { 0x23, { 3, 2, 1.0f, 0.5f, "111111" } },
    { 0x25, { 4, 2, 1.5f, 0.5f, "11111111" } },
    { 0x27, { 3, 2, 1.0f, 0.5f, "111111" } },
    { 0x29, { 4, 2, 1.5f, 0.5f, "11111111" } },
    { 0x2A, { 4, 2, 1.5f, 0.5f, "11111111" } },
    { 0x2C, { 8, 2, 3.5f, 0.5f, "1111111111111111" } },
    { 0x2D, { 5, 2, 2.0f, 0.5f, "1111111111" } },
    { 0x2E, { 9, 1, 4.0f, 0.0f, "111111111" } },
    { 0x2F, { 7, 2, 3.0f, 0.5f, "11111111111111" } },
    { 0x30, { 3, 2, 1.0f, 0.5f, "111111" } },
    { 0x34, { 7, 3, 3.0f, 1.0f, "111111111111111111111" } },
    { 0x35, { 8, 2, 3.5f, 0.5f, "1111111111111111" } },
    { 0x36, { 5, 2, 2.0f, 0.5f, "1111111111" } },
    { 0x37, { 4, 2, 1.5f, 0.5f, "11111111" } },
    { 0x38, { 1, 3, 0.0f, 1.0f, "111" } },
    { 0x94, { 8, 2, 3.5f, 0.5f, "1111111111111111" } },
    { 0x17, { 8, 2, 3.5f, 0.5f, "1111111111111111" } },
    { 0x6D, { 8, 2, 3.5f, 0.5f, "1111111111111111" } },
    { 0x3E, { 4, 2, 1.5f, 0.5f, "11111111" } },
    { 0x52, { 7, 3, 3.0f, 1.0f, "111111111111111111111" } },
    { 0x04, { 2, 1, 0.5f, 0.0f, "11" } },
    { 0x20, { 2, 1, 0.5f, 0.0f, "11" } },
    { 0x18, { 2, 1, 0.5f, 0.0f, "11" } },
    { 0x07, { 2, 1, 0.5f, 0.0f, "11" } },
    { 0x6A, { 2, 1, 0.5f, 0.0f, "11" } },
    { 0x1A, { 2, 1, 0.5f, 0.0f, "11" } },
    { 0x00, { 2, 1, 0.5f, 0.0f, "11" } },
    { 0x46, { 2, 1, 0.5f, 0.0f, "11" } },
    { 0x72, { 4, 1, 1.5f, 0.0f, "1111" } },
    { 0x3F, { 2, 1, 0.5f, 0.0f, "11" } },
    { 0x42, { 3, 1, 1.0f, 0.0f, "111" } },
    { 0x43, { 2, 2, 0.5f, 0.5f, "1111" } },
    { 0x44, { 3, 1, 1.0f, 0.0f, "111" } },
    { 0x45, { 3, 1, 1.0f, 0.0f, "111" } },
    { 0xAA, { 2, 2, 0.5f, 0.5f, "1111" } },
    { 0xC5, { 3, 1, 1.0f, 0.0f, "111" } },
    { 0x01, { 1, 2, 0.0f, 0.5f, "11" } },
    { 0x02, { 1, 2, 0.0f, 0.5f, "11" } },
    { 0x0E, { 1, 2, 0.0f, 0.5f, "11" } },
    { 0x05, { 1, 2, 0.0f, 0.5f, "11" } },
    { 0x08, { 1, 1, 0.0f, 0.0f, "1" } },
    { 0x09, { 1, 1, 0.0f, 0.0f, "1" } },
    { 0x0A, { 1, 1, 0.0f, 0.0f, "1" } },
    { 0x95, { 1, 3, 0.0f, 1.0f, "111" } },
    { 0x97, { 2, 6, 0.5f, 2.5f, "111111111111" } },
    { 0x06, { 1, 2, 0.0f, 0.5f, "11" } },
    { 0x19, { 1, 2, 0.0f, 0.5f, "11" } },
    { 0x1C, { 1, 2, 0.0f, 0.5f, "11" } },
    { 0x14, { 1, 2, 0.0f, 0.5f, "11" } },
    { 0x16, { 1, 2, 0.0f, 0.5f, "11" } },
    { 0xA8, { 1, 2, 0.0f, 0.5f, "11" } },
    { 0x12, { 1, 2, 0.0f, 0.5f, "11" } },
    { 0x13, { 1, 2, 0.0f, 0.5f, "11" } },
    { 0x15, { 1, 2, 0.0f, 0.5f, "11" } },
    { 0x0C, { 1, 2, 0.0f, 0.5f, "11" } },
    { 0x41, { 7, 3, 3.0f, 1.0f, "111111111111111111111" } },
    { 0x10, { 5, 3, 2.0f, 1.0f, "111111111111111" } },
    { 0x11, { 4, 1, 1.5f, 0.0f, "1111" } },
    { 0x47, { 6, 2, 2.5f, 0.5f, "111111111111" } },
    { 0x53, { 7, 3, 3.0f, 1.0f, "111111111111111111111" } },
    { 0x22, { 2, 2, 0.5f, 0.5f, "1111" } },
    { 0xFFFF, { 0, 0, 0.0f, 0.0f, "" } },
};

static u8 pieceMax = 121;
static u8 sideBoardW = 6;
static u8 sideBoardH = 12;

/* All cells of a piece from its first one; a turned piece has negative sizes. */
#define FOR_SIZE(i, size) for (i = 0; i != size; size > 0 ? i++ : i--)

pieceData* searchItemPieceData(u16 id, ITEM_PIECE_INFO* info)
{
    for (int i = 0;; i++) {
        if (info[i].id == id) {
            return &info[i].piece;
        }
        if (info[i].id == 0xFFFF) {
            return NULL;
        }
    }
}

ITEM_PIECE_MODEL* searchItemModelData(u16 id, ITEM_PIECE_INFO* info)
{
    if (pG->field_0x7eea == 0 && pG->field_0x7eeb == 4) {
        if (id == 0x34) {
            id = 0x53;
        }
    }
    for (int i = 0;; i++) {
        if (info[i].id == id) {
            return &info[i].model;
        }
        if (info[i].id == 0xFFFF) {
            return NULL;
        }
    }
}

void pzlPiece::orientation(s8 no)
{
    ofs_x = data->ofs_x;
    ofs_y = data->ofs_y;
    dir = 0;
    int i;
    if (no < 4) {
        for (i = 0; i < no; i++) {
            rotate(ROTATE_R);
        }
    } else {
        mirror(MIRROR_X);
        for (i = 0; i < no - 4; i++) {
            rotate(ROTATE_R);
        }
    }
}

void pzlPiece::rotate(ROTATE_DIR type)
{
    float ofs;

    switch (type) {
    case ROTATE_R:
        if (dir >= 0) {
            if (dir < 4) {
                dir++;
                if (dir >= 4) {
                    dir -= 4;
                }
            } else if (dir < 8) {
                dir++;
                if (dir >= 8) {
                    dir -= 4;
                }
            }
        }
        ofs = -ofs_y;
        ofs_y = ofs_x;
        ofs_x = ofs;
        break;
    case ROTATE_L:
        if (dir >= 0) {
            if (dir < 4) {
                dir--;
                if (dir < 0) {
                    dir += 4;
                }
            } else if (dir < 8) {
                dir--;
                if (dir < 4) {
                    dir += 4;
                }
            }
        }
        ofs = -ofs_x;
        ofs_x = ofs_y;
        ofs_y = ofs;
        break;
    }
}

void pzlPiece::mirror(MIRROR_DIR type)
{
    switch (type) {
    case MIRROR_X:
        switch (dir) {
        case 0: dir = 4; break;
        case 1: dir = 7; break;
        case 2: dir = 6; break;
        case 3: dir = 5; break;
        case 4: dir = 0; break;
        case 5: dir = 3; break;
        case 6: dir = 2; break;
        case 7: dir = 1; break;
        }
        ofs_x = -ofs_x;
        break;
    case MIRROR_Y:
        switch (dir) {
        case 0: dir = 6; break;
        case 1: dir = 5; break;
        case 2: dir = 4; break;
        case 3: dir = 7; break;
        case 4: dir = 2; break;
        case 5: dir = 1; break;
        case 6: dir = 0; break;
        case 7: dir = 3; break;
        }
        ofs_y = -ofs_y;
        break;
    }
}

void pzlPiece::init(pieceData* piece)
{
    flag |= 1;
    data = piece;
    ofs_x = piece->ofs_x;
    ofs_y = piece->ofs_y;
    state = 0;
    dir = 0;
}

float pzlPiece::ver0_x()
{
    return x - ofs_x;
}

float pzlPiece::ver0_y()
{
    return y - ofs_y;
}

INCLUDE_ASM(size_x__8pzlPiece);

INCLUDE_ASM(size_y__8pzlPiece);

/* Puts the first cell exactly on a cell of the board. */
void pzlPiece::snap()
{
    s8 cell;

    if (ver0_x() >= 0.0f) {
        cell = ver0_x() + 0.5f;
        x += ver0_x() - cell;
    } else {
        cell = ver0_x() - 0.5f;
        x += ver0_x() - cell;
    }
    if (ver0_y() >= 0.0f) {
        cell = ver0_y() + 0.5f;
        y += ver0_y() - cell;
    } else {
        cell = ver0_y() - 0.5f;
        y += ver0_y() - cell;
    }
}

/* Whether the cell is filled; it counts from the first cell of the turned piece. */
bool pzlPiece::shape(s8 cx, s8 cy)
{
    s8 m[2][2];
    s8 no;

    if (dir >= 4) {
        no = dir - 4;
    } else {
        no = dir;
    }
    float ang = no * -PI * 0.5f;

    m[0][0] = Vu0Cosf(ang);
    m[0][1] = (s8)Vu0Sinf(ang) * -1;
    m[1][0] = Vu0Sinf(ang);
    m[1][1] = Vu0Cosf(ang);

    s8 px = cx * m[0][0] + cy * m[0][1];
    s8 py = cx * m[1][0] + cy * m[1][1];

    if (dir < 8) {
        if (dir >= 4) {
            px = -px;
        }
    }
    if (px < 0 || px >= data->w || py < 0 || py >= data->h) {
        return false;
    }
    return data->shape[data->w * py + px] == '1';
}

bool pzlBoard::init(u8 width, u8 height, u8 num)
{
    cells = (u8*)mem_alloc(width * height, NULL, 0, true, 13, 16);
    if (cells == NULL) {
        w = 0;
        h = 0;
        return false;
    }
    w = width;
    h = height;
    clearState(CELL_ALL);
    piece = (pzlPiece**)mem_alloc(num * sizeof(pzlPiece*), NULL, 0, true, 13, 16);
    if (piece == NULL) {
        Mem_free(cells);
        return false;
    }
    for (int i = 0; i < num; i++) {
        piece[i] = NULL;
    }
    piece_num = num;
    return true;
}

void pzlBoard::quit()
{
    if (cells) {
        Mem_free(cells);
    }
    if (piece) {
        Mem_free(piece);
    }
}

u8 pzlBoard::getPieceNum()
{
    u8 num = 0;

    for (int i = 0; i < piece_num; i++) {
        if (piece[i]) {
            num++;
        }
    }
    return num;
}

bool pzlBoard::search(pzlPiece* p)
{
    for (int i = 0; i < piece_num; i++) {
        if (piece[i] && p == piece[i]) {
            return true;
        }
    }
    return false;
}

bool pzlBoard::search(u16 id)
{
    for (int i = 0; i < piece_num; i++) {
        if (piece[i] && id == piece[i]->item->id) {
            return true;
        }
    }
    return false;
}

/* The frame around the board counts as inside. */
bool pzlBoard::ckInsideWall(pzlPiece* p)
{
    s8 ox;
    s8 oy;
    int size_x;
    int size_y;
    int i;
    int j;

    wall_side = 0;
    size_x = p->size_x();
    size_y = p->size_y();
    ox = p->ver0_x();
    oy = p->ver0_y();
    wall_side = 0;

    FOR_SIZE(i, size_x) {
        FOR_SIZE(j, size_y) {
            if (p->shape(i, j)) {
                int cx = ox + i;
                int cy = oy + j;
                if (cellState(cx, cy) & CELL_OUT && !(cellState(cx, cy) & CELL_FRAME)) {
                    if (cx < -1) {
                        wall_side = 1;
                    }
                    if (cx > w) {
                        wall_side = 2;
                    }
                    if (cy < -1) {
                        wall_side = 3;
                    }
                    if (cy > h) {
                        wall_side = 4;
                    }
                    return false;
                }
            }
        }
    }
    return true;
}

/* Whether no cell of the piece lies on the board. */
bool pzlBoard::outPiece(pzlPiece* p)
{
    s8 ox;
    s8 oy;
    int size_x;
    int size_y;
    int i;
    int j;

    out_side = 0;
    bool left = true;
    bool right = true;
    bool up = true;
    bool down = true;
    size_x = p->size_x();
    size_y = p->size_y();
    ox = p->ver0_x();
    oy = p->ver0_y();

    FOR_SIZE(i, size_x) {
        FOR_SIZE(j, size_y) {
            if (p->shape(i, j)) {
                int cx = ox + i;
                int cy = oy + j;
                if (!(cellState(cx, cy) & CELL_OUT)) {
                    return false;
                }
                if (cx >= 0) {
                    left = false;
                }
                if (cx <= w - 1) {
                    right = false;
                }
                if (cy >= 0) {
                    up = false;
                }
                if (cy <= h - 1) {
                    down = false;
                }
            }
        }
    }
    if (left) {
        out_side = 1;
    }
    if (right) {
        out_side = 2;
    }
    if (up) {
        out_side = 3;
    }
    if (down) {
        out_side = 4;
    }
    return true;
}

bool pzlBoard::putPiece(pzlPiece* p)
{
    s8 ox;
    s8 oy;
    int size_x;
    int size_y;
    int i;
    int j;

    p->snap();
    size_x = p->size_x();
    size_y = p->size_y();
    ox = p->ver0_x();
    oy = p->ver0_y();

    FOR_SIZE(i, size_x) {
        FOR_SIZE(j, size_y) {
            if (p->shape(i, j)) {
                if (cellState(ox + i, oy + j) & CELL_FILL) {
                    return false;
                }
            }
        }
    }
    for (int no = 0; no < piece_num; no++) {
        if (piece[no] == NULL) {
            piece[no] = p;
            FOR_SIZE(i, size_x) {
                FOR_SIZE(j, size_y) {
                    if (p->shape(i, j)) {
                        s8 cx = ox + i;
                        s8 cy = oy + j;
                        if ((cellState(cx, cy) ^ CELL_FILL) & CELL_FILL) {
                            *cell(cx, cy) |= CELL_FILL;
                        }
                    }
                }
            }
            p->state = 1;
            return true;
        }
    }
    return false;
}

/* The piece below p; none when there is more than one. */
pzlPiece* pzlBoard::lapPiece(pzlPiece* p)
{
    s8 ox;
    s8 oy;
    int size_x;
    int size_y;
    int i;
    int j;
    pzlPiece* lap = NULL;

    p->snap();
    size_x = p->size_x();
    size_y = p->size_y();
    ox = p->ver0_x();
    oy = p->ver0_y();

    FOR_SIZE(i, size_x) {
        FOR_SIZE(j, size_y) {
            if (p->shape(i, j)) {
                s8 cx = ox + i;
                s8 cy = oy + j;
                if (cellState(cx, cy) & CELL_OUT) {
                    return NULL;
                }
                pzlPiece* now = getPiece(cx, cy);
                if (now) {
                    if (lap == NULL) {
                        lap = now;
                    } else if (lap != now) {
                        return NULL;
                    }
                }
            }
        }
    }
    return lap;
}

pzlPiece* pzlBoard::getPiece(s8 cx, s8 cy)
{
    pzlPiece* ret = NULL;

    if ((cellState(cx, cy) ^ CELL_FILL) & CELL_FILL) {
        return NULL;
    }
    for (int i = 0; i < piece_num; i++) {
        if (piece[i]) {
            s8 px = piece[i]->ver0_x();
            s8 py = piece[i]->ver0_y();
            if (piece[i]->shape(cx - px, cy - py)) {
                ret = piece[i];
                break;
            }
        }
    }
    return ret;
}

bool pzlBoard::rmPiece(pzlPiece* p)
{
    s8 ox = p->ver0_x();
    s8 oy = p->ver0_y();
    int size_x = p->size_x();
    int size_y = p->size_y();
    int i;
    int j;

    FOR_SIZE(i, size_x) {
        FOR_SIZE(j, size_y) {
            if (p->shape(i, j)) {
                *cell(ox + i, oy + j) &= ~CELL_FILL;
            }
        }
    }
    for (int no = 0; no < piece_num; no++) {
        if (p == piece[no]) {
            piece[no] = NULL;
            break;
        }
    }
    p->state = 0;
    return true;
}

pzlPiece* pzlBoard::rmPiece(s8 cx, s8 cy)
{
    pzlPiece* p = getPiece(cx, cy);

    if (p) {
        rmPiece(p);
    }
    return p;
}

u8* pzlBoard::cell(s8 cx, s8 cy)
{
    return &cells[cx + cy * w];
}

int pzlBoard::cellState(s8 cx, s8 cy)
{
    if (cx >= w || cx < 0 || cy >= h || cy < 0) {
        if ((cx == -1 || cx == w) && cy >= -1 && cy <= h) {
            return CELL_FRAME | CELL_OUT | CELL_FILL;
        }
        if ((cy == -1 || cy == h) && cx >= -1 && cx <= w) {
            return CELL_FRAME | CELL_OUT | CELL_FILL;
        }
        return CELL_OUT | CELL_FILL;
    }
    return *cell(cx, cy);
}

void pzlBoard::clearState(CELL_STATE state)
{
    for (int i = 0; i < w; i++) {
        for (int j = 0; j < h; j++) {
            *cell(i, j) &= ~state;
        }
    }
}

bool pzlPlayer::init(u32 size)
{
    int chara;

    if (pG->field_0x7eea == 1) {
        chara = 1;
    } else {
        chara = 0;
    }
    u8 width;
    u8 height;

    switch (size) {
    case 3:
        width = 15;
        height = 8;
        break;
    case 2:
        width = 12;
        height = 8;
        break;
    case 1:
        width = 11;
        height = 7;
        break;
    case 0:
    default:
        width = 10;
        height = 6;
        break;
    }

    item_case = new pzlBoard;
    if (item_case == NULL) {
        return false;
    }
    if (!item_case->init(width, height, pieceMax)) {
        delete item_case;
        return false;
    }
    side_board = new pzlBoard;
    if (side_board == NULL) {
        item_case->quit();
        delete item_case;
        return false;
    }
    if (!side_board->init(sideBoardW, sideBoardH, pieceMax)) {
        item_case->quit();
        delete item_case;
        delete side_board;
        return false;
    }
    piece = new pzlPiece[pieceMax];
    if (piece == NULL) {
        item_case->quit();
        delete item_case;
        side_board->quit();
        delete side_board;
        return false;
    }
    piece_num = pieceMax;
    for (int i = 0; i < piece_num; i++) {
        piece[i].flag = 0;
    }

    int i;
    pzlPiece* p;
    int no = 0;
    for (i = 0; i < ItemMgr.item_num; i++) {
        cItem* item = ItemMgr.at(i);
        if (item->isOwner(chara)) {
            p = &piece[no];
            pieceData* data = searchItemPieceData(item->id, piece_info);
            if (data) {
                p->init(data);
                no++;
                p->x = item->x * 0.5f;
                p->y = item->y * 0.5f;
                p->orientation(item->rot);
                p->item = item;
            }
        }
    }
    for (i = 0; i < piece_num; i++) {
        p = &piece[i];
        if (!p->isFree()) {
            (p->item->board ? item_case : side_board)->putPiece(p);
        }
    }
    board = item_case;
    return true;
}

void pzlPlayer::quit()
{
    if (item_case) {
        item_case->quit();
        delete item_case;
    }
    if (side_board) {
        side_board->quit();
        delete side_board;
    }
    if (piece) {
        delete[] piece;
    }
}

INCLUDE_ASM(pieceNum__9pzlPlayer);

pzlPiece* pzlPlayer::piecePtr(int no)
{
    int num = 0;

    for (int i = 0; i < piece_num; i++) {
        if (!piece[i].isFree()) {
            if (num == no) {
                return &piece[i];
            }
            num++;
        }
    }
    return NULL;
}

pzlPiece* pzlPlayer::piecePtr(cItem* item)
{
    for (int i = 0; i < piece_num; i++) {
        if (!piece[i].isFree() && item == piece[i].item) {
            return &piece[i];
        }
    }
    return NULL;
}

/* Writes the places of the pieces into their items. */
void pzlPlayer::save()
{
    for (int i = 0; i < piece_num; i++) {
        pzlPiece* p = &piece[i];
        if (!p->isFree()) {
            cItem* item = p->item;
            item->x = p->x * 2.0f;
            item->y = p->y * 2.0f;
            item->rot = p->dir;
            if (item_case->search(p)) {
                item->board = 1;
            } else if (side_board->search(p)) {
                item->board = 0;
            }
        }
    }
}

bool pzlPlayer::appendExtraPiece(cItem* item)
{
    pzlPiece* p = NULL;

    if (item == NULL) {
        return false;
    }
    pieceData* data = searchItemPieceData(item->id, piece_info);
    if (data == NULL) {
        return false;
    }
    for (int i = 0; i < piece_num; i++) {
        if (piece[i].isFree()) {
            p = &piece[i];
            break;
        }
    }
    if (p == NULL) {
        return false;
    }
    p->init(data);
    p->item = item;
    p->x = 0.0f;
    p->y = 0.0f;
    extra = p;
    return true;
}

bool pzlPlayer::removeExtraPiece()
{
    if (extra->state & 1) {
        if (item_case->search(extra)) {
            if (!item_case->rmPiece(extra)) {
                return false;
            }
        } else if (side_board->search(extra)) {
            if (!side_board->rmPiece(extra)) {
                return false;
            }
        } else {
            return false;
        }
    }
    ItemMgr.erase(extra->item);
    extra->model->push();
    extra->flag = 0;
    hand = NULL;
    extra = NULL;
    return true;
}

void pzlPlayer::inHandExtraPiece()
{
    extra->state = 2;
    hand = extra;
}

void pzlPlayer::giveupExtraPiece()
{
    extra = NULL;
}

INCLUDE_ASM(selPiece__9pzlPlayerP8pzlBoardUi);

pzlPiece* pzlPlayer::ptrPiece(pzlBoard* b)
{
    return b->getPiece(b->cursor_x, b->cursor_y);
}

/* Takes the piece below the cursor into the hand. */
void pzlPlayer::getPiece(pzlBoard* b)
{
    pzlPiece* p = b->rmPiece(b->cursor_x, b->cursor_y);

    if (p) {
        p->state = 2;
        hand_x = p->x;
        hand_y = p->y;
        hand_dir = p->dir;
        hand_board = board;
    }
    hand = p;
}

bool pzlPlayer::putPiece(pzlBoard* b)
{
    if (hand == NULL) {
        return false;
    }
    if (b->putPiece(hand)) {
        b->cursor_x = hand->x;
        b->cursor_y = hand->y;
        hand = NULL;
        return true;
    } else {
        return false;
    }
}

/* Puts the piece in the hand back to where it was. */
bool pzlPlayer::relPiece(pzlBoard*)
{
    if (hand == NULL) {
        return false;
    }
    hand->x = hand_x;
    hand->y = hand_y;
    hand->orientation(hand_dir);
    if (hand_board) {
        if (putPiece(hand_board)) {
            board = hand_board;
            return true;
        } else {
            board = hand_board;
            return false;
        }
    } else {
        return false;
    }
}

/* Puts the piece in the hand down and takes the one below it. */
bool pzlPlayer::chgPiece(pzlBoard* b)
{
    if (hand == NULL) {
        return false;
    }
    pzlPiece* p = b->lapPiece(hand);
    if (p) {
        b->rmPiece(p);
        b->putPiece(hand);
        p->state = 2;
        hand = p;
        hand_x = p->x;
        hand_y = p->y;
        hand_dir = p->dir;
        hand_board = board;
        return true;
    } else {
        return false;
    }
}

/* Combines the item in the hand with the one below it. */
pzlPiece* pzlPlayer::cmbPiece(pzlBoard* b)
{
    bool parts = false;

    if (hand == NULL) {
        return NULL;
    }
    pzlPiece* lap = b->lapPiece(hand);
    if (lap) {
        pzlPiece* p = hand;
        cItem* item = NULL;
        if (extra == lap || extra == p) {
            item = extra->item;
            switch (itemType(item->id)) {
            case ITEM_TYPE_BULLET:
            case ITEM_TYPE_RECOVER:
                break;
            default:
                return NULL;
            }
        }
        if (itemType(lap->item->id) == ITEM_TYPE_PARTS || itemType(p->item->id) == ITEM_TYPE_PARTS) {
            parts = true;
        }
        if (!ItemMgr.combine(lap->item, p->item, 0)) {
            return NULL;
        }
        if (item) {
            giveupExtraPiece();
        }
        if (!p->item->isFree()) {
            if (parts) {
                relPiece(board);
            }
        } else {
            hand = NULL;
        }
        return lap;
    }
    return NULL;
}

INCLUDE_ASM(movePiece__9pzlPlayer);

/* Takes the pieces away whose items are gone. */
void pzlPlayer::rehash()
{
    for (int i = 0; i < piece_num; i++) {
        pzlPiece* p = &piece[i];
        if (!p->isFree() && p->item->flag == 0) {
            if (p->state & 1) {
                if (item_case->search(p)) {
                    item_case->rmPiece(p);
                } else if (side_board->search(p)) {
                    side_board->rmPiece(p);
                }
            }
            p->model->push();
            p->flag = 0;
        }
    }
}

void pzlPlayer::saveCursor()
{
    save_board = board;
    save_x = board->cursor_x;
    save_y = board->cursor_y;
}

void pzlPlayer::loadCursor()
{
    board = save_board;
    board->cursor_x = save_x;
    board->cursor_y = save_y;
}

void pzlPlayer::salvCursor()
{
    if (side_board == board) {
        board = item_case;
        board->cursor_x = 0;
        board->cursor_y = 0;
    }
}

INCLUDE_ASM(PutInCase__FUsUsUi);
