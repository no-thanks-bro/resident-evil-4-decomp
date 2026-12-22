/* Best 54% (flow). The same source as RouteCkToEm, with the height; see there. In the game "pos" lies on the stack
   (0x30) and the table of the ways in $fp. */

/* RouteCkToEm for a place. height gets the largest difference in height on the way. */
int RouteCkToPos(cEm* em, tagVec* target, tagVec* pos, u32 flag, float* height)
{
    Vec from, to;
    u32 atari = em->atari_info.flag;

    from = em->pos;
    from.y += 500.0f;
    if (em->id == 3) {
        flag |= 4;
    }
    to = *target;
    to.y += 500.0f;
    if (!(flag & 1)) {
        if (pG->route == NULL) {
            *pos = *target;
            if (height) {
                *height = from.y - to.y;
                *height = ABSF(*height);
            }
            return 1;
        }
        if (hitCheck(&from, &to, atari, flag) == 0) {
            Vec mid;
            PosToPos(&from, &to, &mid, 0.33f);
            if (SatMgr.getFloor(&mid, NULL, 600.0f, 100000.0f, 0) > mid.y - 2000.0f) {
                PosToPos(&from, &to, &mid, 0.66f);
                if (SatMgr.getFloor(&mid, NULL, 600.0f, 100000.0f, 0) > mid.y - 2000.0f) {
                    *pos = *target;
                    if (height) {
                        *height = from.y - to.y;
                        *height = ABSF(*height);
                    }
                    return 1;
                }
            }
        }
    }
    em->field_0x4c3 = em->field_0x4c5 = getNearPointEm(em, 0, atari);
    em->field_0x4c4 = getNearPoint(&to, 0, atari);
    if (em->field_0x4c3 == -1 || em->field_0x4c4 == -1) {
        *pos = *target;
        if (height) {
            *height = from.y - to.y;
            *height = ABSF(*height);
        }
        return 1;
    }
    s8* table = ROUTE_TABLE();
    int next = table[pG->route->point_num * em->field_0x4c3 + em->field_0x4c4];
    if (next == -1) {
        *pos = *target;
        if (height) {
            *height = from.y - to.y;
            *height = ABSF(*height);
        }
        return 1;
    }
    if (flag & 1) {
        if (next == em->field_0x4c4) {
            if (2000.0f > ABSF(from.y - to.y)) {
                if (pG->route == NULL || hitCheck(&from, &to, atari, flag) == 0) {
                    *pos = *target;
                    if (height) {
                        *height = from.y - to.y;
                        *height = ABSF(*height);
                    }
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
    if (height) {
        f32 max = from.y - to.y;
        max = ABSF(max);
        next = table[pG->route->point_num * em->field_0x4c3 + em->field_0x4c4];
        while (next != -1) {
            f32 d = from.y - ROUTE_POINTS()[next].pos.y;
            d = ABSF(d);
            if (max < d) {
                max = d;
            }
            if (next == em->field_0x4c4) {
                break;
            }
            next = table[pG->route->point_num * next + em->field_0x4c4];
        }
        *height = max;
    }
    return 0;
}
