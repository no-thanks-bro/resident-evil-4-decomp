#include "ps2trans.h"
#include "new.h"
#include "TexRender.h"
#include "camera.h"
#include "eeregs.h"
#include "esp_sub.h"
#include "foot_shadow.h"
#include "global.h"
#include "libvu0.h"
#include "main.h"
#include "main_sub.h"
#include "model.h"
#include "ps2_dealtim2.h"
#include "ps2global.h"
#include "ps2gx.h"
#include "ps2mtx.h"
#include "ps2otw.h"
#include "shape.h"
#include "ps2vif1.h"
#include "trans_light.h"
#include "vu0math.h"
#include "vu0model.h"
#include "vu0packet.h"
#include "vu0ps2mtx.h"

/* A point or a normal of a model that changes its shape */
struct SHAPE_VTX {
    s16 x;
    s16 y;
    s16 z;
    s16 mtx; /* 0x6: the number of its matrix */
};

/* The part of a model for shapes */
struct MODEL_SHAPE_DATA {
    u32 uv;   /* offsets from the top of the model */
    u32 field_0x04;
    u32 nrm;
    u16 num;  /* 0xC: how many points */
};

struct SHAPE_UV {
    s16 u;
    s16 v;
};

/* A corner of a polygon: the numbers of its parts */
struct SHAPE_INDEX {
    u16 pos;
    u16 nrm;
    u16 col;
    u16 uv;
};

/* The register for the depth buffer, field by field */
struct GS_ZBUF {
    u64 ZBP : 9;
    u64 pad09 : 15;
    u64 PSM : 8;
    u64 ZMSK : 1;
    u64 pad33 : 31;
};

union ZBUF_REG {
    u64 value;
    GS_ZBUF bits;
};

/* What a list of polygons begins with. */
struct POLY_PACKET {
    u16 next;     /* 0x0: where its second part is */
    u8 two;       /* 0x2: it has a second part */
    u8 num;       /* 0x3: how many matrices */
    u8 matrix[1]; /* 0x4: their numbers */
};

void shape_trans(cModel* model, cModelInfo* info, f32 scale, u32 light_adr, const tagVec& amb, const tagVec& mat);
void specular_trans(cModel* model, cModelInfo* info, f32 scale, u32 light_adr, const tagVec& amb, const tagVec& mat);
static void shape_quads(cModel* model, const SHAPE_VTX* vtx, const SHAPE_VTX* nrm_tbl, const SHAPE_UV* uv, const Mtx* mtx, const tagVec& amb,
    const tagVec& mat, u8*& list);
static void shape_triangles(cModel* model, const SHAPE_VTX* vtx, const SHAPE_VTX* nrm_tbl, const SHAPE_UV* uv, const Mtx* mtx, const tagVec& amb,
    const tagVec& mat, u8*& list);
static void shape_strip(cModel* model, const SHAPE_VTX* vtx, const SHAPE_VTX* nrm_tbl, const SHAPE_UV* uv, const Mtx* mtx, const tagVec& amb,
    const tagVec& mat, u8*& list);
void InsertPacketThermo(cModel* model);
void InsertPacketSCRThermo(cModel* model);

/* The ways to blend a list of polygons with the picture: mixed or added by the alpha of the polygons, added or mixed by a fixed share */
static const u64 alpha_tbl[] = {
    SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80),
    SCE_GS_SET_ALPHA(0, 2, 0, 1, 0x80),
    SCE_GS_SET_ALPHA(0, 2, 2, 1, 0x80),
    SCE_GS_SET_ALPHA(0, 1, 2, 1, 0x80),
};
static TEXHeader blend_tex; /* the picture that TexBlend() puts in place of another one */
static f32 pos_scale;       /* the size of one step in the numbers of a shape */
static f32 nrm_scale;
static f32 uv_scale;

/* The code for the vector unit: num quadwords go to its memory at adr. */
static inline u32 VifUnpack(u32 num, u32 adr) { return 0x6C000000 | (num << 16 | adr); }

/* The lights go to one of two places, in turns; gives the place. */
static inline u32 LightPacket(OTW* otw)
{
    ps2gl.light_flip ^= 1;
    u32 adr = ps2gl.light_flip ? 0x32E : 0x33E;
    AppendQuad(otw, DMA_CNT(16), 0x01000404, VifUnpack(16, adr));
    for (int i = 0; i < 4; i++) {
        AppendMatrix(otw, ((const Mtx*)ps2gl.light)[i]);
    }
    return adr;
}

/* The matrices from the parts of a model to the camera, into the scratch pad. */
static inline void MatrixPalette(cModel* model)
{
    Mtx* mtx = (Mtx*)SCRATCH_PAD;
    if (model->parts_num == 1 && model->be_flag & 0x40000000) {
        PSMTXConcat(pG->camera.view, model->parts->mat, mtx[0]);
    } else {
        LoadViewMatrix(pG->camera.view);
        for (u32 i = 0; i < model->parts_num; i++) {
            cParts* parts = model->getPartsPtr(i);
            if (parts) {
                ConcatViewMatrix(parts->mat, parts->offset_mat, mtx[i]);
            }
        }
    }
}

/* The registers for a list of polygons. */
static inline void SetDrawEnv(OTW* otw, u64 zbuf, u64 frame, u64 test, u64 alpha, u64 tex1, u64 tex0, u64 miptbp1)
{
    StoreQuad(otw, DmaTag(12, 0, ID_CNT, 0, 0, 0), VIF_FLUSH, VIF_DIRECT(5));
    StoreQuad(otw, GifTag(4, 1, 0, 0, 0, 1), 0xE);
    StoreQuad(otw, 0, SCE_GS_NOP);
    StoreQuad(otw, zbuf, SCE_GS_ZBUF_1);
    StoreQuad(otw, frame, SCE_GS_FRAME_1);
    StoreQuad(otw, test, SCE_GS_TEST_1);
    StoreQuad(otw, 0, 0, VIF_FLUSHA, VIF_DIRECT(6));
    StoreQuad(otw, GifTag(5, 1, 0, 0, 0, 1), 0xE);
    StoreQuad(otw, 0, SCE_GS_TEXFLUSH);
    StoreQuad(otw, alpha, SCE_GS_ALPHA_1);
    StoreQuad(otw, tex1, SCE_GS_TEX1_1);
    StoreQuad(otw, tex0, SCE_GS_TEX0_1);
    StoreQuad(otw, miptbp1, SCE_GS_MIPTBP1_1);
}

/* The same for the highlights, in the second set of registers. */
static inline void SetSpecularEnv(OTW* otw)
{
    StoreQuad(otw, DmaTag(6, 0, ID_CNT, 0, 0, 0), 0, VIF_DIRECT(6));
    StoreQuad(otw, GifTag(5, 1, 0, 0, 0, 1), 0xE);
    StoreQuad(otw, SCE_GS_SET_ZBUF(0xE0, SCE_GS_PSMZ24, 0), SCE_GS_ZBUF_2);
    if (PS2VIF1::current_type == MPGTYPE_SSCRN) {
        StoreQuad(otw, SCE_GS_SET_FRAME(0x70, 8, 0, 0), SCE_GS_FRAME_2);
    } else {
        StoreQuad(otw, SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000), SCE_GS_FRAME_2);
    }
    StoreQuad(otw, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_2);
    if (PS2VIF1::current_type == MPGTYPE_SSCRN) {
        StoreQuad(otw, SCE_GS_SET_ALPHA(0, 2, 1, 1, 0x80), SCE_GS_ALPHA_2);
    } else {
        StoreQuad(otw, SCE_GS_SET_ALPHA(0, 2, 2, 1, 0x80), SCE_GS_ALPHA_2);
    }
    StoreQuad(otw, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_2);
}

