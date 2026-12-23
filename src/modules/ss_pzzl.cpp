#include "cockpit.h"
#include "dvd.h"
#include "em.h"
#include "examine.h"
#include "fade.h"
#include "fade_white.h"
#include "global.h"
#include "id_sys.h"
#include "id_tex.h"
#include "include_asm.h"
#include "item.h"
#include "libc.h"
#include "light.h"
#include "main.h"
#include "map_obj.h"
#include "math.h"
#include "mes.h"
#include "model.h"
#include "pad.h"
#include "player.h"
#include "ps2mtx.h"
#include "ps2otw.h"
#include "ps2snd.h"
#include "pzl.h"
#include "ss_lib.h"
#include "ss_main.h"
#include "ss_model.h"
#include "ss_pzzl.h"
#include "sscrn.h"
#include "vu0math.h"

#define SOURCE_FILE "D:/ps2/Bio4/Prog/ss_pzzl.cpp"

/* The pictures of the screen: classes of IdSub. */
enum {
    ID_CASE = 1,
    ID_MESSAGE = 3,
    ID_MARK = 4,
    ID_SIDE = 0x10,
    ID_MENU = 0x14,
    ID_COMMAND_L = 0x1C,
    ID_COMMAND_R = 0x1D,
    ID_NAME = 0x1E,
    ID_NUM = 0x40
};

#define PIECE_NUM_MAX 62

int g_case_y_scrn_ofs = -12;
float g_case_z_wrld_ofs = -300.0f;

/* The frame around the cell with the cursor */
static u16 cursor_ot = 8;
static u16 cursor_prio = 0;
static u32 cursor_color = 0xC0C080FF;
static int cursor_width = 10;

/* The lines of the case and of the board beside it */
static u16 grid_ot = 6;
static u16 grid_prio = 0;
static u16 side_grid_ot = 8;
static u16 side_grid_prio = 0;
static u32 grid_color = 0x606060FF;
static u32 side_grid_color = 0x909090FF;

/* The corners of a piece */
static u16 corner_ot = 6;
static u16 corner_prio = 0;
static u32 corner_color = 0xE0B0A0FF;
static int corner_width = 12;
static float corner_length = 40.0f;

/* The field behind a piece: with the cursor, of the item that is combined, of the weapon in the hand, in the hand */
static u16 select_ot = 6;
static u16 select_prio = 0;
static int select_z = 0;
static u32 select_blend = 2;
static u16 combine_ot = 8;
static u16 combine_prio = 0;
static int combine_z = 0;
static u16 equip_ot = 8;
static u16 equip_prio = 0;
static int equip_z = 0;
static u16 hand_ot = 8;
static u16 hand_prio = 0;
static u32 hand_color = 0x30503080;
static int hand_z = 0;

static float hand_height = 30.0f; /* how far the piece in the hand stands in front of the others */
static Vec case_ang = { -0.57f, 0.0f, 0.0f };

itemPiece* g_p_Item_piece;

/* What is drawn for a piece: its corners, or a field behind it */
enum { FIELD_CORNER, FIELD_SELECT, FIELD_COMBINE, FIELD_EQUIP, FIELD_HAND };

/* What the player does with a piece */
enum {
    COMMAND_EQUIP,
    COMMAND_RELOAD,
    COMMAND_COMBINE,
    COMMAND_REMOVE,
    COMMAND_USE,
    COMMAND_EXAMINE,
    COMMAND_DUMP
};

#define COMMAND_TYPE_NUM 10
#define CONFIRM_NUM 11

/* Which corner of a piece */
enum { CORNER_RU, CORNER_RD, CORNER_LU, CORNER_LD };

static void cursorVtxInit(SUB_SCREEN*, Vec*);
static void cursorCellDisp(SUB_SCREEN*, pzlBoard*, int, int, Vec*, bool);
static bool worldToScreen(Vec* world, Vec* scrn);
static void modelFieldDisp(cModel* model, u32 color, u8 type);
static void pieceCorner(pzlPiece* piece, Vec* corner, u32 type);
static void caseFrameOut(SUB_SCREEN*);
static int caseFrameOutMove(SUB_SCREEN*);
static void caseFrameIn(SUB_SCREEN* wk);
static int commandType(cItem*);
static void commandUnit(u8, ID_UNIT**, s8*, int);

static void zbufferClear(SUB_SCREEN* wk)
{
    static int z;
    OTW otw;

    otw.Append(&z, (void (*)(void*))clearZbuffer, (OT_TYPE)8, 2);
}

static u32 rgba(u8 r, u8 g, u8 b, u8 a)
{
    return (r << 24) | (g << 16) | (b << 8) | a;
}

/* The board beside the case goes away when nothing lies there. */
static bool sideBoardEnd(SUB_SCREEN* wk)
{
    if (wk->field_0x330->side_board->getPieceNum() == 0) {
        Cckpt.life_meter.frameIn();
        IdSub.unitPtr(0, (ID_CLASS)2)->field_0xb2 &= 0xF0;
        tempSpaceDisp(false);
        idMainMenuFade(wk, true);
        return true;
    }
    return false;
}

/* The marks of the weapon in the hand and of its parts */
void pzzlEquipDisp(SUB_SCREEN* wk, bool disp)
{
    pzlPlayer* player = wk->field_0x330;
    ID_UNIT* mark[3];
    ID_UNIT* mark2[3];
    Vec scrn[4];
    Vec world[4];
    pzlPiece* piece;

    mark[0] = IdSub.unitPtr(0x30, (ID_CLASS)ID_MARK);
    mark2[0] = IdSub.unitPtr(0x31, (ID_CLASS)ID_MARK);
    mark2[0]->field_0x00 &= ~8;
    mark[1] = IdSub.unitPtr(0x40, (ID_CLASS)ID_MARK);
    mark2[1] = IdSub.unitPtr(0x41, (ID_CLASS)ID_MARK);
    mark2[1]->field_0x00 &= ~8;
    mark[2] = IdSub.unitPtr(0x50, (ID_CLASS)ID_MARK);
    mark2[2] = IdSub.unitPtr(0x51, (ID_CLASS)ID_MARK);
    mark2[2]->field_0x00 &= ~8;

    switch (itemType(ItemMgr.weapon_id)) {
    case ITEM_TYPE_WEAPON:
        piece = player->piecePtr(ItemMgr.equip);
        break;
    case ITEM_TYPE_GRENADE:
    case ITEM_TYPE_RECOVER:
        if (ItemMgr.num(ItemMgr.equip) && ItemMgr.weapon_id == ItemMgr.equip->id) {
            piece = player->piecePtr(ItemMgr.equip);
        } else {
            piece = player->piecePtr(ItemMgr.minimumSearch(ItemMgr.weapon_id));
        }
        break;
    default:
        piece = NULL;
        break;
    }

    if (disp && piece) {
        if (piece == player->hand) {
            mark[0]->field_0x00 &= ~8;
        } else {
            pieceCorner(piece, world, CORNER_LU);
            worldToScreen(world, scrn);
            mark[0]->field_0x00 |= 8;
            mark[0]->field_0xc0 = scrn[0];
            modelFieldDisp(piece->model, rgba(mark[0]->field_0x130, mark[0]->field_0x131, mark[0]->field_0x132, 0x20),
                FIELD_EQUIP);
        }
        mark[1]->field_0x00 &= ~8;
        mark[2]->field_0x00 &= ~8;
        for (int i = 0; i < 2; i++) {
            cItem* parts = ItemMgr.weaponParts(ItemMgr.equip, i);

            if (parts == NULL) {
                break;
            }
            pzlPiece* parts_piece = player->piecePtr(parts);
            if (parts_piece != player->hand) {
                pieceCorner(parts_piece, world, CORNER_LU);
                worldToScreen(world, scrn);
                mark[i + 1]->field_0x00 |= 8;
                mark[i + 1]->field_0xc0 = scrn[0];
                modelFieldDisp(parts_piece->model,
                    rgba(mark[i + 1]->field_0x130, mark[i + 1]->field_0x131, mark[i + 1]->field_0x132, 0x20),
                    FIELD_EQUIP);
            }
        }
    } else {
        mark[0]->field_0x00 &= ~8;
        mark2[0]->field_0x00 &= ~8;
        mark[1]->field_0x00 &= ~8;
        mark2[1]->field_0x00 &= ~8;
        mark[2]->field_0x00 &= ~8;
        mark2[2]->field_0x00 &= ~8;
    }
}

/* What lies under the cursor */
void pzzlCursorDisp(SUB_SCREEN* wk, bool disp)
{
    Vec vtx[4];
    ID_UNIT* cursor = IdSub.unitPtr(0x20, (ID_CLASS)ID_MARK);
    ID_UNIT* cursor2 = IdSub.unitPtr(0x21, (ID_CLASS)ID_MARK);
    ID_UNIT* combine = IdSub.unitPtr(0x22, (ID_CLASS)ID_MARK);
    int x = wk->field_0x330->board->cursor_x;
    int y = wk->field_0x330->board->cursor_y;
    pzlPiece* piece;
    u32 color;

    cursor->field_0x00 &= ~8;
    cursor2->field_0x00 &= ~8;
    combine->field_0x00 &= ~8;
    if (disp == false) {
        wk->field_0x2d8 = 0;
        return;
    }
    cursorVtxInit(wk, vtx);
    cursorCellDisp(wk, wk->field_0x330->board, x, y, vtx, false);
    switch (wk->field_0x2d7) {
    case 1:
        if (wk->field_0x2d8 & 3) {
            IdSub.setTime(cursor, 0);
        }
        pzzlEquipDisp(wk, true);
        cursorVtxInit(wk, vtx);
        cursorCellDisp(wk, wk->field_0x330->board, x, y, vtx, true);
        color = rgba((int)cursor->field_0x138, (int)cursor->field_0x13c, (int)cursor->field_0x140,
            (int)cursor->field_0x144);
        piece = wk->field_0x330->ptrPiece(wk->field_0x330->board);
        if (piece) {
            modelFieldDisp(piece->model, color, FIELD_SELECT);
        }
        break;
    case 2:
        if (wk->field_0x2d8 & 3) {
            IdSub.setTime(cursor2, 0);
        }
        if (wk->field_0x2d8 & 2) {
            IdSub.setTime(combine, 0);
        }
        pzzlEquipDisp(wk, true);
        cursorVtxInit(wk, vtx);
        cursorCellDisp(wk, wk->field_0x330->board, x, y, vtx, true);
        color = rgba((int)cursor2->field_0x138, (int)cursor2->field_0x13c, (int)cursor2->field_0x140,
            (int)cursor2->field_0x144);
        piece = wk->field_0x330->ptrPiece(wk->field_0x330->board);
        if (piece) {
            modelFieldDisp(piece->model, color, FIELD_SELECT);
        }
        color = rgba((int)combine->field_0x138, (int)combine->field_0x13c, (int)combine->field_0x140,
            (int)combine->field_0x144);
        if (g_p_Item_piece) {
            modelFieldDisp(g_p_Item_piece->model, color, FIELD_COMBINE);
        }
        break;
    default:
        cursor->field_0x00 &= ~8;
        cursor2->field_0x00 &= ~8;
        combine->field_0x00 &= ~8;
        pzzlEquipDisp(wk, true);
        cursorVtxInit(wk, vtx);
        cursorCellDisp(wk, wk->field_0x330->board, x, y, vtx, false);
        break;
    }
    wk->field_0x2d8 = 0;
    drawGridLine(wk);
}

