#ifndef PZL_H
#define PZL_H

#include "types.h"
#include "vec.h"

class cModel;
struct cItem;

/* The form of a piece: '1' in shape = this cell is filled, line by line. */
struct pieceData {
    s8 w;                            /* 0x00 */
    s8 h;                            /* 0x01 */
    float ofs_x;                     /* 0x04: from the first cell to the middle */
    float ofs_y;                     /* 0x08 */
    char shape[64];                  /* 0x0C */
};

struct ITEM_PIECE_MODEL {
    u32 bin;                         /* 0x00 */
    u32 tpl;                         /* 0x04 */
};

struct ITEM_PIECE_INFO {
    u16 id;                          /* 0x00: 0xFFFF = the end of the table */
    pieceData piece;                 /* 0x04 */
    ITEM_PIECE_MODEL model;          /* 0x50 */
};

/* A piece in the case, or in the hand. */
class pzlPiece {
public:
    enum MIRROR_DIR { MIRROR_X, MIRROR_Y };
    enum ROTATE_DIR { ROTATE_R, ROTATE_L };

    u8 flag;                         /* 0x00: bit 0 = in use */
    pieceData* data;                 /* 0x04 */
    u8 field_0x08[0x4];              /* 0x08 */
    float ofs_x;                     /* 0x0C: from the first cell to the middle, as it is turned now */
    float ofs_y;                     /* 0x10 */
    float x;                         /* 0x14: the middle on the board */
    float y;                         /* 0x18 */
    u8 field_0x1c[0x4];              /* 0x1C */
    s8 dir;                          /* 0x20: 0-3 turned, 4-7 mirrored and turned */
    u8 state;                        /* 0x21: 1 = on a board, 2 = in the hand */
    cItem* item;                     /* 0x24 */
    cModel* model;                   /* 0x28 */

    bool isFree() { return (flag ^ 1) & 1; }
    bool isInHand() { return (state >> 1) & 1; }

    void orientation(s8);
    void rotate(ROTATE_DIR);
    void mirror(MIRROR_DIR);
    void init(pieceData*);
    float ver0_x();
    float ver0_y();
    s8 size_x();
    s8 size_y();
    void snap();
    bool shape(s8, s8);
};

/* A piece as the screens know it */
class itemPiece : public pzlPiece {
};

/* A field of cells: the case, and the one beside it. */
class pzlBoard {
public:
    enum CELL_STATE {
        CELL_FILL = 0x01,
        CELL_OUT = 0x02,             /* not on the board */
        CELL_FRAME = 0x40,           /* directly at its edge */
        CELL_ALL = 0xFF
    };

    u8* cells;                       /* 0x00: CELL_STATE */
    s8 w;                            /* 0x04 */
    s8 h;                            /* 0x05 */
    u8 piece_num;                    /* 0x06: how many piece can hold */
    pzlPiece** piece;               /* 0x08 */
    Mtx mtx __attribute__((aligned(16))); /* 0x10 */
    s8 cursor_x;                     /* 0x50 */
    s8 cursor_y;                     /* 0x51 */
    s8 wall_side;                    /* 0x52: where a piece leaves the frame: 1 = left, 2 = right, 3 = above, 4 = below */
    s8 out_side;                     /* 0x53: where a piece is completely outside, the same */

    static float m_grid_size;        /* of a cell in the world */

    s8 size_x() { return w; }
    s8 size_y() { return h; }
    static void setGridSize(float size) { m_grid_size = size; }
    static float getGridSize() { return m_grid_size; }

    bool init(u8, u8, u8);
    void quit();
    u8 getPieceNum();
    bool search(pzlPiece*);
    bool search(u16);
    bool ckInsideWall(pzlPiece*);
    bool outPiece(pzlPiece*);
    bool putPiece(pzlPiece*);
    pzlPiece* lapPiece(pzlPiece*);
    pzlPiece* getPiece(s8, s8);
    bool rmPiece(pzlPiece*);
    pzlPiece* rmPiece(s8, s8);
    u8* cell(s8, s8);
    int cellState(s8, s8);
    void clearState(CELL_STATE);
};

class pzlPlayer {
public:
    pzlBoard* item_case;             /* 0x00 */
    pzlBoard* side_board;            /* 0x04: beside the case */
    pzlPiece* piece;                /* 0x08 */
    u8 piece_num;                    /* 0x0C */
    pzlPiece* hand;                 /* 0x10: the piece in the hand */
    pzlPiece* extra;                /* 0x14: the piece of an item that was just found */
    float hand_x;                    /* 0x18: where the piece in the hand was before */
    float hand_y;                    /* 0x1C */
    s8 hand_dir;                     /* 0x20 */
    pzlBoard* hand_board;            /* 0x24 */
    pzlBoard* save_board;            /* 0x28: from saveCursor */
    s8 save_x;                       /* 0x2C */
    s8 save_y;                       /* 0x2D */
    pzlBoard* board;                 /* 0x30: the one with the cursor */

    bool init(u32);
    void quit();
    int getArrayNum() { return piece_num; }
    pzlPiece* getArray(int i) { return &piece[i]; }
    int pieceNum();
    pzlPiece* piecePtr(int);
    pzlPiece* piecePtr(cItem*);
    void save();
    bool appendExtraPiece(cItem*);
    bool removeExtraPiece();
    void inHandExtraPiece();
    void giveupExtraPiece();
    int selPiece(pzlBoard*, u32);
    pzlPiece* ptrPiece(pzlBoard*);
    void getPiece(pzlBoard*);
    bool putPiece(pzlBoard*);
    bool relPiece(pzlBoard*);
    bool chgPiece(pzlBoard*);
    pzlPiece* cmbPiece(pzlBoard*);
    int movePiece();
    void rehash();
    void saveCursor();
    void loadCursor();
    void salvCursor();
};

extern ITEM_PIECE_INFO piece_info[];

pieceData* searchItemPieceData(u16, ITEM_PIECE_INFO*);
ITEM_PIECE_MODEL* searchItemModelData(u16, ITEM_PIECE_INFO*);
int PutInCase(u16, u16, u32);

#endif
