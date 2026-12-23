/* The text below is a MATCH with the compiler copy of process/notes/S3_widths.md (constants of two widths not joined); 89.61% with the present one. */
/* Em32JumpPosCk, 89.61%: only the constant 1 (of `p->kind == 1` and `r_no[0] = 1`) sits in $s6 for the whole loop; the game loads
   it at both places, which also makes the frame 0x10 smaller. Tried: declarations inside the loop, break instead of
   return, else, other orders of from.y / to.y, `!hitCheck` around the block, switch for the kind, a pointer to r_no.
   Next idea: something that makes the loop longer, or lets the loop pass see the last block as outside the loop. */
bool Em32JumpPosCk(cEm32* em)
{
    EM32_WORK* wk = &em->wk;

    Mtx mat;
    Vec pos;
    Vec from;
    Vec to;
    float ang;

    if (pG->emi == NULL) {
        return false;
    }
    if (wk->field_0xbaf != 0) {
        return false;
    }
    if (em->hp <= 1) {
        return false;
    }
    for (int i = 0; i < pG->emi->num; i++) {
        EMI_POINT* p = &pG->emi->point[i];
        if (p->type != 18) {
            continue;
        }
        if (p->kind == 1) {
            continue;
        }
        if (SQ_DIST_XZ(&wk->field_0x820, &p->pos) > 25000000.0f) {
            continue;
        }
        ang = GetXZAngle(&p->pos, &wk->field_0x820);
        PSMTXRotRad(mat, 'y', ang);
        TransMatrix(mat, p->pos);
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 2000.0f;
        PSMTXMultVec(mat, &pos, &pos);
        if (SQ_DIST_XZ(&wk->field_0x820, &pos) > 250000.0f) {
            continue;
        }
        if (p->pos.x < -11550.0f && pPL->pos.x > -11550.0f) {
            continue;
        }
        if (p->pos.x > -11550.0f && pPL->pos.x < -11550.0f) {
            continue;
        }
        if (p->pos.x < 6921.0f && pPL->pos.x > 6921.0f) {
            continue;
        }
        if (p->pos.x > 6921.0f && pPL->pos.x < 6921.0f) {
            continue;
        }
        from = p->pos;
        to = pPL->pos;
        from.y = pPL->pos.y + 500.0f;
        to.y = pPL->pos.y + 500.0f;
        if (SatMgr.hitCheck(from, to, NULL, NULL, 0, 0)) {
            return false;
        }
        wk->point = p;
        em->pos = p->pos;
        em->ang.y = ang;
        em->r_no[0] = 1;
        em->r_no[1] = 0x1A;
        em->r_no[2] = 0;
        em->r_no[3] = 0;
        return true;
    }
    return false;
}
