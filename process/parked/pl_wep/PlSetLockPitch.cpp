/* 87.5% [order], same length: the address of m3r is loaded behind the product in the original, and `target` is stored
   before `keep`. Tried: init, set, setKeep in all orders, the members written out, inline functions with two
   parameters, the product from the member. 0.0f must come through a parameter (mtc1, not sw $zero). */
/* Lets the weapon point to where the player looks. */
void PlSetLockPitch(cPlayer* pl)
{
    float pitch;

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
    pl->field_0x958->field_0x28 = pitch;
    pitch *= 2.0f / PI;
    m3r.init(pitch);
    m3r.setKeep(0.0f);
    m3r.move();
}
