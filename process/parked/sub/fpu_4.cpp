/* Four functions of sub, every one a MATCH in src/sub.cpp with LIMIT_ANGLE of process/parked/math/fpu_5.cpp. Not in src/
   because tools/check_rules.py does not allow ordinary instructions in asm. When it does: put them in the place of their
   INCLUDE_ASM lines. */

f32 GetXZAngle(const Vec* from, const Vec* to)
{
    return LIMIT_ANGLE(Vu0Atan2f(to->x - from->x, to->z - from->z));
}

f32 GetXYAngle(const Vec* from, const Vec* to)
{
    f32 x = to->x - from->x;
    f32 y = to->y - from->y;

    return LIMIT_ANGLE(Vu0Atan2f(y, x));
}

f32 GetXZAngleLocal(const Vec* from, const Vec* to, f32 ang)
{
    return LIMIT_ANGLE(GetXZAngle(from, to) - ang);
}

f32 Muku(Vec* from, Vec* to, f32 ang, f32 limit)
{
    f32 d = LIMIT_ANGLE(GetXZAngle(from, to) - ang);

    if (d > 0.0f) {
        if (d < limit) {
            limit = d;
        }
    } else {
        if (d > -limit) {
            limit = -d;
        }
    }
    return d >= 0.0f ? limit : -limit;
}
