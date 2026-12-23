/* 80.98% [flow], same length. The game tests `parts < 0` the other way round (bltzl) and ends the cone part with `movn`. Not tried: `if (AreaViewCheck(..) == 1)` nested with a variable for the result. */
static int areaHitCheck(SCE_AT_DATA* at, cModel* model, tagVec* front, tagVec* pos)
{
    AREA_HIT_DATA area;
    int hit = 0;
    float ang;

    areaWorldCalc(&area, at);
    ang = at->field_0x48 * 2 * DEG_TO_RAD;
    if (at->parent) {
        float ang_y;
        if (at->parts >= 0) {
            ang_y = at->parent->getPartsPtr(at->parts)->ang.y;
        } else {
            ang_y = at->parent->ang.y;
        }
        if (!(at->flag & 8)) {
            ang += ang_y;
            ang = LIMIT_ANGLE(ang);
        }
    }
    if (area.type == AREA_TYPE_CONE) {
        Vec center = (Vec){ area.cone.x, area.cone.y, area.cone.z };
        tagGEOM_CONE_REV cone;
        if (AreaViewCheck(&area, &cone) != 1) {
            return hit;
        }
        hit = 1;
        if (InScreenCheck(&center) != 1) {
            hit = 0;
        }
        return hit;
    }
    if (at->field_0x37 & 1) {
        if (front) {
            hit = AreaHitCheck(&area, front) == 1;
        }
    } else {
        if (pos) {
            hit = AreaHitCheck(&area, pos) == 1;
        }
    }
    if (model && at->field_0x37 & 2 && hit == 1) {
        float dir = ang - model->ang.y;
        dir = LIMIT_ANGLE(dir);
        if (dir < -at->field_0x49 * 2 * DEG_TO_RAD || dir > at->field_0x49 * 2 * DEG_TO_RAD) {
            hit = 0;
        }
    }
    if (at->type == 3 && hit == 1) {
        if (!SceAtItemHitCheck((SCE_AT_ITEM*)at, NULL)) {
            hit = 0;
        }
    }
    return hit;
}
