/* em40: MATCH. em10: 75.68%, flow. The game loads pPL again behind ABSF, ours keeps it. MATCH at both levels when the asm of ABSF
   in vu0math.h has the clobber "memory" (the text is fixed in tools/check_rules.py: process/leads.md, "ABSF keeps too much"). */

/* Offers the knife when the player stands in front of one who is on his knees. */
void Em10ActBtnCk2(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float ang;
    float dy;
    Vec from;
    Vec to;

    if (em->hp <= 0) {
        return;
    }
    if (pG->field_0x7eea == 1) {
        return;
    }
    if (em->pl_dist > 1000.0f * 1000.0f) {
        return;
    }
    ang = Muku(&pPL->pos, &em->pos, pPL->ang.y, PI);
    ang = ABSF(ang);
    if (ang > RAD(60.0f)) {
        return;
    }
    if (em->field_0x11d == 0xA) {
        return;
    }
    if (em->field_0x11d == 0xD) {
        return;
    }
    if (em->field_0x11d == 2) {
        return;
    }
    if (em->field_0x11d == 0x16) {
        return;
    }
    if (pG->field_0x7eea != 4 && wk->field_0x3fb == 0) {
        return;
    }
    dy = em->pos.y - pPL->pos.y;
    dy = ABSF(dy);
    if (dy > 700.0f) {
        return;
    }
    from = em->pos;
    to = pPL->pos;
    from.y += 1500.0f;
    to.y += 1500.0f;
    if (SatMgr.hitCheck(from, to, NULL, NULL, 0, 0)) {
        return;
    }
    from = em->pos;
    to = pPL->pos;
    from.y += 1500.0f;
    to.y += 1500.0f;
    if (EatMgr.hitCheck(from, to, NULL, NULL, 0, 0)) {
        return;
    }
    if (pG->field_0x7eea == 4) {
        ActBtn.set((ACTION_TYPE)0x3A, (SCE_PRIORITY)11, (void*)Em10ActKnife, em, 1, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
    } else {
        ActBtn.set((ACTION_TYPE)0x2C, (SCE_PRIORITY)11, (void*)Em10ActKnife, em, 1, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
    }
}
