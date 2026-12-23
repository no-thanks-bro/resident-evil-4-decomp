/* 53.96% [flow], 202 instructions, the game 196. The matrix of the parent is copied whole twice (parent, then mat). First idea: the choice of the matrix as an inline function (mat, at) that SceAtItemHitCheck uses too (same code there), and `if` in place of `switch` for the type. */
/* The area where its model is now */
static void areaWorldCalc(AREA_HIT_DATA* area, SCE_AT_DATA* at)
{
    *area = at->area;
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
        switch (area->type) {
        case AREA_TYPE_SQUARE: {
            Vec point[4];
            point[0].x = area->square.corner[0][0];
            point[0].y = area->square.y;
            point[0].z = area->square.corner[0][1];
            point[1].x = area->square.corner[1][0];
            point[1].y = area->square.y;
            point[1].z = area->square.corner[1][1];
            point[2].x = area->square.corner[2][0];
            point[2].y = area->square.y;
            point[2].z = area->square.corner[2][1];
            point[3].x = area->square.corner[3][0];
            point[3].y = area->square.y;
            point[3].z = area->square.corner[3][1];
            PSMTXMultVec(mat, &point[0], &point[0]);
            PSMTXMultVec(mat, &point[1], &point[1]);
            PSMTXMultVec(mat, &point[2], &point[2]);
            PSMTXMultVec(mat, &point[3], &point[3]);
            area->square.y = point[0].y;
            area->square.corner[0][0] = point[0].x;
            area->square.corner[0][1] = point[0].z;
            area->square.corner[1][0] = point[1].x;
            area->square.corner[1][1] = point[1].z;
            area->square.corner[2][0] = point[2].x;
            area->square.corner[2][1] = point[2].z;
            area->square.corner[3][0] = point[3].x;
            area->square.corner[3][1] = point[3].z;
            break;
        }
        case AREA_TYPE_CIRCLE:
        case AREA_TYPE_CONE: {
            Vec pos;
            pos.x = area->square.corner[0][0];
            pos.y = area->square.y;
            pos.z = area->square.corner[0][1];
            PSMTXMultVec(mat, &pos, &pos);
            area->square.corner[0][0] = pos.x;
            area->square.y = pos.y;
            area->square.corner[0][1] = pos.z;
            break;
        }
        }
    }
}
