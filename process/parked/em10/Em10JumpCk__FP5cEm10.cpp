// Em10JumpCk (em10 0x37070, em40 0x5ba00): MATCH at -O0, 98.77% at -O1 [code]: one lwc1 missing. The game loads em->pos.y again
// for `height`, ours keeps the value of `floor = em->pos.y - floor` (first pass of cse, no store and no label between the two).
// An empty `do { } while (0);` in front of `height` gives the MATCH at -O1, but six words too many at -O0, so it is not that.
// Tried without any change: nested ifs, height outside, bool ok, the comparisons turned round, `+ -floor`, a cast of em.
// Next: what else ends the reach of cse at -O1 and gives no code at -O0; or a rule of the game's compiler that the copy
// with the late loads does not have yet.

bool Em10JumpCk(cEm10* em)
{
    EM10_WORK* wk = &em->wk;

    if (Em10BullCk(em)) {
        return true;
    }
    if (pG->room_no != 0x513 && pG->room_no != 0x532) {
        if (wk->field_0x364 % 15 != 7) {
            return false;
        }
    }
    Vec start;
    Vec end;
    Vec norm;
    start.x = 0.0f;
    start.y = 500.0f;
    start.z = 0.0f;
    if (pG->room_no == 0x513 || pG->room_no == 0x532) {
        end.x = 0.0f;
        end.y = 500.0f;
        end.z = 1200.0f;
    } else if (wk->shield) {
        end.x = 0.0f;
        end.y = 500.0f;
        end.z = 700.0f;
    } else {
        end.x = 0.0f;
        end.y = 500.0f;
        end.z = 500.0f;
    }
    PSMTXMultVec(em->field_0x10, &start, &start);
    PSMTXMultVec(em->field_0x10, &end, &end);
    int at;
    if (pG->room_no == 0x513 || pG->room_no == 0x532) {
        at = SatMgr.hitCheck(start, end, NULL, &norm, 0x2000, 0);
    } else {
        at = SatMgr.hitCheck(start, end, NULL, &norm, 0, 0);
    }
    if (!(at & 0x80000)) {
        return false;
    }
    float ang = Vu0Atan2f(-norm.x, -norm.z);
    if (pG->room_no != 0x513 && pG->room_no != 0x532) {
        Mtx mat;
        PSMTXRotRad(mat, 'y', ang);
        TransMatrix(mat, em->pos);
        start.x = 0.0f;
        start.y = 500.0f;
        start.z = 4500.0f;
        start.w = 1.0f;
        PSMTXMultVec(mat, &start, &start);
        float floor = SatMgr.getFloor(&start, NULL, 600.0f, 100000.0f, 0);
        floor = em->pos.y - floor;
        floor = ABSF(floor);
        if (floor > 1000.0f) {
            return false;
        }
    }
    wk->field_0x40f = 0;
    if (pG->field_0x7e70) {
        if (pG->room_no == 0x513 || pG->room_no == 0x532) {
            if (em->pos.y < -7000.0f && em->pos.z > -14000.0f) {
                return false;
            }
            if (em->pos.z >= -22000.0f) {
                Mtx mat;
                float floor = 0.0f;
                float dir = 0.0f;
                u8 ok = 0;
                PSMTXRotRad(mat, 'y', ang);
                TransMatrix(mat, em->pos);
                end.x = 0.0f;
                end.y = 0.0f;
                end.z = 3000.0f;
                end.w = 1.0f;
                PSMTXMultVec(mat, &end, &end);
                floor = SatMgr.getFloor(&end, NULL, 3500.0f, 3500.0f, 0);
                floor = em->pos.y - floor;
                dir = ABSF(em->ang.y);
                if (em->pos.z >= -13500.0f) {
                    if (em->pos.z <= -7000.0f) {
                        if (dir >= 0.0f && dir <= 0.8f && floor >= 1300.0f && floor <= 2800.0f) {
                            float height = em->pos.y - pPL->pos.y;
                            height = ABSF(height);
                            if (height <= 4000.0f) {
                                ok = 1;
                            }
                        }
                    } else {
                        if (dir >= 2.74f && dir <= PI && floor >= -2000.0f && floor <= -500.0f) {
                            ok = 1;
                        }
                    }
                } else if (em->pos.z >= -20000.0f) {
                    if (dir >= 2.34f && dir <= PI && floor >= -500.0f && floor <= 2000.0f) {
                        ok = 1;
                    }
                } else {
                    if (dir >= 0.0f && dir <= 0.4f && floor >= 700.0f && floor <= 2000.0f) {
                        ok = 1;
                    }
                }
                if (ok) {
                    wk->field_0x40f = 1;
                } else {
                    return false;
                }
            }
        }
    }
    em->ang.y = ang;
    em->r_no[0] = 1;
    em->r_no[1] = 0x44;
    em->r_no[2] = 0;
    em->r_no[3] = 0;
    return true;
}
