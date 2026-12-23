/* Espgen45_SetFreeWork: 88.33% [code] +andi -nop, equal length; the text below. Espgen42_SetFreeWork is the same without the flags
   and matches (the rest of the division in a variable, the rate in a variable). Next: the flag with 0x2 and 0x1 and where wk->flat is set. */
int Espgen45_SetFreeWork(cEspgen* gen, cEspSeqTbl* tbl, cEspSeqHead*, cModel*, u32, float ((*)[4])[4], tagVec*, tagVec*, ESPSEQ_CONTROL*)
{
    ESPGEN_WATER_WORK* wk = (ESPGEN_WATER_WORK*)gen->work;
    u32 width = 0x40;
    u32 depth = 0x40;

    if (tbl->flag & 1) {
        wk->flag |= 1;
    }
    if (tbl->flag & 0x4000) {
        wk->flag |= 2;
        wk->mask_tex_id = tbl->mask_tex_id;
        wk->flag |= 1;
    }
    if (tbl->prm_sub[0]) {
        width = tbl->prm_sub[0];
        if (width > 0xB8) {
            width = 0xB8;
        }
    }
    if (tbl->prm_sub[1]) {
        depth = tbl->prm_sub[1];
        if (depth > 0xB8) {
            depth = 0xB8;
        }
    }
    u32 rest = width & 7;
    if (rest) {
        width -= rest;
    }
    rest = depth & 7;
    if (rest) {
        depth -= rest;
    }
    wk->flat = tbl->prm_sub[2];

    Vec ang, pos;
    ang.x = tbl->ang.x;
    ang.y = tbl->ang.y;
    ang.z = tbl->ang.z;
    ang.w = 1.0f;
    PSVECScale(&ang, &ang, 3.14f / 180.0f);
    pos.x = tbl->pos.x;
    pos.y = tbl->pos.y;
    pos.z = tbl->pos.z;
    pos.w = 1.0f;
    if (SetWaterWork45(gen, pos, ang, width, depth, tbl->width, 1.0f - wk->flat / 255.0f)) {
        wk->color.r = tbl->color.r;
        wk->color.g = tbl->color.g;
        wk->color.b = tbl->color.b;
        wk->color.a = tbl->color.a;
        wk->rate.r = (u8)(tbl->r_rate * 255.0f);
        wk->rate.g = (u8)(tbl->g_rate * 255.0f);
        wk->rate.b = (u8)(tbl->b_rate * 255.0f);
        wk->rate.a = (u8)(tbl->a_rate * 255.0f);
        wk->height = wk->pos.y;
        wk->type = tbl->prm[0];
        if (wk->type == 2) {
            wk->field_0xc8 = 0.5f - tbl->prm[1] * 0.005f;
            if (wk->field_0xc8 > 0.5f) {
                wk->field_0xc8 = 0.5f;
            }
            if (wk->field_0xc8 < 0.0f) {
                wk->field_0xc8 = 0.0f;
            }
            wk->field_0xcc = 0.99f - (u8)tbl->prm[2] * 0.001f;
        }
        wk->tex_id = tbl->tex_id;
        wk->field_0xc4 = tbl->prm_int[0];
        wk->field_0xc6 = tbl->prm_int[1];
        wk->field_0xc1 = tbl->prm[3];
        g_pWater45 = gen;
        Espgen45_Move(gen);
        return 1;
    }
    return 0;
}
