#ifndef PS2TRANS_H
#define PS2TRANS_H

#include "types.h"

class OTW;
struct TEXHeader;
class cModel;
class cModelInfo;
struct tagVec;

/* A matrix that is made from up to three parts of the model. */
struct WEIGHT {
    u8 parts[3];                     /* 0x00: the numbers of the parts */
    u8 num;                          /* 0x03: how many */
    u8 rate[4];                      /* 0x04: how much of each, in percent */
    /* size 0x8 */
};

struct cPolyHeader {
    u8 flag;                         /* 0x00: 4 = with alpha, 0x13 = with a highlight */
    u8 tex_no;                       /* 0x01 */
    u8 field_0x02[0x2];              /* 0x02 */
    u8 spec_tex_no;                  /* 0x04: the picture of the highlight */
    u8 spec_r;                       /* 0x05 */
    u8 spec_g;                       /* 0x06 */
    u8 spec_b;                       /* 0x07 */
    u8 field_0x08[0x2];              /* 0x08 */
    u8 spec_size;                    /* 0x0A: in hundredths, 0 = 50 */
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
