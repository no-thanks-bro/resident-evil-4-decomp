/* InsertPacket: 54% [flow] printed, but most of it are registers: ours 689 of 713 instructions, every block is there and in its place.
   The start, LightPacket, MatrixPalette (both in src/ps2trans.cpp), the list walk and zbuf are right.
   Left: the game keeps `model` on the stack (0x88), ours in s2, so its loop holds more values (or more instructions before they are
   combined: ours also takes 0x50000005 and 0x1400000A out of the loop, the game does not).
   Settled: `&model->otw` written out everywhere, no OTW* variable (the copies s7 = s1, s5 = s7 are the compiler's); PutQuad on the member
   (best here), zbuf as a union with bit fields (every plain form, 30 tried, becomes movz; the game has a bne); a number is PutQuadF.
   Open: the place of `u64 adr = 0` (the game adds the zero to every DMA tag). DmaTag(qwc, id, adr) as a function: 54%.
   Next: count the insns of the loop with -dL (leads: "Why an address or constant is not taken out of a loop"), longer inline forms of the quadwords.
   Its sisters: specular_trans (beside this file), InsertPacketSCR, InsertPacketThermo, InsertPacketSCRThermo (not begun).
   Newer: InsertPacketSCR__FP6cModel.cpp has better helpers (AddQuad, DmaTag, ModelBuffer) and the count for the loop; put them in here first. */
struct GsZbuf { u64 ZBP : 9; u64 pad09 : 15; u64 PSM : 8; u64 ZMSK : 1; u64 pad33 : 31; };
union ZBUF_REG { u64 value; GsZbuf bits; };
/* The registers for a list of polygons; the colour and the texture go in behind what is drawn already. */
static inline void SetDrawEnv(OTW* otw, u64 zbuf, u64 frame, u64 test, u64 alpha, u64 tex1, u64 tex0, u64 miptbp1)
{
    PutQuad(otw->vif1_ptr, DMA_CNT(12), VIF_FLUSH, VIF_DIRECT(5));
    PutQuad(otw->vif1_ptr, SCE_GIF_SET_TAG(4, 1, 0, 0, 0, 1), 0xE);
    PutQuad(otw->vif1_ptr, 0, SCE_GS_NOP);
    PutQuad(otw->vif1_ptr, zbuf, SCE_GS_ZBUF_1);
    PutQuad(otw->vif1_ptr, frame, SCE_GS_FRAME_1);
    PutQuad(otw->vif1_ptr, test, SCE_GS_TEST_1);
    PutQuad(otw->vif1_ptr, 0, 0, VIF_FLUSHA, VIF_DIRECT(6));
    PutQuad(otw->vif1_ptr, SCE_GIF_SET_TAG(5, 1, 0, 0, 0, 1), 0xE);
    PutQuad(otw->vif1_ptr, 0, SCE_GS_TEXFLUSH);
    PutQuad(otw->vif1_ptr, alpha, SCE_GS_ALPHA_1);
    PutQuad(otw->vif1_ptr, tex1, SCE_GS_TEX1_1);
    PutQuad(otw->vif1_ptr, tex0, SCE_GS_TEX0_1);
    PutQuad(otw->vif1_ptr, miptbp1, SCE_GS_MIPTBP1_1);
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

/* Draws a model; its points are made from the matrices of its parts by the vector unit. */
void InsertPacket(cModel* model)
{
    if (!STA_CK(STATUS_FLAG_37) && model->field_0x398 && model->be_flag & 0x10) {
        DrawFootShadow(model);
    }
    model->otw.Open();
    cModelInfo* info = model->model_info;
    Vec amb = { 0.0f, 0.0f, 0.0f, 0.0f };
    Vec mat = { 0.0f, 0.0f, 0.0f, 0.0f };
    f32 scale = calc_src_col(amb, mat, model);
    ScaleByW(mat, amb);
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
    u32 light_adr = LightPacket(&model->otw);
    u32 spec_adr = 0;
    MatrixPalette(model);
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
        if (model->field_0x157 == 7) {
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
        for (u32 i = 0; i < info->field_0x28; i++) {
            TEXHeader* tex = &info->tex_palette->header[poly->field_0x01];
            if (info->blend_flag & 0x4) {
                TexBlend(poly, info, tex);
                tex1 = SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0);
                mip = true;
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
            if (model->field_0x156 == 5) {
                alpha = 0;
            } else {
                alpha = tex->field_0x06;
            }
            u64 adr = 0;
            if (ps2gl.field_0x270) {
                PutQuad(model->otw.vif1_ptr, DMA_CNT(qwc) | adr, 0x01000404, VifUnpack(qwc, 0x2E3));
            } else {
                PutQuad(model->otw.vif1_ptr, DMA_CNT(qwc) | adr, 0x01000404, VifUnpack(qwc, 0x298));
            }
            u8 num = *p++;
            PutQuadF(model->otw.vif1_ptr, alpha & 1, light_adr, scale, spec_adr);
            PutQuad(model->otw.vif1_ptr, *(u128*)&amb);
            PutQuad(model->otw.vif1_ptr, *(u128*)&mat);
            while (num--) {
                AppendMatrix(&model->otw, ((const Mtx*)SCRATCH_PAD)[*p++]);
            }
            PutQuad(model->otw.vif1_ptr, DMA_CALL(((u32)p + 15) & ~15) | adr, 0);
            SetDrawEnv(&model->otw, zbuf, SCE_GS_SET_FRAME(0x70, 8, 0, 0xFF000000), test, alpha_tbl[info->field_0x34], tex1, tex->tex0, tex->miptbp1);
            if (PS2VIF1::specular == 1) {
                SetSpecularEnv(&model->otw);
            }
            if (STA_CK(STATUS_FLAG_19) && model->field_0x156 == 6) {
                if (ps2gl.field_0x270) {
                    PutQuad(model->otw.vif1_ptr, DMA_CNT(0), 0, VIF_MSCAL(38));
                } else {
                    PutQuad(model->otw.vif1_ptr, DMA_CNT(0), 0, VIF_MSCAL(28));
                }
            } else {
                if (ps2gl.field_0x270) {
                    PutQuad(model->otw.vif1_ptr, DMA_CNT(0), 0, VIF_MSCAL(10));
                } else {
                    PutQuad(model->otw.vif1_ptr, DMA_CNT(0), 0, VIF_MSCAL(0));
                }
            }
            if (pkt->two) {
                PutQuad(model->otw.vif1_ptr, DMA_CALL(next) | adr, 0);
            }
            ps2gl.field_0x270 ^= 1;
            poly++;
        }
        info = info->next_info;
    } while (info);
    if (model->field_0x157 == 7) {
        model->be_flag |= 0x08000000;
    }
    model->otw.Close();
}
