#include "hermite.h"

/* Is the time inside the curve? */
int Hermite_1CurveRight(HERMITE_1_PTR* curve, float time)
{
    if (curve == NULL || curve->num <= 0) {
        return 0;
    }
    if (time < curve->point[0].time) {
        return 0;
    }
    if (time > curve->point[curve->num - 1].time) {
        return 0;
    }
    return 1;
}

int Hermite_1CurveCalc(HERMITE_1_PTR* curve, float time, float* value)
{
    if (value == NULL) {
        return 0;
    }
    if (!Hermite_1CurveRight(curve, time)) {
        return 0;
    }
    *value = Hermite_1CurveCalc(curve, time);
    return 1;
}

float Hermite_1CurveCalc(HERMITE_1_PTR* curve, float time)
{
    _HERMITE_1_POINT* a = NULL;
    _HERMITE_1_POINT* b = NULL;
    int found = 0;
    int num = curve->num;
    float value;

    for (int i = 0; i < num - 1; i++) {
        a = &curve->point[i];
        b = &curve->point[i + 1];
        if (a->time <= time && time <= b->time) {
            found = 1;
            break;
        }
    }
    if (found) {
        Hermite_1(a, b, time, &value);
    } else {
        value = 0.0f;
    }
    return value;
}

/* The value between two points. */
void Hermite_1(_HERMITE_1_POINT* a, _HERMITE_1_POINT* b, float time, float* value)
{
    float dt = b->time - a->time;
    float t = (time - a->time) / dt;
    float t2 = t * t;
    float t3 = t * t2;
    float h01 = -(2.0f * t3) + 3.0f * t2;
    float h00 = -h01 + 1.0f;
    float h11 = t3 - t2;
    float h10 = h11 - t2 + t;

    *value = h00 * a->value + h01 * b->value + dt * (h10 * a->out_tan + h11 * b->in_tan);
}

/* The slope there. */
void Hermite_1_dt(_HERMITE_1_POINT* a, _HERMITE_1_POINT* b, float time, float* value)
{
    float dt = b->time - a->time;
    float t = (time - a->time) / dt;
    float t2 = t * t;
    float h11 = 3.0f * t2 - 2.0f * t;
    float h10 = h11 - 2.0f * t + 1.0f;
    float h00 = h10 + h11 - 1.0f;

    *value = h00 * a->value + -h00 * b->value + dt * (h10 * a->out_tan + h11 * b->in_tan);
}
