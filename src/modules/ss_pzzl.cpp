#include "cockpit.h"
#include "dvd.h"
#include "em.h"
#include "examine.h"
#include "fade.h"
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
#include "new.h"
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

pzlPiece* g_p_Item_piece;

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
void modelFieldDisp(cModel* model, u32 color, u8 type);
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
INCLUDE_ASM(drawGridLine__FP10SUB_SCREEN);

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
INCLUDE_ASM(pieceTblInit__FP10SUB_SCREEN);

/* Puts the model of a piece where it lies. */
INCLUDE_ASM(pieceModelOrientation__FP10SUB_SCREENP9itemPiece);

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
INCLUDE_ASM(modelFieldDisp__FP6cModelUiUc);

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
    case 0x34:
    case 0x37:
    case 0x41:
    case 0x53:
        ret = WeaponId2ChargeNum(item->id, item->chargeLevel()) == 0x8000;
        break;
    case 0x6D:
        ret = true;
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
INCLUDE_ASM(pieceModelDisp__FP10SUB_SCREEN);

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
INCLUDE_ASM(caseModelMove__FUi);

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

INCLUDE_ASM(move__10SsPzzlMainP10SUB_SCREEN);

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
    case ITEM_TYPE_BULLET:
        return 0x29;
    default:
        return 0x28;
    case ITEM_TYPE_RECOVER:
        return 0x27;
    }
}

INCLUDE_ASM(move__12PzzlThinkingP10SUB_SCREEN);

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

static bool messageEndCk()
{
    if (cMes.getMes(1)->flag & 2) {
        return true;
    }
    return false;
}

static void messageDelete()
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

INCLUDE_ASM(move__11PieceSelectP10SUB_SCREEN);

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

INCLUDE_ASM(move__12PieceCombineP10SUB_SCREEN);

void PieceCombine::quit(SUB_SCREEN* wk)
{
    sideBoardEnd(wk);
}

/* At the corner of the piece that is nearest to the middle */
static inline void commandPos(PieceCommand* list)
{
    Vec corner;

    pieceCorner(g_p_Item_piece, &corner, list->is_left ? (list->is_up ? CORNER_LD : CORNER_LU) : (list->is_up ? CORNER_RD : CORNER_RU));
    worldToScreen(&corner, &list->unit[0]->field_0xc0);
    if (list->is_up) {
        list->unit[0]->field_0xc0.y += list->unit[2]->field_0x124;
    }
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

INCLUDE_ASM(move__12PieceCommandP10SUB_SCREEN);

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
