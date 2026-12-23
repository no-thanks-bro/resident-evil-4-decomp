/* 97.2% [regs], same length: only `start` and the constant 3 of the loop have changed places ($s7, $fp).
   The constant needs fewer uses, or `start` more. Tried: the form of `part` (this one is right), both hit checks beside it match.
   When it is in: checkWaterHit becomes static again.
   A second session (compile with the unit's flags: `try.py src/pl_wep.cpp --variants`, -O2) needs one of: loop 2 instructions longer when the uses are counted, or 1 longer and
   1 less outside of it in front of checkWaterHit, or 3 less outside. 200 more forms measured (accessors of every type for each member read in the loop, locals, `while` with i++ in
   each branch, order and form of all tests, max, part, norm, water): what gives the right registers leaves 1 or 2 instructions (bool function for the test of sub_costume; s8 accessor
   for the last id: 98.2%). The call of EmDmBloodSet2 written in two cases gives the right registers too, but calls at the end of a block are not joined.
   The last clamp `if (max > 20)` taken away gives them as well: a cheaper form of this clamp (or its place) would do.
   Numbers of .lreg: the constant 3 has 5 uses / 142 long (0.0704), `start` 7 / 201 (0.0697): the loop must be 2 instructions longer before the
   registers are dealt out, or what stands in front of it 3 shorter (8 uses of `start` are too many: it then passes a third value). About 60 forms
   compiled: inline tests for every condition of the loop (`if (em->id == 3 && ...) { return true; } return false;` gives the right registers, but 2
   instructions too many), order of the tests, forms of `max`, `part`, `norm` and of the part with the water.
   Third session: `tools/permute.py` needs a line `void checkWaterHit(Vec* start, Vec* end, u8 no);` in front of this text; 12 minutes brought nothing.
   No effect on the registers: the clamp as `?:`, `>= 21` or with an `else`, `part` in front of the clamp, `norm` cleared in front of the clamp, `max` of case 1 with
   if/else, the last two tests of the loop joined or nested, `cEm* em` in a variable. Blocks written twice that are not joined again (longer code): the
   part from `!(dmg->flag & 1)` on in case 20, the effect on the wall in both branches of GetWaterHeight, the last tests behind EmDmBloodSet2 and without it. */
/* Hits what is on the line of a shot, or near the start with the weapons that explode; returns how many.
   kind: bit 0 = no effect at the wall, bit 1 = does not count as a shot, bit 2 = not all enemies */
int PlWepHitCheck2(cPlayer* pl, Vec* start, Vec* end, u16 no, u32 kind, float range)
{
    tagTARGET_WK list[20];
    Vec hit;
    Vec norm;
    u32 type;
    u32 max;
    u32 num;
    u32 i;
    u32 part;

    switch (no) {
    case 1:
        max = 2;
        if (pG->field_0x7ee5 >= 6) {
            max = 5;
        }
        break;
    case 5:
    case 6:
        max = 3;
        break;
    case 9:
    case 10:
    case 15:
        max = 5;
        break;
    case 16:
    case 18:
    case 19:
    case 20:
    case 22:
    case 23:
    case 45:
    case 46:
        max = 20;
        break;
    case 48:
    default:
        max = 1;
        break;
    }
    if (max > 20) {
        max = 20;
    }
    part = 0;
    if (kind & 4) {
        part = 1;
    }
    norm.x = 0.0f;
    norm.y = 0.0f;
    norm.z = 0.0f;
    switch (no) {
    case 18:
    case 19:
    case 20:
    case 22:
    case 23:
    case 41:
    case 45:
        num = GetWepTargetListBomb(start, range, list, max, no, part);
        break;
    case 46:
        if (pPL->field_0x990 != 1) {
            num = GetWepTargetListBomb(start, range, list, max, no, part);
            break;
        }
    default:
        num = GetWepTargetList2(start, end, list, max, &hit, &norm, type, no, part);
        break;
    }
    for (i = 0; i < num; i++) {
        YARARE_INFO* yarare = list[i].yarare;
        cDmgInfo* dmg = &list[i].em->dmg_info;

        switch (no) {
        case 20:
            if (list[i].em->id == 3) {
                continue;
            }
            break;
        case 9:
        case 10:
            if ((list[i].em->id == 3 || list[i].em->id == 4) && i != 0) {
                continue;
            }
            break;
        }
        if (!(dmg->flag & 1)) {
            dmg->set(0, 10, no, *start, yarare->dist2, yarare);
            if (yarare->flag & 0x20) {
                dmg->flag |= 0x20;
            }
        }
        switch (no) {
        case 25:
        case 31:
        case 32:
            EmDmBloodSet2(list[i].em, 0, 0x44, 0, 0, 0);
            break;
        }
        if (list[i].em->id == 0x38) {
            break;
        }
        if (no == 1 && list[i].em->id == 3 && pG->sub_costume == 2) {
            break;
        }
    }
    if (!(kind & 1) && (norm.x != 0.0f || norm.y != 0.0f || norm.z != 0.0f)) {
        float height;

        if (!GetWaterHeight(hit, &height) || hit.y > height) {
            EspSetEatEffect(hit, norm, (EAT_EFFECT_TYPE)EatGetEffectType(type), no);
            STA_ON(STATUS_FLAG_22);
            pG->sound_pos = hit;
            pG->sound_kind = 0;
        }
    }
    if (pl && !(kind & 1) && pl->wep->obj) {
        checkWaterHit(start, end, no);
        pG->sound_pos = pl->wep->obj->field_0x420;
        switch (no) {
        case 13:
        case 18:
        case 19:
            pG->sound_kind = 1;
            break;
        default:
            pG->sound_kind = 0;
            break;
        }
    }
    if (!(kind & 2) && num == 0) {
        STA_ON(STATUS_FLAG_47);
        switch (no) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 17:
            GameAddPoint(LVADD_4);
            break;
        case 7:
        case 8:
        case 33:
            GameAddPoint(LVADD_5);
            break;
        case 9:
        case 10:
            GameAddPoint(LVADD_7);
            break;
        case 11:
        case 12:
            if (ItemMgr.bulletNumCurrent() % 5 == 0) {
                GameAddPoint(LVADD_8);
            }
            break;
        case 15:
        case 19:
            GameAddPoint(LVADD_6);
            break;
        }
    }
    if (pl && pl->id == 0 && !STA_CK(STATUS_FLAG_0E)) {
        switch (PlGetWeaponNo()) {
        case 0:
        case 13:
        case 14:
        case 16:
        case 18:
        case 19:
        case 20:
        case 22:
        case 23:
        case 25:
        case 26:
        case 31:
        case 32:
        case 46:
            break;
        case 7:
        case 8:
        case 33:
            if (kind & 4) {
                break;
            }
        default:
            if (!(kind & 2)) {
                if (num) {
                    pG->hit_cnt++;
                    pG->hit_cnt_all++;
                }
                pG->shot_cnt++;
                pG->shot_cnt_all++;
            }
            break;
        }
    }
    return num;
}
