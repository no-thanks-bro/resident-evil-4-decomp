#ifndef SCR_SMD_H
#define SCR_SMD_H

#include "types.h"
#include "vec.h"
#include "obj02.h"

class cEm;
struct TEXPalette;
class cObj;
class cSmd;
struct tagVec;

/* How an object of the room moves and looks */
struct SMX_DATA {
    u8 group;          /* 0x00 */
    u8 type;           /* 0x01: how it moves, 0 = not */
    u8 ot_kind;        /* 0x02 */
    u8 field_0x03;     /* 0x03 */
    u32 light_mask;    /* 0x04 */
    u32 flag;          /* 0x08: SmxSetFlag */
    _GXColor color;    /* 0x0C */
    OBJ_SCR_WORK work; /* 0x10 */
    float field_0x88;  /* 0x88 */
    float field_0x8c;  /* 0x8C */
};

struct cSmxData {
    u8 version;
    u8 num;       /* 0x1 */
    u8 field_0x02[0xE];
    SMX_DATA data[1]; /* 0x10 */
};

/* An object of the room */
struct SMD_WORK {
    Vec pos;
    Vec ang;           /* 0x10 */
    Vec sca;           /* 0x20 */
    u8 bin_no;         /* 0x30 */
    u8 tpl_no;         /* 0x31 */
    u8 mot_no;         /* 0x32: 0xFF = none */
    u8 group;          /* 0x33: 0xFE = none, 0xFF = no object */
    u8 field_0x34[4];
    u32 flag;          /* 0x38: 0x10 = model, 0x40 = motion from the common file */
    u8 field_0x3c[4];
};

/* The file with the objects of a room */
class cSmd {
public:
    u8 version;
    u8 flag;           /* 0x01: 0x1 = with a table of further numbers */
    u16 num;           /* 0x02 */
    u32 bin_ofs;       /* 0x04 */
    u32 tpl_ofs;       /* 0x08 */
    u32 mot_ofs;       /* 0x0C */
    u32 table_num;     /* 0x10: without the flag the objects begin here */
    u32 table[1];      /* 0x14 */

    SMD_WORK* getWorkPtr(int no);
    u32 getBinPtr(int no);
    u32 getTplPtr(int no);
    u32 getMotPtr(int no);
    u32 getWorkNum();
};

int SmdInit(cSmd*, cSmxData*, cSmd*);
void SmdClear(int);
void SmdSetup(int);
void SmxSetFlag(cObj*, u32);
cObj* SmdGetObjPtr(int);
int SmdGetObjNum();
SMD_WORK* SmdGetWorkPtr(int);
cObj* SmdGetGroupObjPtr(int);
cObj* SmdGetGroupObjPtr2(int);
cObj* SmdGetGroupNext(cObj*);
void SmdSetTrans(int, int);
cObj* SetObjSmd(u32, u32, const tagVec&, const tagVec&, u8, bool);

#endif
