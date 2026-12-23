#include "pzl.h"
#include "global.h"
#include "item.h"
#include "main_mem.h"
#include "model.h"
#include "pad.h"
#include "vu0math.h"

/* How big the pieces are, and which cells of w * h they fill. */
ITEM_PIECE_INFO piece_info[] = {
    { ITEM_MATILDA, { 5, 2, 2.0f, 0.5f, "1111111111" } },
    { ITEM_PUNISHER, { 3, 2, 1.0f, 0.5f, "111111" } },
    { ITEM_PUNISHER_FREE, { 3, 2, 1.0f, 0.5f, "111111" } },
    { ITEM_HANDGUN, { 3, 2, 1.0f, 0.5f, "111111" } },
    { ITEM_RED9, { 4, 2, 1.5f, 0.5f, "11111111" } },
    { ITEM_BLACKTAIL, { 3, 2, 1.0f, 0.5f, "111111" } },
    { ITEM_BROKEN_BUTTERFLY, { 4, 2, 1.5f, 0.5f, "11111111" } },
    { ITEM_KILLER7, { 4, 2, 1.5f, 0.5f, "11111111" } },
    { ITEM_SHOTGUN, { 8, 2, 3.5f, 0.5f, "1111111111111111" } },
    { ITEM_STRIKER, { 5, 2, 2.0f, 0.5f, "1111111111" } },
    { ITEM_RIFLE, { 9, 1, 4.0f, 0.0f, "111111111" } },
    { ITEM_RIFLE_SEMI_AUTO, { 7, 2, 3.0f, 0.5f, "11111111111111" } },
    { ITEM_TMP, { 3, 2, 1.0f, 0.5f, "111111" } },
    { ITEM_CHICAGO_TYPEWRITER, { 7, 3, 3.0f, 1.0f, "111111111111111111111" } },
    { ITEM_ROCKET_LAUNCHER, { 8, 2, 3.5f, 0.5f, "1111111111111111" } },
    { ITEM_MINE_THROWER, { 5, 2, 2.0f, 0.5f, "1111111111" } },
    { ITEM_HANDCANNON, { 4, 2, 1.5f, 0.5f, "11111111" } },
    { ITEM_COMBAT_KNIFE, { 1, 3, 0.0f, 1.0f, "111" } },
    { ITEM_RIOT_GUN, { 8, 2, 3.5f, 0.5f, "1111111111111111" } },
    { ITEM_ROCKET_LAUNCHER_SPECIAL, { 8, 2, 3.5f, 0.5f, "1111111111111111" } },
    { ITEM_INFINITE_LAUNCHER, { 8, 2, 3.5f, 0.5f, "1111111111111111" } },
    { ITEM_CUSTOM_TMP, { 4, 2, 1.5f, 0.5f, "11111111" } },
    { ITEM_KRAUSERS_BOW, { 7, 3, 3.0f, 1.0f, "111111111111111111111" } },
    { ITEM_HANDGUN_AMMO, { 2, 1, 0.5f, 0.0f, "11" } },
    { ITEM_TMP_AMMO, { 2, 1, 0.5f, 0.0f, "11" } },
    { ITEM_SHOTGUN_SHELLS, { 2, 1, 0.5f, 0.0f, "11" } },
    { ITEM_RIFLE_AMMO, { 2, 1, 0.5f, 0.0f, "11" } },
    { ITEM_CHICAGO_TYPEWRITER_AMMO, { 2, 1, 0.5f, 0.0f, "11" } },
    { ITEM_HANDCANNON_AMMO, { 2, 1, 0.5f, 0.0f, "11" } },
    { ITEM_MAGNUM_AMMO, { 2, 1, 0.5f, 0.0f, "11" } },
    { ITEM_MINE_DARTS, { 2, 1, 0.5f, 0.0f, "11" } },
    { ITEM_ARROWS, { 4, 1, 1.5f, 0.0f, "1111" } },
    { ITEM_PARTS_HANDGUN_SILENCER, { 2, 1, 0.5f, 0.0f, "11" } },
    { ITEM_PARTS_RED9_STOCK, { 3, 1, 1.0f, 0.0f, "111" } },
    { ITEM_PARTS_TMP_STOCK, { 2, 2, 0.5f, 0.5f, "1111" } },
    { ITEM_PARTS_RIFLE_SCOPE, { 3, 1, 1.0f, 0.0f, "111" } },
    { ITEM_PARTS_SEMI_AUTO_SCOPE, { 3, 1, 1.0f, 0.0f, "111" } },
    { ITEM_PARTS_MINE_SCOPE, { 2, 2, 0.5f, 0.5f, "1111" } },
    { ITEM_PARTS_INFRARED_SCOPE, { 3, 1, 1.0f, 0.0f, "111" } },
    { ITEM_HAND_GRENADE, { 1, 2, 0.0f, 0.5f, "11" } },
    { ITEM_INCENDIARY_GRENADE, { 1, 2, 0.0f, 0.5f, "11" } },
    { ITEM_FLASH_GRENADE, { 1, 2, 0.0f, 0.5f, "11" } },
    { ITEM_FIRST_AID_SPRAY, { 1, 2, 0.0f, 0.5f, "11" } },
    { ITEM_CHICKEN_EGG, { 1, 1, 0.0f, 0.0f, "1" } },
    { ITEM_BROWN_CHICKEN_EGG, { 1, 1, 0.0f, 0.0f, "1" } },
    { ITEM_GOLD_CHICKEN_EGG, { 1, 1, 0.0f, 0.0f, "1" } },
    { ITEM_BLACK_BASS, { 1, 3, 0.0f, 1.0f, "111" } },
    { ITEM_BLACK_BASS_L, { 2, 6, 0.5f, 2.5f, "111111111111" } },
    { ITEM_GREEN_HERB, { 1, 2, 0.0f, 0.5f, "11" } },
    { ITEM_RED_HERB, { 1, 2, 0.0f, 0.5f, "11" } },
    { ITEM_YELLOW_HERB, { 1, 2, 0.0f, 0.5f, "11" } },
    { ITEM_MIXED_HERBS_GR, { 1, 2, 0.0f, 0.5f, "11" } },
    { ITEM_MIXED_HERBS_GY, { 1, 2, 0.0f, 0.5f, "11" } },
    { ITEM_MIXED_HERBS_RY, { 1, 2, 0.0f, 0.5f, "11" } },
    { ITEM_GREEN_HERB_X2, { 1, 2, 0.0f, 0.5f, "11" } },
    { ITEM_GREEN_HERB_X3, { 1, 2, 0.0f, 0.5f, "11" } },
    { ITEM_MIXED_HERBS_GRY, { 1, 2, 0.0f, 0.5f, "11" } },
    { ITEM_PLAGA_SAMPLE, { 1, 2, 0.0f, 0.5f, "11" } },
    { ITEM_PRL_412, { 7, 3, 3.0f, 1.0f, "111111111111111111111" } },
    { ITEM_BOWGUN, { 5, 3, 2.0f, 1.0f, "111111111111111" } },
    { ITEM_BOWGUN_BOLTS, { 4, 1, 1.5f, 0.0f, "1111" } },
    { ITEM_SHOTGUN_ADA, { 6, 2, 2.5f, 0.5f, "111111111111" } },
    { ITEM_CHICAGO_TYPEWRITER_ADA, { 7, 3, 3.0f, 1.0f, "111111111111111111111" } },
    { ITEM_PARTS_PRL_412, { 2, 2, 0.5f, 0.5f, "1111" } },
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
    if (pG->pl_type == 0 && pG->pl_costume == 4) {
        if (id == ITEM_CHICAGO_TYPEWRITER) {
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

/* How far the piece goes from its first cell; less than 0: to the left, or up. */
s8 pzlPiece::size_x()
{
    s8 size;

    if (data == NULL) {
        return 0;
    }
    switch (dir) {
    case 0:
    case 6:
        size = data->w;
        break;
    case 1:
    case 5:
        size = data->h * -1;
        break;
    case 2:
    case 4:
        size = data->w * -1;
        break;
    case 3:
    case 7:
        size = data->h;
        break;
    default:
        size = 0;
        break;
    }
    return size;
}

s8 pzlPiece::size_y()
{
    s8 size;

    if (data == NULL) {
        return 0;
    }
    switch (dir) {
    case 0:
    case 4:
        size = data->h;
        break;
    case 1:
    case 7:
        size = data->w;
        break;
    case 2:
    case 6:
        size = data->h * -1;
        break;
    case 3:
    case 5:
        size = data->w * -1;
        break;
    default:
        size = 0;
        break;
    }
    return size;
}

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

    if (pG->pl_type == 1) {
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

int pzlPlayer::pieceNum()
{
    int num = 0;

    for (int i = 0; i < piece_num; i++) {
        if (!piece[i].isFree()) {
            num++;
        }
    }
    return num;
}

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

/* Moves the cursor to the next piece. 0 = no further, 1 to 4 = it leaves the board
   above, below, on the left, on the right, 5 = it is on another cell. stop: it leaves only when the key was pressed anew. */
int pzlPlayer::selPiece(pzlBoard* b, u32 stop)
{
    int ret = Key.rep & 0xF000000 ? 5 : 0;
    pzlPiece* p;
    pzlPiece* now;
    s8 add;

    add = Key.rep & 0x8000000 ? -1 : 0;
    if (Key.rep & 0x4000000) {
        add = 1;
    }
    if (add) {
        s8 old = b->cursor_x;
        p = b->getPiece(b->cursor_x, b->cursor_y);
        for (;;) {
            b->cursor_x += add;
            if (p == NULL) {
                if (b->cursor_x < 0 || b->cursor_x > b->w - 1) {
                    if (b->cursor_x <= -1) {
                        ret = 3;
                    }
                    if (b->cursor_x > b->w - 1) {
                        ret = 4;
                    }
                    b->cursor_x = old;
                }
                break;
            }
            now = b->getPiece(b->cursor_x, b->cursor_y);
            if (now) {
                if (now->item != p->item) {
                    break;
                }
            } else {
                if (b->cursor_x < 0 || b->cursor_x > b->w - 1) {
                    if (b->cursor_x <= -1) {
                        ret = 3;
                    }
                    if (b->cursor_x > b->w - 1) {
                        ret = 4;
                    }
                    b->cursor_x = old;
                }
                break;
            }
        }
    }

    add = Key.rep & 0x1000000 ? -1 : 0;
    if (Key.rep & 0x2000000) {
        add = 1;
    }
    if (add) {
        s8 old = b->cursor_y;
        p = b->getPiece(b->cursor_x, b->cursor_y);
        for (;;) {
            b->cursor_y += add;
            if (p == NULL) {
                if (b->cursor_y < 0 || b->cursor_y > b->h - 1) {
                    ret = 0;
                    if (!stop || Key.trg & 0x3000000) {
                        if (b->cursor_y <= -1) {
                            ret = 1;
                        }
                        if (b->cursor_y > b->h - 1) {
                            ret = 2;
                        }
                    }
                    b->cursor_y = old;
                }
                break;
            }
            now = b->getPiece(b->cursor_x, b->cursor_y);
            if (now) {
                if (now->item != p->item) {
                    break;
                }
            } else {
                if (b->cursor_y < 0 || b->cursor_y > b->h - 1) {
                    ret = 0;
                    if (!stop || Key.trg & 0x3000000) {
                        if (b->cursor_y <= -1) {
                            ret = 1;
                        }
                        if (b->cursor_y > b->h - 1) {
                            ret = 2;
                        }
                    }
                    b->cursor_y = old;
                }
                break;
            }
        }
    }
    return ret;
}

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

/* Moves and turns the piece in the hand with the keys. 0 = nothing, 1 = it was moved, 2 = it was turned. */
int pzlPlayer::movePiece()
{
    JOY* joy = &Joy[0];
    pzlPiece* p = hand;
    int ret = 0;
    int side = 0;
    int dir;
    int max;

    if (ABSF(p->size_y()) > board->h + 2) {
        p->rotate(pzlPiece::ROTATE_R);
    }
    if (!board->ckInsideWall(p)) {
        side = board->wall_side;
    }

    if (Key.rep & 0x8000000) {
        if ((int)p->ver0_y() != p->ver0_y()) {
            p->y -= 0.5f;
        }
        if ((int)p->ver0_x() != p->ver0_x()) {
            p->x -= 0.5f;
        } else {
            p->x -= 1.0f;
        }
        ret = 1;
    } else if (Key.rep & 0x4000000) {
        if ((int)p->ver0_y() != p->ver0_y()) {
            p->y += 0.5f;
        }
        if ((int)p->ver0_x() != p->ver0_x()) {
            p->x += 0.5f;
        } else {
            p->x += 1.0f;
        }
        ret = 1;
    } else if (Key.rep & 0x1000000) {
        if ((int)p->ver0_x() != p->ver0_x()) {
            p->x -= 0.5f;
        }
        if ((int)p->ver0_y() != p->ver0_y()) {
            p->y -= 0.5f;
        } else {
            p->y -= 1.0f;
        }
        ret = 1;
    } else if (Key.rep & 0x2000000) {
        if ((int)p->ver0_x() != p->ver0_x()) {
            p->x += 0.5f;
        }
        if ((int)p->ver0_y() != p->ver0_y()) {
            p->y += 0.5f;
        } else {
            p->y += 1.0f;
        }
        ret = 1;
    } else if (joy->trg & 0x20) {
        p->rotate(pzlPiece::ROTATE_R);
        if (ABSF(p->size_y()) > board->h + 2) {
            p->rotate(pzlPiece::ROTATE_R);
        }
        ret = 2;
        goto cursor;
    } else if (joy->trg & 0x40) {
        p->rotate(pzlPiece::ROTATE_L);
        if (ABSF(p->size_y()) > board->h + 2) {
            p->rotate(pzlPiece::ROTATE_L);
        }
        ret = 2;
        goto cursor;
    } else if (joy->trg & 0xC00000) {
        p->mirror(pzlPiece::MIRROR_Y);
        ret = 2;
        goto cursor;
    } else if (joy->trg & 0x300000) {
        p->mirror(pzlPiece::MIRROR_X);
        ret = 2;
        goto cursor;
    }

    if (Key.rep & 0xF000000) {
        bool out;
        bool wall;
        if (board->outPiece(p) == true) {
            out = true;
        } else {
            out = false;
        }
        if (!board->ckInsideWall(p)) {
            wall = true;
        } else {
            wall = false;
        }
        if (out || wall) {
            dir = 0;
            if (wall) {
                switch (board->wall_side) {
                case 1:
                    dir = 1;
                    break;
                case 2:
                    dir = 2;
                    break;
                case 3:
                    dir = 3;
                    break;
                case 4:
                    dir = 4;
                    break;
                case 0:
                    dir = 0;
                    break;
                }
            } else if (out) {
                switch (board->out_side) {
                case 1:
                    dir = 1;
                    break;
                case 2:
                    dir = 2;
                    break;
                case 3:
                    dir = 3;
                    break;
                case 4:
                    dir = 4;
                    break;
                case 0:
                    dir = 0;
                    break;
                }
            }
            if (dir == 1 || dir == 2) {
                int cell;
                pzlBoard* first = item_case;
                float y = 0.0f;
                if (board == first) {
                    board = side_board;
                    y = p->y - -2.0f;
                } else if (board == side_board) {
                    board = item_case;
                    y = p->y + -2.0f;
                }
                p->y = y;
                if (ABSF(p->size_y()) > board->h + 2) {
                    p->rotate(pzlPiece::ROTATE_L);
                    p->snap();
                }
                if (dir == 1) {
                    cell = board->w;
                    if (p->size_x() > 0) {
                        cell -= (int)(ABSF(p->size_x()) - 1.0f);
                    }
                } else {
                    cell = -1;
                    if (p->size_x() < 0) {
                        cell += (int)(ABSF(p->size_x()) - 1.0f);
                    }
                }
                p->x = cell + p->ofs_x;
                if (p->size_y() < 0) {
                    if (p->ver0_y() > board->h) {
                        p->y = board->h + p->ofs_y;
                    }
                    if (p->ver0_y() + (p->size_y() + 1) < -1.0f) {
                        p->y = ((int)(ABSF(p->size_y()) - 1.0f) - 1) + p->ofs_y;
                    }
                } else {
                    float last = p->ver0_y() + (p->size_y() - 1);
                    int h = board->h;
                    if (last > h) {
                        int size = p->size_y();
                        max = h + 1;
                        p->y = (max - size) + p->ofs_y;
                    }
                    if (p->ver0_y() < -1.0f) {
                        p->y = p->ofs_y + -1.0f;
                    }
                }
                if (board->outPiece(p) == true) {
                    if (ABSF(p->size_x()) == 1.0f && ABSF(p->size_y()) == 1.0f) {
                        switch (dir) {
                        case 1:
                            p->x -= 1.0f;
                            break;
                        case 2:
                            p->x += 1.0f;
                            break;
                        }
                    }
                    if (ABSF(p->size_y()) == 1.0f && board->outPiece(p) == true) {
                        int size = board->h;
                        s8 cells = size;
                        int sign = p->y < cells / 2 ? 1 : -1;
                        float add = sign;
                        do {
                            p->y += add;
                        } while (board->outPiece(p) == true);
                    }
                    if (ABSF(p->size_x()) == 1.0f && board->outPiece(p) == true) {
                        int size = board->w;
                        s8 cells = size;
                        int sign = p->x < cells / 2 ? 1 : -1;
                        float add = sign;
                        do {
                            p->x += add;
                        } while (board->outPiece(p) == true);
                    }
                }
            } else {
                if (ABSF(p->size_y()) == 1.0f) {
                    if (dir == 3) {
                        do {
                            p->y += 1.0f;
                        } while (!board->outPiece(p));
                        p->y -= 1.0f;
                    } else {
                        do {
                            p->y -= 1.0f;
                        } while (!board->outPiece(p));
                        p->y += 1.0f;
                    }
                } else if (side) {
                    if (dir == 3) {
                        do {
                            p->y += 1.0f;
                        } while (!board->ckInsideWall(p));
                    } else {
                        do {
                            p->y -= 1.0f;
                        } while (!board->ckInsideWall(p));
                    }
                } else {
                    if (dir == 3) {
                        do {
                            p->y += 1.0f;
                        } while (board->ckInsideWall(p) == true);
                        p->y -= 1.0f;
                    } else {
                        do {
                            p->y -= 1.0f;
                        } while (board->ckInsideWall(p) == true);
                        p->y += 1.0f;
                    }
                }
            }
        }
    }

cursor:
    board->cursor_x = p->x + 0.5f;
    board->cursor_y = p->y + 0.5f;
    if (board->cursor_x < 0) {
        board->cursor_x = 0;
    }
    max = board->w - 1;
    if (board->cursor_x > max) {
        board->cursor_x = max;
    }
    if (board->cursor_y < 0) {
        board->cursor_y = 0;
    }
    max = board->h - 1;
    if (board->cursor_y > max) {
        board->cursor_y = max;
    }
    return ret;
}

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

int PutInCase(u16 id, u16 num, u32 size)
{
    int ret = 0;
    cItem item;
    ITEM_INFO info;
    int one = 1; /* FAKE: one variable for the number 1 and, at the end, for the address of the new item */
    u16 max;

    itemInfo(id, &info);
    if (info.type == one || info.type == ITEM_TYPE_PARTS) {
        if (num == 0) {
            num = 1;
        }
        max = 1;
    } else {
        if (num == 0) {
            num = info.num;
        }
        max = info.num_max;
    }
    if (num > max) {
        num = max;
    }

    ItemMgr.ordering(id);
    int space = 0;
    for (int i = 0; i < ItemMgr.order_num; i++) {
        space += max - ItemMgr.order[i].item->num;
    }
    if (space >= num) {
        u16 rest = num;
        for (int i = 0; i < ItemMgr.order_num; i++) {
            cItem* item = ItemMgr.order[i].item;
            u16 add = max - item->num;
            if (add >= rest) {
                item->num += rest;
                break;
            }
            item->num = max;
            rest -= add;
        }
        return 1;
    }

    pzlPlayer* pl = new pzlPlayer;
    if (pl == NULL) {
        return 0;
    }
    if (!pl->init(size)) {
        delete pl;
        return 0;
    }

    ItemMgr.construct(&item, id);
    item.flag |= 1;
    item.num = num;
    pl->appendExtraPiece(&item);
    pl->inHandExtraPiece();

    pzlPiece* p = pl->extra;
    int w = pl->item_case->w;
    int h = pl->item_case->h;
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            p->x = x + p->ofs_x;
            p->y = y + p->ofs_y;
            if (pl->putPiece(pl->item_case)) {
                ret = 1;
                goto end;
            }
        }
    }
    p->orientation(1);
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            p->x = x + p->ofs_x;
            p->y = y + p->ofs_y;
            if (pl->putPiece(pl->item_case)) {
                ret = 1;
                goto end;
            }
        }
    }
end:
    pl->save();
    if (ret) {
        ItemMgr.ordering(id);
        u16 rest = num;
        for (int i = 0; i < ItemMgr.order_num; i++) {
            cItem* now = ItemMgr.order[i].item;
            u16 add = max - now->num;
            now->num = max;
            rest -= add;
        }
        ItemMgr.get(id, rest);
        one = (int)ItemMgr.get_item;
        if (one) {
            cItem* now = (cItem*)one;
            now->x = item.x;
            now->y = item.y;
            now->rot = item.rot;
            now->board = item.board;
        }
    }
    pl->quit();
    delete pl;
    return ret;
}
