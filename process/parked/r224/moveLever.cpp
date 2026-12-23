/* moveLever (r224, st2_3:0x15FC0), parked at 99.14%, class code: 115 of 116 instructions are the same.
   Left: the 0.0f of `speed >= 0.0f`, which the compiler moves in front of the loop. The game loads it anew (`mtc1 $zero, $f25`),
   ours copies `speed`, which is 0 there (`mov.s $f25, $f20`).
   Tried: about 25 forms: a variable for the 0, `speed` set at other places or through a pointer or a reference, an inline function for
   the step (it returns through a `bnez` that the game does not have), for / do / while with a flag, the comparison turned round,
   `obj->pos.y` without the pointer, `SceExit` in the branch.
   Next: something between `speed = 0.0f` and the loop that makes the compiler forget that `speed` is 0.
   The names lever_start, lever_end, lever_accel and the declaration stand in the unit. */
/* The lever goes down, and up again when the trapdoor is closed. */
static void moveLever()
{
    cObj* obj = SmdGetObjPtr(0x3F);
    float start = lever_start;
    float end = lever_end;
    float speed = 0.0f;

    SndCall(6, 4, &obj->pos, 0, 0, NULL);
    obj->be_flag |= 0x20;
    float* y = &obj->pos.y;
    float accel = lever_accel;
    while (1) {
        int up;

        if (start < end) {
            *y += speed;
            up = 1;
        } else {
            *y -= speed;
            up = 0;
        }
        if (speed >= 0.0f) {
            if ((up && *y < end) || (!up && *y > end)) {
                speed += accel * 1.85f;
            } else if (RMF_CK(1)) {
                speed = 0.0f;
                *y = lever_end;
            } else {
                speed = -accel;
            }
        } else {
            if ((up && *y > start) || (!up && *y < start)) {
                speed -= accel;
            } else {
                *y = lever_start;
                SceAtSetEnable(4, true);
                break;
            }
        }
        SceSleep(1);
    }
    SceExit();
}
