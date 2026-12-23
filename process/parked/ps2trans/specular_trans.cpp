/* specular_trans__FP6cModelP10cModelInfofUiRC6tagVecT4: 76.53%, ours 488 of 490 instructions (two daddu from $zero fewer); the blocks are all right.
   The helpers (StoreQuad, StoreMatrix, DmaTag, SetDrawEnv, SetSpecularEnv, ModelBuffer) are those of InsertPacket in src/ps2trans.cpp, which matches.
   Differences: info in s6 (original fp), the packet in fp (original s7), and the two stack places for the pointer the other way round: the original uses 0x50 for
   the quadwords of SetDrawEnv and SetSpecularEnv and 0x40 for the others.
   Tried: zbuf and test as in InsertPacket, poly++ in the head of the loop, the scale through a pointer: no difference beyond 0.6%.
   Next: as in InsertPacket the registers came right with the frame value as a variable and the last `| 0` of DmaTag kept; look which constants leave the
   loop (one 64-bit value more in SetDrawEnv takes fp away), and i / poly declared at the top. */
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
        if (ModelBuffer(&ps2gl)) {
            StoreQuad(&model->otw, DmaTag(qwc, 0, ID_CNT, 0, 0, 0), 0x01000404, VIF_UNPACK(qwc, 0x2E3));
        } else {
            StoreQuad(&model->otw, DmaTag(qwc, 0, ID_CNT, 0, 0, 0), 0x01000404, VIF_UNPACK(qwc, 0x298));
        }
        u8 num = *p++;
        StoreQuad(&model->otw, tex->field_0x06 & 1, light_adr, *(u32*)&scale, spec_adr);
        StoreQuad(&model->otw, *(const u128*)&amb);
        StoreQuad(&model->otw, *(const u128*)&mat);
        while (num--) {
            StoreMatrix(&model->otw, pad[*p++]);
        }
        StoreQuad(&model->otw, DmaTag(0, 0, ID_CALL, 0, ((u32)p + 0xF) & ~0xF, 0), 0);
        SetDrawEnv(&model->otw, zbuf, frame, test, alpha_tbl[info->field_0x34], tex1, tex->tex0, tex->miptbp1);
        SetSpecularEnv(&model->otw);
        if (ModelBuffer(&ps2gl)) {
            StoreQuad(&model->otw, DmaTag(0, 0, ID_CNT, 0, 0, 0), 0, VIF_MSCAL(10));
        } else {
            StoreQuad(&model->otw, DmaTag(0, 0, ID_CNT, 0, 0, 0), 0, VIF_MSCAL(0));
        }
        if (pkt->two) {
            StoreQuad(&model->otw, DmaTag(0, 0, ID_CALL, 0, next, 0), 0);
        }
        FlipModelBuffer(&ps2gl);
    }
}