static void cursorVtxInit(SUB_SCREEN* wk, Vec* vtx)
{
    wk->field_0x330->item_case->clearState((pzlBoard::CELL_STATE)0x80);
    wk->field_0x330->side_board->clearState((pzlBoard::CELL_STATE)0x80);
    memset(vtx, 0, sizeof(Vec) * 4);
    vtx[0].x = 1000.0f;
    vtx[0].y = -1000.0f;
    vtx[1].x = -1000.0f;
    vtx[1].y = -1000.0f;
    vtx[2].x = -1000.0f;
    vtx[2].y = 1000.0f;
    vtx[3].x = 1000.0f;
    vtx[3].y = 1000.0f;
}

/* A frame around the item in a cell */
static void cursorCellDisp(SUB_SCREEN* wk, pzlBoard* board, int x, int y, Vec* vtx, bool disp)
{
    static Vec frame[4];
    Mtx mtx;
    float size;
    float left, right, up, down;
    pzlPiece* piece;
    cItem* item;

    mtx = board->mtx;
    size = pzlBoard::m_grid_size;
    if (board->cellState(x, y) & 0x82) {
        return;
    }
    *board->cell(x, y) |= 0x80;
    piece = board->getPiece(x, y);
    item = NULL;
    if (piece) {
        item = piece->item;
    }
    down = y;
    while (true) {
        piece = board->getPiece(x, (int)down);
        if (piece && item == piece->item) {
            down += 1.0f;
        } else {
            break;
        }
    }
    up = y;
    while (true) {
        piece = board->getPiece(x, (int)up);
        if (piece && item == piece->item) {
            up -= 1.0f;
        } else {
            up += 1.0f;
            break;
        }
    }
    left = x;
    while (true) {
        piece = board->getPiece((int)left, y);
        if (piece && item == piece->item) {
            left -= 1.0f;
        } else {
            left += 1.0f;
            break;
        }
    }
    right = x;
    while (true) {
        piece = board->getPiece((int)right, y);
        if (piece && item == piece->item) {
            right += 1.0f;
        } else {
            break;
        }
    }
    frame[0].x = left;
    frame[0].y = down;
    frame[0].z = 0.0f;
    frame[1].x = right;
    frame[1].y = down;
    frame[1].z = 0.0f;
    frame[2].x = right;
    frame[2].y = up;
    frame[2].z = 0.0f;
    frame[3].x = left;
    frame[3].y = up;
    frame[3].z = 0.0f;
    for (int i = 0; i < 4; i++) {
        frame[i].x = size * frame[i].x;
        frame[i].y = -size * frame[i].y;
        PSMTXMultVec(mtx, &frame[i], &frame[i]);
    }
    if (disp) {
        for (int i = 0; i < 4; i++) {
            ss_Draw_line3d(frame[i], frame[(i + 1) % 4], cursor_color, cursor_width, 0, 0, cursor_ot, cursor_prio);
        }
    }
}

/* The lines between the cells of the boards */
void drawGridLine(SUB_SCREEN* wk)
{
    float size = pzlBoard::m_grid_size;
    Mtx mtx;
    Vec start;
    Vec end;
    Vec p;
    Vec q;
    int w, h;
    u32 color;
    u16 ot, prio;

    mtx = wk->field_0x330->item_case->mtx;
    w = wk->field_0x330->item_case->w;
    h = wk->field_0x330->item_case->h;
    color = grid_color;
    ot = grid_ot;
    prio = grid_prio;
    start.x = 0.0f;
    start.y = 0.0f;
    start.z = 0.0f;
    end = start;
    end.y -= h * size;
    for (int x = 0; x <= w; x++) {
        PSMTXMultVec(mtx, &start, &p);
        PSMTXMultVec(mtx, &end, &q);
        ss_Draw_line3d(p, q, color, 6, 0, 1, ot, prio);
        start.x += size;
        end.x += size;
    }
    start.x = 0.0f;
    start.y = 0.0f;
    start.z = 0.0f;
    end = start;
    end.x += w * size;
    for (int y = 0; y <= h; y++) {
        PSMTXMultVec(mtx, &start, &p);
        PSMTXMultVec(mtx, &end, &q);
        ss_Draw_line3d(p, q, color, 6, 0, 1, ot, prio);
        start.y -= size;
        end.y -= size;
    }

    mtx = wk->field_0x330->side_board->mtx;
    w = wk->field_0x330->side_board->w;
    h = wk->field_0x330->side_board->h;
    color = side_grid_color;
    ot = side_grid_ot;
    prio = side_grid_prio;
    start.x = 0.0f;
    start.y = 0.0f;
    start.z = 0.0f;
    end = start;
    end.y -= h * size;
    for (int x = 0; x <= w; x++) {
        PSMTXMultVec(mtx, &start, &p);
        PSMTXMultVec(mtx, &end, &q);
        ss_Draw_line3d(p, q, color, 6, 0, 1, ot, prio);
        start.x += size;
        end.x += size;
    }
    start.x = 0.0f;
    start.y = 0.0f;
    start.z = 0.0f;
    end = start;
    end.x += w * size;
    for (int y = 0; y <= h; y++) {
        PSMTXMultVec(mtx, &start, &p);
        PSMTXMultVec(mtx, &end, &q);
        ss_Draw_line3d(p, q, color, 6, 0, 1, ot, prio);
        start.y -= size;
        end.y -= size;
    }
}

void puzzleCameraInit(SUB_SCREEN* wk, CAMERA* camera)
{
    sscrnCameraInit(wk, camera);
}

/* Where a point of the world is on the screen; false = in front of the camera's near plane */
static bool worldToScreen(Vec* world, Vec* scrn)
{
    Mtx view;
    float ang;
    float h;
    float x, y, z;

    PSMTXInverse(pG->camera.mtx, view);
    PSMTXMultVec(view, world, scrn);
    if (scrn->z > -ABSF(ZNEAR)) {
        return false;
    }
    ang = RAD(pG->camera.fovy * 0.5f);
    h = ABSF(scrn->z);
    h *= Vu0Tanf(ang);
    x = 320.0f / (h * (4.0f / 3.0f)) * scrn->x;
    y = 240.0f / h * scrn->y;
    z = scrn->z * 0.0f;
    scrn->x = -x;
    scrn->y = -y;
    scrn->z = -z;
    return true;
}

/* The point of the world, in the plane of the screen, for a place on the screen */
static void screenToWorld(Vec* scrn, Vec* world)
{
    CAMERA* camera = &pG->camera;
    float z = camera->pos.z;
    float h;

    h = ABSF(z * Vu0Tanf(camera->fovy * 0.5f * 3.1415927f / 180.0f));

    world->x = h * scrn->x / 240.0f;
    world->y = h * scrn->y / 240.0f;
}

/* Where the model of each item is in the data of the screen */
void pieceTblInit(SUB_SCREEN* wk)
{
    int i = 0;

    if (piece_info[i].id == 0xFFFF) {
        return;
    }
    do {
        int bin_no;
        int tpl_no;
        int bin;
        int tpl;

        /* some items share a model, or its textures */
        switch (piece_info[i].id) {
        case 0x40:
            bin_no = 0x21;
            break;
        case 0x17:
        case 0x35:
        case 0x6D:
            bin_no = 0x35;
            break;
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x15:
        case 0x16:
        case 0xA8:
            bin_no = 0x12;
            break;
        case 0x01:
        case 0x02:
        case 0x0E:
            bin_no = 1;
            break;
        case 0x08:
        case 0x09:
        case 0x0A:
            bin_no = 8;
            break;
        case 0x06:
        case 0x19:
        case 0x1C:
            bin_no = 6;
            break;
        case 0x00:
        case 0x04:
        case 0x07:
        case 0x18:
        case 0x1A:
        case 0x20:
        case 0x6A:
        case 0xA0:
            bin_no = 0;
            break;
        default:
            bin_no = piece_info[i].id;
            break;
        }
        bin = bin_no * 2 + 4;
        switch (piece_info[i].id) {
        case 0x40:
            tpl_no = 0x21;
            break;
        case 0x95:
        case 0x97:
            tpl_no = 0x95;
            break;
        case 0x6D:
            tpl_no = 0x35;
            break;
        default:
            tpl_no = piece_info[i].id;
            break;
        }
        tpl = tpl_no * 2 + 5;
        piece_info[i].model.bin = DataAdr(wk->field_0x254, bin);
        piece_info[i].model.tpl = DataAdr(wk->field_0x254, tpl);
        i++;
    } while (piece_info[i].id != 0xFFFF);
}

/* The board that a piece is on */
static inline pzlBoard* pieceBoard(SUB_SCREEN* wk, pzlPiece* piece)
{
    if (!piece->isInHand()) {
        if (wk->field_0x330->item_case->search(piece)) {
            return wk->field_0x330->item_case;
        }
        /* FAKE: the result of this search makes no difference */
        if (wk->field_0x330->side_board->search(piece)) {
            return wk->field_0x330->side_board;
        }
        return wk->field_0x330->side_board;
    }
    return wk->field_0x330->board;
}

/* Puts the model of a piece where it lies. */
void pieceModelOrientation(SUB_SCREEN* wk, itemPiece* piece)
{
    cModel* model;
    pzlBoard* board;

    if (piece == NULL) {
        return;
    }
    model = piece->model;
    switch (piece->dir) {
    case 0:
        model->ang.x = 0.0f;
        model->ang.y = 0.0f;
        model->ang.z = 0.0f;
        break;
    case 1:
        model->ang.x = 0.0f;
        model->ang.y = 0.0f;
        model->ang.z = RAD(-90.0f);
        break;
    case 2:
        model->ang.x = 0.0f;
        model->ang.y = 0.0f;
        model->ang.z = RAD(-180.0f);
        break;
    case 3:
        model->ang.x = 0.0f;
        model->ang.y = 0.0f;
        model->ang.z = RAD(-270.0f);
        break;
    case 4:
        model->ang.x = RAD(180.0f);
        model->ang.y = 0.0f;
        model->ang.z = RAD(180.0f);
        break;
    case 5:
        model->ang.x = RAD(180.0f);
        model->ang.y = 0.0f;
        model->ang.z = RAD(90.0f);
        break;
    case 6:
        model->ang.x = RAD(180.0f);
        model->ang.y = 0.0f;
        model->ang.z = 0.0f;
        break;
    case 7:
        model->ang.x = RAD(180.0f);
        model->ang.y = 0.0f;
        model->ang.z = RAD(-90.0f);
        break;
    }
    board = pieceBoard(wk, piece);
    model->pos.x = pzlBoard::getGridSize() * (piece->x + 0.5f);
    model->pos.y = -pzlBoard::getGridSize() * (piece->y + 0.5f);
    model->matUpdate();
    PSMTXConcat(board->mtx, model->field_0x10, model->field_0x10);
    model->partsWorldCalc();
}