/* The matrices of the camera, and the registers that stay the same for all models. */
void Trans_before()
{
    ps2gl.clip_matrix(ZNEAR, ZFAR);
    CameraCurrentProjection();
    if (SYS_CK(SYSTEM_FLAG_14)) {
        pG->status_flag[3] |= 0x10000000;
        SetScissorState();
    }
    OTW otw;
    otw.Open();
    AppendQuad(&otw, DMA_CNT(18), 0x01000404, 0x6C080000);
    AppendMatrix(&otw, ps2gl.proj);
    AppendMatrix(&otw, ps2gl.clip);
    AppendQuad(&otw, 0, 0, 0x01000404, 0x6C04034E);
    AppendMatrix(&otw, ps2gl.screen);
    AppendQuad(&otw, 0, 0, VIF_FLUSHE, VIF_DIRECT(4));
    AppendQuad(&otw, SCE_GIF_SET_TAG(3, 1, 0, 0, 0, 1), 0xE);
    AppendQuad(&otw, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_1);
    AppendQuad(&otw, SCE_GS_SET_CLAMP(0, 0, 0x3F0, 0, 0x3F0, 0), SCE_GS_CLAMP_1);
    AppendQuad(&otw, SCE_GS_SET_CLAMP(0, 0, 0x3F0, 0, 0x3F0, 0), SCE_GS_CLAMP_2);
    otw.Close();
}

/* The matrices of the camera again, after they changed in the middle of the picture. */
void UpdateMtx()
{
    ps2gl.clip_matrix(ZNEAR, ZFAR);
    CameraCurrentProjection();
    OTW otw;
    otw.Open();
    u64 nop = 0;
    AppendQuad(&otw, DMA_CNT(9), nop);
    AppendQuad(&otw, 0, 0x10000000, 0x01000404, 0x6C080000);
    AppendMatrix(&otw, ps2gl.proj);
    AppendMatrix(&otw, ps2gl.clip);
    otw.Close();
}

/* Puts a model into the list for drawing that its kind asks for. */
void AppendModelOt(cModel* model)
{
    Vec pos;
    f32 size = 0.0f;
    cLightInfo* info = &model->light_info;
    cParts* parts;
    if (model->ot_kind != 6) {
        size = 999999.0f;
        if (!(model->be_flag & 0x1000)) {
            size = PSVECMag(&model->light_info.size);
            if (model->sca.x == model->sca.y && model->sca.x == model->sca.z) {
                size *= model->sca.x;
            } else if (model->sca.x > model->sca.y) {
                if (model->sca.x > model->sca.z) {
                    size *= model->sca.x;
                } else {
                    size *= model->sca.z;
                }
            } else {
                if (model->sca.y > model->sca.z) {
                    size *= model->sca.y;
                } else {
                    size *= model->sca.z;
                }
            }
        }
    }
    switch (model->ot_kind) {
    case 7:
        model->be_flag &= ~0x08000000;
        parts = model->getPartsPtr(info->parts - 1);
        PSMTXMultVecSR(parts->mat, &info->ofs, &pos);
        PSVECAdd(&pos, &parts->world, &pos);
        OtSort(&pos, size, 1.0f, OT_TYPE_0A, model->ot_no);
        if (model->ot_no == 0xFFFF) {
            return;
        }
        if (!STA_CK(STATUS_FLAG_25)) {
            model->otw.Append(model, (void (*)(void*))InsertPacket, OT_TYPE_0B, 0xFFFF);
        } else {
            model->otw.Append(model, (void (*)(void*))InsertPacketThermo, OT_TYPE_0B, 0xFFFF);
        }
        model->ot_type = 4;
        model->ot_no = 1;
        break;
    case 0:
        parts = model->getPartsPtr(0);
        pos = parts->world;
        model->ot_type = 6;
        break;
    case 1:
        parts = model->getPartsPtr(info->parts - 1);
        PSMTXMultVecSR(parts->mat, &info->ofs, &pos);
        PSVECAdd(&pos, &parts->world, &pos);
        model->ot_type = 10;
        break;
    case 2:
        parts = model->getPartsPtr(info->parts - 1);
        PSMTXMultVecSR(parts->mat, &info->ofs, &pos);
        PSVECAdd(&pos, &parts->world, &pos);
        model->ot_type = 4;
        model->ot_no = 4;
        break;
    case 3:
        parts = model->getPartsPtr(info->parts - 1);
        PSMTXMultVecSR(parts->mat, &info->ofs, &pos);
        PSVECAdd(&pos, &parts->world, &pos);
        model->ot_type = 4;
        model->ot_no = 2;
        break;
    case 4:
        parts = model->getPartsPtr(info->parts - 1);
        PSMTXMultVecSR(parts->mat, &info->ofs, &pos);
        PSVECAdd(&pos, &parts->world, &pos);
        model->ot_type = 4;
        model->ot_no = 1;
        break;
    case 5:
        parts = model->getPartsPtr(info->parts - 1);
        PSMTXMultVecSR(parts->mat, &info->ofs, &pos);
        PSVECAdd(&pos, &parts->world, &pos);
        model->ot_type = 9;
        model->ot_no = 1;
        break;
    case 6:
        model->ot_type = 14;
        model->ot_no = 1;
        break;
    case 8:
        parts = model->getPartsPtr(info->parts - 1);
        PSMTXMultVecSR(parts->mat, &info->ofs, &pos);
        PSVECAdd(&pos, &parts->world, &pos);
        model->ot_type = 11;
        break;
    }
    if (model->ot_kind != 6) {
        OtSort(&pos, size, 1.0f, (OT_TYPE)model->ot_type, model->ot_no);
    } else {
        OtSort(NULL, size, 0.0f, (OT_TYPE)model->ot_type, model->ot_no);
    }
    if (model->ot_no == 0xFFFF) {
        return;
    }
    if (model->model_type == 2) {
        if (!STA_CK(STATUS_FLAG_25)) {
            model->otw.Append(model, (void (*)(void*))InsertPacketSCR, (OT_TYPE)model->ot_type, model->ot_no);
        } else {
            model->otw.Append(model, (void (*)(void*))InsertPacketSCRThermo, (OT_TYPE)model->ot_type, model->ot_no);
        }
    } else if (STA_CK(STATUS_FLAG_09) || PS2VIF1::current_type == MPGTYPE_SSCRN) {
        model->otw.Append(model, (void (*)(void*))InsertPacketSS, (OT_TYPE)model->ot_type, model->ot_no);
    } else if (!STA_CK(STATUS_FLAG_25)) {
        model->otw.Append(model, (void (*)(void*))InsertPacket, (OT_TYPE)model->ot_type, model->ot_no);
    } else {
        model->otw.Append(model, (void (*)(void*))InsertPacketThermo, (OT_TYPE)model->ot_type, model->ot_no);
    }
}

