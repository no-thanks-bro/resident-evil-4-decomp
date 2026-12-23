/* 70.49%, 244 instructions, the game 238. The matrix part as in areaWorldCalc; do that one first. */
/* No wall is between the player and the item */
int SceAtItemHitCheck(SCE_AT_ITEM* at, tagVec* item_pos)
{
    Vec pos;

    if (at->item.flag & 0x10) {
        return 0;
    }
    if (at->item.flag & 4) {
        return 1;
    }
    if (item_pos == NULL) {
        pos = at->item.pos;
        if (at->parent) {
            Mtx mat;
            Mtx parent;

            if (at->parts >= 0) {
                parent = at->parent->getPartsPtr(at->parts)->field_0x10;
            } else {
                parent = at->parent->field_0x10;
            }
            if (at->flag & 8) {
                low_RotMatrix(mat, (Vec){ 0.0f, 0.0f, 0.0f });
                mat[3][0] = parent[3][0];
                mat[3][1] = parent[3][1];
                mat[3][2] = parent[3][2];
            } else {
                mat = parent;
            }
            PSMTXMultVec(mat, &pos, &pos);
        }
    } else {
        pos = *item_pos;
    }
    Vec from;
    Vec to;
    from = pPL->pos;
    to = pos;
    to.y += 200.0f;
    from.y = to.y;
    if (!EatMgr.hitCheck(to, from, NULL, NULL, 0, 0)) {
        return 1;
    }
    from = pPL->pos;
    to = pos;
    to.y += 600.0f;
    from.y = to.y;
    if (!EatMgr.hitCheck(to, from, NULL, NULL, 0, 0)) {
        return 1;
    }
    from = pPL->pos;
    to = pos;
    to.y += 200.0f;
    from.y += 1800.0f;
    return !EatMgr.hitCheck(to, from, NULL, NULL, 0, 0);
}
