#ifndef PZL_H
#define PZL_H

#include "types.h"

struct cItem;
class pzlBoard;
class pzlPiece;

struct ITEM_PIECE_INFO {
};

struct pieceData {
};

class pzlPiece {
public:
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
    enum CELL_STATE { CELL_STATE_0 };

    int init(u8, u8, u8);
    void quit();
    int getPieceNum();
    int search(pzlPiece*);
    int search(u16);
    int ckInsideWall(pzlPiece*);
    int outPiece(pzlPiece*);
    int putPiece(pzlPiece*);
    int lapPiece(pzlPiece*);
    int getPiece(s8, s8);
    int rmPiece(pzlPiece*);
    int rmPiece(s8, s8);
    int cell(s8, s8);
    int cellState(s8, s8);
    void clearState(CELL_STATE);
};

class pzlPlayer {
public:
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

int searchItemPieceData(u16, ITEM_PIECE_INFO*);
int searchItemModelData(u16, ITEM_PIECE_INFO*);
int PutInCase(u16, u16, u32);

#endif
