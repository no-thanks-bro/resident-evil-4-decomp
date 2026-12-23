/* The text below is a MATCH with the compiler copy of process/notes/S3_widths.md (constants of two widths not joined); 67.09% with the present one. */
// 67.09%, 79 instructions, the original 78. "One constant, two widths" (process/leads.md): the 1 of `se_kind[i] == 1` and
// the 1 stored into se_done[i] are loaded one after the other in the game, ours takes both out of the loop into $s5.
// Everything else is the same but for the registers that follow from it. Next: nothing before that question is solved.
void Em3fSeMove(cEm3f* em)
{
    EM3F_WORK* wk = &em->wk;
    int i;
    u32 handle;

    for (i = 0; i < wk->se_num; i++) {
        if (wk->se_motion[i] && wk->se_motion[i] == em->motion.data) {
            if (wk->se_done[i]) {
                if ((wk->se_flag[i] & 1) && wk->se_frame[i] >= em->motion.frame) {
                    wk->se_done[i] = 0;
                } else {
                    continue;
                }
            }
            if (wk->se_frame[i] <= em->motion.frame) {
                handle = SndCall(8, wk->se_no[i], &em->pos, em->id, 0, em);
                if (wk->se_kind[i] == 1) {
                    wk->se_handle = handle;
                }
                wk->se_done[i] = 1;
            }
        }
    }
}