/* Draws a model; its points are made from the matrices of its parts by the vector unit. */
void InsertPacket(cModel* model)
{
    if (!STA_CK(STATUS_FLAG_37) && model->foot_shadow && model->be_flag & 0x10) {
        DrawFootShadow(model);
    }
    model->otw.Open();
    cModelInfo* info = model->model_info;
    Vec amb = { 0.0f, 0.0f, 0.0f, 0.0f };
    Vec mat = { 0.0f, 0.0f, 0.0f, 0.0f };
    f32 scale = calc_src_col(amb, mat, model);
    ScaleByW(mat, amb);
    ZBUF_REG zbuf_reg;
    if (model->field_0x154 == 1) {
        zbuf_reg.value = 0;
        zbuf_reg.bits.ZBP = 0xE0;
        zbuf_reg.bits.PSM = SCE_GS_PSMZ24;
        zbuf_reg.bits.ZMSK = 1;
    } else {
        zbuf_reg.value = 0;
        zbuf_reg.bits.ZBP = 0xE0;
        zbuf_reg.bits.PSM = SCE_GS_PSMZ24;
        zbuf_reg.bits.ZMSK = 0;
    }
    u64 zbuf = zbuf_reg.value;
    u64 frame = SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000);
    u64 test_solid = SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 2);
    u64 test_alpha = SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2);
    u64 test = model->field_0x11f != 0xFF ? test_alpha : test_solid;
    u32 light_adr = LightPacket(&model->otw);
    u32 spec_adr = 0;
    MatrixPalette(model);
    Mtx* pad = (Mtx*)SCRATCH_PAD;
    Mtx mtx;
    u64 tex1 = 0;
    bool mip = false;
    if (PS2VIF1::specular == 1) {
        calc_specular_mtx(model, mtx);
    }
    do {
        if (!(info->be_flag & 0x8)) {
            info = info->next_info;
            continue;
        }
        if (model->ot_kind == 7) {
            if (model->be_flag & 0x08000000) {
                if (!(info->be_flag & 0x40)) {
                    info = info->next_info;
                    continue;
                }
            } else {
                if (info->be_flag & 0x40) {
                    info = info->next_info;
                    continue;
                }
            }
        }
        cPolyHeader* poly = (cPolyHeader*)info->field_0x20;
        cModelData* data = info->model_data;
        for (u32 i = 0; i < info->field_0x28; i++, poly++) {
            TEXHeader* tex = &info->tex_palette->header[poly->field_0x01];
            if (info->blend_flag & 0x4) {
                TexBlend(poly, info, tex);
                mip = true;
                tex1 = SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0);
            } else {
                PS2TEX::BuildTex(tex, &model->otw, tex1, mip);
            }
            if (PS2VIF1::specular == 1) {
                specular_setup(poly, info, tex, mtx, mat, spec_adr, &model->otw);
            }
            POLY_PACKET* pkt = (POLY_PACKET*)((u32)data + poly->num);
            u8* p = &pkt->num;
            u32 qwc = pkt->num * 4 + 3;
            u32 next = (u32)pkt + pkt->next;
            u32 alpha;
            if (model->model_type != 5) {
                alpha = tex->field_0x06;
            } else {
                alpha = 0;
            }
            if (ps2gl.field_0x270) {
                StoreQuad(&model->otw, DmaTag(qwc, 0, ID_CNT, 0, 0, 0), 0x01000404, VIF_UNPACK(qwc, 0x2E3));
            } else {
                StoreQuad(&model->otw, DmaTag(qwc, 0, ID_CNT, 0, 0, 0), 0x01000404, VIF_UNPACK(qwc, 0x298));
            }
            u8 num = *p++;
            StoreQuad(&model->otw, alpha & 1, light_adr, *(u32*)&scale, spec_adr);
            StoreQuad(&model->otw, *(u128*)&amb);
            StoreQuad(&model->otw, *(u128*)&mat);
            while (num--) {
                StoreMatrix(&model->otw, pad[*p++]);
            }
            StoreQuad(&model->otw, DmaTag(0, 0, ID_CALL, 0, ((u32)p + 0xF) & ~0xF, 0), 0);
            SetDrawEnv(&model->otw, zbuf, frame, test, alpha_tbl[info->field_0x34], tex1, tex->tex0, tex->miptbp1);
            if (PS2VIF1::specular == 1) {
                SetSpecularEnv(&model->otw);
            }
            if (STA_CK(STATUS_FLAG_19) && model->model_type == 6) {
                if (ps2gl.field_0x270) {
                    StoreQuad(&model->otw, DmaTag(0, 0, ID_CNT, 0, 0, 0), 0, VIF_MSCAL(38));
                } else {
                    StoreQuad(&model->otw, DmaTag(0, 0, ID_CNT, 0, 0, 0), 0, VIF_MSCAL(28));
                }
            } else {
                if (ps2gl.field_0x270) {
                    StoreQuad(&model->otw, DmaTag(0, 0, ID_CNT, 0, 0, 0), 0, VIF_MSCAL(10));
                } else {
                    StoreQuad(&model->otw, DmaTag(0, 0, ID_CNT, 0, 0, 0), 0, VIF_MSCAL(0));
                }
            }
            if (pkt->two) {
                StoreQuad(&model->otw, DmaTag(0, 0, ID_CALL, 0, next, 0), 0);
            }
            ps2gl.field_0x270 ^= 1;
        }
        info = info->next_info;
    } while (info);
    if (model->ot_kind == 7) {
        model->be_flag |= 0x08000000;
    }
    model->otw.Close();
}

/* A part of the scenery: it has one matrix. The vector unit works out what is needed to clip it (ClipModel) while the packet is written. */
void InsertPacketSCR(cModel* model)
{
    cModelInfo* info = model->model_info;
    Vec amb = { 0.0f, 0.0f, 0.0f, 0.0f };
    Vec mat = { 0.0f, 0.0f, 0.0f, 0.0f };
    f32 scale = calc_src_col(amb, mat, model);
    if (scale == 0.0f) {
        return;
    }
    uv_animate(info);
    ZBUF_REG zbuf_reg;
    if (model->field_0x154 == 1) {
        zbuf_reg.value = 0;
        zbuf_reg.bits.ZBP = 0xE0;
        zbuf_reg.bits.PSM = SCE_GS_PSMZ24;
        zbuf_reg.bits.ZMSK = 1;
    } else {
        zbuf_reg.value = 0;
        zbuf_reg.bits.ZBP = 0xE0;
        zbuf_reg.bits.PSM = SCE_GS_PSMZ24;
        zbuf_reg.bits.ZMSK = 0;
    }
    u64 zbuf = zbuf_reg.value;
    u64 frame = SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000);
    u64 test_solid = SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2);
    u64 test_alpha = SCE_GS_SET_TEST(1, 6, 0x40, 0, 0, 0, 1, 2);
    u64 test = model->field_0x11f != 0xFF ? test_alpha : test_solid;
    PS2GLOBAL* gl = &ps2gl; /* FAKE: a name for the first use only, it gives the registers and the number of constants kept over the loop */
    model->otw.Open();
    if (gl->field_0x270) {
        StoreQuad(&model->otw, DmaTag(11, 0, ID_CNT, 0, 0, 0), 0x01000404, VIF_UNPACK(11, 0x2E3));
    } else {
        StoreQuad(&model->otw, DmaTag(11, 0, ID_CNT, 0, 0, 0), 0x01000404, VIF_UNPACK(11, 0x298));
    }
    f32 rate = model->field_0x15c_b[1] == 0 ? 1.0f : 0.0f;
    StoreQuadF(&model->otw, *(u32*)&info->tex_anm.u, *(u32*)&info->tex_anm.v, scale, rate);
    StoreQuad(&model->otw, *(u128*)&amb);
    StoreQuad(&model->otw, *(u128*)&mat);
    cParts* parts = model->getPartsPtr(0);
    ClipModel(parts->mat, parts->offset_mat, ps2gl.view_proj, ps2gl.view_clip);
    u128* clip;
    Reserve(&model->otw, clip, 8);
    cModelData* data = info->model_data;
    cPolyHeader* poly = (cPolyHeader*)info->field_0x20;
    u64 tex1 = 0;
    bool mip = false;
    for (u32 i = 0; i < info->field_0x28; i++) {
        TEXHeader* tex = &info->tex_palette->header[poly->field_0x01];
        if (info->blend_flag & 0x4) {
            TexBlend(poly, info, tex);
            mip = true;
            tex1 = SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0);
        } else {
            PS2TEX::BuildTex(tex, &model->otw, tex1, mip);
        }
        POLY_PACKET* packet = (POLY_PACKET*)((u32)data + poly->num);
        u32 next = (u32)packet + packet->next;
        StoreQuad(&model->otw, DmaTag(0, 0, ID_CALL, 0, (u32)packet + 0x10, 0), 0);
        SetDrawEnv(&model->otw, zbuf, frame, test, alpha_tbl[info->field_0x34], tex1, tex->tex0, tex->miptbp1);
        if (ps2gl.field_0x270) {
            StoreQuad(&model->otw, DmaTag(0, 0, ID_CNT, 0, 0, 0), 0, VIF_MSCAL(24));
        } else {
            StoreQuad(&model->otw, DmaTag(0, 0, ID_CNT, 0, 0, 0), 0, VIF_MSCAL(20));
        }
        if (packet->two) {
            StoreQuad(&model->otw, DmaTag(0, 0, ID_CALL, 0, next, 0), 0);
        }
        poly++;
    }
    StoreClip(clip);
    model->otw.Close();
    ps2gl.field_0x270 ^= 1;
}

