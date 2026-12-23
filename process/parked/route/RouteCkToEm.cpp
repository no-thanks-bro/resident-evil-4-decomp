/* Best 71% (flow); 76.5% with "if (field_0x4c3 != -1 && field_0x4c4 != -1) { all the rest }" and the direct way behind it. The parts are all there. What differs starts with one thing: the game reads pG and pG->route again for
   the test in front of the second hitCheck, ours keeps pG->route in $a0 from the look into the table. From it follow the
   registers of the copies "*pos = target->pos", and so which of them are joined: in the game the one of the
   floor check goes to the one of next == -1, the one of field_0x4c3 == -1 to the one of the straight way.
   The build without the alias rule changes nothing here. Tried: goto to one common copy, ROUTE_NEXT / ROUTE_POINTS as inline functions, separate returns, one condition.
   Next idea: what makes pG be read again there (a store or call between?); then RouteCkToPos follows. */

/* The place to go to next on the way to another one. Returns 1 when the way is straight. */
int RouteCkToEm(cEm* em, cEm* target, tagVec* pos, u32 flag)
{
    Vec from, to;
    u32 atari = em->atari_info.flag;

    from = em->pos;
    from.y += 500.0f;
    if (em->id == 3) {
        flag |= 4;
    }
    to = target->pos;
    to.y += 500.0f;
    if (!(flag & 1)) {
        if (pG->route == NULL) {
            *pos = target->pos;
            return 1;
        }
        if (hitCheck(&from, &to, atari, flag) == 0) {
            Vec mid;
            PosToPos(&from, &to, &mid, 0.33f);
            if (SatMgr.getFloor(&mid, NULL, 600.0f, 100000.0f, 0) > mid.y - 2000.0f) {
                PosToPos(&from, &to, &mid, 0.66f);
                if (SatMgr.getFloor(&mid, NULL, 600.0f, 100000.0f, 0) > mid.y - 2000.0f) {
                    *pos = target->pos;
                    return 1;
                }
            }
        }
    }
    em->field_0x4c3 = em->field_0x4c5 = getNearPointEm(em, 0, atari);
    em->field_0x4c4 = target->field_0x4c5 = getNearPointEm(target, 0, atari);
    if (em->field_0x4c3 == -1 || em->field_0x4c4 == -1) {
        *pos = target->pos;
        return 1;
    }
    int next = ROUTE_NEXT(em->field_0x4c3, em->field_0x4c4);
    if (next == -1) {
        *pos = target->pos;
        return 1;
    }
    if (flag & 1) {
        if (next == em->field_0x4c4) {
            if (2000.0f > ABSF(from.y - to.y)) {
                if (pG->route == NULL || hitCheck(&from, &to, atari, flag) == 0) {
                    *pos = target->pos;
                    return 1;
                }
            }
        }
    }
    ROUTE_POINT* p = ROUTE_POINTS();
    f32 dx = em->pos.x - p[em->field_0x4c3].pos.x;
    f32 dz = em->pos.z - p[em->field_0x4c3].pos.z;
    atari |= 0x80;
    if (dx * dx + dz * dz < 62500.0f || (next != em->field_0x4c3 && hitCheck(&from, &p[next].pos, atari, flag) == 0)) {
        em->field_0x4c3 = next;
    }
    *pos = ROUTE_POINTS()[em->field_0x4c3].pos;
    return 0;
}
