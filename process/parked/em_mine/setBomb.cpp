/* setBomb (em_mine), parked at 94.33%.
   Left: the state at the end. The game's TYPE_BOMB_ARROW path uses the 1 that `sound_kind = 1` left in s0, the other path loads its own 1
   and is merged with the early return (v0 = 1, v1 = 5 or 6).
   Tried: switch, early return, two ifs, else-if, reversed, inside an else, direct writes, setRno, an int for the kind, inline
   function for the sound (all the same or worse).
   With it back, `setWallEffect` is static again.
   Next: a form where the second path is reached twice, so that the compiler does not know the 1 there. */
void cEmMine::setBomb()
{
    EM_MINE_WORK* p = &wk;
    Vec v;

    hp = 0;
    if (field_0x11d != TYPE_BOMB_ARROW && p->hit_wall) {
        setRno(1, 5, 0, 0);
        return;
    }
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
    } else {
        r_no[0] = 1;
        r_no[1] = 6;
        r_no[2] = 0;
        r_no[3] = 0;
    }
}
