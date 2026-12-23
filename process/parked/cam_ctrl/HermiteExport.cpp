/* HermiteExport__13CameraControlP12_CAMERA_DATAPUc: best 20.7%, flow.
   first draft, only compiled once. Reading of the file format is complete. The value goes into the four bytes at 0x10(sp) with `sw zero; lw; mfc1; or; sw`: a union cleared through its u32 and then `|=`; two unions, not one. Look at the difference block by block first. */

union FLOAT_BYTE {
    f32 f;
    u8 b[4];
    u32 bits;
};

static inline void putBytes(u8*& p, const FLOAT_BYTE& value)
{
    for (int i = 0; i < 4; i++) {
        *p++ = value.b[i];
    }
}

/* The camera as a motion file, for CameraMotion */
int CameraControl::HermiteExport(_CAMERA_DATA* data, u8* buf)
{
    u8* p = buf;
    u16 type;
    int i;
    int j;
    int k;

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

            prev = next = now = 0.0f;
            *(u16*)p = data->num;
            p += 2;
            time = (u16*)p;
            for (k = 0; k < data->num; k++) {
                *(u16*)p = data->time ? data->time[k] : k * 30;
                p += 2;
            }
            for (k = 0; k < data->num; k++) {
                int k1 = data->num - 1 < k + 1 ? data->num - 1 : k + 1;
                int k0 = k - 1 > -1 ? k - 1 : 0;
                FLOAT_BYTE value;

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
                value.f = now;
                putBytes(p, value);
                f32 t0 = time[k] - time[k0];
                f32 t1 = time[k1] - time[k];
                f32 speed;
                if (k == 0) {
                    speed = (next - now) / t1;
                } else if (k == data->num - 1) {
                    speed = (now - prev) / t0;
                } else {
                    speed = (t1 * ((now - prev) / t0) + t0 * ((next - now) / t1)) / (t0 + t1);
                }
                value.f = speed * t0;
                putBytes(p, value);
                putBytes(p, value);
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
