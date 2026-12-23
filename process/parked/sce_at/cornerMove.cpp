/* 67.68% [flow], 297 instructions, the game 296. First full draft, no variants tried. */
/* The camera looks around the corner where the player stands */
static void cornerMove()
{
    SCE_AT_DATA_CORNER* found = NULL;
    float min = 100000000.0f;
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
        float dist;
        float ang;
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
        ang = pPL->pos.y - corner->pos.y;
        if (ang * ang > 250000.0f) {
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
    case 0:
    case 1:
        if (pSceAtSys->corner) {
            if (PSVECSquareDistance(&pPL->pos, &pSceAtSys->corner->pos) > 250000.0f) {
                pSceAtSys->corner = NULL;
            } else {
                float ang = pSceAtSys->corner->ang - pPL->ang.y;
                ang = LIMIT_ANGLE(ang);
                if (ang < -70.0f * DEG_TO_RAD || ang > 70.0f * DEG_TO_RAD) {
                    pSceAtSys->corner = NULL;
                }
            }
        }
        CamCtrl.qfps.LRinfo(pSceAtSys->corner);
        break;
    case 2:
        pSceAtSys->corner = &pl_corner;
        pl_corner.pos = pPL->pos;
        pl_corner.ang = pPL->ang.y;
        CamCtrl.qfps.LRinfo(&pl_corner);
        break;
    }
}