/* The four corners of a model on the board; is_front = not those of its shadow on the bottom */
static void modelVtx(cModel* model, Vec* vtx, u8 is_front)
{
    cBoundingBox* box = &model->model_info->bounding_box;
    Vec size;
    Vec ofs;
    Vec pos;
    int i;

    size.x = box->size.x;
    size.y = box->size.y;
    size.z = 0.0f;
    for (i = 0; i < 4; i++) {
        switch (i) {
        case 0:
            size.x = ABSF(size.x);
            size.y = ABSF(size.y);
            break;
        case 1:
            size.x = -ABSF(size.x);
            size.y = ABSF(size.y);
            break;
        case 2:
            size.x = -ABSF(size.x);
            size.y = -ABSF(size.y);
            break;
        case 3:
            size.x = ABSF(size.x);
            size.y = -ABSF(size.y);
            break;
        }
        PSMTXMultVecSR(model->field_0x10, &size, &ofs);
        pos.x = model->field_0x10[3][0];
        pos.y = model->field_0x10[3][1];
        pos.z = model->field_0x10[3][2];
        PSVECAdd(&pos, &ofs, &vtx[i]);
    }
    if (!is_front && model->pos.z != 0.0f) {
        pos.x = model->field_0x10[2][0];
        pos.y = model->field_0x10[2][1];
        pos.z = model->field_0x10[2][2];
        Vec z = { 0.0f, 0.0f, 1.0f };
        if (PSVECDotProduct(&pos, &z) > 0.0f) {
            PSVECScale(&pos, &pos, model->pos.z);
        } else {
            PSVECScale(&pos, &pos, -model->pos.z);
        }
        for (int j = 0; j < 4; j++) {
            PSVECSubtract(&vtx[j], &pos, &vtx[j]);
        }
    }
}

/* The field under a model */
static void modelFieldDisp(cModel* model, u32 color, u8 type)
{
    Vec vtx[4];

    if (model == NULL || model->model_info == NULL) {
        return;
    }
    modelVtx(model, vtx, false);
    switch (type) {
    case FIELD_CORNER:
        for (int i = 0; i < 4; i++) {
            int prev = i - 1;
            int next = i + 1;

            if (prev < 0) {
                prev = i + 3;
            }
            if (next >= 4) {
                next = i - 3;
            }

            for (int j = 0; j < 2; j++) {
                Vec v;

                int no = j == 0 ? next : prev;

                PSVECSubtract(&vtx[no], &vtx[i], &v);
                VECNormalize(&v, &v);
                PSVECScale(&v, &v, corner_length);
                PSVECAdd(&v, &vtx[i], &v);
                ss_Draw_line3d(vtx[i], v, corner_color, corner_width, 0, 1, corner_ot, corner_prio);
            }
        }
        break;
    case FIELD_SELECT:
        ss_Draw_tile3d(vtx[0], vtx[1], vtx[3], vtx[2], color, select_z, select_blend, select_ot, select_prio);
        break;
    case FIELD_COMBINE:
        ss_Draw_tile3d(vtx[0], vtx[1], vtx[3], vtx[2], color, combine_z, 1, combine_ot, combine_prio);
        break;
    case FIELD_EQUIP:
        ss_Draw_tile3d(vtx[0], vtx[1], vtx[3], vtx[2], color, equip_z, 1, equip_ot, equip_prio);
        break;
    case FIELD_HAND:
        ss_Draw_tile3d(vtx[0], vtx[1], vtx[3], vtx[2], hand_color, hand_z, 1, hand_ot, hand_prio);
        break;
    }
}

/* One corner of a piece, as it is seen on the screen */
static void pieceCorner(pzlPiece* piece, Vec* corner, u32 type)
{
    Vec vtx[4];
    Vec pos;
    int i;

    modelVtx(piece->model, vtx, false);
    pos = vtx[0];
    for (i = 1; i < 4; i++) {
        PSVECAdd(&vtx[i], &pos, &pos);
    }
    PSVECScale(&pos, &pos, 0.25f);
    switch (type) {
    case CORNER_RU:
        for (i = 0; i < 4; i++) {
            if (vtx[i].x > pos.x && vtx[i].y > pos.y) {
                pos = vtx[i];
                break;
            }
        }
        break;
    case CORNER_RD:
        for (i = 0; i < 4; i++) {
            if (vtx[i].x > pos.x && vtx[i].y < pos.y) {
                pos = vtx[i];
                break;
            }
        }
        break;
    case CORNER_LU:
        for (i = 0; i < 4; i++) {
            if (vtx[i].x < pos.x && vtx[i].y > pos.y) {
                pos = vtx[i];
                break;
            }
        }
        break;
    case CORNER_LD:
        for (i = 0; i < 4; i++) {
            if (vtx[i].x < pos.x && vtx[i].y < pos.y) {
                pos = vtx[i];
                break;
            }
        }
        break;
    }
    *corner = pos;
}

/* A weapon that is never empty */
static inline bool isInfinite(cItem* item)
{
    bool ret = false;

    switch (item->id) {
    case 0x6D:
        ret = true;
        break;
    case 0x34:
    case 0x37:
    case 0x41:
    case 0x53:
        if (WeaponId2ChargeNum(item->id, item->chargeLevel()) == 0x8000) {
            ret = true;
        }
        break;
    }
    return ret;
}

static inline u16 itemNumMax(u16 id)
{
    ITEM_INFO info;

    itemInfo(id, &info);
    return info.num_max;
}

/* The items on the boards with their numbers */
void pieceModelDisp(SUB_SCREEN* wk)
{
    pzlPiece* hand;
    int num = 0;
    int i;

    for (i = 0; i < PIECE_NUM_MAX; i++) {
        numDisp((ID_CLASS)(i + ID_NUM), 0, NULL, 0);
    }
    hand = wk->field_0x330->hand;
    for (int i = 0; i < wk->field_0x330->pieceNum(); i++) {
        pzlPiece* piece = wk->field_0x330->piecePtr(i);
        cModel* model = piece->model;

        if (wk->field_0x330->side_board->search(piece)) {
            model->field_0x157 = 1;
        } else {
            model->field_0x157 = 3;
        }
        if ((piece->state & 1) || (hand && hand == piece)) {
            Vec world;
            Vec scrn;
            int id;
            cItem* item;

            model->be_flag |= 2;
            id = num + ID_NUM + 1;
            if (hand && piece == hand) {
                model->pos.z = hand_height;
                id = ID_NUM;
                model->field_0x157 = 1;
            } else {
                model->pos.z = 0.0f;
            }
            pieceModelOrientation(wk, (itemPiece*)piece);
            pieceCorner(piece, &world, CORNER_RD);
            worldToScreen(&world, &scrn);
            item = piece->item;
            if (item->id != 0x52 && item->id != 0x10) {
                if (itemType(item->id) == ITEM_TYPE_WEAPON || item->id == 0x6D) {
                    int bullet;

                    if (isInfinite(item)) {
                        bullet = 0x8000;
                    } else {
                        bullet = item->bullet_num;
                    }

                    if (item->bulletType() == 1) {
                        numDisp((ID_CLASS)id, bullet, &scrn, 3);
                    } else {
                        numDisp((ID_CLASS)id, bullet, &scrn, 1);
                    }
                    num++;
                } else if (itemType(item->id) != ITEM_TYPE_PARTS) {
                    int num_max = itemNumMax(item->id);

                    if (num_max != 1 || item->num != num_max) {
                        numDisp((ID_CLASS)id, item->num, &scrn, 1);
                        num++;
                    }
                }
            }
            if (hand && hand == piece) {
                modelFieldDisp(model, 0, FIELD_HAND);
            } else {
                modelFieldDisp(model, 0, FIELD_CORNER);
            }
        } else {
            model->be_flag &= ~2;
        }
    }
}

void pieceModelInit(SUB_SCREEN* wk)
{
    pzlPlayer* player = wk->field_0x330;
    cMap* model;
    int i;

    pieceTblInit(wk);
    for (i = 0; i < player->getArrayNum(); i++) {
        player->getArray(i)->model = MapMgr.at(i + 5);
        player->getArray(i)->model->be_flag &= ~2;
    }
    for (i = 0; i < player->pieceNum(); i++) {
        pieceModelSet((itemPiece*)player->piecePtr(i));
    }
    model = MapMgr.at(4);
    switch (wk->field_0x32e) {
    case 0:
        model->modelInit(DataAdr(wk->field_0x254, 0x658 / 4), DataAdr(wk->field_0x254, 0x654 / 4));
        break;
    case 1:
        model->modelInit(DataAdr(wk->field_0x254, 0x65C / 4), DataAdr(wk->field_0x254, 0x654 / 4));
        break;
    case 2:
        model->modelInit(DataAdr(wk->field_0x254, 0x660 / 4), DataAdr(wk->field_0x254, 0x654 / 4));
        break;
    case 3:
        model->modelInit(DataAdr(wk->field_0x254, 0x664 / 4), DataAdr(wk->field_0x254, 0x654 / 4));
        break;
    }
    model->light_info.init2(0, 0, &(Vec){ 0.0f, 0.0f, 0.0f }, &(Vec){ 1000.0f, 1000.0f, 0.0f }, 0x10);
    model->field_0x15c_b[1] = 2;
    model->ang = case_ang;
    model->matUpdate();
    model->field_0x157 = 3;
    caseModelMove(1);
    zbufferClear(wk);
    pieceModelDisp(wk);
    pzzlCursorDisp(wk, true);
    model->be_flag |= 2;
}

void pieceModelSet(itemPiece* piece)
{
    ITEM_PIECE_MODEL* data = searchItemModelData(piece->item->id, piece_info);

    if (data) {
        cModel* model = piece->model;
        model->modelInit(data->bin, data->tpl);
        Vec size = { 1000.0f, 1000.0f, 0.0f };
        model->light_info.init2(0, 0, &(Vec){ 0.0f, 0.0f, 0.0f }, &size, 0x10);
        model->field_0x15c_b[1] = 2;
        if (model->model_info->be_flag & 2) {
            model->model_info->be_flag &= ~2;
        }
        model->field_0x157 = 3;
    }
}

