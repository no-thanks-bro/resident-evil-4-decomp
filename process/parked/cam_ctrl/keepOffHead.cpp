/* keepOffHead__FPA3_fP6tagVec: best 65.6% with `!(dist < near)`, 65.3% with `>=`.
   the game has `bc1t next; b end; v0 = 0` and computes the addresses of pG and head_size anew behind it: a label must stand between the test and the rest. */

extern Vec head_ofs[6];   /* for each player: the head, from the bone */
extern f32 head_size[6];
extern f32 head_near;
extern f32 head_side;

/* Is the camera too near to the head of the player? Then it goes to the side. */
static int keepOffHead(Mtx m, Vec* pos)
{
    Vec p;
    Vec head;
    Mtx inv;
    Vec head_l;
    Vec pos_l;

    PSMTXMultVec(pPL->getPartsPtr(4)->field_0x10, &head_ofs[pG->field_0x7eea], &head);
    p = *pos;
    if (PSVECDistance(&p, &head) >= head_near * head_size[pG->field_0x7eea]) {
        return 0;
    }
    PSMTXInverse(m, inv);
    PSMTXMultVec(inv, &head, &head_l);
    PSMTXMultVec(inv, pos, &pos_l);
    pos_l.x = head_l.x - head_side * head_size[pG->field_0x7eea];
    PSMTXMultVec(m, &pos_l, pos);
    return 1;
}
