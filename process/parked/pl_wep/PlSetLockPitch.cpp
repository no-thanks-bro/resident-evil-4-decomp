/* 96.43% [order], same length, in the form below: only `lq $s0` has to come before `mul.s $f0, $f2, $f1`, `ld $ra` before `add.s`. Without the loop
   around the last lines 87.5%. The loop is only a border for the scheduler: something in the game stands between the store to
   field_0x28 and the use of m3r that holds the later instructions back (`lui m3r` would come first otherwise). In .sched2 the epilogue's `lq` waits
   for the first product here, because the first instruction behind the border counts as the last one that set $sp; so the border is
   another instruction or another kind (a block of its own?). 0.0f must come through a parameter (mtc1, not sw $zero), setKeep before init.
   Compiled: the border at every pair of places, all orders of the three stores, inline functions with both values.
   When it matches with the loop only: mark it FAKE. */
/* Lets the weapon point to where the player looks. */
void PlSetLockPitch(cPlayer* pl)
{
    float pitch;
    float rate;

    if (pSys->field_0x00 & 0x20000000) {
        if (pl->field_0x62c) {
            Vec dir;

            PSVECSubtract(&pl->field_0x62c->getPartsPtr(pl->field_0x62c->target_kind)->world, &pl->parts->world, &dir);
            pitch = VecElevation(dir);
        } else {
            pitch = 0.0f;
        }
    } else {
        pitch = CamCtrl.getCameraPitch();
        if (pitch > 0.0f) {
            pitch *= 2.0f;
        }
    }
    rate = 2.0f / PI;
    pl->field_0x958->field_0x28 = pitch;
    do {
        pitch *= rate;
        m3r.setKeep(0.0f);
        m3r.init(pitch);
        m3r.move();
    } while (0);
}
