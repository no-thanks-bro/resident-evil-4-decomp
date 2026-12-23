/* Em10ActBtnCk: MATCH in em40 (-O0), 94.28% in em10 (-O1), class code: one `lw pPL` missing.
   The game loads pPL again for `pos1 = pPL->pos;` behind `height = ABSF(height);`, ours keeps the value from the line before it.
   Cause: ABSF in vu0math.h names no "memory". Tried in a lane: with `: "memory"` in that asm this function matches at both levels as it
   stands here, and all others that use ABSF stay as they are (em10 247 at -O1, 279 at -O0; ctrl14, em_bar, math, route).
   The text of ABSF is fixed in tools/check_rules.py, so the main session decides. No other form helped (initialised vectors, blocks,
   ABSF inside the comparison). When the text is changed: put this in the place of its INCLUDE_ASM line, take away the HAS_SWITCH. */
void Em10ActBtnCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;
    float ang;
    float height;
    Vec pos0;
    Vec pos1;

    if (em->hp <= 0) {
        return;
    }
    if (pG->field_0x7eea == 1) {
        return;
    }
    switch (pG->field_0x7eea) {
    default:
        if (em->pl_dist > 2250000.0f) {
            return;
        }
        break;
    case 5:
        if (em->pl_dist > 2250000.0f) {
            return;
        }
        break;
    case 4:
        if (em->pl_dist > 4000000.0f) {
            return;
        }
        break;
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
    height = em->pos.y - pPL->pos.y;
    height = ABSF(height);
    if (height > 700.0f) {
        return;
    }
    pos0 = em->pos;
    pos1 = pPL->pos;
    if (pG->field_0x7eea == 3) {
        pos0.y += 500.0f;
        pos1.y += 500.0f;
    } else {
        pos0.y += 1500.0f;
        pos1.y += 1500.0f;
    }
    if (SatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
        return;
    }
    switch (pG->field_0x7eea) {
    default:
        break;
    case 3:
        pos0 = em->pos;
        pos1 = pPL->pos;
        if (pG->field_0x7eea == 3) {
            pos0.y += 500.0f;
            pos1.y += 500.0f;
        } else {
            pos0.y += 1500.0f;
            pos1.y += 1500.0f;
        }
        if (EatMgr.hitCheck(pos0, pos1, NULL, NULL, 0, 0)) {
            return;
        }
        break;
    }
    switch (pG->field_0x7eea) {
    default:
        if (wk->flag & 0x40000000) {
            ActBtn.set((ACTION_TYPE)7, (SCE_PRIORITY)0xB, (void*)Em10ActSuplex, em, 1, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
        } else {
            ActBtn.set((ACTION_TYPE)7, (SCE_PRIORITY)0xB, (void*)Em10ActKick, em, 1, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
        }
        break;
    case 5:
        if (wk->flag & 0x40000000) {
            ActBtn.set((ACTION_TYPE)0x3D, (SCE_PRIORITY)0xB, (void*)Em10ActSuplex, em, 1, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
        } else {
            ActBtn.set((ACTION_TYPE)0x3C, (SCE_PRIORITY)0xB, (void*)Em10ActKick, em, 1, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
        }
        break;
    case 2:
        if (wk->flag & 0x40000000) {
            ActBtn.set((ACTION_TYPE)0x39, (SCE_PRIORITY)0xB, (void*)Em10ActSuplex, em, 1, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
        } else {
            ActBtn.set((ACTION_TYPE)0x38, (SCE_PRIORITY)0xB, (void*)Em10ActKick, em, 1, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
        }
        break;
    case 3:
        if (wk->flag & 0x40000000) {
            ActBtn.set((ACTION_TYPE)7, (SCE_PRIORITY)0xB, (void*)Em10ActSuplex, em, 1, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
        } else {
            if (wk->parasite || wk->parasite_em || (wk->flag & 0x80)) {
                ActBtn.set((ACTION_TYPE)7, (SCE_PRIORITY)0xB, (void*)Em10ActSuplex, em, 1, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
            } else {
                ActBtn.set((ACTION_TYPE)0x3B, (SCE_PRIORITY)0xB, (void*)Em10ActKick, em, 1, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
            }
        }
        break;
    case 4:
        ActBtn.set((ACTION_TYPE)7, (SCE_PRIORITY)0xB, (void*)Em10ActKick, em, 1, (ActionButton::DISP_FLAG)1, (ACTION_FUNC_TYPE)0, NULL);
        break;
    }
}
