/* Best: 88.5%, code; 94.9% with fabsf and the member written without the pointer.
   Next: as Em2cAimMotionSet. */
void Em2cAimMotionSet2(cEm2c* em, void* mot0, void* mot1, void* mot2, void* mot3, u32 flag)
{
    EM2C_WORK* wk = &em->wk;
    MOTION_INFO* info;
    float rate = ABSF(wk->field_0x704);

    MotionSetCore(em, &em->motion, mot0, mot2, wk->field_0x708, flag, wk->field_0x70c);
    info = &wk->motion2;
    MotionSetCore(em, info, mot1, mot3, wk->field_0x708, flag, wk->field_0x70c);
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