/* Moves the case and the board beside it with their pictures; is_out = they are still outside. */
void caseModelMove(u32 is_out)
{
    static int side_time = 0;
    SUB_SCREEN* wk = &SubScreenWk;
    Vec case_out = { -1280.0f, 0.0f, 0.0f };
    Vec side_out = { 1280.0f, 0.0f, 0.0f };
    Vec scrn;
    Vec side_pos;
    ID_UNIT* pos_unit = IdSub.unitPtr(0xFE, (ID_CLASS)ID_CASE);
    ID_UNIT* ang_unit = IdSub.unitPtr(0xFD, (ID_CLASS)ID_CASE);
    cMap* model = MapMgr.at(4);
    cParts* parts = model->getPartsPtr(1);
    pzlBoard* board;

    if (is_out) {
        scrn = case_out;
    } else {
        scrn = pos_unit->field_0xd0;
    }
    scrn.y += g_case_y_scrn_ofs;
    screenToWorld(&scrn, &model->pos);
    PSVECScale(&ang_unit->field_0x160, &parts->ang, RAD(1.0f));
    model->pos.z = g_case_z_wrld_ofs;
    model->matUpdate();
    pzlBoard::setGridSize(100.0f);
    board = wk->field_0x330->item_case;
    {
        Mtx mtx;
        Vec corner;
        Vec x, y, z;

        corner.x = board->w * -0.5f * pzlBoard::m_grid_size;
        corner.y = -0.0f;
        corner.z = 0.0f;
        PSMTXMultVec(model->field_0x10, &corner, &corner);
        mtx = model->field_0x10;
        x.x = model->field_0x10[0][0];
        x.y = model->field_0x10[0][1];
        x.z = model->field_0x10[0][2];
        y.x = model->field_0x10[1][0];
        y.y = model->field_0x10[1][1];
        y.z = model->field_0x10[1][2];
        z.x = model->field_0x10[2][0];
        z.y = model->field_0x10[2][1];
        z.z = model->field_0x10[2][2];
        SetMatrix(mtx, x, y, z, corner);
        board->mtx = mtx;
    }

    pos_unit = IdSub.unitPtr(0, (ID_CLASS)ID_SIDE);
    board = wk->field_0x330->side_board;
    if (is_out == 0 && (pos_unit->field_0xb9 & 1)) {
        if (side_time++ >= 6) {
            return;
        }
    } else {
        side_time = 0;
    }
    screenToWorld(&pos_unit->field_0xd0, &side_pos);
    if (is_out) {
        side_pos = side_out;
    }
    {
        Vec name_pos;
        Mtx mtx;
        Vec pos;
        Vec ofs;
        Vec unused;
        Mtx case_mtx;

        case_mtx = wk->field_0x330->item_case->mtx;
        ofs.x = 0.0f;
        ofs.y = 2.0f * pzlBoard::m_grid_size;
        ofs.z = 0.0f;
        PSMTXMultVecSR(case_mtx, &ofs, &ofs);
        pos.x = case_mtx[3][0];
        pos.y = case_mtx[3][1];
        pos.z = case_mtx[3][2];
        PSVECAdd(&pos, &ofs, &pos);
        mtx = case_mtx;
        mtx[3][0] = side_pos.x;
        mtx[3][1] = pos.y;
        mtx[3][2] = pos.z;
        board->mtx = mtx;
        worldToScreen(&side_pos, &name_pos);
        pos_unit->field_0xc0.y = name_pos.y;
    }
}

void SsPzzlInit::move(SUB_SCREEN* wk)
{
    static int wait = 0;
    static int read_id;

    switch (step) {
    case 0:
        if (wk->exit_func(wk) == 1) {
            if (wk->field_0x2d6 == 2) {
                wk->field_0x44 = 1;
            }
            IdSubErase();
            IdNumErase();
            IdFreeBuffer();
            IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->field_0x24c, 12), 0xFF, (ID_CLASS)ID_MENU, 5, 6, 0);
            wait = 0;
            step++;
        }
        break;
    case 1:
        if (--wait < 0) {
            step++;
        }
        break;
    case 2:
        IdSys.dispSw((ID_CLASS)0x21, true);
        IdSys.dispSw((ID_CLASS)0x32, true);
        IdSub.dispSw((ID_CLASS)2, true);
        switch (pG->field_0x7eea) {
        case 0:
        case 1:
            sscrnDataFilename(wk, "ss_pzzl.dat");
            break;
        default:
            sscrnDataFilename(wk, "omk_pzzl.dat");
            break;
        }
        read_id = DvdReadN(wk->path, (u32)wk->field_0x250, 0, 0, 0, 0, SOURCE_FILE, 0x7A1);
        if (read_id <= 0) {
            break;
        }
        if (wk->field_0x2d6 == 2 && wk->field_0x2c != 4) {
            sscrnModelFree(wk);
            generalModelAlloc(wk);
            playerModelInit();
            sscrnLightClear(wk);
            LifeMeter* meter = &Cckpt.life_meter;

            meter->fix(1);
            meter->frameIn();
        } else {
            sscrnModelClear(wk);
        }
        wk->field_0x44 = 0;
        step++;
    case 3: {
        u32 mram_size;
        u32 aram_size;

        if (Dvd.ReadCheck(read_id, &mram_size, &aram_size, NULL) != 1) {
            break;
        }
        wk->field_0x254 = wk->field_0x250;
        step++;
    }
    case 4:
        if (wk->field_0x2c == 4) {
            FadeSet(0, (_GXColor){ 0, 0, 0, 0xFF }, (_GXColor){ 0, 0, 0, 0 }, 5, 0, 0x80000000);
        }
        change(0, wk);
        break;
    }
    if (wk->field_0x2d6 == 2 && wk->field_0x2c != 4) {
        if (g_pPl) {
            g_pPl->field_0x18c = 0.0f;
        }
        if (g_pWp) {
            g_pWp->field_0x18c = 0.0f;
        }
        if (g_pBl) {
            g_pBl->field_0x18c = 0.0f;
        }
    }
}

/* The picture of the board beside the case */
void tempSpaceDisp(bool disp)
{
    ID_UNIT* unit = IdSub.unitPtr(0, (ID_CLASS)ID_SIDE);

    switch (disp) {
    case true:
        unit->field_0x00 |= 8;
        unit->field_0xb2 &= 0xF0;
        break;
    case false:
        unit->field_0xb2 |= 0xF;
        break;
    }
}

static bool isEgg(u16 id)
{
    bool ret = false;

    switch (id) {
    case 8:
    case 9:
    case 10:
        ret = true;
        break;
    }
    return ret;
}

/* The player has to take another weapon in the hand: it was changed, or the last one of them is gone. */
static bool weaponChangeCk(u16 old_id, u16 old_num)
{
    if (old_id != ItemMgr.weapon_id) {
        return true;
    }
    if (old_num && (itemType(old_id) == ITEM_TYPE_GRENADE || isEgg(old_id))) {
        if (ItemMgr.bulletNum() == 0) {
            ItemMgr.arm(NULL);
            return true;
        }
    }
    return false;
}

/* Puts the piece of a found item on the first free place beside the case, turned when it does not fit. */
static inline void extraPiecePut(pzlPlayer* player)
{
    pzlPiece* piece = player->extra;
    s8 w = player->side_board->w;
    s8 h = player->side_board->h;
    int x;
    int y;

    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            piece->x = x + piece->ofs_x;
            piece->y = y + piece->ofs_y;
            if (player->putPiece(player->side_board)) {
                return;
            }
        }
    }
    piece->orientation(1);
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            piece->x = x + piece->ofs_x;
            piece->y = y + piece->ofs_y;
            if (player->putPiece(player->side_board)) {
                return;
            }
        }
    }
}

static inline void extraPieceInit(pzlPlayer* player)
{
    extraPiecePut(player);
    player->board = player->side_board;
    player->getPiece(player->side_board);
}

void SsPzzlMain::init(SUB_SCREEN* wk)
{
    int i;

    thinking = new PzzlThinking;
    pop_up = new PiecePopUp;
    pop_down = new PiecePopDown;
    select = new PieceSelect;
    combine = new PieceCombine;
    command = new PieceCommand;
    examine = new SsItemExamine;
    case_change = new CaseChange;

    thinking->setChild(0, select);
    select->setChild(0, command);
    select->setChild(1, thinking);
    select->setChild(2, case_change);
    command->setChild(0, select);
    command->setChild(1, combine);
    command->setChild(2, examine);
    combine->setChild(0, select);
    combine->setChild(1, command);
    examine->setChild(0, select);
    case_change->setChild(0, select);

    puzzleCameraInit(wk, &pG->camera);
    IdTexDataLoad(DataAdr(wk->field_0x254, 0x668 / 4), (TEX_OWNER)9);
    if (IdSub.setCk((ID_CLASS)ID_MENU) == 0) {
        IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->field_0x24c, 12), 0xFF, (ID_CLASS)ID_MENU, 5, 6, 0);
    }
    IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->field_0x254, 0x66C / 4), 0xFF, (ID_CLASS)ID_SIDE, 8, 0, 0);
    tempSpaceDisp(false);
    idMainMenuFade(wk, true);
    for (i = 0; i < PIECE_NUM_MAX; i++) {
        if (i == 0) {
            IdNum.set((_ID_FILE_HEADER*)DataAdr(wk->field_0x24c, 8), 0xFF, (ID_CLASS)ID_NUM, 13, 8, 0);
        } else {
            IdNum.set((_ID_FILE_HEADER*)DataAdr(wk->field_0x24c, 8), 0xFF, (ID_CLASS)(i + ID_NUM), 13, 9, 0);
        }
    }
    numRetain(PIECE_NUM_MAX);
    IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->field_0x24c, 13), 0xFF, (ID_CLASS)ID_COMMAND_L, 13, 2, 0);
    IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->field_0x24c, 14), 0xFF, (ID_CLASS)ID_COMMAND_R, 13, 2, 0);
    for (int side = 0; side < 2; side++) {
        ID_UNIT* unit[16];
        s8 num;
        int id_class;
        int no;

        for (i = 0; i < COMMAND_TYPE_NUM; i++) {
            commandUnit(i, unit, &num, side);
            for (int j = 0; j < num * 2 + 6; j++) {
                unit[j]->field_0xb2 |= 0xF;
                unit[j]->field_0x00 &= ~8;
            }
        }
        id_class = side == 0 ? ID_COMMAND_L : ID_COMMAND_R;
        no = 0x70;
        for (i = 0; i < CONFIRM_NUM; i++) {
            unit[i] = IdSub.unitPtr(no + i, (ID_CLASS)id_class);
            unit[i]->field_0x00 &= ~8;
            unit[i]->field_0xb2 |= 0xF;
        }
        no = 0x80;
        for (i = 0; i < CONFIRM_NUM; i++) {
            unit[i] = IdSub.unitPtr(no + i, (ID_CLASS)id_class);
            unit[i]->field_0x00 &= ~8;
            unit[i]->field_0xb2 |= 0xF;
        }
    }
    IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->field_0x24c, 16), 0xFF, (ID_CLASS)ID_NAME, 13, 1, 0);
    sscrnLightCreate(wk, DataAdr(wk->field_0x24c, 18));
    if (wk->field_0x2d6 == 2 && wk->field_0x2c != 4) {
        wk->field_0x2d9 = 0;
        wk->field_0x2da = 10;
    }
    wk->field_0x330 = new pzlPlayer;
    if (!wk->field_0x330->init(wk->field_0x32e)) {
        delete wk->field_0x330;
    }
    pieceModelInit(wk);
    MesData.setAddr(DataAdr(wk->field_0x24c, 5), 0, 1);
    MesData.setAddr(DataAdr(wk->field_0x254, 0x650 / 4), 2, 1);
    if (wk->field_0x2c & 4) {
        ItemMgr.get(wk->field_0x37a, wk->field_0x37c);
        wk->field_0x380 = ItemMgr.get_item;
        wk->field_0x330->appendExtraPiece(wk->field_0x380);
        wk->field_0x330->inHandExtraPiece();
        wk->field_0x37c = wk->field_0x380->num;
        extraPieceInit(wk->field_0x330);
        pieceModelSet((itemPiece*)wk->field_0x330->extra);
        cur = thinking;
        cur->init(wk);
    } else {
        if ((wk->field_0x30 & 4) && wk->field_0x330->side_board->getPieceNum()) {
            wk->field_0x330->board = wk->field_0x330->side_board;
            thinking->init(wk);
            select->init(wk);
        }
        cur = select;
    }
    sscrnMainMenuInit(wk, false);
    is_first = 1;
    step = 0;
    caseFrameIn(wk);
    SndCall(0, 0x1E, NULL, 0, 0, NULL);
}

