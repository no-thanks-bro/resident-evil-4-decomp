/* checkAction (em_box), parked at 97.2%, class code.
   Only the place of `abs.s`: the game loads the constant PI / 4 before it. It needs ABSF with another text
   (process/notes/S2_helpers.md: without `volatile`, with "memory"); fabsf gives the same as today's ABSF.
   When the text of ABSF is changed: put the function into src/em_box.cpp as it is and make it and pushButton
   `static` again. It is the last one of the unit. */
/* In some rooms the player can look at it. */
static void checkAction(cEmBox* em)
{
    EM_BOX_WORK* wk = &em->wk;
    Mtx mat;
    Vec v;
    Vec from;
    Vec to;

    if (em->hp <= 0) {
        return;
    }
    if (ABSF(Muku(&pPL->pos, &em->pos, pPL->ang.y, PI)) > PI / 4) {
        return;
    }
    PSMTXInverse(em->field_0x10, mat);
    PSMTXMultVec(mat, &pPL->pos, &v);
    if (v.x > wk->w + 1000.0f || v.x < -(wk->w + 1000.0f) || v.y > wk->h + 0.0f || v.y < -(wk->h + 2000.0f)
        || v.z > wk->d + 1000.0f || v.z < -(wk->d + 1000.0f)) {
        return;
    }
    from = em->pos;
    to = pPL->pos;
    from.y += 200.0f;
    to.y = from.y;
    if (EatMgr.hitCheck(from, to, NULL, NULL, 0, 0)) {
        return;
    }
    if (pG->room_no == 0x100 || pG->room_no == 0x101 || pG->room_no == 0x103 || pG->room_no == 0x106) {
        ActBtn.set((ACTION_TYPE)1, (SCE_PRIORITY)5, (void*)pushButton, em, 0, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
    }
}
