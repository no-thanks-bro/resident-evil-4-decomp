#ifndef PS2OTW_H
#define PS2OTW_H

#include "types.h"
#include "ps2gif.h"
#include "ps2ot.h"
#include "ps2vif1.h"

struct TEXHeader;
struct tagVec;

/* The ordering tables */
enum OT_TYPE {
    OT_TYPE_0, OT_TYPE_01, OT_TYPE_02, OT_TYPE_03, OT_TYPE_04, OT_TYPE_05, OT_TYPE_06, OT_TYPE_07, OT_TYPE_08,
    OT_TYPE_09, OT_TYPE_0A, OT_TYPE_0B, OT_TYPE_0C, OT_TYPE_0D, OT_TYPE_0E, OT_TYPE_0F, OT_TYPE_NUM = 0x12
};

class OTW : public PS2VIF1, PS2GIF {
public:
    u128* vif1_start; /* 0x08 */
    u128* vif1_ptr;   /* 0x0C */
    u128* gif_start;  /* 0x10 */
    u128* gif_ptr;    /* 0x14 */

    OTW();
    virtual ~OTW();

    static void Init();
    static void OtReset();
    static void ClearOt(OT_TYPE type);
    static void Render();
    static u32 Capacity(OT_TYPE type);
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

    static const u32 clt_packet[8][4];
    static const u32 tex_packet[8][4];
    static const u32 ot_depth_tbl[OT_TYPE_NUM];
    static PS2OT* ot[OT_TYPE_NUM];
    static u32 store_num;
};

int sphere_clip(tagVec*, float);
void OtSort(tagVec*, float, float, OT_TYPE, u16&);

#endif
