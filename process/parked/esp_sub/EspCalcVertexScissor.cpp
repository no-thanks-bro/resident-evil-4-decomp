/* EspCalcVertexScissor, 98.02% (101 of 101 instructions): only the order of two additions at the end of the loop is left
   (the game: `st`, `pos`, `cut_buf2`; ours: `st`, `cut_buf2`, `pos`).
   Decided: `view` must be an "=m" operand of ClipPoint (`0x0($sp)` in the loop, no register for its address).
   Tried without effect: a reference or pointer to cut_buf2[i] (97.03% or the same), pointers that are moved on, st[i]
   for the closing corner, pos in a variable. Next idea: another order of the addresses that the loop needs.
   3rd session, about 1,000 forms by hand and 22,000 by the search tool (unnatural steps included): nothing better. What is known now, from `-dL -dS -dg`:
   - With `SCISSOR_POINT* cut = &cut_buf2[i];` in front of ClipPoint (97.03%) the end of the loop is right (st, pos, cut) and only the code in front of it
     is wrong; without the pointer it is the other way round. The loop pass sets up and steps the three addresses in the same order, the reverse of the
     order in which it meets them; the game has them set up as (cut before pos) and stepped as (pos before cut).
   - In front of the loop it is only this: the copy of the address of cut_buf2 must come before the copy of `pos` in the first scheduling. Then `pos` is
     still alive there, gets $t1 instead of $t0, and the rest follows.
   Next idea: a form in which `pos + i * 16` is met only by the second loop pass, through a shared `i * 16` that the first pass steps by itself (a plain
   local for `i * 16` is not enough). */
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