void SsPzzlMain::move(SUB_SCREEN* wk)
{
    static int name_font_w = 18;
    static int name_font_h = 24;
    static int name_space = -1;
    ID_UNIT* unit;
    u16 bullet_num;
    u16 weapon_id;
    int old_step;

    caseModelMove(is_first);
    zbufferClear(wk);
    pieceModelDisp(wk);
    pzzlCursorDisp(wk, true);
    if (cur != examine) {
        u16 id = 0;
        bool disp = false;
        int x, y;
        s8 font_h;
        cItem* item;

        unit = IdSub.unitPtr(1, (ID_CLASS)ID_NAME);
        if (wk->field_0x330->hand) {
            item = wk->field_0x330->hand->item;
            id = item->id;
            disp = true;
        } else if (wk->field_0x330->ptrPiece(wk->field_0x330->board)) {
            item = wk->field_0x330->ptrPiece(wk->field_0x330->board)->item;
            id = item->id;
            disp = true;
        }
        x = (int)((unit->field_0xd0.x + 320.0f) * 0.8f);
        y = (int)((240.0f - unit->field_0xd0.y) * 0.8f);
        font_h = cMes.getFontHeight(0);
        y -= font_h / 2;
        if (disp && is_first == 0) {
            cMes.setFontSize(0, name_font_w, name_font_h);
            cMes.setCharSpace(0, name_space);
            cMes.setLineSpace(0, 0);
            cMes.MesSet(id, x, y, 0x20088, 0, 0, 4);
        } else {
            cMes.Delete(0);
        }
    }
    switch (pSys->field_0x0b) {
    case 0:
    default:
        IdSub.unitPtr(2, (ID_CLASS)ID_NAME)->field_0x00 &= ~8;
        break;
    case 1:
        IdSub.unitPtr(2, (ID_CLASS)ID_NAME)->field_0x00 |= 8;
        break;
    }

    weapon_id = ItemMgr.weapon_id;
    bullet_num = ItemMgr.bulletNum();
    old_step = step;
    wk->field_0x2d7 = 0;
    switch (step) {
    case 0:
        next_state = (SWidget*)cur->exec(wk);
        wk->field_0x330->save();
        if (cur == select) {
            switch (select->result) {
            case 2:
                step = 1;
                wk->field_0x34 |= 1;
                sscrnMainMenuInit(wk, true);
                break;
            case 1:
                wk->field_0x34 |= 1;
                change(4, wk);
                break;
            default:
                if (wk->field_0x2c != 4 && next_state == cur && wk->field_0x330->side_board->getPieceNum() == 0
                    && (Key.trg & 0x400000) && !SYS_CK(SYSTEM_FLAG_00) && !SYS_CK(SYSTEM_FLAG_01)) {
                    wk->field_0x34 = 0;
                    wk->field_0x2d6 = 1;
                    change(0, wk);
                }
                break;
            }
        }
        cur = next_state;
        break;
    case 1:
        if (sscrnMainMenu(wk)) {
            switch (wk->field_0x2d4) {
            case 1:
                select->result = 0;
                sscrnMainMenuInit(wk, false);
                step = 0;
                SndCall(0, 6, NULL, 0, 0, NULL);
                break;
            case 0:
                change(0, wk);
                break;
            case 3:
                change(3, wk);
                break;
            case 2:
                change(2, wk);
                break;
            case 4:
                change(4, wk);
                break;
            }
        }
        if (Key.trg & 0x3000000) {
            select->result = 0;
            sscrnMainMenuInit(wk, false);
            step = 0;
            wk->field_0x330->board = wk->field_0x330->item_case;
            if (Key.trg & 0x1000000) {
                wk->field_0x330->item_case->cursor_y = wk->field_0x330->item_case->size_y() - 1;
            } else {
                wk->field_0x330->item_case->cursor_y = 0;
            }
            SndCall(0, 6, NULL, 0, 0, NULL);
        }
        break;
    }
    if (weaponChangeCk(weapon_id, bullet_num)) {
        u16 no = WeaponId2WeaponNo(ItemMgr.weapon_id);

        weaponChangeRequest(no, WeaponId2WeaponType(ItemMgr.weapon_id));
    }
    if (old_step != step) {
        wk->field_0x2d8 |= 2;
    }
    if (is_first) {
        is_first = 0;
    }
}

void SsPzzlMain::quit(SUB_SCREEN* wk)
{
    pzzlCursorDisp(wk, false);
    pzzlEquipDisp(wk, false);
    if (wk->field_0x2c & 4) {
        if (wk->field_0x330->extra && wk->field_0x330->side_board->search(wk->field_0x330->extra)) {
            wk->field_0x330->removeExtraPiece();
            ItemMgr.dumpAll(wk->field_0x380);
            cItem* equip = ItemMgr.equip;

            if (wk->field_0x380 == equip) {
                ItemMgr.arm(NULL);
            }
            wk->field_0x380 = NULL;
            wk->field_0x40 = 0;
        } else {
            wk->field_0x330->save();
            wk->field_0x40 = 1;
        }
    }
    delete thinking;
    delete pop_up;
    delete pop_down;
    delete select;
    delete combine;
    delete command;
    delete examine;
    delete case_change;
    wk->field_0x330->quit();
    delete wk->field_0x330;
    caseFrameOut(wk);
    wk->exit_func = caseFrameOutMove;
}

/* The case leaves the screen. */
static void caseFrameOut(SUB_SCREEN* wk)
{
    ID_UNIT* unit;

    unit = IdSub.unitPtr(0xFE, (ID_CLASS)ID_CASE);
    unit->field_0xb2 |= 0xF;
    unit = IdSub.unitPtr(0xFD, (ID_CLASS)ID_CASE);
    unit->field_0xb2 |= 0xF;
    unit = IdSub.unitPtr(1, (ID_CLASS)ID_NAME);
    unit->field_0xb2 |= 1;
    if (wk->field_0x2d5 == 2) {
        Cckpt.life_meter.frameOut();
        wk->field_0x2d9 = 1;
    }
}

/* 1 = the case is outside */
static int caseFrameOutMove(SUB_SCREEN* wk)
{
    ID_UNIT* unit;
    ID_UNIT* unit2;

    caseModelMove(0);
    zbufferClear(wk);
    pieceModelDisp(wk);
    pzzlCursorDisp(wk, true);
    unit = IdSub.unitPtr(0xFE, (ID_CLASS)ID_CASE);
    unit2 = IdSub.unitPtr(0xFD, (ID_CLASS)ID_CASE);
    if ((unit->field_0xb9 & 1) && (unit2->field_0xb9 & 4)) {
        return 1;
    }
    return 0;
}

static void caseFrameIn(SUB_SCREEN* wk)
{
    ID_UNIT* unit;

    unit = IdSub.unitPtr(0xFE, (ID_CLASS)ID_CASE);
    unit->field_0xb2 &= 0xF0;
    unit = IdSub.unitPtr(0xFD, (ID_CLASS)ID_CASE);
    unit->field_0xb2 &= 0xF0;
}

void PiecePopUp::move(SUB_SCREEN* wk)
{
    if (time++ > 0) {
        change(0, wk);
    }
}

void PiecePopDown::move(SUB_SCREEN* wk)
{
    if (time++ > 0) {
        change(0, wk);
    }
}

void PzzlThinking::init(SUB_SCREEN* wk)
{
    Cckpt.life_meter.frameOut();
    IdSub.unitPtr(0, (ID_CLASS)2)->field_0xb2 |= 0xF;
    tempSpaceDisp(true);
    idMainMenuFade(wk, false);
}

/* The sound for a combined item */
static inline int combineSe(u16 id)
{
    switch (itemType(id)) {
    case ITEM_TYPE_RECOVER:
        return 0x27;
    case ITEM_TYPE_BULLET:
        return 0x29;
    default:
        return 0x28;
    }
}

void PzzlThinking::move(SUB_SCREEN* wk)
{
    if (Key.trg & 0x4080000000ULL) {
        if (wk->field_0x330->putPiece(wk->field_0x330->board)) {
            change(0, wk);
            SndCall(0, 0xC, NULL, 0, 0, NULL);
        } else {
            pzlPiece* piece = wk->field_0x330->cmbPiece(wk->field_0x330->board);

            if (piece) {
                pieceModelSet((itemPiece*)piece);
                pieceModelOrientation(wk, (itemPiece*)piece);
                wk->field_0x330->rehash();
                if (wk->field_0x330->hand == NULL) {
                    change(0, wk);
                }
                SndCall(0, combineSe(piece->item->id), NULL, 0, 0, NULL);
            } else if (wk->field_0x330->chgPiece(wk->field_0x330->board)) {
                SndCall(0, 0xD, NULL, 0, 0, NULL);
            }
        }
    } else if (Key.trg & 0x40000000) {
        if (wk->field_0x330->relPiece(wk->field_0x330->board)) {
            change(0, wk);
            SndCall(0, 0xC, NULL, 0, 0, NULL);
        }
    } else {
        switch (wk->field_0x330->movePiece()) {
        case 1:
            SndCall(0, 0xA, NULL, 0, 0, NULL);
            break;
        case 2:
            SndCall(0, 0xB, NULL, 0, 0, NULL);
            break;
        }
    }
}

void PzzlThinking::quit(SUB_SCREEN* wk)
{
    sideBoardEnd(wk);
}

/* Can the player leave the screen? Not with something beside the case, but for the item just found. */
static bool sideBoardCk(SUB_SCREEN* wk, int* is_key)
{
    pzlPlayer* player = wk->field_0x330;
    int num;

    *is_key = 0;
    num = player->side_board->getPieceNum();
    if (num) {
        if (player->side_board->search((u16)0xC)) {
            *is_key = 1;
            return false;
        }
        if (num == 1 && player->side_board->search(player->extra)) {
            return true;
        }
        return false;
    }
    return true;
}

static bool messageEndCk(SUB_SCREEN* wk)
{
    if (cMes.getMes(1)->flag & 2) {
        return true;
    }
    return false;
}

static void messageDelete(SUB_SCREEN* wk)
{
    IdSub.kill(0xFF, (ID_CLASS)ID_MESSAGE);
    cMes.Delete(1);
}

static void messageSet(SUB_SCREEN* wk, u32 no)
{
    static int message_x = 100;
    static int message_y = 160;

    cMes.Delete(1);
    cMes.Delete(2);
    cMes.setLayout(1, (MessageControl::LAYOUT_TYPE)2);
    cMes.MesSet(no, message_x, message_y, 0x11, 1, 0, 3);
    IdSub.set((_ID_FILE_HEADER*)DataAdr(wk->field_0x24c, 10), 0xFF, (ID_CLASS)ID_MESSAGE, 13, 0, 0);
}

void PieceSelect::init(SUB_SCREEN* wk)
{
    if (wk->field_0x2c == 1 && (wk->field_0x30 & 4)) {
        wk->field_0x30 = 0;
        messageSet(wk, 0x39);
        step = 3;
    } else {
        step = 0;
    }
}

