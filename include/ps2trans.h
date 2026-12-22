#ifndef PS2TRANS_H
#define PS2TRANS_H

#include "types.h"

class OTW;
struct TEXHeader;
class cModel;
class cModelInfo;
struct tagVec;

struct WEIGHT {
};

struct cPolyHeader {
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
