/* specular_trans__FP6cModelP10cModelInfofUiRC6tagVecT4: 46.5%, ours 492 of 490 instructions; the blocks are all right, registers and stack differ.
   See InsertPacket__FP6cModel.cpp for the helpers and what is settled. Here AppendQuad (pointer in a variable) is nearer than PutQuad on
   the member, except in SetSpecularEnv. The game uses the stack place 0x50 for all quadwords of SetDrawEnv and 0x40 for the others: two
   different forms of writing a quadword, or a function with a larger frame. `scale` gets a register first and loses it later (0xA4).
   Newer: InsertPacketSCR__FP6cModel.cpp has better helpers (AddQuad, DmaTag, ModelBuffer) and the count for the loop; put them in here first. */
struct GsZbuf { u64 ZBP : 9; u64 pad09 : 15; u64 PSM : 8; u64 ZMSK : 1; u64 pad33 : 31; };
union ZBUF_REG { u64 value; GsZbuf bits; };
/* The registers for a list of polygons; the colour and the texture go in behind what is drawn already. */
static inline void SetDrawEnv(OTW* otw, u64 zbuf, u64 frame, u64 test, u64 alpha, u64 tex1, u64 tex0, u64 miptbp1)
{
    AppendQuad(otw, DMA_CNT(12), VIF_FLUSH, VIF_DIRECT(5));
    AppendQuad(otw, SCE_GIF_SET_TAG(4, 1, 0, 0, 0, 1), 0xE);
    AppendQuad(otw, 0, SCE_GS_NOP);
    AppendQuad(otw, zbuf, SCE_GS_ZBUF_1);
    AppendQuad(otw, frame, SCE_GS_FRAME_1);
    AppendQuad(otw, test, SCE_GS_TEST_1);
    AppendQuad(otw, 0, 0, VIF_FLUSHA, VIF_DIRECT(6));
    AppendQuad(otw, SCE_GIF_SET_TAG(5, 1, 0, 0, 0, 1), 0xE);
    AppendQuad(otw, 0, SCE_GS_TEXFLUSH);
    AppendQuad(otw, alpha, SCE_GS_ALPHA_1);
    AppendQuad(otw, tex1, SCE_GS_TEX1_1);
    AppendQuad(otw, tex0, SCE_GS_TEX0_1);
    AppendQuad(otw, miptbp1, SCE_GS_MIPTBP1_1);
}

/* The same for the highlights, in the second set of registers. */
static inline void SetSpecularEnv(OTW* otw)
{
    PutQuad(otw->vif1_ptr, DMA_CNT(6), 0, VIF_DIRECT(6));
    PutQuad(otw->vif1_ptr, SCE_GIF_SET_TAG(5, 1, 0, 0, 0, 1), 0xE);
    PutQuad(otw->vif1_ptr, SCE_GS_SET_ZBUF(0xE0, SCE_GS_PSMZ24, 0), SCE_GS_ZBUF_2);
    if (PS2VIF1::current_type == MPGTYPE_SSCRN) {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_FRAME(0x70, 8, 0, 0), SCE_GS_FRAME_2);
    } else {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000), SCE_GS_FRAME_2);
    }
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_2);
    if (PS2VIF1::current_type == MPGTYPE_SSCRN) {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_ALPHA(0, 2, 1, 1, 0x80), SCE_GS_ALPHA_2);
    } else {
        PutQuad(otw->vif1_ptr, SCE_GS_SET_ALPHA(0, 2, 2, 1, 0x80), SCE_GS_ALPHA_2);
    }
    PutQuad(otw->vif1_ptr, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_2);
}

/* What a list of polygons begins with. */
struct POLY_PACKET {
    u16 next;      /* 0x0: where its second part is */
    u8 two;        /* 0x2: it has a second part */
    u8 num;        /* 0x3: how many matrices */
    u8 matrix[1];  /* 0x4: their numbers */
};

/* Draws a model with highlights: each list of polygons twice, the second time with the texture of the highlights. */
void specular_trans(cModel* model, cModelInfo* info, f32 scale, u32 light_adr, const tagVec& amb, const tagVec& mat)
{
    Mtx mtx;
    ZBUF_REG zb;
    zb.value = SCE_GS_SET_ZBUF(0xE0, SCE_GS_PSMZ24, 0);
    if (model->field_0x154 == 1) {
        zb.bits.ZBP = 0xE0;
        zb.bits.PSM = SCE_GS_PSMZ24;
        zb.bits.ZMSK = 1;
    }
    u64 zbuf = zb.value;
    u64 test = SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 2);
    if (model->field_0x11f != 0xFF) {
        test = SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2);
    }
    cPolyHeader* poly = (cPolyHeader*)info->field_0x20;
    cModelData* data = info->model_data;
    u32 spec_adr = 0;
    u64 tex1 = 0;
    bool mip = false;
    calc_specular_mtx(model, mtx);
    for (u32 i = 0; i < info->field_0x28; i++) {
        u64 adr = 0;
        TEXHeader* tex = &info->tex_palette->header[poly->field_0x01];
        if (info->blend_flag & 0x4) {
            TexBlend(poly, info, tex);
            tex1 = SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0);
            mip = true;
        } else {
            PS2TEX::BuildTex(tex, &model->otw, tex1, mip);
        }
            specular_setup(poly, info, tex, mtx, mat, spec_adr, &model->otw);
        POLY_PACKET* pkt = (POLY_PACKET*)((u32)data + poly->num);
        u8* p = &pkt->num;
        u32 qwc = pkt->num * 4 + 3;
        u32 next = (u32)pkt + pkt->next;
        if (ps2gl.field_0x270) {
            AppendQuad(&model->otw, DMA_CNT(qwc) | adr, 0x01000404, VifUnpack(qwc, 0x2E3));
        } else {
            AppendQuad(&model->otw, DMA_CNT(qwc) | adr, 0x01000404, VifUnpack(qwc, 0x298));
        }
        u8 num = *p++;
        AppendQuadF(&model->otw, tex->field_0x06 & 1, light_adr, scale, spec_adr);
        AppendQuad(&model->otw, *(const u128*)&amb);
        AppendQuad(&model->otw, *(const u128*)&mat);
        while (num--) {
            AppendMatrix(&model->otw, ((const Mtx*)SCRATCH_PAD)[*p++]);
        }
        AppendQuad(&model->otw, DMA_CALL(((u32)p + 15) & ~15) | adr, 0);
        SetDrawEnv(&model->otw, zbuf, SCE_GS_SET_FRAME(0x70, 8, 0, 0), test, alpha_tbl[info->field_0x34], tex1, tex->tex0, tex->miptbp1);
        SetSpecularEnv(&model->otw);
        if (ps2gl.field_0x270) {
            AppendQuad(&model->otw, DMA_CNT(0), 0, VIF_MSCAL(10));
        } else {
            AppendQuad(&model->otw, DMA_CNT(0), 0, VIF_MSCAL(0));
        }
        if (pkt->two) {
            AppendQuad(&model->otw, DMA_CALL(next) | adr, 0);
        }
        ps2gl.field_0x270 ^= 1;
        poly++;
    }
}