void PieceSelect::move(SUB_SCREEN* wk)
{
    pzlBoard* board;
    pzlBoard* other;
    pzlBoard* side;
    int is_key;

    wk->field_0x2d7 = 1;
    board = wk->field_0x330->board;
    other = board == wk->field_0x330->item_case ? wk->field_0x330->side_board : wk->field_0x330->item_case;
    side = wk->field_0x330->side_board;
    if (wk->field_0x32e != wk->field_0x32f) {
        change(2, wk);
        return;
    }
    switch (step) {
    case 0:
        result = 0;
        if (Key.trg & 0x100000) {
            result = 1;
            if (!sideBoardCk(wk, &is_key)) {
                result |= 8;
                if (is_key) {
                    messageSet(wk, 0x3A);
                    step = 3;
                } else {
                    messageSet(wk, 0);
                    step = 1;
                }
                SndCall(0, 0x2A, NULL, 0, 0, NULL);
            }
        } else if (Key.trg & 0x40000000) {
            if (wk->field_0x2c & 4) {
                result = 1;
                if (!sideBoardCk(wk, &is_key)) {
                    result |= 8;
                    if (is_key) {
                        messageSet(wk, 0x3A);
                        step = 3;
                    } else {
                        messageSet(wk, 0);
                        step = 1;
                    }
                    SndCall(0, 0x2A, NULL, 0, 0, NULL);
                } else {
                    Cckpt.life_meter.frameIn();
                    IdSub.unitPtr(0, (ID_CLASS)2)->field_0xb2 &= 0xF0;
                }
            } else if (child[3] == NULL) {
                result = 2;
                if (!sideBoardCk(wk, &is_key)) {
                    result |= 8;
                    if (is_key) {
                        messageSet(wk, 0x3A);
                        step = 3;
                    } else {
                        messageSet(wk, 0);
                        step = 1;
                    }
                    SndCall(0, 0x2A, NULL, 0, 0, NULL);
                } else {
                    wk->field_0x2d5 = 4;
                    SndCall(0, 0xA, NULL, 0, 0, NULL);
                }
            } else {
                result = 4;
                if (!sideBoardCk(wk, &is_key)) {
                    result |= 8;
                    if (is_key) {
                        messageSet(wk, 0x3A);
                        step = 3;
                    } else {
                        messageSet(wk, 0);
                        step = 1;
                    }
                    SndCall(0, 9, NULL, 0, 0, NULL);
                } else {
                    change(3, wk);
                }
            }
        } else if (Key.trg & 0x80000000) {
            if (wk->field_0x330->ptrPiece(wk->field_0x330->board) && child[0]) {
                g_p_Item_piece = (itemPiece*)wk->field_0x330->ptrPiece(wk->field_0x330->board);
                change(0, wk);
            }
        } else if (Key.trg & 0x4000000000ULL) {
            if (wk->field_0x330->ptrPiece(wk->field_0x330->board)) {
                wk->field_0x330->getPiece(wk->field_0x330->board);
                change(1, wk);
                SndCall(0, 0xD, NULL, 0, 0, NULL);
            }
        } else {
            int is_empty = side->getPieceNum() == 0;
            int ret = wk->field_0x330->selPiece(wk->field_0x330->board, is_empty);

            if (ret == 5) {
                wk->field_0x2d8 |= 1;
                SndCall(0, 6, NULL, 0, 0, NULL);
            }
            switch (ret) {
            case 1:
                if (child[3] == NULL && side->getPieceNum() == 0 && wk->field_0x2c != 4) {
                    result = 2;
                    wk->field_0x2d5 = 0;
                    SndCall(0, 0xA, NULL, 0, 0, NULL);
                } else {
                    board->cursor_y = board->size_y() - 1;
                    SndCall(0, 6, NULL, 0, 0, NULL);
                }
                break;
            case 2:
                if (child[3] == NULL && side->getPieceNum() == 0 && wk->field_0x2c != 4) {
                    result = 2;
                    wk->field_0x2d5 = 0;
                    SndCall(0, 0xA, NULL, 0, 0, NULL);
                } else {
                    board->cursor_y = 0;
                    SndCall(0, 6, NULL, 0, 0, NULL);
                }
                break;
            case 3:
                if (other->getPieceNum()) {
                    wk->field_0x330->board = other;
                    board = wk->field_0x330->board;
                }
                board->cursor_x = board->size_x() - 1;
                SndCall(0, 6, NULL, 0, 0, NULL);
                break;
            case 4:
                if (other->getPieceNum()) {
                    wk->field_0x330->board = other;
                    board = wk->field_0x330->board;
                }
                board->cursor_x = 0;
                SndCall(0, 6, NULL, 0, 0, NULL);
                break;
            }
        }
        break;
    case 1: {
        s8 answer = cMes.getMes(1)->result;

        if (answer) {
            messageDelete(wk);
            if (answer == 1) {
                if (wk->field_0x2c & 4) {
                    if (wk->field_0x330->extra) {
                        ItemMgr.offboardDump(wk->field_0x380);
                    } else {
                        ItemMgr.offboardDump(NULL);
                    }
                } else {
                    ItemMgr.offboardDump(NULL);
                }
                wk->field_0x330->rehash();
                sideBoardEnd(wk);
                step = 2;
                SndCall(0, 0xD, NULL, 0, 0, NULL);
            } else if (answer == 2) {
                step = 0;
                SndCall(0, 5, NULL, 0, 0, NULL);
            }
        }
        break;
    }
    case 2:
        result &= ~8;
        switch (result) {
        case 1:
            break;
        case 2:
            wk->field_0x2d5 = 4;
            break;
        case 4:
            change(3, wk);
            break;
        }
        step = 0;
        break;
    case 3:
        if (messageEndCk(wk)) {
            messageDelete(wk);
            step = 0;
            SndCall(0, 5, NULL, 0, 0, NULL);
        }
        break;
    }
}

void PieceSelect::quit(SUB_SCREEN* wk) {}

/* Why two weapon parts do not go together; no = the message */
static bool partsMessageCk(u16 id, u16 id2, u32* no)
{
    for (int i = 0; i < 2; i++) {
        switch (i == 0 ? id : id2) {
        case 0x12:
            *no = 0x21;
            return true;
        case 0x14:
            *no = 0x22;
            return true;
        case 0x16:
            *no = 0x23;
            return true;
        case 0xA8:
            *no = 0x24;
            return true;
        }
    }
    return false;
}

void PieceCombine::init(SUB_SCREEN* wk)
{
    step = 0;
}

void PieceCombine::move(SUB_SCREEN* wk)
{
    pzlBoard* board;
    pzlBoard* other;

    wk->field_0x2d7 = 2;
    board = wk->field_0x330->board;
    other = board == wk->field_0x330->item_case ? wk->field_0x330->side_board : wk->field_0x330->item_case;
    switch (step) {
    case 0:
        if (Key.trg & 0x40000000) {
            wk->field_0x330->loadCursor();
            g_p_Item_piece = (itemPiece*)wk->field_0x330->ptrPiece(wk->field_0x330->board);
            change(1, wk);
        } else if (Key.trg & 0x80000000) {
            if (wk->field_0x330->ptrPiece(wk->field_0x330->board)) {
                pzlPiece* piece = wk->field_0x330->ptrPiece(wk->field_0x330->board);
                bool is_extra = false;
                u16 id, item_id;

                if (piece == wk->field_0x330->extra) {
                    is_extra = true;
                }
                if (g_p_Item_piece == wk->field_0x330->extra) {
                    is_extra = true;
                }
                id = piece->item->id;
                item_id = g_p_Item_piece->item->id;
                if (piece != g_p_Item_piece) {
                    if (ItemMgr.combine(piece->item, g_p_Item_piece->item, 0)) {
                        if (is_extra == true) {
                            wk->field_0x330->giveupExtraPiece();
                        }
                        if (id != piece->item->id) {
                            pieceModelSet((itemPiece*)piece);
                            pieceModelOrientation(wk, (itemPiece*)piece);
                        }
                        if (item_id != g_p_Item_piece->item->id) {
                            pieceModelSet(g_p_Item_piece);
                            pieceModelOrientation(wk, g_p_Item_piece);
                        }
                        wk->field_0x330->rehash();
                        change(0, wk);
                        SndCall(0, combineSe(item_id), NULL, 0, 0, NULL);
                    } else {
                        u32 no;

                        if (partsMessageCk(piece->item->id, g_p_Item_piece->item->id, &no)) {
                            messageSet(wk, no);
                            step = 1;
                        }
                        SndCall(0, 7, NULL, 0, 0, NULL);
                    }
                } else {
                    SndCall(0, 7, NULL, 0, 0, NULL);
                }
            } else {
                SndCall(0, 7, NULL, 0, 0, NULL);
            }
        } else {
            int ret = wk->field_0x330->selPiece(wk->field_0x330->board, 0);

            if (ret) {
                wk->field_0x2d8 |= 1;
                SndCall(0, 6, NULL, 0, 0, NULL);
            }
            switch (ret) {
            case 1:
                board->cursor_y = board->size_y() - 1;
                break;
            case 2:
                board->cursor_y = 0;
                break;
            case 3:
                if (other->getPieceNum()) {
                    wk->field_0x330->board = other;
                    board = wk->field_0x330->board;
                }
                board->cursor_x = board->size_x() - 1;
                break;
            case 4:
                if (other->getPieceNum()) {
                    wk->field_0x330->board = other;
                    board = wk->field_0x330->board;
                }
                board->cursor_x = 0;
                break;
            }
        }
        break;
    case 1:
        if (messageEndCk(wk)) {
            messageDelete(wk);
            step = 0;
        }
        break;
    }
}

void PieceCombine::quit(SUB_SCREEN* wk)
{
    sideBoardEnd(wk);
}

static inline void commandFadeOut(PieceCommand* list)
{
    for (int i = 0; i < list->num * 2 + 6; i++) {
        list->unit[i]->field_0xb2 |= 0xF;
    }
}

void PieceCommand::init(SUB_SCREEN* wk)
{
    Vec corner;
    Vec center;
    Vec pos;
    int corner_type;
    u8 type = commandType(g_p_Item_piece->item);

    center.x = wk->field_0x330->board->w * 0.5f;
    center.y = wk->field_0x330->board->h * 0.5f;
    pos.x = g_p_Item_piece->x;
    pos.y = g_p_Item_piece->y;
    if (wk->field_0x330->item_case->search(g_p_Item_piece)) {
        is_left = 0;
    } else {
        is_left = 1;
    }
    if (pos.y > center.y - 0.5f) {
        is_up = 1;
    } else {
        is_up = 0;
    }
    commandUnit(type, unit, &num, is_left);
    for (int i = 0; i < num * 2 + 6; i++) {
        unit[i]->field_0xb2 &= 0xF0;
        unit[i]->field_0x00 |= 8;
    }
    if (is_left) {
        corner_type = is_up ? CORNER_LD : CORNER_LU;
    } else {
        corner_type = is_up ? CORNER_RD : CORNER_RU;
    }
    pieceCorner(g_p_Item_piece, &corner, corner_type);
    worldToScreen(&corner, &unit[0]->field_0xc0);
    if (is_up) {
        unit[0]->field_0xc0.y += unit[2]->field_0x124;
    }
    step = 0;
    old_cursor = 1;
    wk->field_0x2dc = 0;
    SndCall(0, 4, NULL, 0, 0, NULL);
}

