/* InsertPacketThermo__FP6cModel: 95.90%, ours 658 of 658 instructions, all blocks and all stack places right.
   Class: registers in the last blocks only (from 0x7F0): the buffer flag (ps2gl.field_0x270) in front of VIF_MSCAL(38) / (28) is in a3, the original has it
   in v1 and the pointer of the packet in a3 (ours a0). Everything else that differs follows from it.
   Cause (greg dump, "preferences"): in the last quadword the flag stands in for the 0 of its else-arm. The notes REG_DEAD there are in the order pointer,
   code, flag, so expand_preferences() hands a3 (from alpha_tbl, through the pointer) on to the flag. In the original the flag's note must come first, or the
   flag gets there as a copy of its own (then combine puts its note in front).
   Stack: the order of poly / otw / i needs a table of 265 in gcse (527 - 529 instructions) and i with a register number of 243 - 255: i and poly are
   declared in front of the outer loop. 16 instructions more than with StoreQuad everywhere are needed; here from AppendQuad in four places, which may not
   be the right four: the four quadwords with VIF_MSCAL would also give 16, but AppendQuad there gives 667 instructions.
   Tried without effect: type and form of the flag, frame / 0 / alpha in other places, helpers with one more level or a copy of the arguments for VIF_MSCAL.
   Next: a form for VIF_MSCAL whose 0 is a variable of its own until combine. */
void InsertPacketThermo(cModel* model)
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
                if (model->field_0x156 == 0 && model->id < 0x50) {
                    color = 1;
                } else if (!(poly->field_0x00 & 0x4) || model->field_0x156 == 1 || (model->field_0x156 == 6 && STA_CK(STATUS_FLAG_55))) {
                    if (!(pG->room_no == 0x306 && model->field_0x156 == 6 && model->id == 0x51) &&
                        !(pG->room_no == 0x327 && model->field_0x156 == 6 && model->id == 0x51 && model->pos.y > 5000.0f)) {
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
            if (model->field_0x156 != 5) {
                alpha = tex->field_0x06;
            } else {
                alpha = 0;
            }
            if (ModelBuffer(&ps2gl)) {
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
            if (STA_CK(STATUS_FLAG_19) && model->field_0x156 == 6) {
                if (ModelBuffer(&ps2gl)) {
                    StoreQuad(&model->otw, DmaTag(0, 0, ID_CNT, 0, 0, 0), 0, VIF_MSCAL(38));
                } else {
                    StoreQuad(&model->otw, DmaTag(0, 0, ID_CNT, 0, 0, 0), 0, VIF_MSCAL(28));
                }
            } else {
                if (ModelBuffer(&ps2gl)) {
                    StoreQuad(&model->otw, DmaTag(0, 0, ID_CNT, 0, 0, 0), 0, VIF_MSCAL(10));
                } else {
                    StoreQuad(&model->otw, DmaTag(0, 0, ID_CNT, 0, 0, 0), 0, VIF_MSCAL(0));
                }
            }
            if (pkt->two) {
                StoreQuad(&model->otw, DmaTag(0, 0, ID_CALL, 0, next, 0), 0);
            }
            FlipModelBuffer(&ps2gl);
        }
        info = info->next_info;
    } while (info);
    if (model->field_0x157 == 7) {
        model->be_flag |= 0x08000000;
    }
    model->otw.Close();
}
