/* Best: 97.3%, code: one move too many (a3 from t0).
   Next: ABSF and fabsf give other registers; em10 has the same function (Em10AimMotionSet): look there first. */
void Em2cAimMotionSet(cEm2c* em, void* mot0, void* mot1, void* mot2, void* mot3, void* mot4, void* mot5, u32 flag)
{
    EM2C_WORK* wk = &em->wk;
    MOTION_INFO* info;
    void* mot;
    void* seq;
    float rate = ABSF(wk->field_0x704);

    MotionSetCore(em, &em->motion, mot0, mot3, wk->field_0x708, flag, wk->field_0x70c);
    if (wk->field_0x704 > 0.0f) {
        mot = mot1;
        seq = mot4;
    } else {
        mot = mot2;
        seq = mot5;
    }
    info = &wk->motion2;
    MotionSetCore(em, info, mot, seq, wk->field_0x708, flag, wk->field_0x70c);
    em->field_0x310 = info;
    info->blend_ratio = rate * (1.0f / 256.0f);
    if (wk->field_0x708) {
        wk->field_0x708--;
    }
    wk->field_0x70c++;
    if (wk->field_0x70c >= (u16)em->motion.field_0xdc) {
        wk->field_0x70c = 0;
    }
}
