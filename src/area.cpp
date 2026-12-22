#include "area.h"
#include "angle.h"
#include "geometry.h"
#include "math.h"
#include "ps2mtx.h"
#include "rnd.h"
#include "sub.h"
#include "vec.h"
#include "vu0math.h"

static int areaHitSquare(AREA_SQUARE* s, const tagVec* pos);
static int areaHitCircle(AREA_SQUARE* s, const tagVec* pos);

int AreaHitCheck(AREA_HIT_DATA* data, const tagVec* pos)
{
    int hit = 0;

    switch (data->type) {
    case AREA_TYPE_SQUARE:
        hit = areaHitSquare(&data->square, pos);
        break;
    case AREA_TYPE_CIRCLE:
        hit = areaHitCircle(&data->square, pos);
        break;
    case AREA_TYPE_CONE:
        break;
    default:
        hit = 0;
        break;
    }
    return hit;
}

/* Is the point on the inner side of all four sides? */
static int areaHitSquare(AREA_SQUARE* s, const tagVec* pos)
{
    if (pos->y + 100.0f < s->y || pos->y >= s->y + s->height) {
        return 0;
    }
    if ((s->corner[3][0] - s->corner[0][0]) * (pos->z - s->corner[0][1]) > (s->corner[3][1] - s->corner[0][1]) * (pos->x - s->corner[0][0]) || (s->corner[1][0] - s->corner[0][0]) * (pos->z - s->corner[0][1]) < (s->corner[1][1] - s->corner[0][1]) * (pos->x - s->corner[0][0])) {
        return 0;
    }
    if ((s->corner[3][0] - s->corner[2][0]) * (pos->z - s->corner[2][1]) < (s->corner[3][1] - s->corner[2][1]) * (pos->x - s->corner[2][0]) || (s->corner[1][0] - s->corner[2][0]) * (pos->z - s->corner[2][1]) > (s->corner[1][1] - s->corner[2][1]) * (pos->x - s->corner[2][0])) {
        return 0;
    }
    return 1;
}

static int areaHitCircle(AREA_SQUARE* s, const tagVec* pos)
{
    if (pos->y + 100.0f < s->y) {
        return 0;
    }
    if (pos->y >= s->y + s->height) {
        return 0;
    }

    float dx = pos->x - s->corner[0][0];
    float dz = pos->z - s->corner[0][1];
    if (SQRTF(dx * dx + dz * dz) < s->r) {
        return 1;
    }
    return 0;
}

/* Does something that looks through a cone see the area? */
int AreaViewCheck(AREA_HIT_DATA* data, tagGEOM_CONE_REV* view)
{
    int hit = 0;

    switch (data->type) {
    case AREA_TYPE_SQUARE:
    case AREA_TYPE_CIRCLE:
        break;
    case AREA_TYPE_CONE: {
        tagGEOM_POINT point;
        Mtx mtx;
        Vec dir;
        Vec ang;
        float angle;

        if (data->cone.angle == 0.0f) {
            angle = PI;
        } else {
            angle = data->cone.angle * 0.5f;
        }
        point.pos.x = data->cone.x;
        point.pos.y = data->cone.y;
        point.pos.z = data->cone.z;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 1.0f;
        ang.x = data->cone.ang_x;
        ang.y = data->cone.ang_y;
        ang.z = 0.0f;
        RotMatrix(mtx, ang);
        PSMTXMultVecSR(mtx, &dir, &dir);
        hit = collision_point_cone_rev_play_face(&point, view, data->cone.length, &dir, angle);
        break;
    }
    }
    return hit;
}

void AreaGetCenterPos(tagVec& pos, const AREA_HIT_DATA& data)
{
    switch (data.type) {
    case AREA_TYPE_SQUARE:
        pos.x = (data.square.corner[0][0] + data.square.corner[1][0] + data.square.corner[2][0] + data.square.corner[3][0]) * 0.25f;
        pos.y = data.square.y;
        pos.z = (data.square.corner[0][1] + data.square.corner[1][1] + data.square.corner[2][1] + data.square.corner[3][1]) * 0.25f;
        break;
    case AREA_TYPE_CIRCLE:
        pos.x = data.square.corner[0][0];
        pos.y = data.square.y;
        pos.z = data.square.corner[0][1];
        break;
    case AREA_TYPE_CONE:
        pos.x = data.cone.x;
        pos.y = data.cone.y;
        pos.z = data.cone.z;
        break;
    }
}

