/* setBomb (em_mine), parked at 97.16% (139 instructions against 141).
   Right in this form: the last path makes its own 1 (v0) and the arrow keeps the 1 of `sound_kind` (s0), because the state 5 / 6 is set
   at one place for both. Left: the early return. The game: `beqz hit_wall; li v0,1; b; li v1,5`, so the early path holds both values
   and joins behind the `li v0,1`; ours only sets v1 in the slot and jumps.
   What decides: the block of the last path must be reached twice while the compiler looks for equal values, else it takes s0 there.
   Tried: `case 0:` beside `default:`, or `&& this` in the last test (97.20%, 143 instructions: all right but for that test, which stays);
   two variables for r_no[0] and r_no[1], a variable for the kind, a constant variable in the last test, else-if, return, switch.
   Second session (560 forms): the early path with its own setRno(1, 5, 0, 0) and `if (arrow) setRno(1, 10..) else setRno(1, 6..)` is right but for
   the 1 of the last arm (94.33%, 139): it is taken from s0, because the arm has one way in while equal values are looked for. No gain: equal arms
   around each part, eight kinds of an inline `isBombArrow()`, loops around the arms, all widths of the 1, the switch with every set of cases,
   a constant flag in the last test (it is folded too early, the 1 is shared again).
   Next: a second way into the last arm that is folded only after the second search for equal values (cse2).
   With it back, `setWallEffect` is static again. */
void cEmMine::setBomb()
{
    EM_MINE_WORK* p = &wk;
    Vec v;
    int no;

    hp = 0;
    if (field_0x11d != TYPE_BOMB_ARROW && p->hit_wall) {
        no = 5;
    } else {
    setWallEffect(this);
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = -250.0f;
    PSMTXMultVec(field_0x10, &v, &v);
    pos.x = field_0x10[3][0];
    pos.y = field_0x10[3][1];
    pos.z = field_0x10[3][2];
    EstSet(NULL, 0xFFFFFFFF, &pos, NULL, p->est_id, p->est_no, 0, 0, NULL, NULL);
    if (field_0x11d == TYPE_BOMB_ARROW && p->est_id == 0 && p->est_no == 0x15) {
        EstSet(NULL, 0xFFFFFFFF, &pos, NULL, (u32)0, 0x28, 0, 0, NULL, NULL);
    }
    SndCall(p->se_type, p->se_no, &v, 0, 0, this);
    AddWaterPower(pos, 1.0f);
    EffectEspDelete(0, p->esp_no, this, NULL);
    EffectEspgenDelete(0, p->esp_no, this);
    EffectEfmDelete(0, p->esp_no, this);
    Flg_on(pG->status_flag, 8);
    Flg_on(pG->status_flag, 34);
    pG->sound_pos = v;
    pG->sound_kind = 1;
    setLost();
        if (field_0x11d == TYPE_BOMB_ARROW) {
            r_no[0] = 1;
            r_no[1] = 10;
            r_no[2] = 0;
            r_no[3] = 0;
            return;
        }
        no = 6;
    }
    r_no[0] = 1;
    r_no[1] = no;
    r_no[2] = 0;
    r_no[3] = 0;
}
