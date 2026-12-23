/* EspCalcVertexScissor, 98.02% (101 of 101 instructions): only the order of two additions at the end of the loop is left
   (the game: `st`, `pos`, `cut_buf2`; ours: `st`, `cut_buf2`, `pos`).
   Decided: `view` must be an "=m" operand of ClipPoint (`0x0($sp)` in the loop, no register for its address).
   Tried without effect: a reference or pointer to cut_buf2[i] (97.03% or the same), pointers that are moved on, st[i]
   for the closing corner, pos in a variable. Next idea: another order of the addresses that the loop needs. */
int EspCalcVertexScissor(tagVec* pos, tagVec* st, float ((*m)[4])[4], int num)
{
    Vec view, clip;

    LoadClipMatrices(*m, ps2gl.clip);
    for (int i = 0; i < num; i++) {
        ClipPoint(&pos[i], &view, &clip);
        cut_buf2[i].clip = clip;
        cut_buf2[i].view = view;
        cut_buf2[i].st = st[i];
        if (i == 0) {
            cut_buf2[num].clip = clip;
            cut_buf2[num].view = view;
            cut_buf2[num].st = st[0];
        }
    }
    return EspCutPolygon(num);
}