void PieceCommand::move(SUB_SCREEN* wk)
{
    static int command = COMMAND_USE;
    Vec corner;
    int corner_type;

    wk->field_0x2d7 = 1;
    if (is_left) {
        corner_type = is_up ? CORNER_LD : CORNER_LU;
    } else {
        corner_type = is_up ? CORNER_RD : CORNER_RU;
    }
    pieceCorner(g_p_Item_piece, &corner, corner_type);
    worldToScreen(&corner, &unit[0]->field_0xc0);
    if (is_up) {
        unit[0]->field_0xc0.y += unit[2]->field_0x124;
    }
    switch (step) {
    case 0: {
        if (Key.trg & 0x40000000) {
            commandFadeOut(this);
            change(0, wk);
            SndCall(0, 5, NULL, 0, 0, NULL);
            break;
        }
        if (Key.trg & 0x80000000) {
            int ret = 0;

            switch (commandType(g_p_Item_piece->item)) {
            case 0:
                switch (wk->field_0x2dc) {
                case 0:
                    command = COMMAND_EQUIP;
                    break;
                case 1:
                    command = COMMAND_EXAMINE;
                    break;
                case 2:
                    command = COMMAND_DUMP;
                    break;
                }
                break;
            case 1:
                switch (wk->field_0x2dc) {
                case 0:
                    command = COMMAND_EQUIP;
                    break;
                case 1:
                    command = COMMAND_RELOAD;
                    break;
                case 2:
                    command = COMMAND_EXAMINE;
                    break;
                case 3:
                    command = COMMAND_DUMP;
                    break;
                }
                break;
            case 2:
                switch (wk->field_0x2dc) {
                case 0:
                    command = COMMAND_EQUIP;
                    break;
                case 1:
                    command = COMMAND_RELOAD;
                    break;
                case 2:
                    command = COMMAND_COMBINE;
                    break;
                case 3:
                    command = COMMAND_EXAMINE;
                    break;
                case 4:
                    command = COMMAND_DUMP;
                    break;
                }
                break;
            case 3:
                switch (wk->field_0x2dc) {
                case 0:
                    command = COMMAND_COMBINE;
                    break;
                case 1:
                    command = COMMAND_EXAMINE;
                    break;
                case 2:
                    command = COMMAND_DUMP;
                    break;
                }
                break;
            case 6:
                switch (wk->field_0x2dc) {
                case 0:
                    command = COMMAND_REMOVE;
                    break;
                case 1:
                    command = COMMAND_EXAMINE;
                    break;
                case 2:
                    command = COMMAND_DUMP;
                    break;
                }
                break;
            case 4:
                switch (wk->field_0x2dc) {
                case 0:
                    command = COMMAND_USE;
                    break;
                case 1:
                    command = COMMAND_EXAMINE;
                    break;
                case 2:
                    command = COMMAND_DUMP;
                    break;
                }
                break;
            case 7:
                switch (wk->field_0x2dc) {
                case 0:
                    command = COMMAND_EXAMINE;
                    break;
                case 1:
                    command = COMMAND_DUMP;
                    break;
                }
                break;
            case 8:
                switch (wk->field_0x2dc) {
                case 0:
                    command = COMMAND_USE;
                    break;
                case 1:
                    command = COMMAND_EQUIP;
                    break;
                case 2:
                    command = COMMAND_EXAMINE;
                    break;
                case 3:
                    command = COMMAND_DUMP;
                    break;
                }
                break;
            case 5:
            default:
                switch (wk->field_0x2dc) {
                case 0:
                    command = COMMAND_USE;
                    break;
                case 1:
                    command = COMMAND_COMBINE;
                    break;
                case 2:
                    command = COMMAND_EXAMINE;
                    break;
                case 3:
                    command = COMMAND_DUMP;
                    break;
                }
                break;
            case 9:
                switch (wk->field_0x2dc) {
                case 0:
                    command = COMMAND_EXAMINE;
                    break;
                }
                break;
            }
            if (command == COMMAND_COMBINE || command == COMMAND_EXAMINE) {
                commandFadeOut(this);
                wk->field_0x330->saveCursor();
            }
            switch (command) {
            case COMMAND_EQUIP:
                if (pG->field_0x7eea != 1) {
                    if (wk->field_0x30 & 2) {
                        commandFadeOut(this);
                        step = 3;
                        messageSet(wk, 0x27);
                        break;
                    }
                    ret = ItemMgr.arm(g_p_Item_piece->item);
                    if (ret) {
                        wk->field_0x330->rehash();
                        commandFadeOut(this);
                    }
                }
                break;
            case COMMAND_RELOAD: {
                u16 bullet = 0;
                pzlPiece* extra = NULL;

                if (wk->field_0x330->extra) {
                    extra = wk->field_0x330->extra;
                    bullet = extra->item->num;
                }
                ret = ItemMgr.reload(g_p_Item_piece->item, 1);
                if (wk->field_0x330->extra && bullet != extra->item->num) {
                    wk->field_0x330->giveupExtraPiece();
                }
                break;
            }
            case COMMAND_COMBINE:
                change(1, wk);
                SndCall(0, 9, NULL, 0, 0, NULL);
                return;
            case COMMAND_REMOVE:
                g_p_Item_piece->item->attached = 0;
                ret = 1;
                if (itemType(ItemMgr.weapon_id) == ITEM_TYPE_WEAPON) {
                    ItemMgr.arm(ItemMgr.equip);
                }
                break;
            case COMMAND_USE:
                if (pSUB && pSUB->id == 3 && !SYS_CK(SYSTEM_FLAG_13)) {
                    step = 1;
                    answer = 0;
                    SndCall(0, 4, NULL, 0, 0, NULL);
                    return;
                }
                ItemMgr.target = 0;
                ret = ItemMgr.use(g_p_Item_piece->item);
                if (ret) {
                    wk->field_0x3e4 = 1;
                }
                break;
            case COMMAND_EXAMINE:
                wk->field_0x2b8 = g_p_Item_piece->item;
                wk->field_0x2bc = MapMgr.at(2);
                change(2, wk);
                SndCall(0, 0x1A, NULL, 0, 0, NULL);
                return;
            case COMMAND_DUMP:
                step = 1;
                answer = 1;
                SndCall(0, 0x2A, NULL, 0, 0, NULL);
                return;
            }
            if (ret == 1) {
                wk->field_0x330->rehash();
                commandFadeOut(this);
                change(0, wk);
                SndCall(0, 8, NULL, 0, 0, NULL);
                break;
            }
            SndCall(0, 7, NULL, 0, 0, NULL);
        }
        if (Key.rep & 0x1000000) {
            wk->field_0x2dc--;
        } else if (Key.rep & 0x2000000) {
            wk->field_0x2dc++;
        }
        wk->field_0x2dc = wk->field_0x2dc < 0 ? num - 1 : wk->field_0x2dc > num - 1 ? 0 : wk->field_0x2dc;
        if (Key.rep & 0x3000000) {
            SndCall(0, 0xA, NULL, 0, 0, NULL);
        }
        if (old_cursor != wk->field_0x2dc) {
            for (int i = 0; i < num; i++) {
                if (i == wk->field_0x2dc) {
                    unit[i * 2 + 6]->field_0x00 |= 8;
                } else {
                    unit[i * 2 + 6]->field_0x00 &= ~8;
                }
            }
            old_cursor = wk->field_0x2dc;
        }
        break;
    }
    case 1: {
        int id_class = ID_COMMAND_L;
        int no = 0;
        ID_UNIT* line;

        switch (command) {
        case COMMAND_USE:
            no = 0x70;
            break;
        case COMMAND_DUMP:
            no = 0x80;
            break;
        }
        switch (is_left) {
        case 0:
            id_class = ID_COMMAND_L;
            break;
        case 1:
            id_class = ID_COMMAND_R;
            break;
        }
        for (int i = 0; i < CONFIRM_NUM; i++) {
            confirm[i] = IdSub.unitPtr(no + i, (ID_CLASS)id_class);
            confirm[i]->field_0x00 |= 8;
            confirm[i]->field_0xb2 &= 0xF0;
        }
        line = unit[wk->field_0x2dc * 2 + 6];
        PSVECAdd(&line->field_0xc0, &line->field_0x90->field_0xc0, &confirm[0]->field_0xc0);
        step = 2;
    }
    case 2:
        if (Key.trg & 0x40000000) {
            for (int i = 0; i < CONFIRM_NUM; i++) {
                confirm[i]->field_0xb2 |= 0xF;
            }
            step = 0;
            SndCall(0, 5, NULL, 0, 0, NULL);
        } else if (Key.trg & 0x80000000) {
            int ret = 0;
            bool is_message = false;

            switch (command) {
            case COMMAND_USE:
                if (answer == 0) {
                    ItemMgr.target = 0;
                } else {
                    ItemMgr.target = 1;
                }
                if (ItemMgr.target == 1) {
                    switch (wk->field_0x22c) {
                    case -1:
                        ret = 0;
                        step = 3;
                        messageSet(wk, 0x26);
                        is_message = true;
                        break;
                    case 0:
                        ret = 0;
                        step = 3;
                        messageSet(wk, 0x25);
                        is_message = true;
                        break;
                    case 1:
                        ret = ItemMgr.use(g_p_Item_piece->item);
                        break;
                    }
                } else {
                    ret = ItemMgr.use(g_p_Item_piece->item);
                }
                if (ret) {
                    if (ItemMgr.target == 0) {
                        wk->field_0x3e4 = 1;
                    } else {
                        wk->field_0x3e8 = 1;
                    }
                    SndCall(0, 8, NULL, 0, 0, NULL);
                } else {
                    SndCall(0, 7, NULL, 0, 0, NULL);
                }
                break;
            case COMMAND_DUMP:
                if (answer == 0) {
                    ret = ItemMgr.dumpAll(g_p_Item_piece->item);
                    SndCall(0, 0xD, NULL, 0, 0, NULL);
                } else {
                    SndCall(0, 5, NULL, 0, 0, NULL);
                }
                break;
            }
            commandFadeOut(this);
            for (int i = 0; i < CONFIRM_NUM; i++) {
                confirm[i]->field_0xb2 |= 0xF;
            }
            if (ret) {
                wk->field_0x330->rehash();
                if (wk->field_0x330->side_board->getPieceNum() == 0) {
                    wk->field_0x330->salvCursor();
                }
            }
            if (!is_message) {
                change(0, wk);
            }
        } else {
            s8 old_answer = answer;

            if (Key.trg & 0x8000000) {
                answer--;
            } else if (Key.trg & 0x4000000) {
                answer++;
            }
            answer = answer < 0 ? 0 : answer > 1 ? 1 : answer;
            if (old_answer != answer) {
                SndCall(0, 0xA, NULL, 0, 0, NULL);
            }
            confirm[5]->field_0x00 &= ~8;
            confirm[7]->field_0x00 &= ~8;
            if (answer == 0) {
                confirm[5]->field_0x00 |= 8;
            } else {
                confirm[7]->field_0x00 |= 8;
            }
        }
        break;
    case 3:
        if (messageEndCk(wk)) {
            messageDelete(wk);
            change(0, wk);
        }
        break;
    }
}

void PieceCommand::quit(SUB_SCREEN* wk)
{
    sideBoardEnd(wk);
}

void CaseChange::init(SUB_SCREEN* wk)
{
    unit = IdSub.unitPtr(0xFE, (ID_CLASS)ID_CASE);
    unit2 = IdSub.unitPtr(0xFD, (ID_CLASS)ID_CASE);
    step = 0;
}

