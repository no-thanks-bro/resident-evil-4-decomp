#ifndef PS2TRANS_H
#define PS2TRANS_H

#include "types.h"

class OTW;
struct TEXHeader;
class cModel;
class cModelInfo;
struct tagVec;

struct WEIGHT {
    u8 field_0x00;                   /* 0x00 ? */
    u8 field_0x01[2];                /* 0x01 ? */
    u8 field_0x03;                   /* 0x03 ? */
    u8 field_0x04;                   /* 0x04 ? */
    u8 field_0x05;                   /* 0x05 ? */
    u8 field_0x06[0x2];              /* 0x06 */
    /* size 0x8 or more */
};

struct cPolyHeader {
    u8 field_0x00;                   /* 0x00 ? */
    u8 field_0x01;                   /* 0x01 ? */
    u8 field_0x02[0x2];              /* 0x02 */
    u8 field_0x04;                   /* 0x04 ? */
    u8 field_0x05;                   /* 0x05 ? */
    u8 field_0x06;                   /* 0x06 ? */
    u8 field_0x07;                   /* 0x07 ? */
    u8 field_0x08[0x2];              /* 0x08 */
    u8 field_0x0a;                   /* 0x0A ? */
    u8 field_0x0b[0x1];              /* 0x0B */
    u32 num;                         /* 0x0C: how many polygons, or an offset to their packets */
    /* size 0x10 */
};

void Trans_before();
void UpdateMtx();
void AppendModelOt(cModel*);
void InsertPacket(cModel*);
void InsertPacketSCR(cModel*);
void InsertPacketSS(cModel*);
float calc_src_col(tagVec&, tagVec&, cModel*);
void uv_animate(cModelInfo*);
int TexBlend(const cPolyHeader*, cModelInfo*, TEXHeader*&);
void MakeWeightPalette(const WEIGHT*, cModel*, int, float ((*)[4])[4]);
void specular_setup(const cPolyHeader*, const cModelInfo*, const TEXHeader*, const float (*)[4], const tagVec&, u32&, OTW*);
void calc_specular_mtx(cModel*, float (*)[4]);

#endif
