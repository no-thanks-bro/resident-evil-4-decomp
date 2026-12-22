#ifndef PZL_H
#define PZL_H

#include "types.h"
#include "vec.h"

struct pieceData;
class cModel;
struct cItem;
class pzlBoard;
class pzlPiece;

struct ITEM_PIECE_INFO {
    u16 field_0x00;                  /* 0x00 */
    u8 field_0x02[0x4e];             /* 0x02 */
    s32 field_0x50;                  /* 0x50 ? */
    s32 field_0x54;                  /* 0x54 ? */
    u16 field_0x58;                  /* 0x58 ? */
    u8 field_0x5a[0x2];              /* 0x5A */
    /* size 0x5C or more */
};

struct pieceData {
    s8 field_0x00;                   /* 0x00 */
    s8 field_0x01;                   /* 0x01 */
    u8 field_0x02[0x2];              /* 0x02 */
    float field_0x04;                /* 0x04 */
    float field_0x08;                /* 0x08 */
    s8 field_0x0c;                   /* 0x0C ? */
    u8 field_0x0d[0x3];              /* 0x0D */
    /* size 0x10 or more */
};

class pzlPiece {
public:
    u8 field_0x00;                   /* 0x00 */
    u8 field_0x01[0x3];              /* 0x01 */
    pieceData* field_0x04;           /* 0x04 ? */
    u8 field_0x08[0x4];              /* 0x08 */
    float field_0x0c;                /* 0x0C */
    Vec field_0x10;                  /* 0x10 ? */
    s8 field_0x20;                   /* 0x20 ? */
    u8 field_0x21;                   /* 0x21 */
    u8 field_0x22[0x2];              /* 0x22 */
    cItem* field_0x24;               /* 0x24 */
    cModel* field_0x28;              /* 0x28 */
    /* size 0x30 or more */

    enum MIRROR_DIR { MIRROR_DIR_0 };
    enum ROTATE_DIR { ROTATE_DIR_0 };

    void orientation(s8);
    void rotate(ROTATE_DIR);
    void mirror(MIRROR_DIR);
    void init(pieceData*);
    float ver0_x();
    float ver0_y();
    int size_x();
    int size_y();
    void snap();
    int shape(s8, s8);
};

class pzlBoard {
public:
    s32 field_0x00;                  /* 0x00 */
    s8 field_0x04;                   /* 0x04 ? */
    s8 field_0x05;                   /* 0x05 */
    u8 field_0x06;                   /* 0x06 */
    u8 field_0x07[0x1];              /* 0x07 */
    void* field_0x08;                /* 0x08 */
    u8 field_0x0c[0x4];              /* 0x0C */
    float field_0x10;                /* 0x10 */
    float field_0x14[3];             /* 0x14 */
    u8 field_0x20[3][0x10];          /* 0x20 ?: float first in each */
    s8 field_0x50;                   /* 0x50 ? */
    s8 field_0x51;                   /* 0x51 ? */
    s8 field_0x52;                   /* 0x52 */
    s8 field_0x53;                   /* 0x53 */
    /* size 0x54 or more */

    enum CELL_STATE { CELL_STATE_0 };

    int init(u8, u8, u8);
    void quit();
    int getPieceNum();
    int search(pzlPiece*);
    int search(u16);
    int ckInsideWall(pzlPiece*);
    int outPiece(pzlPiece*);
    int putPiece(pzlPiece*);
    pzlPiece* lapPiece(pzlPiece*);
    pzlPiece* getPiece(s8, s8);
    int rmPiece(pzlPiece*);
    pzlPiece* rmPiece(s8, s8);
    int cell(s8, s8);
    int cellState(s8, s8);
    void clearState(CELL_STATE);
};

class pzlPlayer {
public:
    pzlBoard* field_0x00;            /* 0x00 */
    pzlBoard* field_0x04;            /* 0x04 */
    void* field_0x08;                /* 0x08 */
    u8 field_0x0c;                   /* 0x0C */
    u8 field_0x0d[0x3];              /* 0x0D */
    pzlPiece* field_0x10;            /* 0x10 */
    pzlPiece* field_0x14;            /* 0x14 ? */
    float field_0x18;                /* 0x18 */
    float field_0x1c;                /* 0x1C */
    s8 field_0x20;                   /* 0x20 */
    u8 field_0x21[0x3];              /* 0x21 */
    pzlBoard* field_0x24;            /* 0x24 */
    pzlBoard* field_0x28;            /* 0x28 ? */
    u8 field_0x2c;                   /* 0x2C */
    u8 field_0x2d;                   /* 0x2D */
    u8 field_0x2e[0x2];              /* 0x2E */
    pzlBoard* field_0x30;            /* 0x30 */
    /* size 0x34 or more */

    int init(u32);
    void quit();
    int pieceNum();
    int piecePtr(int);
    int piecePtr(cItem*);
    void save();
    int appendExtraPiece(cItem*);
    int removeExtraPiece();
    void inHandExtraPiece();
    void giveupExtraPiece();
    int selPiece(pzlBoard*, u32);
    int ptrPiece(pzlBoard*);
    void getPiece(pzlBoard*);
    int putPiece(pzlBoard*);
    int relPiece(pzlBoard*);
    int chgPiece(pzlBoard*);
    int cmbPiece(pzlBoard*);
    int movePiece();
    void rehash();
    void saveCursor();
    void loadCursor();
    void salvCursor();
};

pieceData* searchItemPieceData(u16, ITEM_PIECE_INFO*);
int searchItemModelData(u16, ITEM_PIECE_INFO*);
int PutInCase(u16, u16, u32);

#endif