/* A model whose points are worked out here (shape_trans), or that has highlights. */
void InsertPacketSS(cModel* model)
{
    if (!STA_CK(STATUS_FLAG_37) && model->foot_shadow && model->be_flag & 0x10) {
        DrawFootShadow(model);
    }
    model->otw.Open();
    cModelInfo* info = model->model_info;
    Vec amb = { 0.0f, 0.0f, 0.0f, 0.0f };
    Vec mat = { 0.0f, 0.0f, 0.0f, 0.0f };
    f32 scale = calc_src_col(amb, mat, model);
    ScaleByW(mat, amb);
    u32 adr = LightPacket(&model->otw);
    MatrixPalette(model);
    do {
        if (!(info->be_flag & 0x8)) {
            info = info->next_info;
            continue;
        }
        if (info->model_data->field_0x20) {
            shape_trans(model, info, scale, adr, amb, mat);
        } else {
            specular_trans(model, info, scale, adr, amb, mat);
        }
        info = info->next_info;
    } while (info);
    model->otw.Close();
}

/* A model whose points move by themselves: the corners are worked out here, not by the vector unit. */
void shape_trans(cModel* model, cModelInfo* info, f32, u32, const tagVec& amb, const tagVec& mat)
{
    Mtx mtx[0x100];
    cModelData* data = info->model_data;
    MODEL_SHAPE_DATA* shape = (MODEL_SHAPE_DATA*)&data->field_0x30;
    const SHAPE_VTX* nrm = (const SHAPE_VTX*)((u32)data + shape->nrm);
    const SHAPE_UV* uv = (const SHAPE_UV*)((u32)data + data->field_0x30);
    MakeWeightPalette((const WEIGHT*)((u32)data + data->field_0x10), model, data->field_0x14, mtx);
    SHAPE_VTX* vtx = new SHAPE_VTX[shape->num];
    for (u32 i = 0; i < 5; i++) {
        if (i == 0) {
            ResetShape(info, (u32)vtx);
        }
        if (info->shape[i].data) {
            CalculateShape_new(info, info->shape[i].frame, info->shape[i].data, (u32)vtx);
        }
    }
    pos_scale = 1.0f / (1 << info->model_data->point_shift);
    nrm_scale = 1.0f / 127.0f;
    uv_scale = 1.0f / 256.0f;
    cPolyHeader* poly = (cPolyHeader*)info->field_0x20;
    for (u32 i = 0; i < info->field_0x28; i++) {
        TEXHeader* tex = &info->tex_palette->header[poly->field_0x01];
        PS2TEX::BuildTex(tex, &model->otw, 1);
        AppendQuad(&model->otw, DMA_CNT(4), VIF_FLUSHE, VIF_DIRECT(4));
        AppendGifTag(&model->otw, 3, 1, 0xE);
        AppendQuad(&model->otw, alpha_tbl[info->field_0x34], SCE_GS_ALPHA_1);
        AppendQuad(&model->otw, 0, SCE_GS_TEXFLUSH);
        AppendQuad(&model->otw, tex->tex0, SCE_GS_TEX0_1);
        u8* list = (u8*)(poly + 1);
        for (u32 j = 0; j < poly->num; j++) {
            u8 type = *list++ & 0xF8;
            list++;
            switch (type) {
            case 0x80:
                shape_quads(model, vtx, nrm, uv, mtx, amb, mat, list);
                break;
            case 0x90:
                shape_triangles(model, vtx, nrm, uv, mtx, amb, mat, list);
                break;
            case 0x98:
                shape_strip(model, vtx, nrm, uv, mtx, amb, mat, list);
                break;
            default:
                shape_strip(model, vtx, nrm, uv, mtx, amb, mat, list);
                break;
            }
        }
        poly = (cPolyHeader*)list;
    }
    delete[] vtx;
}

/* The place, the light and the texture of a corner. */
#define CALC_SHAPE_VERTEX(p, nm, uvq, c)          \
    p.x = vtx[idx->pos].x * pos_scale;            \
    p.y = vtx[idx->pos].y * pos_scale;            \
    p.z = vtx[idx->pos].z * pos_scale;            \
    p.w = 1.0f;                                   \
    nm.x = nrm_tbl[idx->nrm].x * nrm_scale;       \
    nm.y = nrm_tbl[idx->nrm].y * nrm_scale;       \
    nm.z = nrm_tbl[idx->nrm].z * nrm_scale;       \
    nm.w = 1.0f;                                  \
    uvq.x = uv[idx->uv].u * uv_scale;             \
    uvq.y = uv[idx->uv].v * uv_scale;             \
    uvq.z = 1.0f;                                 \
    uvq.w = 1.0f;                                 \
    PSMTXMultVec(mtx[vtx[idx->pos].mtx], &p, &p); \
    n = &nm;                                      \
    PSMTXMultVecSR(mtx[vtx[idx->pos].mtx], n, n); \
    PSMTXMultVec(ps2gl.proj, &p, &p);             \
    d = PSVECDotProduct(&nm, &dir[0]);            \
    if (d < 0.0f) {                               \
        d = 0.0f;                                 \
    }                                             \
    PSVECScale(&light[0], &tmp, d);               \
    PSVECScale(&tmp, &tmp, dir[0].w);             \
    PSVECAdd((Vec*)&amb, &tmp, &c);               \
    d = PSVECDotProduct(&nm, &dir[1]);            \
    if (d < 0.0f) {                               \
        d = 0.0f;                                 \
    }                                             \
    PSVECScale(&light[1], &tmp, d);               \
    PSVECScale(&tmp, &tmp, dir[1].w);             \
    PSVECAdd(&tmp, &c, &c);                       \
    c.x *= mat.x;                                 \
    c.y *= mat.y;                                 \
    c.z *= mat.z;                                 \
    c.w = 128.0f;                                 \
    if (c.x > 255.0f) {                           \
        c.x = 255.0f;                             \
    }                                             \
    if (c.y > 255.0f) {                           \
        c.y = 255.0f;                             \
    }                                             \
    if (c.z > 255.0f) {                           \
        c.z = 255.0f;                             \
    }                                             \
    q = 1.0f / p.w;                               \
    PSVECScale(&p, &p, q);                        \
    PSVECScale(&uvq, &uvq, q);

