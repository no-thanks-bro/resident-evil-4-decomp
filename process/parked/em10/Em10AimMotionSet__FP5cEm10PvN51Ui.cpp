/* em40: MATCH. em10: 97.30%, code. MATCH at both levels, with nothing else in the file changed, when ABSF in vu0math.h is
   an asm without `volatile` (the text is fixed in tools/check_rules.py: process/leads.md, "ABSF without volatile"). */

/* Aims to the side: mixes the motion mot with mot_l or mot_r. */
void Em10AimMotionSet(cEm10* em, void* mot, void* mot_l, void* mot_r, void* seq, void* seq_l, void* seq_r, u32 flag)
{
    EM10_WORK* wk = &em->wk;
    float ratio = ABSF(wk->field_0x39c);
    void* side_mot;
    void* side_seq;

    MotionSetCore(em, &em->motion, mot, seq, wk->field_0x3a0, flag, wk->field_0x3a4);
    if (wk->field_0x39c < 0.0f) {
        side_mot = mot_l;
        side_seq = seq_l;
    } else {
        side_mot = mot_r;
        side_seq = seq_r;
    }
    MotionSetCore(em, &wk->motion2, side_mot, side_seq, wk->field_0x3a0, flag, wk->field_0x3a4);
    em->field_0x310 = &wk->motion2;
    em->field_0x310->blend_ratio = ratio * (1.0f / 256.0f);
    if (wk->field_0x3a0) {
        wk->field_0x3a0--;
    }
    wk->field_0x3a4++;
    if (wk->field_0x3a4 >= em->motion.field_0xdc) {
        wk->field_0x3a4 = 0;
    }
}
