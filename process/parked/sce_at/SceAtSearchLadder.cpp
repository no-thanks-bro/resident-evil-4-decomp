/* 92.94% [order], 8 places. The other form (`if (ladder == NULL) return 0;` first) gave 89.41% [flow]. */
/* The nearest ladder within 2 m */
int SceAtSearchLadder(cEm* em, tagVec& pos, float& ang, s8& step)
{
    SCE_AT_DATA* at;
    SCE_AT_DATA_LADDER* ladder = NULL;
    float min;

    if (pSceAtSys == NULL) {
        return 0;
    }
    if (em == NULL) {
        return 0;
    }
    min = 4000000.0f;
    at = sceAtSetOtStart();
    while ((at = sceAtGetOtAddr(at)) != NULL) {
        if (!(at->flag & 1)) {
            continue;
        }
        if (at->type != 16) {
            continue;
        }
        if (ladderFreeCk(&at->ladder, em) == 1) {
            float dist = PSVECSquareDistance(&em->pos, &at->ladder.pos);
            if (dist < min) {
                min = dist;
                ladder = &at->ladder;
            }
        }
    }
    if (ladder) {
        ladderPos(ladder, pos, ang);
        step = ladder->step;
        return 1;
    }
    return 0;
}
