/* HermiteExport__13CameraControlP12_CAMERA_DATAPUc: best 97.01%, flow; same number of instructions (268).
   Three things differ: 1. k1: the game has `beqz; daddu t1,v1`, ours `movn` (13 forms of the minimum tried, all movn).
   2. the three copy loops: the game adds `v1, a0` (index first), ours `a0, v1`; with a plain 4-byte union
   (`union { f32 f; u8 b[4]; } value = { now };`) the order is right, but it lies at 4($sp) and its `sw zero; lw; or` is folded.
   3. `sw zero, 0x10(sp); lw; mfc1; or; sw` comes from `value.f = 0.0f; value.bits |= bits of now`; probably the real source is an
   initialiser or an inline function that writes 4 bytes (the frame of an inline function is a 16-byte slot, too).
   Next idea: an inline function for the bytes with the union inside, for the first use and for the last two. */

union FLOAT_BYTE {
    f32 f;
    u32 bits;
    u8 b[16];          /* any type of more than 4 bytes or that forces BLKmode puts it at 0x10($sp) as in the game */
};

union FLOAT_BITS {
    f32 f;
    u32 bits;
};

static inline u32 floatBits(f32 f)
{
    FLOAT_BITS t;

    t.f = f;
    return t.bits;
}

/* The bytes of a value behind p */
#define PUT_BYTES(p, value)             \
    for (n = 0; n < 4; n++) {           \
        *p++ = (value).b[n];            \
    }

/* The camera as a motion file, for CameraMotion */
int CameraControl::HermiteExport(_CAMERA_DATA* data, u8* p)
{
    u8* buf = p;
    u16 type;
    int i;
    int j;
    int k;
    int n;

    *(u16*)p = (data->num - 1) * 30;
    p += 2;
    *p++ = 4;
    for (i = 0; i < 4; i++) {
        switch (i) {
        case 0:
        case 1:
            type = 4;
            p[0] = ((u8*)&type)[0];
            p[1] = ((u8*)&type)[1];
            break;
        case 2:
        case 3:
            type = 2;
            p[0] = ((u8*)&type)[0];
            p[1] = ((u8*)&type)[1];
            break;
        }
        p += 2;
    }
    for (i = 0; i < 4; i++) {
        *p++ = i;
    }
    *p++ = 0;
    *(u32*)p = 0;
    p += 4;
    u32* key = (u32*)p;
    for (i = 0; i < 4; i++) {
        *(u32*)p = 0;
        p += 4;
    }
    u16* time;
    for (i = 0; i < 4; i++) {
        key[i] = p - buf;
        for (j = 0; j < 3; j++) {
            f32 now;
            f32 next;
            f32 prev;

            next = prev = now = 0.0f;
            *(u16*)p = data->num;
            p += 2;
            time = (u16*)p;
            for (k = 0; k < data->num; k++) {
                if (data->time == NULL) {
                    *(u16*)p = k * 30;
                } else {
                    *(u16*)p = data->time[k];
                }
                p += 2;
            }
            for (k = 0; k < data->num; k++) {
                int k1 = k + 1;
                int last = data->num - 1;
                if (last < k1) {
                    k1 = last;
                }
                int k0 = k - 1 > -1 ? k - 1 : 0;

                switch (i) {
                case 0:
                    now = ((f32*)&data->pos[k])[j];
                    prev = ((f32*)&data->pos[k0])[j];
                    next = ((f32*)&data->pos[k1])[j];
                    break;
                case 1:
                    now = ((f32*)&data->target[k])[j];
                    prev = ((f32*)&data->target[k0])[j];
                    next = ((f32*)&data->target[k1])[j];
                    break;
                case 2:
                    now = data->roll[k];
                    prev = data->roll[k0];
                    next = data->roll[k1];
                    break;
                case 3:
                    now = data->fovy[k];
                    prev = data->fovy[k0];
                    next = data->fovy[k1];
                    now *= PI / 180.0f;
                    prev *= PI / 180.0f;
                    next *= PI / 180.0f;
                    break;
                }
                FLOAT_BYTE value;
                value.f = 0.0f;
                value.bits |= floatBits(now);
                PUT_BYTES(p, value);
                f32 t0 = time[k] - time[k0];
                f32 t1 = time[k1] - time[k];
                f32 speed;
                if (k == 0) {
                    speed = (next - now) / t1;
                } else if (data->num - 1 == k) {
                    speed = (now - prev) / t0;
                } else {
                    f32 speed0 = (now - prev) / t0;
                    f32 speed1 = (next - now) / t1;
                    speed = (t1 * speed0 + t0 * speed1) / (t0 + t1);
                }
                value.f = speed * t0;
                PUT_BYTES(p, value);
                PUT_BYTES(p, value);
            }
        }
        int rest = (p - buf) % 4;
        if (rest) {
            rest = 4 - rest;
            for (j = 0; j < rest; j++) {
                *p++ = 0;
            }
        }
    }
    *(u16*)buf = time[data->num - 1];
    return p - buf;
}