/* Quadrangles of a shape */
static void shape_quads(cModel* model, const SHAPE_VTX* vtx, const SHAPE_VTX* nrm_tbl, const SHAPE_UV* uv, const Mtx* mtx, const tagVec& amb,
    const tagVec& mat, u8*& list)
{
    Vec pos[4];
    Vec nrm[4];
    Vec st[4];
    Vec col[4];
    Vec dir[2];
    Vec light[2];
    Vec tmp;
    u16 num = *(u16*)list;
    list += 2;
    dir[0] = *(Vec*)ps2gl.light[0].pos;
    dir[1] = *(Vec*)ps2gl.light[1].pos;
    light[0] = *(Vec*)ps2gl.light[0].color;
    light[1] = *(Vec*)ps2gl.light[1].color;
    SHAPE_INDEX* idx = (SHAPE_INDEX*)list;
    AppendQuad(&model->otw, DMA_TAG(num * 3 + 1, 1), VIF_FLUSHE, VIF_DIRECT(num * 3 + 1));
    AppendQuad(&model->otw, SCE_GIF_SET_TAG(num, 1, 1, SCE_GS_SET_PRIM(4, 1, 1, 0, 1, 0, 0, 0, 0), 0, 3), 0x512);
    for (u32 i = 0; i < num; i += 4) {
        f32 d;
        f32 q;
        Vec* n;
        CALC_SHAPE_VERTEX(pos[0], nrm[0], st[0], col[0]);
        idx++;
        CALC_SHAPE_VERTEX(pos[1], nrm[1], st[1], col[1]);
        idx++;
        CALC_SHAPE_VERTEX(pos[2], nrm[2], st[2], col[2]);
        idx++;
        CALC_SHAPE_VERTEX(pos[3], nrm[3], st[3], col[3]);
        idx++;
        int ipos[4][4];
        int icol[5][4]; /* the last one is white */
        sceVu0FTOI4Vector(ipos[0], (f32*)&pos[0]);
        sceVu0FTOI4Vector(ipos[1], (f32*)&pos[1]);
        sceVu0FTOI4Vector(ipos[2], (f32*)&pos[2]);
        sceVu0FTOI4Vector(ipos[3], (f32*)&pos[3]);
        sceVu0FTOI0Vector(icol[0], (f32*)&col[0]);
        sceVu0FTOI0Vector(icol[1], (f32*)&col[1]);
        sceVu0FTOI0Vector(icol[2], (f32*)&col[2]);
        sceVu0FTOI0Vector(icol[3], (f32*)&col[3]);
        icol[4][0] = 0x80;
        icol[4][1] = 0x80;
        icol[4][2] = 0x80;
        icol[4][3] = 0x80;
        AppendQuad(&model->otw, *(u32*)&st[1].x, *(u32*)&st[1].y, *(u32*)&st[1].z, 0);
        AppendQuad(&model->otw, icol[1][0], icol[1][1], icol[1][2], icol[1][3]);
        AppendQuad(&model->otw, ipos[1][0], ipos[1][1], ipos[1][2], 0x8000);
        AppendQuad(&model->otw, *(u32*)&st[2].x, *(u32*)&st[2].y, *(u32*)&st[2].z, 0);
        AppendQuad(&model->otw, icol[2][0], icol[2][1], icol[2][2], icol[2][3]);
        AppendQuad(&model->otw, ipos[2][0], ipos[2][1], ipos[2][2], 0x8000);
        AppendQuad(&model->otw, *(u32*)&st[0].x, *(u32*)&st[0].y, *(u32*)&st[0].z, 0);
        AppendQuad(&model->otw, icol[0][0], icol[0][1], icol[0][2], icol[0][3]);
        AppendQuad(&model->otw, ipos[0][0], ipos[0][1], ipos[0][2], 0);
        AppendQuad(&model->otw, *(u32*)&st[3].x, *(u32*)&st[3].y, *(u32*)&st[3].z, 0);
        AppendQuad(&model->otw, icol[3][0], icol[3][1], icol[3][2], icol[3][3]);
        AppendQuad(&model->otw, ipos[3][0], ipos[3][1], ipos[3][2], 0);
    }
    list = (u8*)idx;
}

/* Triangles of a shape */
static void shape_triangles(cModel* model, const SHAPE_VTX* vtx, const SHAPE_VTX* nrm_tbl, const SHAPE_UV* uv, const Mtx* mtx, const tagVec& amb,
    const tagVec& mat, u8*& list)
{
    Vec pos[3];
    Vec nrm[3];
    Vec st[3];
    Vec col[3];
    Vec dir[2];
    Vec light[2];
    Vec tmp;
    u16 num = *(u16*)list;
    list += 2;
    dir[0] = *(Vec*)ps2gl.light[0].pos;
    dir[1] = *(Vec*)ps2gl.light[1].pos;
    light[0] = *(Vec*)ps2gl.light[0].color;
    light[1] = *(Vec*)ps2gl.light[1].color;
    SHAPE_INDEX* idx = (SHAPE_INDEX*)list;
    AppendQuad(&model->otw, DMA_TAG(num * 3 + 1, 1), VIF_FLUSHE, VIF_DIRECT(num * 3 + 1));
    AppendQuad(&model->otw, SCE_GIF_SET_TAG(num, 1, 1, SCE_GS_SET_PRIM(4, 1, 1, 0, 1, 0, 0, 0, 0), 0, 3), 0x512);
    for (u32 i = 0; i < num; i += 3) {
        f32 d;
        f32 q;
        Vec* n;
        CALC_SHAPE_VERTEX(pos[0], nrm[0], st[0], col[0]);
        idx++;
        CALC_SHAPE_VERTEX(pos[1], nrm[1], st[1], col[1]);
        idx++;
        CALC_SHAPE_VERTEX(pos[2], nrm[2], st[2], col[2]);
        idx++;
        int ipos[3][4];
        int icol[4][4]; /* the last one is white */
        icol[3][0] = 0x80;
        icol[3][1] = 0x80;
        icol[3][2] = 0x80;
        icol[3][3] = 0x80;
        sceVu0FTOI4Vector(ipos[0], (f32*)&pos[0]);
        sceVu0FTOI4Vector(ipos[1], (f32*)&pos[1]);
        sceVu0FTOI4Vector(ipos[2], (f32*)&pos[2]);
        sceVu0FTOI0Vector(icol[0], (f32*)&col[0]);
        sceVu0FTOI0Vector(icol[1], (f32*)&col[1]);
        sceVu0FTOI0Vector(icol[2], (f32*)&col[2]);
        AppendQuad(&model->otw, *(u32*)&st[0].x, *(u32*)&st[0].y, *(u32*)&st[0].z, 0);
        AppendQuad(&model->otw, icol[0][0], icol[0][1], icol[0][2], icol[0][3]);
        AppendQuad(&model->otw, ipos[0][0], ipos[0][1], ipos[0][2], 0x8000);
        AppendQuad(&model->otw, *(u32*)&st[1].x, *(u32*)&st[1].y, *(u32*)&st[1].z, 0);
        AppendQuad(&model->otw, icol[1][0], icol[1][1], icol[1][2], icol[1][3]);
        AppendQuad(&model->otw, ipos[1][0], ipos[1][1], ipos[1][2], 0x8000);
        AppendQuad(&model->otw, *(u32*)&st[2].x, *(u32*)&st[2].y, *(u32*)&st[2].z, 0);
        AppendQuad(&model->otw, icol[2][0], icol[2][1], icol[2][2], icol[2][3]);
        AppendQuad(&model->otw, ipos[2][0], ipos[2][1], ipos[2][2], 0);
    }
    list = (u8*)idx;
}

