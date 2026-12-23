/* HermiteInterpolation: 84.96% [code], 226 of 226 instructions.
   Only one thing is missing: the third comparison of a round reads a COPY of from_time (`mov.s f0,f21` behind the test
   for equality, then `c.lt.s f20,f0`); ours propagates it. With one register less in use the constant -1 of `no < 0`
   goes in front of the loop (`addiu t0,-1`) and the rest falls into place, it seems.
   Tried (about 300 forms): from_time / now_time as float, int, u16, s16, in both orders; copy behind the first test;
   `no <= -1`; `frame < (float)int`. An int is converted a second time instead of copied.
   Next idea: an inline function for the search, or for the step to the next key. */
/* What the interpolation reads out of the keys of a track; it lies in the scratch pad. */
struct HERMITE_WORK {
    f32 value[2];
    f32 tangent[2]; /* 0x08 */
    union {
        u16 time;
        u8 time_byte[2];
    };              /* 0x10 */
};

/* The keys are packed, so that a time may lie on an odd address. */
#define READ_TIME(p) (wk->time_byte[0] = ((u8*)(p))[0], wk->time_byte[1] = ((u8*)(p))[1], wk->time)

int HermiteInterpolation(_HERMITE_SET* set, float* value, u16* key_no, bool linear)
{
    HERMITE_WORK* wk = (HERMITE_WORK*)SCRATCH_PAD;
    u16* now = key_no - 1;
    f32 frame = set->frame;
    f32 result = 0.0f;
    f32 from_time = 0.0f;
    f32 to_time = 0.0f;
    u32 p = set->key;

    for (int i = 0; i < 3; i++) {
        u16* time = (u16*)(p + 2);
        now++;
        bool done = false;
        int num = READ_TIME((u16*)p);
        u32 key = p + num * 2 + 2;
        p = key + Fcc_next_axis_addr(set->type, num);
        int count = num;
        if (frame >= set->max_frame) {
            if ((set->field_0x8 & 6) == 4) {
                frame -= set->max_frame;
                if (!(set->field_0x8 & 8)) {
                    *now = 0;
                }
            } else {
                get_key_tbl[set->type](key, count - 1, 0, wk->value, wk->tangent);
                done = true;
                result = wk->value[0];
                count = 0;
            }
        }
        int no = 0;
        if (!(set->field_0x8 & 8)) {
            no = *now;
        }
        for (; count; count--) {
            from_time = READ_TIME(&time[no]);
            f32 now_time = from_time;
            if (now_time == frame) {
                get_key_tbl[set->type](key, no, 0, wk->value, wk->tangent);
                result = wk->value[0];
                if (!(set->field_0x8 & 8)) {
                    *now = no;
                }
                done = true;
                break;
            }
            if (now_time < frame) {
                int next = no + 1;
                if (next > num - 1) {
                    next = 0;
                }
                to_time = READ_TIME(&time[next]);
                if (frame < to_time) {
                    get_key_tbl[set->type](key, no, next, wk->value, wk->tangent);
                    if (!(set->field_0x8 & 8)) {
                        *now = no;
                    }
                    break;
                }
            }
            if ((set->field_0x8 & 1) || frame < now_time) {
                no--;
                if (no < 0) {
                    no = num - 1;
                }
            } else {
                no++;
                if (no > num - 1) {
                    no = 0;
                }
            }
        }
        if (!done) {
            f32 t = (frame - from_time) / (to_time - from_time);
            if (linear) {
                result = t * wk->value[1] + (1.0f - t) * wk->value[0];
            } else {
                result = hermite(wk->value, wk->tangent, t);
            }
        }
        value[i] = result;
    }
    return 0;
}
