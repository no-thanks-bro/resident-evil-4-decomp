/* 96.96% [flow]. All is equal but the second "corner = NULL" near the end: the game loads pSceAtSys again there (so its label has a second jump to it, or a label stands inside the second test), ours keeps the register and joins the two stores. With the two tests in an inline function that returns 1 or 0 the load is right (97.99%), but the result stays as a test. Tried: else if, goto, do while, local corner, ? :. Also: lui pPL one place too early (r * r). */
/* The camera looks around the corner where the player stands */
void cornerMove()
{
    SCE_AT_DATA_CORNER* found = NULL;
    float min = 100000000.0f;
    float dist;
    float ang;
    SCE_AT_DATA* at = sceAtSetOtStart();

    while ((at = sceAtGetOtAddr(at)) != NULL) {
        if (!(at->flag & 1)) {
            continue;
        }
        if (at->type != 12) {
            continue;
        }
        SCE_AT_DATA_CORNER* corner = &at->corner;
        float r;
        if (pSceAtSys->corner == corner) {
            r = pSceAtSys->corner->r + pSceAtSys->corner->r_add;
        } else {
            r = corner->r;
        }
        r = r * r;
        dist = PSVECSquareDistance(&pPL->pos, &corner->pos);
        if (!(dist < r)) {
            continue;
        }
        if (!(dist < min)) {
            continue;
        }
        float y = pPL->pos.y - corner->pos.y;
        if (y * y > 250000.0f) {
            continue;
        }
        switch (corner->type) {
        case 0:
            ang = corner->ang - pPL->ang.y;
            ang = LIMIT_ANGLE(ang);
            if (pSceAtSys->corner == corner) {
                if (ang < -80.0f * DEG_TO_RAD || ang > 80.0f * DEG_TO_RAD) {
                    continue;
                }
            } else {
                if (ang < -60.0f * DEG_TO_RAD || ang > 60.0f * DEG_TO_RAD) {
                    continue;
                }
            }
            break;
        case 1:
            ang = GetXZAngleLocal(&pPL->pos, &corner->pos, pPL->ang.y);
            if (pSceAtSys->corner == corner) {
                if (ang < -135.0f * DEG_TO_RAD || ang > 10.0f * DEG_TO_RAD) {
                    continue;
                }
            } else {
                if (ang < -90.0f * DEG_TO_RAD || ang > -10.0f * DEG_TO_RAD) {
                    continue;
                }
            }
            break;
        }
        min = dist;
        found = corner;
    }
    if (found) {
        pSceAtSys->corner = found;
        CamCtrl.qfps.LRinfo(found);
        return;
    }
    switch (PlCornerCheck()) {
    case 2:
        pSceAtSys->corner = &pl_corner;
        pl_corner.pos = pPL->pos;
        pl_corner.ang = pPL->ang.y;
        CamCtrl.qfps.LRinfo(&pl_corner);
        break;
    case 0:
    case 1:
        if (pSceAtSys->corner) {
            dist = PSVECSquareDistance(&pPL->pos, &pSceAtSys->corner->pos);
            if (dist > 250000.0f) {
                pSceAtSys->corner = NULL;
            } else {
                ang = pSceAtSys->corner->ang - pPL->ang.y;
                ang = LIMIT_ANGLE(ang);
                if (ang < -70.0f * DEG_TO_RAD || ang > 70.0f * DEG_TO_RAD) {
                    pSceAtSys->corner = NULL;
                }
            }
        }
        CamCtrl.qfps.LRinfo(pSceAtSys->corner);
        break;
    }
}