/* A strip of triangles of a shape */
static void shape_strip(cModel* model, const SHAPE_VTX* vtx, const SHAPE_VTX* nrm_tbl, const SHAPE_UV* uv, const Mtx* mtx, const tagVec& amb,
    const tagVec& mat, u8*& list)
{
    Vec pos;
    Vec nrm;
    Vec st;
    Vec col;
    Vec dir[2];
    Vec light[2];
    Vec tmp;
    u16 num = *(u16*)list;
    list += 2;
    dir[0] = *(Vec*)ps2gl.light[0].pos;
    dir[1] = *(Vec*)ps2gl.light[1].pos;
    light[0] = *(Vec*)ps2gl.light[0].color;
    light[1] = *(Vec*)ps2gl.light[1].color;
    SHAPE_INDEX* idx = (SHAPE_INDEX*)list;
    AppendQuad(&model->otw, DMA_TAG(num * 3 + 1, 1), VIF_FLUSHE, VIF_DIRECT(num * 3 + 1));
    AppendQuad(&model->otw, SCE_GIF_SET_TAG(num, 1, 1, SCE_GS_SET_PRIM(4, 1, 1, 0, 1, 0, 0, 0, 0), 0, 3), 0x512);
    for (u32 i = 0; i < num; i++) {
        f32 d;
        f32 q;
        Vec* n;
        CALC_SHAPE_VERTEX(pos, nrm, st, col);
        idx++;
        int out[2][4];
        sceVu0FTOI4Vector(out[0], (f32*)&pos);
        sceVu0FTOI0Vector(out[1], (f32*)&col);
        AppendQuad(&model->otw, *(u32*)&st.x, *(u32*)&st.y, *(u32*)&st.z, 0);
        AppendQuad(&model->otw, out[1][0], out[1][1], out[1][2], out[1][3]);
        AppendQuad(&model->otw, out[0][0], out[0][1], out[0][2], 0);
    }
    list = (u8*)idx;
}

/* Draws a model with highlights: each list of polygons twice, the second time with the texture of the highlights. */
void specular_trans(cModel* model, cModelInfo* info, f32 scale, u32 light_adr, const tagVec& amb, const tagVec& mat)
{
    Mtx mtx;
    ZBUF_REG zb;
    if (model->field_0x154 == 1) {
        zb.value = 0;
        zb.bits.ZBP = 0xE0;
        zb.bits.PSM = SCE_GS_PSMZ24;
        zb.bits.ZMSK = 1;
    } else {
        zb.value = 0;
        zb.bits.ZBP = 0xE0;
        zb.bits.PSM = SCE_GS_PSMZ24;
        zb.bits.ZMSK = 0;
    }
    u64 zbuf = zb.value;
    u64 frame = SCE_GS_SET_FRAME(0x70, 8, 0, 0);
    Mtx* pad = (Mtx*)SCRATCH_PAD;
    u64 test_solid = SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 2);
    u64 test_alpha = SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2);
    u64 test = model->field_0x11f != 0xFF ? test_alpha : test_solid;
    cPolyHeader* poly = (cPolyHeader*)info->field_0x20;
    cModelData* data = info->model_data;
    u32 spec_adr = 0;
    u64 tex1 = 0;
    bool mip = false;
    calc_specular_mtx(model, mtx);
    for (u32 i = 0; i < info->field_0x28; i++, poly++) {
        TEXHeader* tex = &info->tex_palette->header[poly->field_0x01];
        if (info->blend_flag & 0x4) {
            TexBlend(poly, info, tex);
            mip = true;
            tex1 = SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0);
        } else {
            PS2TEX::BuildTex(tex, &model->otw, tex1, mip);
        }
        specular_setup(poly, info, tex, mtx, mat, spec_adr, &model->otw);
        POLY_PACKET* pkt = (POLY_PACKET*)((u32)data + poly->num);
        u8* p = &pkt->num;
        u32 qwc = pkt->num * 4 + 3;
        u32 next = (u32)pkt + pkt->next;
        if (ps2gl.field_0x270) {
            StoreQuad(&model->otw, DmaTag(qwc, 0, ID_CNT, 0, 0, 0), 0x01000404, VIF_UNPACK(qwc, 0x2E3));
        } else {
            StoreQuad(&model->otw, DmaTag(qwc, 0, ID_CNT, 0, 0, 0), 0x01000404, VIF_UNPACK(qwc, 0x298));
        }
        u8 num = *p++;
        StoreQuad(&model->otw, tex->field_0x06 & 1, light_adr, *(u32*)&scale, spec_adr);
        StoreQuad(&model->otw, *(const u128*)&amb);
        StoreQuad(&model->otw, *(const u128*)&mat);
        while (num--) {
            OTW* otw = &model->otw;
            u128* next = otw->vif1_ptr;
            PutMatrix(next, pad[*p++]);
            otw->vif1_ptr = next;
        }
        StoreQuad(&model->otw, DmaTag(0, 0, ID_CALL, 0, ((u32)p + 0xF) & ~0xF, 0), 0);
        SetDrawEnv(&model->otw, zbuf, frame, test, alpha_tbl[info->field_0x34], tex1, tex->tex0, tex->miptbp1);
        SetSpecularEnv(&model->otw);
        if (ps2gl.field_0x270) {
            StoreQuad(&model->otw, DmaTag(0, 0, ID_CNT, 0, 0, 0), 0, VIF_MSCAL(10));
        } else {
            StoreQuad(&model->otw, DmaTag(0, 0, ID_CNT, 0, 0, 0), 0, VIF_MSCAL(0));
        }
        if (pkt->two) {
            StoreQuad(&model->otw, DmaTag(0, 0, ID_CALL, 0, next, 0), 0);
        }
        ps2gl.field_0x270 ^= 1;
    }
}

/* The two colours that the vector unit begins with; returns how much of the model is seen. */
float calc_src_col(tagVec& amb, tagVec& mat, cModel* model)
{
    if (model->be_flag & 0x20000) {
        _GXColor color = { 0x40, 0x40, 0x40, 0x40 };
        GXSetNumChans(1);
        GXSetChanCtrl(0, 0, 0, 0, 0, 2, 2);
        GXSetChanCtrl(2, 0, 0, 0, 0, 2, 2);
        GXSetChanAmbColor(4, color);
        GXSetChanMatColor(4, model->model_info->color);
    } else {
        LightSetModel(model);
    }
    if (model->model_type != 2) {
        f32 rate = model->alpha * model->alpha2 * model->model_info->field_0x44;
        if (rate <= 0.02f) {
            return 0.0f;
        }
        if (rate < 1.0f) {
            _GXColor color = model->model_info->color;
            color.a = color.a * rate;
            GXSetChanMatColor(4, color);
        }
    }
    PS2CHAN* chan = &ps2gl.chan[0];
    amb.x = 0.0f;
    amb.y = 0.0f;
    amb.z = 0.0f;
    amb.w = 0.0f;
    if (chan->mat_src == 0) {
        mat.x += (chan->mat.r + 1.0f) / 256.0f;
        mat.y += (chan->mat.g + 1.0f) / 256.0f;
        mat.z += (chan->mat.b + 1.0f) / 256.0f;
        mat.w += (chan->mat.a + 1.0f) / 256.0f;
    } else {
        mat.x = 1.0f;
        mat.y = 1.0f;
        mat.z = 1.0f;
        mat.w = 1.0f;
    }
    if (chan->amb_src == 0) {
        amb.x += (chan->amb.r + 1.0f) / 256.0f;
        amb.y += (chan->amb.g + 1.0f) / 256.0f;
        amb.z += (chan->amb.b + 1.0f) / 256.0f;
        PSVECScale((Vec*)&amb, (Vec*)&amb, 128.0f);
    }
    if (amb.x > 255.0f) {
        amb.x = 255.0f;
    }
    if (amb.y > 255.0f) {
        amb.y = 255.0f;
    }
    if (amb.z > 255.0f) {
        amb.z = 255.0f;
    }
    f32 scale;
    switch (model->color_scale) {
    case 0:
    case 1:
        switch (gxCsScale[model->color_scale]) {
        case 0:
            scale = 1.0f;
            break;
        case 1:
            scale = 2.0f;
            break;
        case 2:
            scale = 4.0f;
            break;
        case 4:
            scale = 0.75f;
            break;
        case 5:
            scale = 1.5f;
            break;
        case 3:
        default:
            scale = 0.5f;
            break;
        }
        break;
    case 5:
        scale = 1.0f;
        break;
    case 6:
        scale = 2.0f;
        break;
    case 2:
    case 3:
    case 4:
    default:
        scale = 0.5f;
        break;
    }
    amb.w = scale;
    return scale;
}

