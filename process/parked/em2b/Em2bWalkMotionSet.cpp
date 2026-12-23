/* 97.30%, code: one daddu. Ours sets a0 and a3 of the first MotionSetCore in front of the abs.s of ABSF, the game behind it and a0 not at all again.
   Tried: the motion and sequence of the side in variables of their own (right), as parameters set again (worse), two calls (much worse).
   ABSF on a variable that is set again (`ang = wk->aim_ang; ang = ABSF(ang);`): 95.95%, one mov.s too many. */
void Em2bWalkMotionSet(cEm2b* em, void* mot, void* mot_l, void* mot_r, void* seq, void* seq_l, void* seq_r, u32 flag)
{
    EM2B_WORK* wk = &em->wk;
    void* side_mot;
    void* side_seq;
    MOTION_INFO* motion2;
    float ang = ABSF(wk->aim_ang);

    MotionSetCore(em, &em->motion, mot, seq, wk->aim_hokan, flag, wk->aim_frame);
    if (wk->aim_ang < 0.0f) {
        side_mot = mot_l;
        side_seq = seq_l;
    } else {
        side_mot = mot_r;
        side_seq = seq_r;
    }
    motion2 = &wk->motion2;
    MotionSetCore(em, motion2, side_mot, side_seq, wk->aim_hokan, flag, wk->aim_frame);
    em->field_0x310 = motion2;
    motion2->blend_ratio = ang * (1.0f / 256.0f);
    if (wk->aim_hokan) {
        wk->aim_hokan--;
    }
    wk->aim_frame++;
    if (wk->aim_frame >= em->motion.field_0xdc) {
        wk->aim_frame = 0;
    }
}