/* Any point in the area; of a circle and a cone only the middle */
void AreaGetInsidePos(tagVec& pos, const AREA_HIT_DATA& data)
{
    switch (data.type) {
    case AREA_TYPE_SQUARE: {
        Vec p0 = (Vec){ data.square.corner[0][0], data.square.y, data.square.corner[0][1] };
        Vec p1 = (Vec){ data.square.corner[1][0], data.square.y, data.square.corner[1][1] };
        Vec p2 = (Vec){ data.square.corner[2][0], data.square.y, data.square.corner[2][1] };
        Vec p3 = (Vec){ data.square.corner[3][0], data.square.y, data.square.corner[3][1] };
        Vec a;
        Vec b;
        Vec va;
        Vec vb;
        Vec v;

        PSVECSubtract(&p1, &p0, &a);
        PSVECSubtract(&p2, &p3, &b);
        float s = fRand0_1();
        float t = fRand0_1();
        PSVECScale(&a, &va, s);
        PSVECScale(&b, &vb, s);
        PSVECAdd(&vb, &p3, &vb);
        PSVECSubtract(&vb, &p0, &vb);
        PSVECSubtract(&vb, &va, &v);
        PSVECScale(&v, &v, t);
        PSVECAdd(&v, &va, (Vec*)&pos);
        PSVECAdd((Vec*)&pos, &p0, (Vec*)&pos);
        break;
    }
    case AREA_TYPE_CIRCLE:
        pos.x = data.square.corner[0][0];
        pos.y = data.square.y;
        pos.z = data.square.corner[0][1];
        break;
    case AREA_TYPE_CONE:
        pos.x = data.cone.x;
        pos.y = data.cone.y;
        pos.z = data.cone.z;
        break;
    default:
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        break;
    }
}

/* An area with its middle at a point */
void AreaDataInit(AREA_HIT_DATA* data, tagVec* pos, float width, float height, u8 type)
{
    data->type = type;
    data->flag = 1;
    data->field_0x02 = 0;
    switch (data->type) {
    case AREA_TYPE_SQUARE: {
        AREA_SQUARE* s = &data->square;
        s->y = pos->y;
        s->height = height;
        s->r = width * 0.5f;
        s->corner[0][0] = pos->x - s->r;
        s->corner[0][1] = pos->z - s->r;
        s->corner[1][0] = pos->x + s->r;
        s->corner[1][1] = pos->z - s->r;
        s->corner[2][0] = pos->x + s->r;
        s->corner[2][1] = pos->z + s->r;
        s->corner[3][0] = pos->x - s->r;
        s->corner[3][1] = pos->z + s->r;
        break;
    }
    case AREA_TYPE_CIRCLE: {
        AREA_SQUARE* s = &data->square;
        s->corner[0][0] = pos->x;
        s->corner[0][1] = pos->z;
        s->y = pos->y;
        s->height = height;
        s->r = width * 0.5f;
        s->corner[1][0] = 0.0f;
        s->corner[1][1] = 0.0f;
        s->corner[2][0] = 0.0f;
        s->corner[2][1] = 0.0f;
        s->corner[3][0] = 0.0f;
        s->corner[3][1] = 0.0f;
        break;
    }
    case AREA_TYPE_CONE: {
        AREA_CONE* s = &data->cone;
        s->x = pos->x;
        s->z = pos->z;
        s->y = pos->y;
        s->height = height;
        s->length = width * 0.5f;
        s->angle = 0.0f;
        s->ang_x = 0.0f;
        s->ang_y = 0.0f;
        s->field_0x1c = 0.0f;
        s->field_0x24 = 0.0f;
        s->field_0x28 = 0.0f;
        break;
    }
    }
}
