/* 57% [regs], 49 of 49 instructions, the same operations; best form 96% (one test too many).
   Only the registers differ: the original has em $s0, wk $s1, damage $s2, yarare $s3; ours yarare $s0, em $s1, ..
   Reason: `yarare` is set and used in one basic block here, so it is given a register first. In the original something
   ends the block between the load of `yarare` and `yarare->field_0x2e == 12` and leaves no instruction behind.
   Seen: `if (em) {` around the last `if` gives all registers right, but its own `beqz` stays (96.0%, 50 instructions);
   `yarare` loaded in front of the test of `kind` too (95.9%, but `lw` stands before the branch); loaded in both arms of
   that test: only $s2 and $s3 change places (87.8%).
   Tried: order of the declarations, five orders of the two members, `switch` on field_0x2e, `do while (0)`, `for` with
   `break`, `goto`, both arms alike, empty `if`, the damage as argument.
   Next idea: a macro or inline function between the two that ends a block (see Em31DamageCk, where the same lines match).
   Second round (170 forms; tools/lreg.py): with yarare as a variable of several blocks (2 uses over 10 = 200) all four registers come
   out right. Not found: inline functions for the test, for the load, for the whole `if`; switch with more cases; two tests;
   LifeDownSet2 in both arms of an if (the arms are not joined at -O1).
   Needs em31.h and the includes of em31.cpp. */
void Em31DamageCk2(cEm31* em)
{
    EM31_WORK* wk = &em->wk;
    YARARE_INFO* yarare;
    int damage;

    if (em->hp <= 0) {
        return;
    }
    if (em->dmg_info.flag == 0) {
        return;
    }
    em->dmg_info.flag = 0;
    em->dmg_info.time = 1;
    if (em->dmg_info.kind == 0x10) {
        em->dmg_info.time = 0x11;
    }
    yarare = em->dmg_info.yarare;
    damage = Em31GetDamage(em);
    LifeDownSet2(em, damage, 0, 0);
    if (yarare->field_0x2e == 12) {
        wk->flag |= 0x100;
        wk->total_damage += damage;
        wk->flag |= 0x2000;
    }
    Em31DamageEff2(em);
}
