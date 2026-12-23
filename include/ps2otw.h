#ifndef PS2OTW_H
#define PS2OTW_H

#include "types.h"
#include "ps2gif.h"
#include "ps2vif1.h"

struct TEXHeader;
struct tagVec;

enum OT_TYPE {
    OT_TYPE_0, OT_TYPE_01, OT_TYPE_02, OT_TYPE_03, OT_TYPE_04,
    OT_TYPE_09 = 0x09, OT_TYPE_0B = 0x0B, OT_TYPE_0C = 0x0C, OT_TYPE_0E = 0x0E
};

class OTW : public PS2VIF1, public PS2GIF {
public:
    u128* vif1_start; /* 0x08 */
    u128* vif1_ptr;   /* 0x0C */
    u128* gif_start;  /* 0x10 */
    u128* gif_ptr;    /* 0x14 */

    OTW();
    virtual ~OTW();

    void Init();
    static void OtReset();
    void ClearOt(OT_TYPE);
    static void Render();
    int Capacity(OT_TYPE);
    void Open();
    void Close();
    void Append(void*, void (*)(void*), OT_TYPE, u16);
    static void ExecOt(OT_TYPE);
    void InsEND();
    void InsCLT(const TEXHeader*);
    void InsCLTNonTexture(const TEXHeader*, int);
    void InsTEX(const TEXHeader*, u32);
    void InsP32(const TEXHeader*, u32);
    void InsIMG(u32, u16, u16, u16, u16, u16, u16, u16);

    // static variable: clt_packet
    // static variable: tex_packet
    // static variable: ot_depth_tbl
    // static variable: ot
    // static variable: store_num
};

int sphere_clip(tagVec*, float);
void OtSort(tagVec*, float, float, OT_TYPE, u16&);

#endif