/* Moves the texture of a model on; the coordinates stay between 0 and 2. */
void uv_animate(cModelInfo* info)
{
    TEX_ANM* anm = &info->tex_anm;
    if (SPF_CK(STOP_FLAG_04)) {
        return;
    }
    if (info->tex_anm.flag & 0x1) {
        anm->u += anm->speed_u;
        anm->v += anm->speed_v;
        while (anm->u > 2.0f) {
            anm->u -= 2.0f;
        }
        while (anm->v > 2.0f) {
            anm->v -= 2.0f;
        }
        while (anm->u < 0.0f) {
            anm->u += 2.0f;
        }
        while (anm->v < 0.0f) {
            anm->v += 2.0f;
        }
    } else {
        anm->u = 0.0f;
        anm->v = 0.0f;
    }
}

/* Takes a texture that the game draws itself in place of the one of the polygons, when the list of the model says so. */
int TexBlend(const cPolyHeader* poly, cModelInfo* info, TEXHeader*& tex)
{
    TEXBLEND_TBL* tbl = info->blend_tbl;
    int ret = tex->field_0x06;
    for (u32 i = 0; i < tbl->field_0x00; i++) {
        if (poly->field_0x01 == tbl->tex[i].no || tbl->tex[i].no == 0xF7) {
            blend_tex.tex0_bits = GetTexRenderMgrAddr(tbl->tex[i].render_no - 0xF8)->tex0_bits;
            tex = &blend_tex;
        }
    }
    return ret;
}

/* Makes the matrices of the weights: for each one the matrices of its parts, added by their share. */
void MakeWeightPalette(const WEIGHT* weight, cModel* model, int num, Mtx* mtx)
{
    for (int i = 0; i < num; i++) {
        /* FAKE: a name for the first use only, it gives the order of the addition */
        f32 (&out)[4][4] = mtx[i];
        MTXClear(out);
        for (u32 j = 0; j < weight->num; j++) {
            cParts* parts = model->getPartsPtr(weight->parts[j]);
            AddWeightMatrix(pG->camera.view, parts->mat, parts->offset_mat, weight->rate[j] * 0.01f, mtx[i]);
        }
        weight++;
    }
}

/* InsertPacket() for the picture that shows the heat: the textures are made again in the colours of warm and cold (BuildTexThermo). */
void InsertPacketThermo(cModel* model)
{
    if (!STA_CK(STATUS_FLAG_37) && model->foot_shadow && model->be_flag & 0x10) {
        DrawFootShadow(model);
    }
    model->otw.Open();
    cModelInfo* info = model->model_info;
    Vec amb = { 0.0f, 0.0f, 0.0f, 0.0f };
    Vec mat = { 0.0f, 0.0f, 0.0f, 0.0f };
    f32 scale = calc_src_col(amb, mat, model);
    ScaleByW(mat, amb);
    ZBUF_REG zb;
    if (model->field_0x154 == 1) {
        zb.value = 0;
        zb.bits.ZBP = 0xE0;
        zb.bits.PSM = SCE_GS_PSMZ24;
        zb.bits.ZMSK = 1;
    } else {
        zb.value = 0;
        zb.bits.ZBP = 0xE0;
        zb.bits.PSM = SCE_GS_PSMZ24;
        zb.bits.ZMSK = 0;
    }
    u64 zbuf = zb.value;
    u64 frame = SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000);
    u64 test_solid = SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 2);
    u64 test_alpha = SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2);
    u64 test = model->field_0x11f != 0xFF ? test_alpha : test_solid;
    u32 light_adr = LightPacket(&model->otw);
    MatrixPalette(model);
    Mtx* pad = (Mtx*)SCRATCH_PAD;
    u64 tex1 = 0;
    bool mip = false;
    cPolyHeader* poly;
    u32 i;
    do {
        if (!(info->be_flag & 0x8)) {
            info = info->next_info;
            continue;
        }
        if (model->ot_kind == 7) {
            if (model->be_flag & 0x08000000) {
                if (!(info->be_flag & 0x40)) {
                    info = info->next_info;
                    continue;
                }
            } else {
                if (info->be_flag & 0x40) {
                    info = info->next_info;
                    continue;
                }
            }
        }
        poly = (cPolyHeader*)info->field_0x20;
        cModelData* data = info->model_data;
        for (i = 0; i < info->field_0x28; i++, poly++) {
            TEXHeader* tex = &info->tex_palette->header[poly->field_0x01];
            if (info->blend_flag & 0x4) {
                TexBlend(poly, info, tex);
                mip = true;
                tex1 = SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0);
            } else {
                int color = 0;
                if (model->model_type == 0 && model->id < 0x50) {
                    color = 1;
                } else if (!(poly->field_0x00 & 0x4) || model->model_type == 1 || (model->model_type == 6 && STA_CK(STATUS_FLAG_55))) {
                    if (!(pG->room_no == 0x306 && model->model_type == 6 && model->id == 0x51) &&
                        !(pG->room_no == 0x327 && model->model_type == 6 && model->id == 0x51 && model->pos.y > 5000.0f)) {
                        color = 2;
                    }
                }
                PS2TEX::BuildTexThermo(tex, &model->otw, tex1, mip, color);
            }
            POLY_PACKET* pkt = (POLY_PACKET*)((u32)data + poly->num);
            u8* p = &pkt->num;
            u32 qwc = pkt->num * 4 + 3;
            u32 next = (u32)pkt + pkt->next;
            u32 alpha;
            if (model->model_type != 5) {
                alpha = tex->field_0x06;
            } else {
                alpha = 0;
            }
            if (ps2gl.field_0x270) {
                AppendQuad(&model->otw, DmaTag(qwc, 0, ID_CNT, 0, 0, 0), 0x01000404, VIF_UNPACK(qwc, 0x2E3));
            } else {
                AppendQuad(&model->otw, DmaTag(qwc, 0, ID_CNT, 0, 0, 0), 0x01000404, VIF_UNPACK(qwc, 0x298));
            }
            u8 num = *p++;
            StoreQuad(&model->otw, alpha & 1, light_adr, *(u32*)&scale, 0);
            AppendQuad(&model->otw, *(u128*)&amb);
            AppendQuad(&model->otw, *(u128*)&mat);
            while (num--) {
                StoreMatrix(&model->otw, pad[*p++]);
            }
            StoreQuad(&model->otw, DmaTag(0, 0, ID_CALL, 0, ((u32)p + 0xF) & ~0xF, 0), 0);
            SetDrawEnv(&model->otw, zbuf, frame, test, alpha_tbl[info->field_0x34], tex1, tex->tex0, tex->miptbp1);
            if (STA_CK(STATUS_FLAG_19) && model->model_type == 6) {
                if (ps2gl.field_0x270) {
                    StoreQuad(&model->otw, DmaTag(0, 0, ID_CNT, 0, 0, 0), 0, VIF_MSCAL(38));
                } else {
                    StoreQuad(&model->otw, DmaTag(0, 0, ID_CNT, 0, 0, 0), 0, VIF_MSCAL(28));
                }
            } else {
                if (ps2gl.field_0x270) {
                    StoreQuad(&model->otw, DmaTag(0, 0, ID_CNT, 0, 0, 0), 0, VIF_MSCAL(10));
                } else {
                    StoreQuad(&model->otw, DmaTag(0, 0, ID_CNT, 0, 0, 0), 0, VIF_MSCAL(0));
                }
            }
            if (pkt->two) {
                StoreQuad(&model->otw, DmaTag(0, 0, ID_CALL, 0, next, 0), 0);
            }
            ps2gl.field_0x270 ^= 1;
        }
        info = info->next_info;
    } while (info);
    if (model->ot_kind == 7) {
        model->be_flag |= 0x08000000;
    }
    model->otw.Close();
}


