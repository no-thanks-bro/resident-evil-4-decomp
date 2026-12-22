/* 67.44% as here, 213 of 215 instructions, [flow]; only 9 forms tried, not stalled yet. Right already: the entry of 0xD8 bytes, the
   bodies for player and other enemy that lie behind the loop (`if (...) { ...; break; }` each).
   Open: 0.3f is read from .rodata (0x2F0210, twice) and not built with lui/ori: `static const float X[1]` gives 68.37%;
   the pointer to the state is made anew in several places (`addiu v1,s2,0x39C`), so inline functions of the state rather than
   one variable; `clearFlag(2)` has the mask as lui/ori 0xFFFFFFFD; abs.s into a register of its own. */
static void checkArea(cEm* em, int target)
{
    LIGHT_AREA_FILE* file = Light_area_file;
    tagVec pos = em->pos;
    pos.y += 100.0f;
    cModelState* state = &em->state;
    LIGHT_AREA* area = file->area;

    if (!(state->field_0x04 & 2)) {
        state->field_0x0c = 1.0f;
    }
    float ratio = 0.0f;
    int hit = 0;
    for (u32 i = 0; i < file->num; i++, area++) {
        if (target == TARGET_PLAYER && area->light_pl == LIGHT_AREA_NONE) {
            continue;
        }
        if (target == TARGET_EM && area->light_em == LIGHT_AREA_NONE) {
            continue;
        }
        if (target == TARGET_SUB && area->light_sub == LIGHT_AREA_NONE) {
            continue;
        }
        if (AreaHitCheck(&area->area, &pos) == 1) {
            ratio = area->ratio / 100.0f;
            hit = 1;
            if (target == TARGET_PLAYER) {
                state->field_0x08 = area->light_pl;
                break;
            }
            if (target == TARGET_EM) {
                state->field_0x08 = area->light_em;
                break;
            }
            if (target == TARGET_SUB) {
                state->field_0x08 = area->light_sub;
            }
            break;
        }
    }
    float now = state->field_0x0c;
    if (hit == 1) {
        now += (ratio - now) * 0.3f;
        state->setFlag(2);
    } else {
        now += (1.0f - now) * 0.3f;
        if (fabsf(1.0f - now) < 0.05f) {
            state->clearFlag(2);
        }
    }
    state->field_0x0c = now;

    if (em == pPL) {
        cPlayer* pl = (cPlayer*)em;
        if (pl->field_0x958->field_0x34) {
            pl->field_0x958->field_0x34->state.setFlag(1);
            pl->field_0x958->field_0x34->state.field_0x0c = now;
            pl->field_0x958->field_0x34->state.field_0x08 = pl->state.field_0x08;
            if (pl->state.field_0x04 & 2) {
                pl->field_0x958->field_0x34->state.setFlag(2);
            } else {
                pl->field_0x958->field_0x34->state.clearFlag(2);
            }
            cObjWep* wep = pl->field_0x958->field_0x34;
            if (wep->id == 0x23 && *(cModel**)((u8*)wep + 0x470)) {
                cModel*& sub = *(cModel**)((u8*)wep + 0x470);
                sub->state.setFlag(1);
                sub->state.field_0x0c = now;
                sub->state.field_0x08 = pl->state.field_0x08;
                if (pl->state.field_0x04 & 2) {
                    sub->state.setFlag(2);
                } else {
                    sub->state.clearFlag(2);
                }
            }
        }
    }
}
