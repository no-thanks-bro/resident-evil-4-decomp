/* cEsp::CommonMove: MATCH with the helper below, which needs the user's yes: it holds ordinary instructions beside those of the vector unit
   (one `sw $8` behind the length, no other). The helper belongs in include/vu0esp.h. Checked with tools/try.py; plain C++ around the
   vector block cannot give it: the result is stored from $t0, the register `qmfc2` puts it in. */
/* The length of (x, y) times scale; it is written where it is needed. */
inline void SetLength2(f32 *len, f32 x, f32 y, f32 scale)
{
    asm("pextlw $8, %2, %1\n"
        "qmtc2.ni $8, vf20\n"
        "vmul.xy vf21, vf20, vf20\n"
        "vaddy.x vf21, vf21, vf21y\n"
        "vsqrt Q, vf21x\n"
        "qmtc2.ni %3, vf20\n"
        "vwaitq\n"
        "vmulq.x vf22, vf20, Q\n"
        "qmfc2.ni $8, vf22\n"
        "sw $8, %0"
        : "=m"(*len) : "r"(x), "r"(y), "r"(scale) : "$8");
}

int cEsp::CommonMove()
{
    if (parent != pEffParentWorld && parent_time != 0xFF && time >= parent_time) {
        ApplyMatrix(&parent->field_0x10);
        parent = pEffParentWorld;
    }
    if (!(flag2 & 0x1000) && (move_start == 0 || time >= move_start)) {
        PSVECAdd(&pos, &speed, &pos);
        PSVECAdd(&speed, &accel, &speed);
        PSVECScale(&speed, &speed, speed_rate);
    }
    if (scale_speed != 0.0f && (scale_start == 0 || time >= scale_start)) {
        scale += scale_speed;
        scale_speed *= scale_rate;
        if (scale <= 0.0f) {
            PushEsp(this);
            return 0;
        }
    }
    if (!(flag2 & 0x2000)) {
        PSVECAdd(&ang, &ang_speed, &ang);
    }
    if (!ColorUpdate()) {
        return 0;
    }
    if (life != 0 && time >= life) {
        PushEsp(this);
        return 0;
    }
    time++;
    SetLength2(&field_0xd8, width, height, scale);
    return 1;
}