/* InsertPacketSCR() for the picture that shows the heat. */
void InsertPacketSCRThermo(cModel* model)
{
    cModelInfo* info = model->model_info;
    Vec amb = { 0.0f, 0.0f, 0.0f, 0.0f };
    Vec mat = { 0.0f, 0.0f, 0.0f, 0.0f };
    f32 scale = calc_src_col(amb, mat, model);
    if (scale == 0.0f) {
        return;
    }
    uv_animate(info);
    ZBUF_REG zbuf_reg;
    if (model->field_0x154 == 1) {
        zbuf_reg.value = 0;
        zbuf_reg.bits.ZBP = 0xE0;
        zbuf_reg.bits.PSM = SCE_GS_PSMZ24;
        zbuf_reg.bits.ZMSK = 1;
    } else {
        zbuf_reg.value = 0;
        zbuf_reg.bits.ZBP = 0xE0;
        zbuf_reg.bits.PSM = SCE_GS_PSMZ24;
        zbuf_reg.bits.ZMSK = 0;
    }
    u64 zbuf = zbuf_reg.value;
    u64 frame = SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000);
    u64 test_solid = SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2);
    u64 test_alpha = SCE_GS_SET_TEST(1, 6, 0x40, 0, 0, 0, 1, 2);
    u64 test = model->field_0x11f != 0xFF ? test_alpha : test_solid;
    PS2GLOBAL* gl = &ps2gl; /* FAKE: a name for the first use only, it gives the registers and the number of constants kept over the loop */
    model->otw.Open();
    if (gl->field_0x270) {
        StoreQuad(&model->otw, DmaTag(11, 0, ID_CNT, 0, 0, 0), 0x01000404, VIF_UNPACK(11, 0x2E3));
    } else {
        StoreQuad(&model->otw, DmaTag(11, 0, ID_CNT, 0, 0, 0), 0x01000404, VIF_UNPACK(11, 0x298));
    }
    f32 rate = model->field_0x15c_b[1] == 0 ? 1.0f : 0.0f;
    StoreQuadF(&model->otw, *(u32*)&info->tex_anm.u, *(u32*)&info->tex_anm.v, scale, rate);
    StoreQuad(&model->otw, *(u128*)&amb);
    StoreQuad(&model->otw, *(u128*)&mat);
    cParts* parts = model->getPartsPtr(0);
    ClipModel(parts->mat, parts->offset_mat, ps2gl.view_proj, ps2gl.view_clip);
    u128* clip;
    Reserve(&model->otw, clip, 8);
    cModelData* data = info->model_data;
    cPolyHeader* poly = (cPolyHeader*)info->field_0x20;
    u64 tex1 = 0;
    bool mip = false;
    for (u32 i = 0; i < info->field_0x28; i++) {
        TEXHeader* tex = &info->tex_palette->header[poly->field_0x01];
        if (info->blend_flag & 0x4) {
            TexBlend(poly, info, tex);
            mip = true;
            tex1 = SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0);
        } else {
            PS2TEX::BuildTexThermo(tex, &model->otw, tex1, mip, !(poly->field_0x00 & 0x4) ? 2 : 4);
        }
        POLY_PACKET* packet = (POLY_PACKET*)((u32)data + poly->num);
        u32 next = (u32)packet + packet->next;
        StoreQuad(&model->otw, DmaTag(0, 0, ID_CALL, 0, (u32)packet + 0x10, 0), 0);
        SetDrawEnv(&model->otw, zbuf, frame, test, alpha_tbl[info->field_0x34], tex1, tex->tex0, tex->miptbp1);
        if (ps2gl.field_0x270) {
            StoreQuad(&model->otw, DmaTag(0, 0, ID_CNT, 0, 0, 0), 0, VIF_MSCAL(24));
        } else {
            StoreQuad(&model->otw, DmaTag(0, 0, ID_CNT, 0, 0, 0), 0, VIF_MSCAL(20));
        }
        if (packet->two) {
            StoreQuad(&model->otw, DmaTag(0, 0, ID_CALL, 0, next, 0), 0);
        }
        poly++;
    }
    StoreClip(clip);
    model->otw.Close();
    ps2gl.field_0x270 ^= 1;
}

/* The packets for the highlights of a polygon list: the matrix that turns normals into places of the texture, and the texture. */
void specular_setup(const cPolyHeader* poly, const cModelInfo* info, const TEXHeader* tex, const Mtx mtx, const tagVec& mat, u32& adr, OTW* otw)
{
    if (!(poly->field_0x00 & 0x13)) {
        adr = 0;
        return;
    }
    u32 r;
    u32 g;
    u32 b;
    if (info->color2.a == 0) {
        r = poly->field_0x05 >> 1;
        g = poly->field_0x06 >> 1;
        b = poly->field_0x07 >> 1;
    } else {
        r = info->color2.r >> 1;
        g = info->color2.g >> 1;
        b = info->color2.b >> 1;
    }
    u32 a = (u32)(mat.w * 128.0f);
    u64 mip;
    bool flip;
    Mtx m;
    Mtx scale;
    Mtx trans;
    TEXHeader* spec = &((TEXPalette*)DataAdr(pG->core_data, 4))->header[poly->field_0x04];
    PS2TEX::BuildTex(spec, otw, mip, flip);
    f32 size = poly->field_0x0a * 0.01f;
    if (size <= 0.0f) {
        size = 0.5f;
    }
    if (poly->field_0x00 & 0x100 || /* never set: the byte has only eight bits */
         PS2VIF1::current_type == MPGTYPE_SSCRN) {
        size *= 0.5f;
    }
    if (PS2VIF1::current_type == MPGTYPE_SSCRN) {
        PSMTXScale(scale, size, -size, 0.0f);
    } else {
        PSMTXScale(scale, size, size, 0.0f);
    }
    PSMTXTrans(trans, 0.5f, 0.5f, 1.0f);
    PSMTXConcat(scale, mtx, m);
    PSMTXConcat(trans, m, m);
    adr = ps2gl.field_0x271 ? 0x3E9 : 0x3E0;
    AppendQuad(otw, DMA_CNT(9), 0x01000404, adr | 0x6C090000);
    AppendQuad(otw, r, g, b, a);
    AppendQuad(otw, SCE_GIF_SET_TAG(2, 1, 0, 0, 0, 1), 0xE);
    AppendQuad(otw, 0, SCE_GS_TEXFLUSH);
    AppendQuad(otw, tex->tex0, SCE_GS_TEX0_1);
    AppendQuad(otw, spec->tex0, SCE_GS_TEX0_2);
    AppendMatrix(otw, m);
    ps2gl.field_0x271 ^= 1;
}

/* The matrix that turns normals of the model into places of the texture for highlights. */
void calc_specular_mtx(cModel* model, Mtx out)
{
    Mtx m;
    if (model->sca.x == 1.0f && model->sca.y == 1.0f && model->sca.z == 1.0f) {
        PSMTXCopy(model->mat, m);
    } else {
        PSMTXScale(m, 1.0f / model->sca.x, 1.0f / model->sca.y, 1.0f / model->sca.z);
        PSMTXConcat(m, model->mat, m);
    }
    PSMTXConcat(pG->camera.view, m, m);
    EspMTXInverse((float (*)[4][4])m, (float (*)[4][4])m);
    out[0][0] = m[0][0];
    out[0][1] = m[1][0];
    out[0][2] = m[2][0];
    out[0][3] = 0.0f;
    out[1][0] = m[0][1];
    out[1][1] = m[1][1];
    out[1][2] = m[2][1];
    out[1][3] = 0.0f;
    out[2][0] = m[0][2];
    out[2][1] = m[1][2];
    out[2][2] = m[2][2];
    out[2][3] = 0.0f;
    out[3][0] = 0.0f;
    out[3][1] = 0.0f;
    out[3][2] = 0.0f;
    out[3][3] = 1.0f;
}