void CaseChange::move(SUB_SCREEN* wk)
{
    switch (step) {
    case 0:
        if (start_init) {
            start_init(wk);
        }
        step++;
    case 1:
        if (start_check == NULL || start_check(wk) == 1) {
            step++;
        }
        break;
    case 2:
        unit->field_0xb2 |= 0xF;
        unit2->field_0xb2 |= 0xF;
        step++;
        break;
    case 3:
        if ((unit->field_0xb9 & 1) && (unit2->field_0xb9 & 4)) {
            wk->field_0x330->quit();
            delete wk->field_0x330;
            wk->field_0x32e = wk->field_0x32f;
            wk->field_0x330 = new pzlPlayer;
            if (!wk->field_0x330->init(wk->field_0x32e)) {
                delete wk->field_0x330;
            }
            pieceModelInit(wk);
            step++;
        }
        break;
    case 4:
        unit->field_0xb2 &= 0xF0;
        unit2->field_0xb2 &= 0xF0;
        step++;
        if (is_wait == 0) {
            step++;
        }
        break;
    case 5:
        if ((unit->field_0xb9 & 1) && (unit2->field_0xb9 & 4)) {
            step++;
        }
        break;
    case 6:
        if (end_init) {
            end_init(wk);
        }
        step++;
    case 7:
        if (end_check == NULL || end_check(wk) == 1) {
            change(0, wk);
        }
        break;
    }
}

void CaseChange::quit(SUB_SCREEN* wk) {}

/* What can be done with an item: which one of the lists of commands */
static int commandType(cItem* item)
{
    int type;

    switch (itemType(item->id)) {
    case ITEM_TYPE_WEAPON:
    case ITEM_TYPE_GRENADE:
        type = 0;
        break;
    case ITEM_TYPE_BULLET:
    case ITEM_TYPE_TREASURE:
    case ITEM_TYPE_12:
        type = 3;
        break;
    case ITEM_TYPE_4:
        type = 7;
        break;
    case ITEM_TYPE_PARTS:
        type = item->attached == 0 ? 3 : 6;
        break;
    case ITEM_TYPE_RECOVER:
        switch (item->id) {
        case 0x08:
        case 0x09:
        case 0x0A:
            type = 8;
            break;
        case 0x19:
        case 0x1C:
        case 0xA8:
            type = 3;
            break;
        default:
            type = itemCombineCheck(item->id) ? 5 : 4;
            break;
        }
        break;
    case ITEM_TYPE_14:
        type = 9;
        break;
    default:
        type = itemCombineCheck(item->id) ? 5 : 4;
        break;
    }
    return type;
}

/* The pictures of a list of commands: its frame, then two for each command */
static void commandUnit(u8 type, ID_UNIT** unit, s8* num, int is_left)
{
    ID_CLASS id_class = (ID_CLASS)(is_left == 0 ? ID_COMMAND_L : ID_COMMAND_R);

    switch (type) {
    case 0:
        unit[0] = IdSub.unitPtr(0x00, id_class);
        unit[1] = IdSub.unitPtr(0x01, id_class);
        unit[2] = IdSub.unitPtr(0x02, id_class);
        unit[3] = IdSub.unitPtr(0x03, id_class);
        unit[4] = IdSub.unitPtr(0x0A, id_class);
        unit[5] = IdSub.unitPtr(0x0B, id_class);
        *num = 3;
        unit[6] = IdSub.unitPtr(0x04, id_class);
        unit[7] = IdSub.unitPtr(0x05, id_class);
        unit[8] = IdSub.unitPtr(0x06, id_class);
        unit[9] = IdSub.unitPtr(0x07, id_class);
        unit[10] = IdSub.unitPtr(0x08, id_class);
        unit[11] = IdSub.unitPtr(0x09, id_class);
        break;
    case 1:
        unit[0] = IdSub.unitPtr(0x10, id_class);
        unit[1] = IdSub.unitPtr(0x11, id_class);
        unit[2] = IdSub.unitPtr(0x12, id_class);
        unit[3] = IdSub.unitPtr(0x13, id_class);
        unit[4] = IdSub.unitPtr(0x1C, id_class);
        unit[5] = IdSub.unitPtr(0x1D, id_class);
        *num = 4;
        unit[6] = IdSub.unitPtr(0x14, id_class);
        unit[7] = IdSub.unitPtr(0x15, id_class);
        unit[8] = IdSub.unitPtr(0x16, id_class);
        unit[9] = IdSub.unitPtr(0x17, id_class);
        unit[10] = IdSub.unitPtr(0x18, id_class);
        unit[11] = IdSub.unitPtr(0x19, id_class);
        unit[12] = IdSub.unitPtr(0x1A, id_class);
        unit[13] = IdSub.unitPtr(0x1B, id_class);
        break;
    case 2:
        unit[0] = IdSub.unitPtr(0x20, id_class);
        unit[1] = IdSub.unitPtr(0x21, id_class);
        unit[2] = IdSub.unitPtr(0x22, id_class);
        unit[3] = IdSub.unitPtr(0x23, id_class);
        unit[4] = IdSub.unitPtr(0x2E, id_class);
        unit[5] = IdSub.unitPtr(0x2F, id_class);
        *num = 5;
        unit[6] = IdSub.unitPtr(0x24, id_class);
        unit[7] = IdSub.unitPtr(0x25, id_class);
        unit[8] = IdSub.unitPtr(0x26, id_class);
        unit[9] = IdSub.unitPtr(0x27, id_class);
        unit[10] = IdSub.unitPtr(0x28, id_class);
        unit[11] = IdSub.unitPtr(0x29, id_class);
        unit[12] = IdSub.unitPtr(0x2A, id_class);
        unit[13] = IdSub.unitPtr(0x2B, id_class);
        unit[14] = IdSub.unitPtr(0x2C, id_class);
        unit[15] = IdSub.unitPtr(0x2D, id_class);
        break;
    case 3:
        unit[0] = IdSub.unitPtr(0x30, id_class);
        unit[1] = IdSub.unitPtr(0x31, id_class);
        unit[2] = IdSub.unitPtr(0x32, id_class);
        unit[3] = IdSub.unitPtr(0x33, id_class);
        unit[4] = IdSub.unitPtr(0x3A, id_class);
        unit[5] = IdSub.unitPtr(0x3B, id_class);
        *num = 3;
        unit[6] = IdSub.unitPtr(0x34, id_class);
        unit[7] = IdSub.unitPtr(0x35, id_class);
        unit[8] = IdSub.unitPtr(0x36, id_class);
        unit[9] = IdSub.unitPtr(0x37, id_class);
        unit[10] = IdSub.unitPtr(0x38, id_class);
        unit[11] = IdSub.unitPtr(0x39, id_class);
        break;
    case 4:
        unit[0] = IdSub.unitPtr(0x40, id_class);
        unit[1] = IdSub.unitPtr(0x41, id_class);
        unit[2] = IdSub.unitPtr(0x42, id_class);
        unit[3] = IdSub.unitPtr(0x43, id_class);
        unit[4] = IdSub.unitPtr(0x4A, id_class);
        unit[5] = IdSub.unitPtr(0x4B, id_class);
        *num = 3;
        unit[6] = IdSub.unitPtr(0x44, id_class);
        unit[7] = IdSub.unitPtr(0x45, id_class);
        unit[8] = IdSub.unitPtr(0x46, id_class);
        unit[9] = IdSub.unitPtr(0x47, id_class);
        unit[10] = IdSub.unitPtr(0x48, id_class);
        unit[11] = IdSub.unitPtr(0x49, id_class);
        break;
    case 5:
        unit[0] = IdSub.unitPtr(0x50, id_class);
        unit[1] = IdSub.unitPtr(0x51, id_class);
        unit[2] = IdSub.unitPtr(0x52, id_class);
        unit[3] = IdSub.unitPtr(0x53, id_class);
        unit[4] = IdSub.unitPtr(0x5C, id_class);
        unit[5] = IdSub.unitPtr(0x5D, id_class);
        *num = 4;
        unit[6] = IdSub.unitPtr(0x54, id_class);
        unit[7] = IdSub.unitPtr(0x55, id_class);
        unit[8] = IdSub.unitPtr(0x56, id_class);
        unit[9] = IdSub.unitPtr(0x57, id_class);
        unit[10] = IdSub.unitPtr(0x58, id_class);
        unit[11] = IdSub.unitPtr(0x59, id_class);
        unit[12] = IdSub.unitPtr(0x5A, id_class);
        unit[13] = IdSub.unitPtr(0x5B, id_class);
        break;
    case 6:
        unit[0] = IdSub.unitPtr(0x90, id_class);
        unit[1] = IdSub.unitPtr(0x91, id_class);
        unit[2] = IdSub.unitPtr(0x92, id_class);
        unit[3] = IdSub.unitPtr(0x93, id_class);
        unit[4] = IdSub.unitPtr(0x9A, id_class);
        unit[5] = IdSub.unitPtr(0x9B, id_class);
        *num = 3;
        unit[6] = IdSub.unitPtr(0x94, id_class);
        unit[7] = IdSub.unitPtr(0x95, id_class);
        unit[8] = IdSub.unitPtr(0x96, id_class);
        unit[9] = IdSub.unitPtr(0x97, id_class);
        unit[10] = IdSub.unitPtr(0x98, id_class);
        unit[11] = IdSub.unitPtr(0x99, id_class);
        break;
    case 7:
        unit[0] = IdSub.unitPtr(0x60, id_class);
        unit[1] = IdSub.unitPtr(0x61, id_class);
        unit[2] = IdSub.unitPtr(0x62, id_class);
        unit[3] = IdSub.unitPtr(0x63, id_class);
        unit[4] = IdSub.unitPtr(0x68, id_class);
        unit[5] = IdSub.unitPtr(0x69, id_class);
        *num = 2;
        unit[6] = IdSub.unitPtr(0x64, id_class);
        unit[7] = IdSub.unitPtr(0x65, id_class);
        unit[8] = IdSub.unitPtr(0x66, id_class);
        unit[9] = IdSub.unitPtr(0x67, id_class);
        break;
    case 8:
        unit[0] = IdSub.unitPtr(0xA0, id_class);
        unit[1] = IdSub.unitPtr(0xA1, id_class);
        unit[2] = IdSub.unitPtr(0xA2, id_class);
        unit[3] = IdSub.unitPtr(0xA3, id_class);
        unit[4] = IdSub.unitPtr(0xAC, id_class);
        unit[5] = IdSub.unitPtr(0xAD, id_class);
        *num = 4;
        unit[6] = IdSub.unitPtr(0xA4, id_class);
        unit[7] = IdSub.unitPtr(0xA5, id_class);
        unit[8] = IdSub.unitPtr(0xA6, id_class);
        unit[9] = IdSub.unitPtr(0xA7, id_class);
        unit[10] = IdSub.unitPtr(0xA8, id_class);
        unit[11] = IdSub.unitPtr(0xA9, id_class);
        unit[12] = IdSub.unitPtr(0xAA, id_class);
        unit[13] = IdSub.unitPtr(0xAB, id_class);
        break;
    case 9:
        unit[0] = IdSub.unitPtr(0xB0, id_class);
        unit[1] = IdSub.unitPtr(0xB1, id_class);
        unit[2] = IdSub.unitPtr(0xB2, id_class);
        unit[3] = IdSub.unitPtr(0xB3, id_class);
        unit[4] = IdSub.unitPtr(0xB6, id_class);
        unit[5] = IdSub.unitPtr(0xB7, id_class);
        *num = 1;
        unit[6] = IdSub.unitPtr(0xB4, id_class);
        unit[7] = IdSub.unitPtr(0xB5, id_class);
        break;
    }
}
